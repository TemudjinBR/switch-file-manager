"""Executa main.cpp real com entrada/fonte de host e arquivos temporários."""

from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
import subprocess
import tempfile
import os
import json
import zipfile
import threading
from urllib.parse import urlsplit, parse_qs
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import unittest

import archive_build

ROOT = Path(__file__).resolve().parents[1]


def seed_simple_account(directory):
    record = {
        "schema": 1, "key": "fixture-key", "client": "fixture-id",
        "refresh": "fixture-refresh", "legacy": "fixture-refresh",
        "name": "Conta fictícia", "permission": "permission-fixture",
        "mode": "simple", "folder": "app-folder", "keep": True,
        "enabled": True, "forgotten": False,
    }
    (directory / "drive-account.json").write_text(json.dumps(record))


class FrontendTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory(prefix="sfm-frontend-build-")
        cls.binary = Path(cls.tmp.name) / "frontend"
        obj = Path(cls.tmp.name) / "miniz.o"
        subprocess.run(
            [
                "gcc",
                "-O2",
                "-c",
                str(ROOT / "third_party/miniz/miniz.c"),
                "-o",
                str(obj),
            ],
            check=True,
            capture_output=True,
        )
        qr_obj = Path(cls.tmp.name) / "qrcodegen.o"
        subprocess.run(
            ["gcc", "-O2", "-std=c99", "-c", str(ROOT / "third_party/qrcodegen/qrcodegen.c"), "-o", str(qr_obj)],
            check=True,
            capture_output=True,
        )
        files = [
            "tests/host/frontend.cpp",
            "src/ui/renderer.cpp",
            "src/ui/menu_view.cpp",
            "src/ui/dialog.cpp",
            "src/ui/guide.cpp",
            "src/ui/operation_panel.cpp",
            "src/ui/about_view.cpp",
            "src/ui/splash_view.cpp",
            "src/ui/home_led.cpp",
            "src/core/paths.cpp",
            "src/storage/filesystem.cpp",
            "src/storage/operations.cpp",
            "src/storage/migration.cpp",
            "src/security/path_policy.cpp",
            "src/security/oauth.cpp",
            "src/archives/zipx.cpp",
            "src/archives/sevenz.cpp",
            "src/network/socket_runtime.cpp",
            "src/network/wifi_transfer.cpp",
            "src/network/torrent.cpp",
            "src/network/torrent_net.cpp",
            "src/store/catalog.cpp",
            "src/store/catalog_net.cpp",
            "src/store/images.cpp",
            "src/store/library.cpp",
            "src/store/cover_queue.cpp",
            "src/store/download_queue.cpp",
            "src/cloud/gdrive.cpp",
            "src/cloud/session_preparation.cpp",
            "src/cloud/download_manager.cpp", "src/storage/big_file.cpp",
            "src/cloud/credential_store.cpp",
            "src/diagnostics/logger.cpp",
            "tests/host/download_fsdev.cpp",
            "tests/host/size_stat_faults.cpp",
            "src/diagnostics/build_info.cpp",
            "src/updates/update_core.cpp",
            "src/updates/update_service.cpp",
            "src/network/update_http.cpp",
            "tests/host/game_install_host.cpp",
            "src/install/install_link.cpp",
            "src/install/title_info.cpp",
            "src/storage/space_cleanup.cpp",
            "src/install/package_verify.cpp",
            "src/install/save_backup.cpp",
        ]
        if os.environ.get("SFM_FRONTEND_BASE"):
            baseline = subprocess.check_output(
                ["git", "show", os.environ["SFM_FRONTEND_BASE"] + ":src/app/main.cpp"],
                cwd=ROOT,
            )
            main = Path(cls.tmp.name) / "base-main.cpp"
            main.write_bytes(baseline)
            original = (ROOT / "tests/host/frontend.cpp").read_text()
            front = Path(cls.tmp.name) / "frontend.cpp"
            front.write_text(
                original.replace('"../../src/app/main.cpp"', '"' + str(main) + '"')
            )
            files[0] = str(front)
        subprocess.run(
            ["python3", str(ROOT / "scripts/prepare.py")],
            check=True,
            capture_output=True,
            env=dict(os.environ, SFM_DRIVE_CLIENT_ID="fixture-id",
                     SFM_DRIVE_CLIENT_SECRET="fixture-secret",
                     SFM_DRIVE_PICKER_CLIENT_ID="fixture-picker-id",
                     SFM_DRIVE_PICKER_CLIENT_SECRET="fixture-picker-secret"),
        )
        result = subprocess.run(
            [
                "g++",
                "-std=c++17",
                "-O1",
                "-pthread",
                "-DHOST_TEST",
                "-ffunction-sections",
                "-fdata-sections",
                *[
                    "-I" + str(ROOT / p)
                    for p in [
                        "include",
                        "tests/stubs",
                        "third_party/stb",
                        "third_party/miniz",
                        "third_party/qrcodegen",
                        "third_party/lzma",
                        "third_party/bzip2",
                        "include/archives",
                        "build/generated",
                    ]
                ],
                *[str(ROOT / p) for p in files],
                str(obj),
                str(qr_obj),
                *archive_build.lzma_objects(cls.tmp.name),
                "-Wl,--gc-sections,--wrap=open,--wrap=close,--wrap=lstat,--wrap=fstat,--wrap=stat,--wrap=mkdir",
                "-o",
                str(cls.binary),
            ],
            capture_output=True,
            text=True,
        )
        if result.returncode:
            raise RuntimeError(result.stderr[-9000:])

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def run_case(self, case):
        with tempfile.TemporaryDirectory(prefix="sfm-frontend-data-") as directory:
            folder = Path(directory) / "sdmc:/fixtures"
            folder.mkdir(parents=True)
            (folder / "folder space").mkdir()
            for name, n, modified in [
                ("zebra.txt", 700, 200),
                ("alpha.zip", 20, 100),
                ("Beta.bin", 300, 300),
            ]:
                (folder / name).write_bytes(b"a" * n)
                os.utime(folder / name, (modified, modified))
            before = {p.name: p.read_bytes() for p in folder.iterdir() if p.is_file()}
            subprocess.run(
                [str(self.binary), case], cwd=directory, check=True, timeout=20
            )
            self.assertEqual(
                before,
                {p.name: p.read_bytes() for p in folder.iterdir() if p.is_file()},
            )

    def run_archive_case(self, case, fixture):
        import sys as _sys
        _sys.path.insert(0, str(ROOT / "tests"))
        from archive_fixture_data import tree
        with tempfile.TemporaryDirectory(prefix="sfm-frontend-arq-") as directory:
            folder = Path(directory) / "sdmc:/arquivos"
            folder.mkdir(parents=True)
            data = (ROOT / "tests/fixtures/archives" / fixture).read_bytes()
            (folder / fixture).write_bytes(data)
            subprocess.run([str(self.binary), case, "sdmc:/arquivos/" + fixture], cwd=directory, check=True, timeout=60)
            out = folder / fixture.rsplit(".", 1)[0]
            if case.endswith("errada"):
                self.assertFalse(out.exists())
            else:
                for rel, content in tree().items():
                    self.assertEqual((out / rel).read_bytes(), content, rel)
            self.assertEqual((folder / fixture).read_bytes(), data)  # o original não muda

    def test_translation_engine_numbers_sentences_and_wrapped_lines(self):
        self.run_case("i18n-engine")

    def test_failed_extraction_removes_only_empty_folders(self):
        self.run_case("empty-tree")

    def test_single_screen_copy_and_paste(self):
        self.run_case("single-copy-paste")

    def test_single_screen_move_and_paste(self):
        self.run_case("single-move-paste")

    def test_7z_with_password_through_the_screens(self):
        self.run_archive_case("ux-7z-senha", "senha.7z")

    def test_7z_wrong_password_creates_nothing(self):
        self.run_archive_case("ux-7z-senha-errada", "senha.7z")

    def test_zip_with_password_through_the_screens(self):
        self.run_archive_case("ux-zip-senha", "aes256.zip")

    def test_store_opens_from_saved_index_and_browses_nine_per_page(self):
        self.run_case("store-library")

    def test_torrent_errors_return_to_the_screen_and_retry(self):
        self.run_case("torrent-screen")

    def test_file_screen_b_goes_home_at_top_level(self):
        self.run_case("file-b-root")

    def test_installed_games_granular_uninstall(self):
        self.run_case("installed-games")

    def test_home_sair_button_exits_app(self):
        self.run_case("home-sair")

    def test_cursor_stays_visible_when_scrolling_down(self):
        self.run_case("scroll-visible")

    def test_home_button_light_follows_option_and_exit(self):
        self.run_case("home-light")

    def test_b_on_home_is_consumed_navigation_floor(self):
        self.run_case("home-b-floor")

    def test_back_returns_one_level_in_actual_menu_chain(self):
        self.run_case("hierarchy")

    def test_long_menu_geometry_stays_inside_screen(self):
        self.run_case("layout-long")

    def test_real_zl_held_then_y_dispatch_selects_all(self):
        self.run_case("selection-combination")

    def test_real_sort_callback_changes_visible_file_order_without_marks(self):
        self.run_case("sort-size")

    def test_sort_preserves_focused_identity_and_marks(self):
        self.run_case("sort-focus")

    def test_real_search_hides_and_clear_restores_entries(self):
        self.run_case("filter-clear")

    def test_all_sort_modes_and_reverse_change_real_rows(self):
        self.run_case("sort-modes")

    def test_all_advanced_selection_options_from_actual_key_sequence(self):
        self.run_case("selection-options")

    def test_plus_resets_deep_menu_without_losing_panel_selection(self):
        self.run_case("plus-reset")

    def test_actual_touch_footer_routes_menu_and_context(self):
        self.run_case("touch-footer")

    def test_actual_progress_pause_continue_cancel_buttons(self):
        self.run_case("progress-controls")

    def test_actual_minus_during_progress_opens_connections_exit_via_plus(self):
        self.run_case("exit-progress")

    def test_local_queue_limit_twenty_executes_copy_and_move_preserving_panels(self):
        self.run_case("queue-smoke")

    def test_favorites_and_history_keep_legacy_persistence_through_real_menu(self):
        self.run_case("favorites-history-smoke")

    def test_size_sort_real_bytes_zero_folders_reverse_focus_and_ties(self):
        self.run_case("size-realistic")

    def test_size_sort_refreshes_stale_path_metadata_from_descriptor(self):
        self.run_case("size-stale")

    def test_size_sort_explains_unknown_instead_of_treating_it_as_zero(self):
        self.run_case("size-unknown")

    def test_actual_menu_about_sort_and_error_frames_render_inside_screen(self):
        with tempfile.TemporaryDirectory(prefix="sfm-frame-fixture-") as directory:
            root = Path(directory)
            (root / "sdmc:/fixtures").mkdir(parents=True)
            (root / "sdmc:/fixtures/Beta.bin").write_bytes(b"fixture")
            for name, size in [
                ("um byte.bin", 1),
                ("nove bytes.bin", 9),
                ("um KiB.bin", 1024),
                ("dois MiB.bin", 2 << 20),
            ]:
                (root / "sdmc:/fixtures" / name).write_bytes(b"a" * size)
            (root / "sdmc:/fixtures/Pasta sem total").mkdir()
            output = Path(os.environ.get("SFM_PREVIEW_OUTPUT", directory))
            output.mkdir(parents=True, exist_ok=True)
            for mode in (
                "preview-menu",
                "preview-sort",
                "preview-size",
                "preview-size-panel",
                "preview-about",
                "preview-error",
                "preview-error-last",
            ):
                image = output / (mode + ".ppm")
                subprocess.run(
                    [str(self.binary), mode, str(image.resolve())],
                    cwd=root,
                    check=True,
                    timeout=15,
                )
                data = image.read_bytes()
                self.assertTrue(data.startswith(b"P6\n1280 720\n255\n"))
                self.assertEqual(len(data.split(b"\n", 3)[3]), 1280 * 720 * 3)

    def test_actual_drive_tree_one_kib_and_three_mib_with_fsdev_conflict(self):
        content = {
            "small": bytes(range(256)) * 4,
            "big": (bytes(range(251)) * ((3 << 20) // 251 + 1))[: 3 << 20],
        }

        class Handler(BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def response(self, code, body, headers=None):
                if isinstance(body, dict):
                    body = json.dumps(body).encode()
                self.send_response(code)
                self.send_header("Content-Length", str(len(body)))
                for key, value in (headers or {}).items():
                    self.send_header(key, value)
                self.end_headers()
                self.wfile.write(body)

            def do_POST(self):
                self.rfile.read(int(self.headers.get("Content-Length", 0)))
                self.response(
                    200,
                    {
                        "access_token": "fixture-access",
                        "refresh_token": "fixture-refresh",
                        "expires_in": 3600,
                    },
                )

            def do_GET(self):
                url = urlsplit(self.path)
                query = parse_qs(url.query)
                if "/about" in url.path:
                    self.response(503, {})
                    return
                if url.path.endswith("/files"):
                    parent = query.get("q", [""])[0]
                    files = (
                        [
                            {
                                "id": "small",
                                "name": "mínimo.bin",
                                "mimeType": "application/octet-stream",
                                "size": "1024",
                            },
                            {
                                "id": "sub",
                                "name": "sub pasta",
                                "mimeType": "application/vnd.google-apps.folder",
                            },
                        ]
                        if "'tree'" in parent
                        else [
                            {
                                "id": "big",
                                "name": "grande.bin",
                                "mimeType": "application/octet-stream",
                                "size": str(3 << 20),
                            }
                        ]
                    )
                    self.response(200, {"files": files})
                    return
                identity = url.path.rsplit("/", 1)[-1]
                data = content[identity]
                if "alt" not in query:
                    self.response(
                        200, {"id": identity, "size": str(len(data)), "version": "1"}
                    )
                    return
                interval = self.headers["Range"].split("=")[1]
                first, last = map(int, interval.split("-"))
                last = min(last, len(data) - 1)
                self.response(
                    206,
                    data[first : last + 1],
                    {
                        "Content-Range": f"bytes {first}-{last}/{len(data)}",
                        "ETag": '"fixture-1"',
                    },
                )

        server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        worker = threading.Thread(target=server.serve_forever, daemon=True)
        worker.start()
        try:
            with tempfile.TemporaryDirectory(prefix="sfm-tree-fixture-") as directory:
                root = Path(directory)
                (root / "sdmc:/fixtures").mkdir(parents=True)
                legacy = root / "legacy"
                legacy.mkdir()
                (legacy / "google.json").write_text(
                    json.dumps(
                        {
                            "installed": {
                                "client_id": "fixture-id",
                                "client_secret": "fixture-secret",
                            }
                        }
                    )
                )
                (legacy / "token.txt").write_text("fixture-refresh")
                seed_simple_account(legacy)
                result = subprocess.run(
                    [str(self.binary), "drive-tree", str(server.server_port)],
                    cwd=root,
                    capture_output=True,
                    text=True,
                    timeout=30,
                    env=dict(os.environ, SFM_TEST_FSDEV_EXCLUSIVE="1"),
                )
                self.assertEqual(result.returncode, 0, result.stderr)
                tree = root / "sdmc:/fixtures/Árvore de teste"
                self.assertEqual((tree / "mínimo.bin").read_bytes(), content["small"])
                self.assertEqual(
                    (tree / "sub pasta/grande.bin").read_bytes(), content["big"]
                )
                self.assertEqual((legacy / "token.txt").read_text(), "fixture-refresh")
        finally:
            server.shutdown()
            server.server_close()
            worker.join()

    def test_destructive_confirmation_defaults_to_cancel_even_if_caller_requests_other(
        self,
    ):
        self.run_case("ux-confirm-default")

    def test_right_stick_navigates_real_menu_and_file_list(self):
        self.run_case("ux-right-menu")
        self.run_case("ux-right-list")

    def test_two_sticks_cannot_move_focus_twice(self):
        self.run_case("ux-both-menu")

    def test_visible_help_touch_opens_guide_without_exiting(self):
        self.run_case("ux-help-touch")

    def test_minus_opens_quick_menu_and_back_preserves_operations(self):
        self.run_case("ux-quick-cancel")

    def test_quick_menu_cannot_reenter_drive_during_operation(self):
        self.run_case("ux-quick-busy")

    def test_exit_from_main_menu_requires_explicit_confirmation(self):
        self.run_case("ux-main-exit")

    def test_clear_favorites_changes_only_references_and_persists(self):
        self.run_case("ux-fav-clear")

    def test_cancel_clear_favorites_preserves_list_and_files(self):
        self.run_case("ux-fav-cancel")

    def test_favorites_storage_error_preserves_previous_list(self):
        self.run_case("ux-fav-io")

    def test_session_screen_has_version_build_start_current_time_and_id(self):
        self.run_case("ux-session")

    def test_migration_success_requires_complete_error_free_result(self):
        self.run_case("ux-migration-summary")

    def test_stopping_ftp_requires_consent_and_cancel_keeps_it_running(self):
        self.run_case("ux-ftp-stop")

    def updater_ui_case(self, mode):
        class Handler(BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def do_GET(self):
                body = json.dumps(
                    {
                        "tag_name": "v0.10.7",
                        "draft": False,
                        "prerelease": False,
                        "assets": [],
                    }
                ).encode()
                self.send_response(200)
                self.send_header("Content-Length", str(len(body)))
                self.end_headers()
                self.wfile.write(body)

        server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        worker = threading.Thread(target=server.serve_forever, daemon=True)
        worker.start()
        try:
            with tempfile.TemporaryDirectory() as directory:
                (Path(directory) / "sdmc:/fixtures").mkdir(parents=True)
                subprocess.run(
                    [str(self.binary), mode, str(server.server_port)],
                    cwd=directory,
                    check=True,
                    timeout=20,
                )
        finally:
            server.shutdown()
            server.server_close()
            worker.join()

    def test_first_updater_action_really_starts_manual_check_without_reading_technical_pages(
        self,
    ):
        self.updater_ui_case("ux-update-check")

    def test_startup_check_notice_comes_from_completed_real_http_query(self):
        self.updater_ui_case("ux-auto-check")

    def test_direct_transfer_details_use_actual_direction_source_and_destination(self):
        self.run_case("ux-transfer-context")

    def test_modal_back_touch_wins_over_underlying_help_button(self):
        self.run_case("ux-modal-back-touch")

    def test_quick_drive_restores_valid_saved_session_before_central_menu(self):
        self.quick_saved_case("ux19-quick-persisted")

    def test_quick_drive_does_not_restore_explicitly_disconnected_account(self):
        self.quick_saved_case("ux19-quick-disabled")

    def test_quick_drive_failure_preserves_token_without_oauth(self):
        self.quick_saved_case("ux19-quick-failure")

    def test_quick_drive_reflects_logout_and_explicit_reconnect(self):
        self.quick_saved_case("ux19-quick-logout")

    def test_quick_drive_retries_transient_startup_restore_without_oauth(self):
        self.quick_saved_case("ux19-quick-retry")

    def test_quick_drive_unreadable_account_preserves_data_without_new_oauth(self):
        self.quick_saved_case("ux19-quick-storage")

    def quick_saved_case(self, mode):
        requests = []

        class Handler(BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def reply(self, status, value):
                data = json.dumps(value).encode()
                self.send_response(status)
                self.send_header("Content-Length", str(len(data)))
                self.end_headers()
                self.wfile.write(data)

            def do_POST(self):
                body = self.rfile.read(
                    int(self.headers.get("Content-Length", 0))
                ).decode()
                requests.append(("POST", parse_qs(body)))
                if mode == "ux19-quick-failure" or (
                    mode == "ux19-quick-retry" and len(requests) == 1
                ):
                    self.reply(503, {"error": "temporarily_unavailable"})
                else:
                    self.reply(
                        200, {"access_token": "fixture-access", "expires_in": 3600}
                    )

            def do_GET(self):
                requests.append(("GET", self.path))
                if self.path.startswith("/drive/v3/files/") and "?" in self.path and "/files?" not in self.path:
                    folder_id = self.path.split("/drive/v3/files/")[1].split("?")[0]
                    self.reply(200, {"id": folder_id, "name": "Switch File Manager",
                                     "mimeType": "application/vnd.google-apps.folder"})
                    return
                if self.path.startswith("/drive/v3/files/root?"):
                    self.reply(
                        200,
                        {
                            "id": "fixture-root",
                            "name": "Meu Drive",
                            "mimeType": "application/vnd.google-apps.folder",
                        },
                    )
                    return
                self.reply(
                    200,
                    {
                        "files": [
                            {
                                "id": "fixture-folder",
                                "name": "pasta fictícia",
                                "mimeType": "application/vnd.google-apps.folder",
                            }
                        ]
                    },
                )

        server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        worker = threading.Thread(target=server.serve_forever, daemon=True)
        worker.start()
        try:
            with tempfile.TemporaryDirectory(prefix="sfm-quick-saved-") as directory:
                root = Path(directory)
                (root / "sdmc:/fixtures").mkdir(parents=True)
                legacy = root / "legacy"
                legacy.mkdir()
                creds = json.dumps(
                    {
                        "installed": {
                            "client_id": "fixture-id",
                            "client_secret": "fixture-secret",
                        }
                    }
                )
                (legacy / "google.json").write_text(creds)
                (legacy / "token.txt").write_text("fixture-refresh")
                seed_simple_account(legacy)
                if mode == "ux19-quick-disabled":
                    record = json.loads((legacy / "drive-account.json").read_text())
                    record["enabled"] = False
                    (legacy / "drive-account.json").write_text(json.dumps(record))
                if mode == "ux19-quick-storage":
                    (legacy / "drive-account.json").write_text("{fixture-corrompida")
                if mode == "ux19-quick-disabled":
                    (legacy / "login.disabled").write_text("1")
                result = subprocess.run(
                    [str(self.binary), mode, str(server.server_port)],
                    cwd=root,
                    capture_output=True,
                    text=True,
                    timeout=20,
                )
                self.assertEqual(result.returncode, 0, result.stderr)
                if mode == "ux19-quick-storage":
                    self.assertEqual(
                        (legacy / "drive-account.json").read_text(),
                        "{fixture-corrompida",
                    )
                self.assertEqual((legacy / "token.txt").read_text(), "fixture-refresh")
                self.assertEqual((legacy / "google.json").read_text(), creds)
                posts = [body for method, body in requests if method == "POST"]
                self.assertEqual(
                    len(posts),
                    (
                        0
                        if mode.endswith(("disabled", "storage"))
                        else 2 if mode.endswith(("logout", "retry")) else 1
                    ),
                )
                self.assertTrue(
                    all(body.get("grant_type") == ["refresh_token"] for body in posts)
                )
        finally:
            server.shutdown()
            server.server_close()
            worker.join()

    def test_progress_y_never_starts_ftp_and_busy_footer_has_only_available_controls(
        self,
    ):
        self.run_case("ux19-no-ftp-controls")

    def test_structured_help_back_returns_to_categories_before_closing(self):
        self.run_case("ux19-help-back")

    def test_actual_migration_screen_has_no_unavailable_footer_or_clipped_text(self):
        self.run_case("ux19-migration-layout")

    def test_busy_long_paths_page_by_button_and_touch_without_cancel(self):
        self.run_case("ux19-busy-pages")

    def test_quick_ftp_start_cancel_never_initializes_server_or_sockets(self):
        self.run_case("ux19-ftp-quick-cancel")

    def test_global_and_quick_menus_omit_help_without_removing_exit(self):
        self.run_case("ux20-no-help-menu")

    def test_loading_b_cancels_only_inside_cooperative_callback(self):
        self.run_case("ux20-wait-cancel")

    def test_loading_touch_uses_measured_cancel_button_without_side_effects(self):
        self.run_case("ux20-wait-touch")

    def drive21_case(self, mode):
        import time

        calls = []
        roots = 0
        gate = threading.Event()

        class Handler(BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def reply(self, status, data):
                raw = json.dumps(data).encode()
                self.send_response(status)
                self.send_header("Content-Length", str(len(raw)))
                self.end_headers()
                try:
                    self.wfile.write(raw)
                except (BrokenPipeError, ConnectionResetError):
                    pass

            def do_POST(self):
                self.rfile.read(int(self.headers.get("Content-Length", 0)))
                calls.append("refresh")
                if mode in ("ux21-startup-slow", "ux21-startup-cancel"):
                    gate.wait(1.5)
                if mode == "ux21-startup-expired":
                    self.reply(400, {"error": "invalid_grant"})
                    return
                self.reply(
                    (
                        503
                        if mode == "ux21-startup-offline"
                        and calls.count("refresh") == 1
                        else 200
                    ),
                    {"access_token": "fixture-access", "expires_in": 3600},
                )

            def do_GET(self):
                nonlocal roots
                url = urlsplit(self.path)
                calls.append(url.path)
                if url.path.startswith("/repos/"):
                    self.reply(404, {})
                    return
                if url.path.endswith("/about"):
                    self.reply(503, {})
                    return
                if url.path.endswith("/files/root") or url.path.endswith(
                    "/files/shared-root"
                ):
                    identity = (
                        "shared-root"
                        if url.path.endswith("shared-root")
                        else "visible-root"
                    )
                    self.reply(
                        200,
                        {
                            "id": identity,
                            "name": "Raiz autorizada",
                            "mimeType": "application/vnd.google-apps.folder",
                        },
                    )
                    return
                parent = parse_qs(url.query).get("q", [""])[0].split("'")[1]
                calls.append("parent:" + parent)
                if parent in ("visible-root", "shared-root"):
                    roots += 1
                    if roots == 2 and mode.endswith("failure"):
                        self.reply(503, {})
                        return
                    if roots == 2 and mode.endswith("invalid"):
                        self.reply(200, {"files": {}})
                        return
                    rows = (
                        []
                        if mode.endswith("empty")
                        else [
                            {
                                "id": "folder-A",
                                "name": "A",
                                "mimeType": "application/vnd.google-apps.folder",
                            }
                        ]
                    )
                elif parent == "folder-A":
                    rows = [
                        {
                            "id": "folder-B",
                            "name": "B",
                            "mimeType": "application/vnd.google-apps.folder",
                        }
                    ]
                elif parent == "folder-B":
                    rows = [
                        {
                            "id": "file-C",
                            "name": "arquivo.txt",
                            "mimeType": "application/octet-stream",
                            "size": "12",
                        }
                    ]
                else:
                    self.reply(403, {})
                    return
                self.reply(200, {"files": rows})

        server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        try:
            with tempfile.TemporaryDirectory(prefix="sfm-21-") as directory:
                root = Path(directory)
                folder = root / "sdmc:/fixtures"
                folder.mkdir(parents=True)
                (folder / "Beta.bin").write_bytes(b"preservar")
                config = root / (
                    "sdmc:/switch/SwitchFileManager/config"
                    if mode.startswith("ux21-startup")
                    else "legacy"
                )
                config.mkdir(parents=True)
                credentials = json.dumps(
                    {
                        "installed": {
                            "client_id": "fixture-id",
                            "client_secret": "fixture-secret",
                        }
                    }
                )
                if mode != "ux21-startup-first":
                    (config / "google.json").write_text(credentials)
                    (config / "token.txt").write_text("fixture-refresh")
                    seed_simple_account(config)
                result = subprocess.run(
                    [str(self.binary), mode, str(server.server_port)],
                    cwd=root,
                    capture_output=True,
                    text=True,
                    timeout=25,
                )
                self.assertEqual(result.returncode, 0, result.stderr)
                self.assertEqual((folder / "Beta.bin").read_bytes(), b"preservar")
                if mode == "ux21-startup-first":
                    self.assertFalse((config / "google.json").exists())
                    self.assertFalse((config / "token.txt").exists())
                    self.assertNotIn("refresh", calls)
                else:
                    self.assertEqual((config / "google.json").read_text(), credentials)
                    self.assertEqual(
                        (config / "token.txt").read_text(), "fixture-refresh"
                    )
                if mode.startswith("ux21-startup"):
                    self.assertFalse(
                        any(c.startswith("/drive/v3/files") for c in calls), calls
                    )
                else:
                    allowed = {
                        "parent:visible-root",
                        "parent:shared-root",
                        "parent:folder-A",
                        "parent:folder-B",
                    }
                    self.assertTrue(
                        set(c for c in calls if c.startswith("parent:")) <= allowed,
                        calls,
                    )
                    self.assertNotIn("parent:root", calls)
                    if mode.endswith("empty"):
                        self.assertEqual(roots, 1)
        finally:
            gate.set()
            server.shutdown()
            server.server_close()
            thread.join()

    def test_first_drive_open_nested_back_extra_root_back_and_reopen(self):
        self.drive21_case("ux21-navigation")

    def test_authorized_shared_root_never_queries_ancestor(self):
        self.drive21_case("ux21-navigation-shared")

    def test_empty_root_is_legitimate_and_extra_back_has_no_request(self):
        self.drive21_case("ux21-navigation-empty")

    def test_failed_return_preserves_previous_folder_and_allows_retry(self):
        self.drive21_case("ux21-navigation-failure")

    def test_invalid_listing_cannot_replace_previous_folder_with_fake_empty(self):
        self.drive21_case("ux21-navigation-invalid")

    def test_first_use_without_credentials_stays_local_without_oauth(self):
        self.drive21_case("ux21-startup-first")

    def test_successful_startup_needs_no_confirmation_or_drive_panel(self):
        self.drive21_case("ux21-startup")

    def test_slow_background_drive_does_not_block_local_input(self):
        self.drive21_case("ux21-startup-slow")

    def test_offline_startup_keeps_local_use_and_saved_credentials(self):
        self.drive21_case("ux21-startup-offline")

    def test_user_can_cancel_wait_for_background_without_losing_credentials(self):
        self.drive21_case("ux21-startup-cancel")

    def test_expired_saved_session_requires_explicit_action_without_oauth_popup(self):
        self.drive21_case("ux21-startup-expired")

    def test_blocked_migration_requires_notice_and_does_not_start_drive(self):
        self.run_case("ux21-startup-blocked")


    def test_zip_destination_race_preserves_personal_folder_in_actual_ui(self):
        with tempfile.TemporaryDirectory(prefix="sfm-zip-ui-") as directory:
            folder = Path(directory) / "sdmc:/fixtures"
            folder.mkdir(parents=True)
            with zipfile.ZipFile(folder / "entrada.zip", "w") as z:
                z.writestr("novo.txt", b"nao-publicar")
            subprocess.run([str(self.binary), "zip-root-race"], cwd=directory, check=True, timeout=20)
            self.assertEqual((folder / "entrada/pessoal.txt").read_text(), "preservar")
            self.assertFalse((folder / "entrada/novo.txt").exists())


    def test_zip_failed_crc_preserves_completed_files_in_actual_ui(self):
        with tempfile.TemporaryDirectory(prefix="sfm-zip-partial-") as directory:
            folder = Path(directory) / "sdmc:/fixtures"
            folder.mkdir(parents=True)
            archive = folder / "entrada.zip"
            with zipfile.ZipFile(archive, "w", compression=zipfile.ZIP_STORED) as z:
                z.writestr("concluido.txt", b"concluido-intacto")
                z.writestr("corrompido.txt", b"conteudo-corrompido")
            with zipfile.ZipFile(archive) as z:
                entry = z.getinfo("corrompido.txt")
            raw = bytearray(archive.read_bytes())
            offset = entry.header_offset
            name_size = int.from_bytes(raw[offset+26:offset+28], "little")
            extra_size = int.from_bytes(raw[offset+28:offset+30], "little")
            raw[offset+30+name_size+extra_size] ^= 1
            archive.write_bytes(raw)
            subprocess.run([str(self.binary), "zip-partial-preserve"], cwd=directory, check=True, timeout=20)
            self.assertEqual((folder / "entrada/concluido.txt").read_bytes(), b"concluido-intacto")
            self.assertFalse((folder / "entrada/corrompido.txt").exists())
            self.assertEqual(archive.read_bytes(), raw)


# Uma execução unittest por combinação: arquivos, subpastas e lista mista, nos
# quatro critérios e dois sentidos. O harness aciona menu, renderer e navegação reais.
def _sort57_case(topology, criterion, descending, fsdev=False):
    def test(self):
        with tempfile.TemporaryDirectory(prefix="sfm-sort57-data-") as directory:
            root=Path(directory)/"sdmc:/fixtures/sort57"
            root.mkdir(parents=True)
            if topology != "folders":
                for name,size,modified in [("alpha.zip",9,100),("Beta.bin",1024,300),("zebra.txt",20,200)]:
                    (root/name).write_bytes(b"x"*size)
                    os.utime(root/name,(modified,modified))
            if topology != "files":
                for name,modified in [("Alpha.zz",300),("mu.aa",100),("Zulu",200)]:
                    (root/name).mkdir()
                    (root/name/"filho.txt").write_bytes(b"fixture preservada")
                    os.utime(root/name,(modified,modified))
            before={str(p.relative_to(root)):p.read_bytes() for p in root.rglob("*") if p.is_file()}
            env=os.environ.copy()
            if fsdev: env["SFM_TEST_DIR_STAT_ZERO"]="1"
            subprocess.run([str(self.binary),"sort57-matrix",f"{topology}-{criterion}-{int(descending)}"],cwd=directory,env=env,check=True,timeout=30)
            self.assertEqual(before,{str(p.relative_to(root)):p.read_bytes() for p in root.rglob("*") if p.is_file()})
    return test

for _topology in ("files","folders","mixed"):
    for _criterion,_label in enumerate(("name","size","date","type")):
        for _descending in (False,True):
            setattr(FrontendTests,f"test_sort57_{_topology}_{_label}_{'desc' if _descending else 'asc'}",_sort57_case(_topology,_criterion,_descending))
for _topology in ("folders","mixed"):
    for _descending in (False,True):
        setattr(FrontendTests,f"test_sort57_fsdev_zero_date_{_topology}_{'desc' if _descending else 'asc'}",_sort57_case(_topology,2,_descending,True))


def _sort57_scroll(self):
    with tempfile.TemporaryDirectory(prefix="sfm-sort57-scroll-") as directory:
        root=Path(directory)/"sdmc:/fixtures/sort57"; root.mkdir(parents=True)
        for n in range(26): (root/f"D{n:02d}").mkdir()
        env=os.environ.copy(); env["SFM_TEST_DIR_STAT_ZERO"]="1"
        subprocess.run([str(self.binary),"sort57-scroll"],cwd=directory,env=env,check=True,timeout=30)


def _sort57_drive_ties(self):
    self.run_case("sort57-drive-ties")

FrontendTests.test_sort57_many_folders_keep_focus_scroll_and_marks = _sort57_scroll
FrontendTests.test_sort57_drive_dates_unknown_and_duplicate_names_keep_ids = _sort57_drive_ties

for _mode in ("empty","create","props","back"):
    def _x58(self,mode=_mode): self.run_case("x58-"+mode)
    setattr(FrontendTests,"test_x58_"+_mode,_x58)

def _size58_real(self):
    with tempfile.TemporaryDirectory() as d:
        r=Path(d)/"sdmc:/fixtures/tree58"
        for name,n in [("alpha",1),("Zulu",5),("beta",20),("empty",0)]:
            (r/name).mkdir(parents=True)
            if n:
                (r/name/"nested").mkdir()
                with (r/name/"nested/data").open("wb") as f:f.truncate(n*1024*1024)
        subprocess.run([str(self.binary),"size58-real"],cwd=d,check=True,timeout=30)
FrontendTests.test_size58_real_folders_properties_cache_and_create = _size58_real

for _mode in ("focused","marked","multi","drive","select","sort","analyze"):
    def _more58(self,mode=_mode):self.run_case("x58-"+mode)
    setattr(FrontendTests,"test_x58_"+_mode,_more58)
def _empty58(self,mode):
    with tempfile.TemporaryDirectory() as d:
        (Path(d)/"sdmc:/fixtures").mkdir(parents=True)
        subprocess.run([str(self.binary),"x58-"+mode],cwd=d,check=True,timeout=30)
FrontendTests.test_x58_empty=lambda self:_empty58(self,"empty")
FrontendTests.test_x58_props=lambda self:_empty58(self,"props")

def _changed58(self):self.run_case("x58-changed")
FrontendTests.test_x58_changed_selection_cannot_delete = _changed58

def _refresh58(self):self.run_case("x58-refresh")
FrontendTests.test_x58_refresh_external_index = _refresh58

def _cancel58(self):self.run_case("x58-cancel")
FrontendTests.test_x58_cancel_before_first_scan_is_preserved = _cancel58


def _cache58_operations(self):
    with tempfile.TemporaryDirectory(prefix="sfm-cache58-operations-") as directory:
        (Path(directory)/"sdmc:/fixtures").mkdir(parents=True)
        subprocess.run([str(self.binary),"cache58-operations"],cwd=directory,check=True,timeout=30)
FrontendTests.test_cache58_copy_move_rename_delete_zip_external_refresh_and_panels = _cache58_operations

FrontendTests.test_index59_splash_real_denominator_elapsed_and_rotating_tips = lambda self:self.run_case("index59-ui")
