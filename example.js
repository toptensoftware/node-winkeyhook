import { hookKey, monitorKeys } from "./winkeyhook.js";
import { codeOfKey } from "./keycodes.js";

monitorKeys((ev) => console.log(ev));
hookKey(codeOfKey("F1"), (ev) => console.log(ev));
