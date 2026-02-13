const keyCodes = [
  // Mouse buttons
  { vk: 0x01, name: "LeftMouseButton" },
  { vk: 0x02, name: "RightMouseButton" },
  { vk: 0x04, name: "MiddleMouseButton" },
  { vk: 0x05, name: "XButton1" },
  { vk: 0x06, name: "XButton2" },

  // Control keys
  { vk: 0x08, name: "Backspace" },
  { vk: 0x09, name: "Tab" },
  { vk: 0x0C, name: "Clear" },
  { vk: 0x0D, name: "Enter" },
  { vk: 0x10, name: "Shift" },
  { vk: 0x11, name: "Control" },
  { vk: 0x12, name: "Alt" },
  { vk: 0x13, name: "Pause" },
  { vk: 0x14, name: "CapsLock" },
  { vk: 0x1B, name: "Escape" },
  { vk: 0x20, name: "Space" },
  { vk: 0x21, name: "PageUp" },
  { vk: 0x22, name: "PageDown" },
  { vk: 0x23, name: "End" },
  { vk: 0x24, name: "Home" },
  { vk: 0x25, name: "ArrowLeft" },
  { vk: 0x26, name: "ArrowUp" },
  { vk: 0x27, name: "ArrowRight" },
  { vk: 0x28, name: "ArrowDown" },
  { vk: 0x2C, name: "PrintScreen" },
  { vk: 0x2D, name: "Insert" },
  { vk: 0x2E, name: "Delete" },

  // Number keys (top row)
  { vk: 0x30, name: "0" },
  { vk: 0x31, name: "1" },
  { vk: 0x32, name: "2" },
  { vk: 0x33, name: "3" },
  { vk: 0x34, name: "4" },
  { vk: 0x35, name: "5" },
  { vk: 0x36, name: "6" },
  { vk: 0x37, name: "7" },
  { vk: 0x38, name: "8" },
  { vk: 0x39, name: "9" },

  // Letters
  { vk: 0x41, name: "A" },
  { vk: 0x42, name: "B" },
  { vk: 0x43, name: "C" },
  { vk: 0x44, name: "D" },
  { vk: 0x45, name: "E" },
  { vk: 0x46, name: "F" },
  { vk: 0x47, name: "G" },
  { vk: 0x48, name: "H" },
  { vk: 0x49, name: "I" },
  { vk: 0x4A, name: "J" },
  { vk: 0x4B, name: "K" },
  { vk: 0x4C, name: "L" },
  { vk: 0x4D, name: "M" },
  { vk: 0x4E, name: "N" },
  { vk: 0x4F, name: "O" },
  { vk: 0x50, name: "P" },
  { vk: 0x51, name: "Q" },
  { vk: 0x52, name: "R" },
  { vk: 0x53, name: "S" },
  { vk: 0x54, name: "T" },
  { vk: 0x55, name: "U" },
  { vk: 0x56, name: "V" },
  { vk: 0x57, name: "W" },
  { vk: 0x58, name: "X" },
  { vk: 0x59, name: "Y" },
  { vk: 0x5A, name: "Z" },

  // Windows / system
  { vk: 0x5B, name: "LeftWindows" },
  { vk: 0x5C, name: "RightWindows" },
  { vk: 0x5D, name: "Applications" },
  { vk: 0x5F, name: "Sleep" },

  // Numpad
  { vk: 0x60, name: "NumPad0" },
  { vk: 0x61, name: "NumPad1" },
  { vk: 0x62, name: "NumPad2" },
  { vk: 0x63, name: "NumPad3" },
  { vk: 0x64, name: "NumPad4" },
  { vk: 0x65, name: "NumPad5" },
  { vk: 0x66, name: "NumPad6" },
  { vk: 0x67, name: "NumPad7" },
  { vk: 0x68, name: "NumPad8" },
  { vk: 0x69, name: "NumPad9" },
  { vk: 0x6A, name: "NumPadMultiply" },
  { vk: 0x6B, name: "NumPadAdd" },
  { vk: 0x6D, name: "NumPadSubtract" },
  { vk: 0x6E, name: "NumPadDecimal" },
  { vk: 0x6F, name: "NumPadDivide" },
  { vk: 0x10D, name: "NumPadEnter" },  // Custom VK code (Windows uses VK_RETURN for both)

  // Function keys
  { vk: 0x70, name: "F1" },
  { vk: 0x71, name: "F2" },
  { vk: 0x72, name: "F3" },
  { vk: 0x73, name: "F4" },
  { vk: 0x74, name: "F5" },
  { vk: 0x75, name: "F6" },
  { vk: 0x76, name: "F7" },
  { vk: 0x77, name: "F8" },
  { vk: 0x78, name: "F9" },
  { vk: 0x79, name: "F10" },
  { vk: 0x7A, name: "F11" },
  { vk: 0x7B, name: "F12" },
  { vk: 0x7C, name: "F13" },
  { vk: 0x7D, name: "F14" },
  { vk: 0x7E, name: "F15" },
  { vk: 0x7F, name: "F16" },
  { vk: 0x80, name: "F17" },
  { vk: 0x81, name: "F18" },
  { vk: 0x82, name: "F19" },
  { vk: 0x83, name: "F20" },
  { vk: 0x84, name: "F21" },
  { vk: 0x85, name: "F22" },
  { vk: 0x86, name: "F23" },
  { vk: 0x87, name: "F24" },

  // Lock keys
  { vk: 0x90, name: "NumLock" },
  { vk: 0x91, name: "ScrollLock" },

  // Modifiers (left/right)
  { vk: 0xA0, name: "LeftShift" },
  { vk: 0xA1, name: "RightShift" },
  { vk: 0xA2, name: "LeftControl" },
  { vk: 0xA3, name: "RightControl" },
  { vk: 0xA4, name: "LeftAlt" },
  { vk: 0xA5, name: "RightAlt" },

  // Browser navigation keys
  { vk: 0xA6, name: "BrowserBack" },
  { vk: 0xA7, name: "BrowserForward" },
  { vk: 0xA8, name: "BrowserRefresh" },
  { vk: 0xA9, name: "BrowserStop" },
  { vk: 0xAA, name: "BrowserSearch" },
  { vk: 0xAB, name: "BrowserFavorites" },
  { vk: 0xAC, name: "BrowserHome" },

  // Volume keys
  { vk: 0xAD, name: "VolumeMute" },
  { vk: 0xAE, name: "VolumeDown" },
  { vk: 0xAF, name: "VolumeUp" },

  // Media keys
  { vk: 0xB0, name: "MediaNextTrack" },
  { vk: 0xB1, name: "MediaPreviousTrack" },
  { vk: 0xB2, name: "MediaStop" },
  { vk: 0xB3, name: "MediaPlayPause" },

  // Launch keys
  { vk: 0xB4, name: "LaunchMail" },
  { vk: 0xB5, name: "LaunchMediaSelect" },
  { vk: 0xB6, name: "LaunchApp1" },
  { vk: 0xB7, name: "LaunchApp2" },

  // OEM / punctuation
  { vk: 0xBA, name: "Semicolon" },
  { vk: 0xBB, name: "Equals" },
  { vk: 0xBC, name: "Comma" },
  { vk: 0xBD, name: "Minus" },
  { vk: 0xBE, name: "Period" },
  { vk: 0xBF, name: "Slash" },
  { vk: 0xC0, name: "Backtick" },
  { vk: 0xDB, name: "LeftBracket" },
  { vk: 0xDC, name: "Backslash" },
  { vk: 0xDD, name: "RightBracket" },
  { vk: 0xDE, name: "Quote" }
];

const vkeyNameMap = new Map();
const vkeyCodeMap = new Map();
for (const entry of keyCodes) {
  vkeyNameMap.set(entry.vk, entry);
  vkeyCodeMap.set(entry.name, entry);
}

export function nameOfKey(vkey) {
  const entry = vkeyNameMap.get(vkey);
  return entry ? entry.name : `Unknown(0x${vkey.toString(16)})`;
}

export function codeOfKey(name) {
  if (typeof(name) === 'number')
    return name;
  const entry = vkeyCodeMap.get(name);
  return entry ? entry.vk : 0;
}   

