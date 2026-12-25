#!/usr/bin/env python3
"""Check the DQV overlay from its partial source tree without game data."""

import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent


def check_build_sources():
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    expected = {
        "add_executable": ("DragonQuestV", "native/Cheats.cpp"),
        "add_library": (
            "dqv_core",
            "native/SettingsFile.cpp",
            "native/Achievements.cpp",
            "native/AchievementList.cpp",
        ),
    }
    for command, (target, *sources) in expected.items():
        declaration = re.search(rf"{command}\s*\(\s*{target}\b([^)]*)\)", cmake)
        registered = declaration[1].split() if declaration else []
        for source in sources:
            if source not in registered:
                raise SystemExit(f"CMakeLists.txt must compile {source} into {target}")
    print("Cheat, settings, and upstream achievement sources are registered.", flush=True)


def compiler_path(requested):
    if requested:
        candidates = (requested,)
    elif os.name == "nt":
        candidates = ("cl", "clang-cl", "g++", "clang++")
    else:
        candidates = ("g++", "clang++")
    for candidate in candidates:
        path = shutil.which(candidate)
        if path:
            return path
    raise SystemExit(
        "A C++20 compiler is required. Use a Visual Studio Developer Command Prompt "
        "or specify the compiler executable with --cxx."
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cxx", default=os.environ.get("CXX"), help="C++20 compiler executable")
    args = parser.parse_args()
    check_build_sources()
    compiler = compiler_path(args.cxx)
    source = str(HERE / "host_tests.cpp")
    include = ROOT / "native"
    with TemporaryDirectory(prefix="dqv-cheats-test-") as directory:
        binary = Path(directory) / ("host-tests.exe" if os.name == "nt" else "host-tests")
        if Path(compiler).stem.lower() in ("cl", "clang-cl"):
            compile_args = ["/nologo", "/std:c++20", "/W4", f"/I{include}", source, f"/Fe{binary}"]
        else:
            compile_args = ["-std=c++20", "-Wall", "-Wextra", f"-I{include}", source, "-o", str(binary)]
        subprocess.run([compiler, *compile_args], cwd=directory, check=True, timeout=60)
        subprocess.run([binary], cwd=directory, check=True, timeout=15)
    print("Cheat defaults, multiplier stepping, and reward bounds passed.")


if __name__ == "__main__":
    main()
