"""Modo simples do Drive: device code + drive.file + pasta do app (API fictícia)."""
from pathlib import Path
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import subprocess
import tempfile
import threading
import unittest
from urllib.parse import urlparse, parse_qs

ROOT = Path(__file__).resolve().parents[1]
EMBEDDED = '--embedded=embedded-client-id:embedded-secret'


class DriveSimpleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix='sfm-simple-')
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
        self.tmp = tempfile.TemporaryDirectory(prefix='sfm-simple-data-')
        self.addCleanup(self.tmp.cleanup)
        self.config = Path(self.tmp.name) / 'config'
        self.config.mkdir()
        self.requests = []
        self.token_script = []          # respostas do /token para device_code
        self.existing_folder = None     # id devolvido na busca da pasta do app
        self.created = []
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
                outer.requests.append(('POST', path, form, raw))
                if path == '/device/code':
                    return self.reply(200, {
                        'device_code': 'device-code-secreto',
                        'user_code': 'ABCD-EFGH',
                        'verification_url': 'https://www.google.com/device',
                        'expires_in': 1800, 'interval': 1})
                if path == '/token':
                    if form.get('grant_type') == 'refresh_token':
                        return self.reply(200, {'access_token': 'access-2',
                                                'expires_in': 3600})
                    step = outer.token_script.pop(0) if outer.token_script else 'ok'
                    if step == 'pending':
                        return self.reply(428, {'error': 'authorization_pending'})
                    if step == 'slow':
                        return self.reply(403, {'error': 'slow_down'})
                    if step == 'denied':
                        return self.reply(403, {'error': 'access_denied'})
                    if step == 'expired':
                        return self.reply(400, {'error': 'expired_token'})
                    return self.reply(200, {'access_token': 'access-1',
                                            'refresh_token': 'refresh-simples',
                                            'expires_in': 3600,
                                            'scope': 'https://www.googleapis.com/auth/drive.file'})
                if path == '/drive/v3/files':
                    payload = json.loads(raw)
                    outer.created.append(payload)
                    return self.reply(200, {'id': 'app-folder-id'})
                if path == '/upload/drive/v3/files':
                    body = b'{}'
                    self.send_response(200)
                    self.send_header('Location',
                                     f'http://127.0.0.1:{outer.port}/upload/session-1')
                    self.send_header('Content-Length', str(len(body)))
                    self.end_headers()
                    return self.wfile.write(body)
                return self.reply(404, {'error': {'message': 'not found'}})

            def do_PUT(self):
                length = int(self.headers.get('Content-Length') or 0)
                self.rfile.read(length)
                outer.requests.append(('PUT', urlparse(self.path).path, {}, ''))
                return self.reply(200, {'id': 'uploaded-id'})

            def do_GET(self):
                parsed = urlparse(self.path)
                query = {k: v[0] for k, v in parse_qs(parsed.query).items()}
                outer.requests.append(('GET', parsed.path, query, ''))
                if parsed.path == '/drive/v3/about':
                    return self.reply(200, {'user': {'displayName': 'Pessoa Teste',
                                                     'permissionId': 'perm-1'}})
                if parsed.path == '/drive/v3/files':
                    q = query.get('q', '')
                    if "name='Switch File Manager'" in q:
                        files = ([{'id': outer.existing_folder,
                                   'name': 'Switch File Manager',
                                   'mimeType': 'application/vnd.google-apps.folder',
                                   'createdTime': '2026-01-01T00:00:00Z'}]
                                 if outer.existing_folder else [])
                        return self.reply(200, {'files': files})
                    return self.reply(200, {'files': [
                        {'id': 'file-1', 'name': 'jogo.zip',
                         'mimeType': 'application/zip', 'size': '123',
                         'modifiedTime': '2026-01-02T00:00:00Z'}]})
                if parsed.path.startswith('/drive/v3/files/'):
                    folder_id = parsed.path.rsplit('/', 1)[-1]
                    return self.reply(200, {'id': folder_id,
                                            'name': 'Switch File Manager',
                                            'mimeType': 'application/vnd.google-apps.folder'})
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

    def account(self):
        return json.loads((self.config / 'drive-account.json').read_text())

    def test_device_login_pending_slow_down_and_success(self):
        self.token_script = ['pending', 'slow', 'ok']
        result = self.run_drive('device', EMBEDDED)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('user_code=ABCD-EFGH', result.stdout)
        self.assertIn('device=1', result.stdout)
        self.assertIn('mode=simple', result.stdout)
        # Escopo pedido: só drive.file, nunca o Drive inteiro.
        device_req = [r for r in self.requests if r[1] == '/device/code'][0]
        self.assertEqual(device_req[2]['scope'],
                         'https://www.googleapis.com/auth/drive.file')
        self.assertEqual(device_req[2]['client_id'], 'embedded-client-id')
        polls = [r for r in self.requests
                 if r[1] == '/token' and 'device_code' in r[2]]
        self.assertEqual(len(polls), 3)
        for poll in polls:
            self.assertEqual(poll[2]['grant_type'],
                             'urn:ietf:params:oauth:grant-type:device_code')
        # Conta salva sem google.json: modo simples, cliente embutido, refresh.
        self.assertFalse((self.config / 'google.json').exists())
        account = self.account()
        self.assertEqual(account['mode'], 'simple')
        self.assertEqual(account['client'], 'embedded-client-id')
        self.assertEqual(account['refresh'], 'refresh-simples')
        # Segredos não vazam para a saída.
        self.assertNotIn('device-code-secreto', result.stdout + result.stderr)
        self.assertNotIn('refresh-simples', result.stdout + result.stderr)

    def test_device_login_denied_and_expired_preserve_nothing(self):
        for step, fragment in (('denied', 'recusou'), ('expired', 'expirou')):
            with self.subTest(step=step):
                self.token_script = [step]
                result = self.run_drive('device', EMBEDDED)
                self.assertEqual(result.returncode, 1)
                self.assertIn('device=-1', result.stdout)
                self.assertIn(fragment, result.stderr)
                self.assertFalse((self.config / 'drive-account.json').exists())

    def test_empty_embedded_credential_is_graceful(self):
        result = self.run_drive('simple-available')
        self.assertIn('available=0', result.stdout)
        result = self.run_drive('device')
        self.assertEqual(result.returncode, 1)
        self.assertIn('A conexão com o Google Drive não está disponível nesta versão.', result.stderr)
        self.assertNotIn('acesso completo', result.stderr)
        self.assertEqual(self.requests, [])

    def login_simple(self):
        self.token_script = ['ok']
        result = self.run_drive('device', EMBEDDED)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_app_folder_created_persisted_and_listed(self):
        self.login_simple()
        result = self.run_drive('app-folder', EMBEDDED)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('folder=app-folder-id', result.stdout)
        self.assertIn('file-1|jogo.zip|123', result.stdout)
        self.assertEqual(self.created[0]['name'], 'Switch File Manager')
        self.assertEqual(self.created[0]['parents'], ['root'])
        self.assertEqual(self.account()['folder'], 'app-folder-id')
        # Listagem restrita à pasta do app, nunca à raiz.
        listings = [r for r in self.requests
                    if r[0] == 'GET' and r[1] == '/drive/v3/files'
                    and 'in parents' in r[2].get('q', '')]
        self.assertTrue(listings)
        for listing in listings:
            self.assertIn("'app-folder-id' in parents", listing[2]['q'])

    def test_app_folder_rediscovered_without_creating(self):
        self.existing_folder = 'pasta-existente'
        self.login_simple()
        result = self.run_drive('app-folder', EMBEDDED)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('folder=pasta-existente', result.stdout)
        self.assertEqual(self.created, [])
        self.assertEqual(self.account()['folder'], 'pasta-existente')

    def test_upload_goes_to_app_folder_and_session_restores(self):
        self.login_simple()
        source = Path(self.tmp.name) / 'upload.bin'
        source.write_bytes(b'x' * 100)
        result = self.run_drive('upload-app', str(source), EMBEDDED)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('folder=app-folder-id', result.stdout)
        # Processo novo restaura a sessão simples via refresh, sem google.json.
        result = self.run_drive('app-folder', EMBEDDED)
        self.assertEqual(result.returncode, 0, result.stderr)
        refresh = [r for r in self.requests
                   if r[1] == '/token' and r[2].get('grant_type') == 'refresh_token']
        self.assertTrue(refresh)
        self.assertEqual(refresh[-1][2]['client_id'], 'embedded-client-id')


if __name__ == '__main__':
    unittest.main()
