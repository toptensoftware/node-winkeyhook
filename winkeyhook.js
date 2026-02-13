import bindings from 'bindings';
import { fileURLToPath } from 'url';
import { dirname } from 'path';
import { codeOfKey } from "./keycodes.js";

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);

// Load native addon
const native = bindings({
    bindings: 'rawinput',
    module_root: __dirname
});

let _running = false;
let hookedKeys = new Map();
let monitorCallbacks = [];

function start() 
{
    if (_running) return;

    native.start((event) => {

        // Call monitor callbacks
        for (let m of monitorCallbacks)
            m(event);

        // Call hooked key handlers
        let handlers = hookedKeys.get(event.vkey);
        if (handlers) 
        {
            for (let h of [...handlers]) 
            {
                h.callback(event);
            }
        }

    });

    process.on('exit', stop);
    process.on('SIGINT', stop);
    process.on('SIGTERM', stop);

    _running = true;
}

function stop()
{
    if (!_running) return;

    process.off('exit', stop);
    process.off('SIGINT', stop);
    process.off('SIGTERM', stop);

    native.stop();
    _running = false;
}


function update() 
{
    // Stop if no-one interested
    if (monitorCallbacks.length == 0 && hookedKeys.size == 0)
    {
        stop();
        return;
    }

    // Make sure started
    start();

    // Setup key filter
    let filter = [];

    // Receive all keys
    if (monitorCallbacks.length != 0)
        filter.push({ vkey: 0, suppress: false });

    // Suppress hooked keys
    for (let [vkey, handlers] of hookedKeys.entries()) 
    {
        // If any handler wants suppression, set suppress to true
        let suppress = handlers.some(h => h.suppress);
        filter.push({ vkey, suppress });
    }
    // Set it
    native.setKeyFilter(filter);
}   



export function hookKey(vkey, callback)
{
    if (typeof(vkey) === 'string')
        vkey = codeOfKey(vkey);

    // Create entry
    let e = {
        vkey, 
        callback,
        suppress: true
    }

    // Add to map
    if (!hookedKeys.has(vkey)) {
        hookedKeys.set(vkey, []);
    }
    hookedKeys.get(vkey).push(e);
    update();

    // Return a function to unhook
    return () => {
        let arr = hookedKeys.get(vkey);
        if (!arr) return;
        let index = arr.indexOf(e);
        if (index !== -1) {
            arr.splice(index, 1);
            if (arr.length === 0) {
                hookedKeys.delete(vkey);
            }
        }
        update();
    }
}

export function monitorKeys(callback)
{
    monitorCallbacks.push(callback);
    update();
    return function()
    {
        let index = monitorCallbacks.indexOf(callback);
        if (index != -1)
        {
            monitorCallbacks.splice(index, 1);
            update();
            callback = null;
        }
    }
}


