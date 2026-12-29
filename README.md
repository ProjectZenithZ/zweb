# zweb

Browser platform runtime for Project Zenith (`zlang` WASM target) — provides the `zreact.PlatformHost` DOM reconciler backend, Canvas 2D drawing API, browser file picker / downloads, and Cache API asset persistence with zero app-level JavaScript.

## Features

- **`WebHost`** (`implements zreact.PlatformHost`):
  - Generic DOM patch applier (`create`, `createText`, `setText`, `setAttr`, `removeAttr`, `remove`, `bindEvent`) with SVG namespace support
  - Declarative `<title>...</title>` hoisting to `document.title` and imperative `WebHost.setTitle(String)`
  - `WebHost.openFilePicker`, `WebHost.downloadBytes`, `WebHost.sleepMs`, `WebHost.log`
- **`Canvas2d`**: Immediate-mode HTML5 2D canvas drawing (`begin`, `clear`, `setFill`, `fillRect`, `setStroke`, `setLineWidth`, `strokeLine`, `nowMs`, `end`)
- **`WebCache`**: Browser Cache API + Emscripten FS bridge for caching large binary assets (e.g. ONNX models) across reloads

## Usage

Add `zweb` to `dependencies` in `z-package.json`. Its `targets.wasm` manifest automatically injects `zweb_init.js` and compiles `zweb_wasm.c` when building with `z build --wasm`.
