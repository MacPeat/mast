# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# tests/launching/server.py FOLDER: the files of a folder, in the place of Microsoft's, see MAST_DOWNLOADS in host/addons.m. The port goes to
# FOLDER/port, and each request to FOLDER/asked. FOLDER/how says what goes wrong: `cut`, `gone`, `away` or `slow`.
import http.server, os, sys, time
folder = sys.argv[1]
def how():
    try: return open(os.path.join(folder, 'how')).read().strip()
    except OSError: return ''
class Files(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        with open(os.path.join(folder, 'asked'), 'a') as f: f.write(self.path + ' ' + self.headers.get('User-Agent', '') + '\n')
        name, what = os.path.join(folder, os.path.basename(self.path)), how()
        if what == 'away':
            self.send_response(302); self.send_header('Location', 'http://localhost:%d%s' % (self.server.server_port, self.path)); self.end_headers(); return
        if what == 'gone' or not os.path.isfile(name): self.send_error(404); return
        data = open(name, 'rb').read()
        self.send_response(200); self.send_header('Content-Length', str(len(data))); self.end_headers()
        if what == 'cut': data = data[:len(data) // 2]
        for at in range(0, len(data), 65536):
            try: self.wfile.write(data[at:at + 65536])
            except OSError: return      # the one that asked has stopped
            if what == 'slow': time.sleep(0.05)
    def log_message(self, *a): pass
server = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Files)
with open(os.path.join(folder, 'port.new'), 'w') as f: f.write(str(server.server_port))
os.rename(os.path.join(folder, 'port.new'), os.path.join(folder, 'port'))
server.serve_forever()
