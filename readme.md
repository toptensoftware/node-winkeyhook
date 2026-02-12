# node-winkeyhook

Low-level Windows keyboard hook for Node.js.

## Installation

```
npm install --save toptensoftware/node-winkeyhook
```

## Usage

Monitor all keys:

```js
// Monitor keys
let stop = monitorKeys((ev) => console.log(ev));

// Stop monitoring keys
stop();
```

Hook and suppress a particular key:

```js
// Hook the F1 key
let unhook = hookKey(codeOfKey("F1"), (ev) => console.log(ev));

// Unhook
unhook();
```

The event object passed to callbacks contains:

```json
{
  vkey: 112,
  scancode: 59,
  down: true,
  suppressed: true,
  repeat: false,
  timestamp: 114863812
}
```

Helper functions:

* `codeOfKey(keyname)` - gets the key code for a key name
* `nameOfKey(keycode)` - gets the name of a key code



## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
