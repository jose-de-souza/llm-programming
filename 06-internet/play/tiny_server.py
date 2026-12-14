#!/usr/bin/env python3
"""A web server in one file, stdlib only — the web is simpler than it looks.

HTTP (Berners-Lee, 1989-91) is just text over a socket: the browser sends
"GET /path", the server sends headers and a page back. Run me and point a
browser at the printed address; every request is logged so you can SEE the
protocol happen. Then try: curl -v http://localhost:8000/hello

    python3 tiny_server.py [port]
"""

import sys
from http.server import BaseHTTPRequestHandler, HTTPServer

PAGE = """<!doctype html>
<title>tiny server</title>
<h1>Hello from {path}</h1>
<p>This page travelled to you as plain text over a TCP socket,
exactly as Berners-Lee designed it in 1990.</p>
<p>Try another path: <a href="/anything/you/like">/anything/you/like</a></p>
"""


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        body = PAGE.format(path=self.path).encode()
        self.send_response(200)                    # "HTTP/1.0 200 OK"
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()                         # blank line = headers done
        self.wfile.write(body)                     # then the page itself


if __name__ == "__main__":
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8000
    print(f"serving on http://localhost:{port}  (Ctrl+C to stop)")
    HTTPServer(("127.0.0.1", port), Handler).serve_forever()
