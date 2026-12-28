# OldGenCraft WebAssembly build

This target compiles the repository's existing C++ gameplay, world, GUI, input, sound and OpenGL renderer sources for browsers. It is not a JavaScript recreation.

## Build

Install and activate the Emscripten SDK, then from the repository root run:

```sh
make -f Makefile.web -j2
```

The browser app is written to `build/web/`. The generated files include `index.html`, `oldgencraft.js`, `oldgencraft.wasm` and the Emscripten-preloaded `oldgencraft.data` file.

GitHub Actions builds the same target on pushes to the `web/emscripten-port` branch and publishes a downloadable Actions artifact.

## Run locally

The build uses WebAssembly pthreads for the existing background chunk workers. Browsers require cross-origin isolation for SharedArrayBuffer, so do not open `index.html` directly as a `file://` URL.

From the repository root:

```sh
python3 serve_web.py
```

Then open http://127.0.0.1:8000.

The server adds the COOP/COEP headers required by the browser. The same headers are included in `web/_headers` for Netlify-style static hosting and `vercel.json` for Vercel.

## Minecraft files

The repository's `data/` directory is intentionally incomplete. The upstream README requires your own Minecraft: Java Edition files and the `tools/get_minecraft_files.pyw` extractor to complete it. This browser page includes a directory picker: select the resulting `data/` folder. The selected files are written to this browser's IndexedDB-backed persistent filesystem and override the source-controlled data files. They are not uploaded to GitHub.

## Known constraints

- The renderer uses desktop OpenGL compatibility calls. Emscripten's legacy OpenGL emulation is enabled over WebGL 2, but this needs runtime testing and may require further renderer changes.
- The browser target uses pthreads. Static hosting must send `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp`.
- The first browser build is experimental. Build success alone does not prove every game screen, shader, sound path or save operation works in all browsers.
