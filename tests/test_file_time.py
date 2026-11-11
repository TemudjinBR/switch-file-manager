"""Ordenação usa datas UTC de arquivos, sem depender de timezone/relógio local."""

from pathlib import Path
from datetime import datetime
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class FileTimeTests(unittest.TestCase):
    def test_rfc3339_utc_fraction_offset_and_invalid_dates(self):
        cases = [
            "2024-02-29T12:34:56.789Z",
            "2026-11-07T10:30:00-03:00",
            "2026-11-07T13:30:00Z",
            "2000-02-29T00:00:00+02:00",
            "2025-01-01T00:00:00Z",
            "2038-01-19T03:14:08Z",
        ]
        source = '#include "core/file_time.h"\n#include <cassert>\nint main(){\n'
        for text in cases:
            expected = int(
                datetime.fromisoformat(text.replace("Z", "+00:00")).timestamp()
            )
            source += (
                'assert(sfm::metadata::fileTime("'
                + text
                + '") == '
                + str(expected)
                + "ll);\n"
            )
        for text in (
            "",
            "2023-02-29T00:00:00Z",
            "2026-13-07T00:00:00Z",
            "2026-11-07T24:00:00Z",
            "2026-11-07T00:00:00.Z",
            "data inválida",
            "2026-11-07T00:00:00Zextra",
        ):
            source += 'assert(sfm::metadata::fileTime("' + text + '") == 0);\n'
        source += "}\n"
        with tempfile.TemporaryDirectory() as directory:
            cpp = Path(directory) / "time.cpp"
            binary = Path(directory) / "time"
            cpp.write_text(source)
            subprocess.run(
                [
                    "g++",
                    "-std=c++17",
                    "-Wall",
                    "-Wextra",
                    "-Werror",
                    "-I" + str(ROOT / "include"),
                    str(cpp),
                    "-o",
                    str(binary),
                ],
                check=True,
                capture_output=True,
            )
            subprocess.run([str(binary)], check=True, timeout=5)
