"""Relink accepted objects with /DEBUG so reccmp has a PDB to read.

This is the explicit "analysis build" step.  It does not recompile and does not
touch the accepted artifacts: the accepted ``Release`` objects are relinked into
``k3_source/BUILD/reccmp/<Module>/`` with ``/DEBUG`` so reccmp has a PDB.  Two
cases:

* the accepted response file has **no** ``/DEBUG`` (a normal release link, where
  ``/OPT:REF`` and ``/OPT:ICF`` were on by default).  Adding ``/DEBUG`` turns
  both off, which would keep unreferenced code and stop COMDAT folding
  (``touch``: 94208 B instead of 65536 B), so ``/OPT:REF /OPT:ICF`` are put
  back;
* the accepted response file **already** carries ``/DEBUG`` (LOCATION's, for
  example).  The original then ran with the linker's no-ref/no-icf defaults, and
  re-adding the switches changes the code (``WorldMap``: ~50 KB of ``.text``
  stripped, 1237/1347 addresses moved), so nothing is appended.

The resulting DLL is an analysis artifact.  Never use it for ``compare.py`` or
``gate.py`` numbers: the debug directory is placed inside ``.rdata`` and moves its
tail, so the image is instruction-identical, not byte-identical.

``net`` caveat: ``net`` is compiled from the E: mirror by
``tools/recon/build_net_e.ps1``, which copies back only the DLL/map/PDB.  Its
source objects must be the ones from that E: build; copy
``e:\\drive_v2\\net\\Release\\*.obj`` (and ``link.rsp``) into the D: build root
before running this script, or relink on E:.  Relinking stale D: objects is
silent and makes reccmp report the previous image (0 diffs for a real change).

Usage:
    python tools/reccmp/build_debug.py --module touch
    python tools/reccmp/build_debug.py --module touch --module GEOMETRY
"""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
import xml.etree.ElementTree as ET
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DEFAULT_BUILD_ROOT = ROOT / "k3_source"
CONFIGURATION = "Release|Win32"


class BuildError(RuntimeError):
    pass


@dataclass(frozen=True)
class Project:
    module: str
    directory: Path
    int_dir: Path
    output_name: str


def _project_config(vcproj: Path, configuration: str) -> tuple[str, str, str] | None:
    """Return ``(name, intermediate_dir, output_file)`` for one .vcproj."""
    try:
        xml = ET.parse(vcproj).getroot()
    except ET.ParseError:
        return None
    name = xml.get("Name") or vcproj.stem
    for config in xml.findall("Configurations/Configuration"):
        if config.get("Name") != configuration:
            continue
        for tool in config.findall("Tool"):
            if tool.get("Name") != "VCLinkerTool":
                continue
            output = tool.get("OutputFile")
            if not output or not output.lower().endswith((".dll", ".exe")):
                return None
            return name, config.get("IntermediateDirectory") or "Release", output
    return None


def find_project(build_root: Path, module: str) -> Project:
    matches: list[Path] = []
    for vcproj in build_root.rglob("*.vcproj"):
        found = _project_config(vcproj, CONFIGURATION)
        if found is None:
            continue
        name, int_dir, output = found
        if name.lower() == module.lower():
            matches.append(vcproj)
    if not matches:
        raise BuildError(f"no .vcproj named {module!r} under {build_root}")
    matches.sort(key=lambda p: (len(p.parts), str(p).lower()))
    vcproj = matches[0]
    name, int_dir, output = _project_config(vcproj, CONFIGURATION)  # type: ignore[misc]
    directory = vcproj.parent
    intermediate = Path(
        os.path.normpath(directory / int_dir.replace("$(ConfigurationName)", "Release"))
    )
    return Project(
        module=module,
        directory=directory,
        int_dir=intermediate,
        output_name=Path(output.replace("\\", "/")).name,
    )


def _toolchain_env(build_root: Path) -> dict[str, str]:
    toolchain = build_root / "TOOLCHAIN"
    vc = toolchain / "VC7"
    psdk = toolchain / "PSDK"
    dx = toolchain / "DX81SDK"
    for required in (vc / "bin" / "cl.exe", psdk / "Include" / "windows.h"):
        if not required.exists():
            raise BuildError(f"toolchain incomplete: {required}")
    env = dict(os.environ)
    env["PATH"] = f"{vc / 'bin'};{env.get('PATH', '')}"
    env["INCLUDE"] = (
        f"{vc / 'include'};{vc / 'atlmfc' / 'include'};{psdk / 'Include'};{dx / 'include'}"
    )
    env["LIB"] = f"{vc / 'lib'};{psdk / 'Lib'};{dx / 'lib'}"
    return env


def build(project: Project, build_root: Path) -> tuple[Path, Path, Path]:
    link_rsp = project.int_dir / "link.rsp"
    if not link_rsp.exists():
        raise BuildError(
            f"{link_rsp} not found; build the module first "
            f"(tools/recon/verify.ps1 or k3_source/tools/build_all.ps1)"
        )
    out_dir = build_root / "BUILD" / "reccmp" / project.module
    out_dir.mkdir(parents=True, exist_ok=True)
    stem = Path(project.output_name).stem
    dll = out_dir / project.output_name
    pdb = out_dir / (stem + ".pdb")
    lib = out_dir / (stem + ".lib")
    map_path = out_dir / (stem + ".map")

    lines: list[str] = []
    has_debug = False
    for raw in link_rsp.read_text(encoding="latin-1").splitlines():
        arg = raw.strip()
        if not arg:
            continue
        low = arg.lower()
        if low.startswith("/map:"):
            continue
        if low.startswith("/out:"):
            lines.append(f'/OUT:"{dll}"')
        elif low.startswith("/pdb:"):
            lines.append(f'/PDB:"{pdb}"')
        elif low.startswith("/implib:"):
            lines.append(f'/IMPLIB:"{lib}"')
        elif low.startswith("/debug"):
            has_debug = True
            lines.append(arg)
        else:
            lines.append(arg)
    if not has_debug:
        # The accepted link was a release link: /OPT:REF and /OPT:ICF were ON by
        # default, and /DEBUG would turn them off, so restore them to keep the
        # instruction stream identical.  When the accepted response file already
        # carries /DEBUG, the accepted build itself ran with the linker's
        # no-ref/no-icf defaults - adding them back would fold COMDATs the
        # original kept (WorldMap: ~50 KB of .text stripped, 1237/1347
        # addresses moved), so leave them alone.
        lines.append("/DEBUG")
        lines.extend(("/OPT:REF", "/OPT:ICF"))
    if not any(line.lower().startswith("/pdb:") for line in lines):
        lines.append(f'/PDB:"{pdb}"')
    lines.append(f'/MAP:"{map_path}"')

    for line in lines:
        if line.lower().endswith(".obj") and not line.lower().startswith("/"):
            if not (project.directory / line).exists():
                raise BuildError(
                    f"{project.directory / line} not found; build the module first"
                )

    rsp = out_dir / "link.rsp"
    rsp.write_text("\n".join(lines) + "\n", encoding="latin-1")
    link = build_root / "TOOLCHAIN" / "VC7" / "bin" / "link.exe"
    proc = subprocess.run(
        [str(link), f"@{rsp}"],
        cwd=project.directory,
        env=_toolchain_env(build_root),
        check=False,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    if proc.returncode != 0 or not dll.exists() or not pdb.exists():
        raise BuildError(
            f"debug link failed for {project.module}:\n{proc.stdout}\n{proc.stderr}"
        )
    return dll, pdb, map_path


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", required=True, action="append", help="module name")
    parser.add_argument("--build-root", type=Path, default=DEFAULT_BUILD_ROOT)
    args = parser.parse_args(argv)

    failures = 0
    for module in args.module:
        try:
            project = find_project(args.build_root, module)
            dll, pdb, map_path = build(project, args.build_root)
            print(f"[{module}] {dll}")
            print(f"[{module}] {pdb}")
            print(f"[{module}] {map_path}")
        except BuildError as error:
            failures += 1
            print(f"[{module}] FAILED: {error}", file=sys.stderr)
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
