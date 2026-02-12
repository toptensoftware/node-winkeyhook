#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <napi.h>
#include <atomic>
#include <thread>
#include <unordered_map>
#include <mutex>
#include <unordered_set>

// Hook state
static std::thread g_hookThread;
static std::atomic<bool> g_hookRunning{ false };
static HHOOK g_hookHandle = nullptr;
static DWORD g_hookThreadId = 0;

// Event callback to JavaScript
static Napi::ThreadSafeFunction g_hookTsfn;
static bool g_hookCallbackSet = false;

// Key filter: maps virtual key code -> suppress flag
// If empty, all keys are captured. If non-empty, only keys in the map are captured.
// The bool value indicates whether to suppress that key.
static std::unordered_map<DWORD, bool> g_keyFilter;
static std::mutex g_keyFilterMutex;

// Event structure for passing to JavaScript
struct KeyEvent {
    DWORD timestamp;
    DWORD vkey;
    DWORD scancode;
    bool down;
    bool suppressed;
    bool repeat;
};

// Custom VK code for NumPad Enter (Windows uses VK_RETURN for both Enter keys)
#define VK_NUMPAD_ENTER 0x10D

// Normalize numpad keys to always use numpad VK codes regardless of NumLock state
// When NumLock is off, Windows sends navigation VK codes (VK_HOME, VK_END, etc.)
// but we want to always report VK_NUMPAD0-9, VK_DECIMAL, etc.
// Non-extended keys (no E0 prefix) with numpad scan codes are numpad keys.
// NumPad Enter is special: it HAS the E0 prefix (scan code 0x1C with E0).
DWORD NormalizeNumpadVKey(DWORD vkCode, DWORD scanCode, bool isExtended) {
    if (isExtended) {
        // NumPad Enter: extended key with scan code 0x1C
        if (scanCode == 0x1C && vkCode == VK_RETURN) {
            return VK_NUMPAD_ENTER;
        }
        // Other extended keys are real navigation keys, not numpad
        return vkCode;
    }

    // Map non-extended numpad scan codes to numpad VK codes
    switch (scanCode) {
        case 0x52: return VK_NUMPAD0;
        case 0x4F: return VK_NUMPAD1;
        case 0x50: return VK_NUMPAD2;
        case 0x51: return VK_NUMPAD3;
        case 0x4B: return VK_NUMPAD4;
        case 0x4C: return VK_NUMPAD5;
        case 0x4D: return VK_NUMPAD6;
        case 0x47: return VK_NUMPAD7;
        case 0x48: return VK_NUMPAD8;
        case 0x49: return VK_NUMPAD9;
        case 0x53: return VK_DECIMAL;
        default: return vkCode;
    }
}


static std::unordered_set<DWORD> keysDown;

// ------------------------------------------------------------
// Low-Level Keyboard Hook
// Runs on dedicated thread for minimal latency
// ------------------------------------------------------------
LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    KBDLLHOOKSTRUCT* kbd = (KBDLLHOOKSTRUCT*)lParam;
    DWORD scanCode = kbd->scanCode;
    bool isExtended = (kbd->flags & LLKHF_EXTENDED) != 0;
    bool isKeyDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
    bool isKeyUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);

    // Normalize numpad keys to always use numpad VK codes regardless of NumLock
    DWORD vkCode = NormalizeNumpadVKey(kbd->vkCode, scanCode, isExtended);
    bool isRepeat = isKeyDown && keysDown.contains(vkCode);

    // Track key state for repeat detection
    if (isKeyDown && !isRepeat) 
        keysDown.insert(vkCode);
    else if (isKeyUp)
        keysDown.erase(vkCode);

    // Handle extended keys (E0 prefix) in scan code
    if (isExtended) {
        scanCode |= 0xE000;
    }

    // Check key filter - if filter is non-empty, only process keys in the filter
    bool shouldCapture = false;
    bool filterSuppresses = false;
    {
        std::lock_guard<std::mutex> lock(g_keyFilterMutex);
        if (g_keyFilter.empty()) {
            // No filter - capture all keys
            shouldCapture = true;
        } else {
            auto it = g_keyFilter.find(vkCode);
            if (it == g_keyFilter.end())
                it = g_keyFilter.find(0);
            if (it != g_keyFilter.end()) {
                shouldCapture = true;
                filterSuppresses = it->second;
            }
        }
    }

    // If key is not in filter (and filter is non-empty), pass through without capturing
    if (!shouldCapture) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    bool shouldSuppress = filterSuppresses;
    DWORD now = GetTickCount();


    // Raise event to JavaScript
    if (g_hookCallbackSet && (isKeyDown || isKeyUp)) {
        auto* ev = new KeyEvent{ now, vkCode, scanCode, isKeyDown, shouldSuppress, isRepeat };

        g_hookTsfn.NonBlockingCall(ev, [](Napi::Env env, Napi::Function cb, KeyEvent* ev) {
            Napi::Object obj = Napi::Object::New(env);
            obj.Set("vkey", ev->vkey);
            obj.Set("scancode", ev->scancode);
            obj.Set("down", ev->down);
            obj.Set("suppressed", ev->suppressed);
            obj.Set("repeat", ev->repeat);
            obj.Set("timestamp", static_cast<double>(ev->timestamp));
            cb.Call({ obj });
            delete ev;
        });
    }

    if (shouldSuppress) {
        return 1;  // Suppress this key
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// ------------------------------------------------------------
// Keyboard Hook Thread
// ------------------------------------------------------------
void KeyboardHookThread() {
    g_hookThreadId = GetCurrentThreadId();

    // Install the hook on this thread
    g_hookHandle = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, NULL, 0);
    if (g_hookHandle == nullptr) {
        g_hookRunning = false;
        return;
    }

    // Clear tracked keys
    keysDown.clear();

    // Run message pump - required for low-level hooks
    MSG msg;
    while (g_hookRunning && GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // Cleanup
    if (g_hookHandle != nullptr) {
        UnhookWindowsHookEx(g_hookHandle);
        g_hookHandle = nullptr;
    }
    g_hookThreadId = 0;
}

// Helper to stop the hook thread
void StopHookThread() {
    if (g_hookRunning) {
        g_hookRunning = false;
        if (g_hookThreadId != 0) {
            PostThreadMessage(g_hookThreadId, WM_QUIT, 0, 0);
        }
        if (g_hookThread.joinable()) {
            g_hookThread.join();
        }
        {
            std::lock_guard<std::mutex> lock(g_keyFilterMutex);
            g_keyFilter.clear();
        }
    }
}

// ------------------------------------------------------------
// JS API: start
// Starts the keyboard hook with a callback for events
// ------------------------------------------------------------
Napi::Value Start(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();

    if (!info[0].IsFunction()) {
        Napi::TypeError::New(env, "Expected callback function").ThrowAsJavaScriptException();
        return env.Null();
    }

    if (g_hookRunning) {
        return env.Null();  // Already running
    }

    // Setup ThreadSafeFunction for callbacks
    g_hookTsfn = Napi::ThreadSafeFunction::New(
        env,
        info[0].As<Napi::Function>(),
        "KeyboardHookCallback",
        0,
        1
    );
    g_hookCallbackSet = true;

    // Start hook thread
    g_hookRunning = true;
    g_hookThread = std::thread(KeyboardHookThread);

    // Give thread a moment to start and verify hook installed
    Sleep(10);
    if (!g_hookRunning || g_hookHandle == nullptr) {
        StopHookThread();
        if (g_hookCallbackSet) {
            g_hookTsfn.Release();
            g_hookCallbackSet = false;
        }
        Napi::Error::New(env, "Failed to install keyboard hook").ThrowAsJavaScriptException();
        return env.Null();
    }

    return env.Null();
}

// ------------------------------------------------------------
// JS API: stop
// Stops the keyboard hook
// ------------------------------------------------------------
Napi::Value Stop(const Napi::CallbackInfo& info) {
    StopHookThread();

    if (g_hookCallbackSet) {
        g_hookTsfn.Release();
        g_hookCallbackSet = false;
    }

    return info.Env().Null();
}

// ------------------------------------------------------------
// JS API: setKeyFilter
// Sets the key filter - an array of { vkey: number, suppress: boolean }
// Only keys in the filter will be captured; suppress flag controls suppression
// ------------------------------------------------------------
Napi::Value SetKeyFilter(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();

    if (!info[0].IsArray()) {
        Napi::TypeError::New(env, "Expected array of { vkey: number, suppress: boolean }").ThrowAsJavaScriptException();
        return env.Null();
    }

    Napi::Array arr = info[0].As<Napi::Array>();
    std::unordered_map<DWORD, bool> newFilter;

    for (uint32_t i = 0; i < arr.Length(); i++) {
        Napi::Value item = arr[i];
        if (!item.IsObject()) {
            Napi::TypeError::New(env, "Each item must be an object with vkey and suppress properties").ThrowAsJavaScriptException();
            return env.Null();
        }

        Napi::Object obj = item.As<Napi::Object>();

        if (!obj.Has("vkey") || !obj.Get("vkey").IsNumber()) {
            Napi::TypeError::New(env, "Each item must have a numeric vkey property").ThrowAsJavaScriptException();
            return env.Null();
        }

        DWORD vkey = obj.Get("vkey").As<Napi::Number>().Uint32Value();
        bool suppress = false;

        if (obj.Has("suppress") && obj.Get("suppress").IsBoolean()) {
            suppress = obj.Get("suppress").As<Napi::Boolean>().Value();
        }

        newFilter[vkey] = suppress;
    }

    {
        std::lock_guard<std::mutex> lock(g_keyFilterMutex);
        g_keyFilter = std::move(newFilter);
    }

    return env.Null();
}

// ------------------------------------------------------------
// JS API: clearKeyFilter
// Clears the key filter (captures all keys again)
// ------------------------------------------------------------
Napi::Value ClearKeyFilter(const Napi::CallbackInfo& info) {
    std::lock_guard<std::mutex> lock(g_keyFilterMutex);
    g_keyFilter.clear();
    return info.Env().Null();
}

// ------------------------------------------------------------
// Module initialization
// ------------------------------------------------------------
Napi::Object Init(Napi::Env env, Napi::Object exports) {
    exports.Set("start", Napi::Function::New(env, Start));
    exports.Set("stop", Napi::Function::New(env, Stop));
    exports.Set("setKeyFilter", Napi::Function::New(env, SetKeyFilter));
    exports.Set("clearKeyFilter", Napi::Function::New(env, ClearKeyFilter));
    return exports;
}

NODE_API_MODULE(rawinput, Init)
