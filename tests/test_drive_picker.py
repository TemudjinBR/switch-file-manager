"""Google Picker no modo simples: concessão, persistência e download (API fictícia)."""
from pathlib import Path
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import re
import socket
import subprocess
import tempfile
import threading
import unittest
import urllib.parse
import urllib.request
from urllib.parse import urlparse, parse_qs

ROOT = Path(__file__).resolve().parents[1]
EMBEDDED = '--embedded=embedded-client-id:embedded-secret'
PICKER = '--picker=picker-client-id:picker-secret'
DATA = b'hello'


class DrivePickerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix='sfm-picker-')
        cls.binary = Path(cls.build.name) / 'drive'
        common = ['g++', '-std=c++17', '-O2', '-pthread', '-DHOST_TEST',
                  '-I' + str(ROOT / 'include'), '-I' + str(ROOT / 'tests/stubs')]
        sources = ('tests/host/drive.cpp', 'src/cloud/gdrive.cpp',
                   'src/cloud/download_manager.cpp', 'src/storage/big_file.cpp', 'src/security/oauth.cpp',
                   'src/network/socket_runtime.cpp', 'src/cloud/credential_store.cpp',
                   'src/diagnostics/logger.cpp', 'tests/host/fsdev_rename.cpp')
        subprocess.run([*common, *[str(ROOT / p) for p in sources],
                        '-Wl,--wrap=rename', '-o', str(cls.binary)],
                       check=True, capture_output=True)

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix='sfm-picker-data-')
        self.addCleanup(self.tmp.cleanup)
        self.config = Path(self.tmp.name) / 'config'
        self.config.mkdir()
        self.requests = []
        self.permission = 'perm-1'
        self.about_fail_picker = False
        self.picker_401_once = False
        outer = self

        class Handler(BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def reply(self, status, payload):
                body = json.dumps(payload).encode()
                self.send_response(status)
                self.send_header('Content-Type', 'application/json')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)

            def do_POST(self):
                length = int(self.headers.get('Content-Length') or 0)
                raw = self.rfile.read(length).decode()
                form = {k: v[0] for k, v in parse_qs(raw).items()}
                path = urlparse(self.path).path
                outer.requests.append(('POST', path, form, self.headers.get('Authorization')))
                if path == '/device/code':
                    return self.reply(200, {
                        'device_code': 'device-code-secreto',
                        'user_code': 'ABCD-EFGH',
                        'verification_url': 'https://www.google.com/device',
                        'expires_in': 1800, 'interval': 1})
                if path == '/token':
                    grant = form.get('grant_type')
                    if grant == 'authorization_code':
                        return self.reply(200, {
                            'access_token': 'picker-access',
                            'refresh_token': 'picker-refresh-secreto',
                            'expires_in': 3600,
                            'scope': 'https://www.googleapis.com/auth/drive.file'})
                    if grant == 'refresh_token' and form.get('client_id') == 'picker-client-id':
                        return self.reply(200, {'access_token': 'picker-access-2',
                                                'expires_in': 3600})
                    if grant == 'refresh_token':
                        return self.reply(200, {'access_token': 'access-2',
                                                'expires_in': 3600})
                    return self.reply(200, {'access_token': 'access-1',
                                            'refresh_token': 'refresh-simples',
                                            'expires_in': 3600,
                                            'scope': 'https://www.googleapis.com/auth/drive.file'})
                if path == '/drive/v3/files':
                    return self.reply(200, {'id': 'app-folder-id'})
                return self.reply(404, {'error': {'message': 'not found'}})

            def do_GET(self):
                parsed = urlparse(self.path)
                query = {k: v[0] for k, v in parse_qs(parsed.query).items()}
                outer.requests.append(('GET', parsed.path, query,
                                       self.headers.get('Authorization')))
                if parsed.path == '/drive/v3/about':
                    if outer.about_fail_picker and self.headers.get('Authorization') == 'Bearer picker-access':
                        return self.reply(503, {'error': {'message': 'indisponivel'}})
                    return self.reply(200, {'user': {'displayName': 'Pessoa Teste',
                                                     'permissionId': outer.permission}})
                if parsed.path == '/drive/v3/files':
                    q = query.get('q', '')
                    if "name='Switch File Manager'" in q:
                        return self.reply(200, {'files': []})
                    return self.reply(200, {'files': [
                        {'id': 'file-1', 'name': 'enviado.zip',
                         'mimeType': 'application/zip', 'size': '123',
                         'modifiedTime': '2026-01-02T00:00:00Z'}]})
                if outer.picker_401_once and self.headers.get('Authorization') == 'Bearer picker-access':
                    outer.picker_401_once = False
                    return self.reply(401, {'error': {'message': 'expirado'}})
                if parsed.path.startswith('/drive/v3/files/'):
                    file_id = parsed.path.rsplit('/', 1)[-1]
                    if query.get('alt') == 'media':
                        start, end = 0, len(DATA) - 1
                        match = re.fullmatch(r'bytes (\d+)-(\d+)',
                                             self.headers.get('Range', ''))
                        if match:
                            start, end = int(match.group(1)), int(match.group(2))
                        body = DATA[start:end + 1]
                        self.send_response(206)
                        self.send_header('Content-Range',
                                         f'bytes {start}-{end}/{len(DATA)}')
                        self.send_header('ETag', '"fixture-1"')
                        self.send_header('Content-Length', str(len(body)))
                        self.end_headers()
                        return self.wfile.write(body)
                    names = {'picked-1': 'meu-jogo.zip', 'picked-2': 'outro.rar',
                             'app-folder-id': 'Switch File Manager'}
                    if file_id not in names:
                        return self.reply(404, {'error': {'message': 'not found'}})
                    folder = file_id == 'app-folder-id'
                    return self.reply(200, {
                        'id': file_id, 'name': names[file_id],
                        'mimeType': ('application/vnd.google-apps.folder' if folder
                                     else 'application/zip'),
                        'size': str(len(DATA)), 'version': '1',
                        'md5Checksum': 'abc',
                        'modifiedTime': '2026-01-03T00:00:00Z',
                        'trashed': False})
                return self.reply(404, {'error': {'message': 'not found'}})

        self.server = ThreadingHTTPServer(('127.0.0.1', 0), Handler)
        self.port = self.server.server_address[1]
        self.thread = threading.Thread(target=self.server.serve_forever, daemon=True)
        self.thread.start()
        self.addCleanup(self.server.shutdown)

    def run_drive(self, command, *extra):
        return subprocess.run(
            [str(self.binary), str(self.port), str(self.config), command, *extra],
            capture_output=True, text=True, timeout=60)

    def login_simple(self):
        result = self.run_drive('device', EMBEDDED, PICKER)
        self.assertEqual(result.returncode, 0, result.stderr)

    def free_port(self):
        with socket.socket() as sock:
            sock.bind(('127.0.0.1', 0))
            return sock.getsockname()[1]

    def picker_round(self, return_query):
        """Abre a página local, confere a URL do Picker e cola o retorno."""
        port = self.free_port()
        proc = subprocess.Popen(
            [str(self.binary), str(self.port), str(self.config), 'picker',
             str(port), EMBEDDED, PICKER],
            stdin=subprocess.PIPE, stdout=subprocess.PIPE,
            stderr=subprocess.PIPE, text=True)
        try:
            url = proc.stdout.readline().strip()
            self.assertTrue(url.startswith('http://127.0.0.1:'), url)
            page = urllib.request.urlopen(url, timeout=10).read().decode()
            csrf = re.search(r'name="csrf" value="([^"]+)"', page).group(1)
            auth = re.search(r'href="([^"]+)"', page).group(1)
            params = {k: v[0] for k, v in parse_qs(urlparse(auth).query).items()}
            self.assertEqual(params['client_id'], 'picker-client-id')
            self.assertEqual(params['scope'],
                             'https://www.googleapis.com/auth/drive.file')
            self.assertEqual(params['prompt'], 'consent')
            self.assertEqual(params['trigger_onepick'], 'true')
            self.assertEqual(params['allow_multiple'], 'true')
            self.assertEqual(params['redirect_uri'], 'http://localhost')
            state = params['state']
            returned = 'http://localhost/?' + return_query.replace('{state}', state)
            body = urllib.parse.urlencode({'csrf': csrf, 'u': returned}).encode()
            try:
                response = urllib.request.urlopen(
                    urllib.request.Request(url + '/code', data=body), timeout=10)
                html = response.read().decode()
            except urllib.error.HTTPError as error:
                html = error.read().decode()
            line = proc.stdout.readline().strip()
            return line, html
        finally:
            proc.stdin.write('stop\n')
            proc.stdin.flush()
            proc.wait(timeout=10)

    def account(self):
        return json.loads((self.config / 'drive-account.json').read_text())

    def test_picker_grants_multiple_and_persists(self):
        self.login_simple()
        line, html = self.picker_round(
            'picked_file_ids=picked-1,picked-2,invalido!!&code=auth-code&state={state}')
        self.assertIn('picker=1 added=2 skipped=1', line)
        self.assertIn('já aparecem no Switch', html)
        account = self.account()
        self.assertEqual(account['pickerClient'], 'picker-client-id')
        self.assertEqual([f['id'] for f in account['picked']],
                         ['picked-1', 'picked-2'])
        # Processo novo: lista restaurada do cartão, sem nova concessão.
        result = self.run_drive('picked', EMBEDDED, PICKER)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('picked-1|meu-jogo.zip|5', result.stdout)
        self.assertIn('picked-2|outro.rar|5', result.stdout)
        # Segredos fora da saída.
        self.assertNotIn('picker-refresh-secreto', result.stdout + result.stderr)
        self.assertNotIn('auth-code', result.stdout + result.stderr)

    def test_picker_cancel_and_wrong_state_preserve_session(self):
        self.login_simple()
        line, _ = self.picker_round('error=access_denied&state={state}')
        self.assertIn('picker=-2', line)
        self.assertEqual(self.account()['picked'], [])
        line, html = self.picker_round(
            'picked_file_ids=picked-1&code=auth-code&state=errado')
        self.assertIn('picker=-1', line)
        self.assertIn('não corresponde', html)
        # Sessão simples continua válida depois do cancelamento/erro.
        result = self.run_drive('app-folder', EMBEDDED, PICKER)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_picker_other_account_is_rejected(self):
        self.login_simple()
        self.permission = 'perm-outra'
        line, html = self.picker_round(
            'picked_file_ids=picked-1&code=auth-code&state={state}')
        self.assertIn('picker=-1', line)
        self.assertIn('outra conta Google', html)
        self.assertEqual(self.account()['picked'], [])

    def test_download_picked_uses_picker_token_and_remove_is_local(self):
        self.login_simple()
        line, _ = self.picker_round(
            'picked_file_ids=picked-1&code=auth-code&state={state}')
        self.assertIn('picker=1 added=1', line)
        destination = Path(self.tmp.name) / 'baixado.zip'
        result = self.run_drive('download-picked', str(destination),
                                'picked-1', str(len(DATA)), EMBEDDED, PICKER)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(destination.read_bytes(), DATA)
        media = [r for r in self.requests
                 if r[0] == 'GET' and r[2].get('alt') == 'media']
        self.assertTrue(media)
        self.assertTrue(all(r[3] == 'Bearer picker-access-2' for r in media))
        # Remover da lista é só local: nenhum DELETE/trash no Drive.
        result = self.run_drive('remove-picked', 'picked-1', EMBEDDED, PICKER)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(self.account()['picked'], [])
        self.assertFalse([r for r in self.requests if r[0] in ('DELETE', 'PATCH')])

    def test_picker_identity_query_failure_blocks_grant(self):
        self.login_simple()
        self.about_fail_picker = True
        line, html = self.picker_round(
            'picked_file_ids=picked-1&code=auth-code&state={state}')
        self.assertIn('picker=-1', line)
        self.assertIn('mesma', html)
        self.assertEqual(self.account()['picked'], [])

    def test_picker_401_renews_token_and_retries(self):
        self.login_simple()
        line, _ = self.picker_round(
            'picked_file_ids=picked-1&code=auth-code&state={state}')
        self.assertIn('picker=1 added=1', line)
        self.requests.clear()
        self.picker_401_once = True
        destination = Path(self.tmp.name) / 'baixado.zip'
        result = self.run_drive('download-picked', str(destination),
                                'picked-1', str(len(DATA)), EMBEDDED, PICKER)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(destination.read_bytes(), DATA)
        refreshes = [r for r in self.requests
                     if r[0] == 'POST' and r[1] == '/token'
                     and r[2].get('grant_type') == 'refresh_token'
                     and r[2].get('client_id') == 'picker-client-id']
        self.assertTrue(refreshes)

    def test_picked_appear_in_app_folder_listing(self):
        self.login_simple()
        line, _ = self.picker_round(
            'picked_file_ids=picked-1&code=auth-code&state={state}')
        self.assertIn('picker=1', line)
        result = self.run_drive('app-folder', EMBEDDED, PICKER)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('file-1|enviado.zip|123', result.stdout)
        self.assertIn('picked-1|meu-jogo.zip|5', result.stdout)


if __name__ == '__main__':
    unittest.main()
