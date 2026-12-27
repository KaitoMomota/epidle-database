import json
import re
import subprocess
import sys
from pathlib import Path

CHECKED = {
    "C-A3", "C-C1", "C-C2", "C-C3", "C-F3", "C-F4", "C-F5", "C-F6", "C-F7", "C-F8", "C-G1",
    "C-G2", "C-G3", "C-G4", "C-G5", "C-G6", "C-G7", "C-G8", "C-G10", "C-H1", "C-H2", "C-H3",
    "C-L1", "C-L2", "C-L3", "C-L4", "C-L5", "C-L6", "C-O3", "C-V3"
}
TYPES = Path("coding-style/types.h")
FAULT = re.compile(r"^(.+?):(\d+):\d+: warning: \[Banana\] \[\w+\] (.+) \((C-\w+)\)$", re.M)
BROKEN = re.compile(r"^(.+?):(\d+):\d+: (?:fatal )?error: (.+)$", re.M)


def run_checker(plugin: str, code: Path) -> str:
    command = ["clang-21", "-fsyntax-only", "-std=gnu17", "-Wno-everything", "-ferror-limit=0",
               f"-fplugin={plugin}", "-include", TYPES.as_posix(), code.as_posix()]
    result = subprocess.run(command, capture_output=True, encoding="utf-8", errors="replace", timeout=60)
    if result.returncode not in (0, 1) or "unable to load plugin" in result.stderr:
        sys.exit(f"The checker crashed on {code.as_posix()}\n{result.stderr}")
    return result.stderr


def check(plugin: str, code: Path, rule: str) -> tuple:
    if code.suffix != ".c":
        return [], "the checker only reads C"
    report = run_checker(plugin, code)
    faults = {(int(line), message, name) for file, line, message, name in FAULT.findall(report) if file == code.as_posix()}
    problems = [(line, f"{message} ({name}), but only {rule} is expected")
                for line, message, name in sorted(faults) if name not in (rule, "C-G1")]
    broken = [f"line {line}: {error}" for file, line, error in BROKEN.findall(report) if file == code.as_posix()]
    if broken:
        return problems, f"the checker can't fully read it ({broken[0]})"
    if any(name == rule for _, _, name in faults):
        return problems, ""
    if rule not in CHECKED:
        return problems, f"the checker can't see {rule} here"
    return [*problems, (1, f"{rule} was not found in this code")], ""


def main() -> int:
    plugin = str(Path(sys.argv[1]).resolve())
    failed = 0
    unsure = 0
    codes = 0
    for file in sorted(Path("coding-style").glob("*/*/object.json")):
        rule = json.loads(file.read_text(encoding="utf-8"))["name"]
        for code in sorted((file.parent / "examples").glob("*.c*")):
            problems, doubt = check(plugin, code, rule)
            codes += 1
            failed += bool(problems)
            unsure += bool(doubt)
            for line, problem in problems:
                print(f"::error file={code.as_posix()},line={line}::{code.as_posix()}: {problem}")
            if doubt:
                print(f"::notice file={code.as_posix()}::{code.as_posix()}: check it by hand, {doubt}")
    print(f"{codes} codes, {failed} to fix, {unsure} to check by hand")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
