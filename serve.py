#!/usr/bin/env python3
import sys
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer


class RequestHandler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs, directory='.')

    def do_GET(self):
        if self.path == '/':
            self.path = '/wasm/piptower.html'
        elif not self.path.startswith('/src/'):
            self.path = '/wasm' + self.path
        super().do_GET()

    def end_headers(self):
        self.send_header('Cross-Origin-Opener-Policy', 'same-origin')
        self.send_header('Cross-Origin-Embedder-Policy', 'require-corp')
        self.send_header("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0")
        self.send_header("Pragma", "no-cache")
        self.send_header("Expires", "0")
        super().end_headers()


if __name__ == '__main__':
    port = 8000
    if len(sys.argv) > 1:
        port = int(sys.argv[-1])
    server = ThreadingHTTPServer(('127.0.0.1', port), RequestHandler)
    print('Serving at http://127.0.0.1:%d/ ...' % port)
    server.serve_forever()
