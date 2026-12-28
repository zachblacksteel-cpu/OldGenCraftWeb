#!/usr/bin/env python3
"""Serve the WebAssembly build with the cross-origin isolation headers it needs."""
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parent / "build" / "web"

class CrossOriginIsolatedHandler(SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        self.send_header("Cross-Origin-Resource-Policy", "same-origin")
        super().end_headers()

if not ROOT.exists():
    raise SystemExit("Web build not found. Run: make -f Makefile.web -j2")

handler = partial(CrossOriginIsolatedHandler, directory=str(ROOT))
server = ThreadingHTTPServer(("127.0.0.1", 8000), handler)
print("OldGenCraft Web is available at http://127.0.0.1:8000")
try:
    server.serve_forever()
except KeyboardInterrupt:
    print("\nStopping web server.")
finally:
    server.server_close()
