"""Tests for the CRT checker's project-file half (the archive half needs a lib)."""

import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))

import crt_check  # noqa: E402


VCPROJ = """<?xml version="1.0" encoding="windows-1251"?>
<VisualStudioProject>
  <Configurations>
    <Configuration Name="Debug|Win32">
      <Tool Name="VCCLCompilerTool" RuntimeLibrary="1"/>
    </Configuration>
    <Configuration Name="Release|Win32">
      <Tool Name="VCCLCompilerTool" RuntimeLibrary="0"/>
    </Configuration>
  </Configurations>
</VisualStudioProject>
"""


def write_project(text: str) -> Path:
    handle = tempfile.NamedTemporaryFile("w", suffix=".vcproj", delete=False, encoding="latin-1")
    handle.write(text)
    handle.close()
    return Path(handle.name)


def test_release_is_preferred_for_normal_modules():
    path = write_project(VCPROJ)
    assert crt_check.project_runtime(path) == "libcmt.lib"


def test_debug_is_preferred_for_debug_only_modules():
    path = write_project(VCPROJ)
    assert crt_check.project_runtime(path, debug_only=True) == "libcmtd.lib"


def test_ml_maps_to_libc():
    text = VCPROJ.replace('RuntimeLibrary="0"', 'RuntimeLibrary="4"')
    path = write_project(text)
    assert crt_check.project_runtime(path) == "libc.lib"


def test_missing_value_is_none():
    path = write_project("<VisualStudioProject></VisualStudioProject>")
    assert crt_check.project_runtime(path) is None


def test_enum_covers_the_static_run_times():
    enum = crt_check.RUNTIME_ENUM
    assert enum["0"] == "libcmt.lib"   # /MT
    assert enum["1"] == "libcmtd.lib"  # /MTd
    assert enum["4"] == "libc.lib"     # /ML
    assert enum["5"] == "libcd.lib"    # /MLd
    # /MD and /MDd are DLL runtimes; they are named, not static libraries.
    assert enum["2"] == "md" and enum["3"] == "mdd"
