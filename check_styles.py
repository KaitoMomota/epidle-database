import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

CHECKED = {
    "C-A3", "C-C1", "C-C2", "C-C3", "C-F3", "C-F4", "C-F5", "C-F6", "C-F7", "C-F8", "C-G1",
    "C-G2", "C-G3", "C-G4", "C-G5", "C-G6", "C-G7", "C-G8", "C-G10", "C-H1", "C-H2", "C-H3",
    "C-L1", "C-L2", "C-L3", "C-L4", "C-L5", "C-L6", "C-O3", "C-V3"
}
HEADERS = ["fcntl", "math", "stdbool", "stdio", "stdlib", "string", "time", "unistd"]
TYPE = re.compile(r"unknown type name '(\w+)'|undeclared identifier '(\w+_t|sf[A-Z]\w*)'")
MEMBER = re.compile(r"no member named '(\w+)' in '(?:struct )?(\w+)'")
INTEGER = re.compile(r"(?:result type|assigning to|initializing|integer type|binary expression) \(?'(\w+)'")
CONSTANT = re.compile(r"undeclared identifier '([A-Z][A-Z\d_]*)'")
FAULT = re.compile(r"^(.+?):(\d+):\d+: warning: \[Banana\] \[\w+\] (.+) \((C-\w+)\)$", re.M)
BROKEN = re.compile(r"^(.+?):(\d+):\d+: (?:fatal )?error: (.+)$", re.M)


def run_checker(plugin: str, code: Path, header: Path) -> str:
    command = ["clang-21", "-fsyntax-only", "-std=gnu17", "-Wno-everything", "-ferror-limit=0",
               f"-fplugin={plugin}", "-include", str(header), code.as_posix()]
    result = subprocess.run(command, capture_output=True, encoding="utf-8", errors="replace", timeout=60)
    if result.returncode not in (0, 1) or "unable to load plugin" in result.stderr:
        sys.exit(f"The checker crashed on {code.as_posix()}\n{result.stderr}")
    return result.stderr


def write_header(header: Path, types: dict, constants: list) -> None:
    lines = [f"#include <{name}.h>" for name in HEADERS]
    if constants:
        lines.append(f"enum {{ {', '.join(constants)} }};")
    for name, members in types.items():
        kind = f"struct {{ int {', '.join(members)}; }}" if members else "int"
        lines.append(f"typedef {kind} {name};")
    header.write_text("\n".join(lines) + "\n", encoding="utf-8")


def read_code(plugin: str, code: Path) -> str:
    types = {}
    constants = []
    with tempfile.TemporaryDirectory() as folder:
        header = Path(folder) / "types.h"
        while True:
            write_header(header, types, constants)
            report = run_checker(plugin, code, header)
            before = str((types, constants))
            for names in TYPE.findall(report):
                types.setdefault("".join(names), ["_unused"])
            for member, name in MEMBER.findall(report):
                if member not in types.get(name, [member]):
                    types[name].append(member)
            for name in INTEGER.findall(report):
                if types.get(name) == ["_unused"]:
                    types[name] = []
            for name in CONSTANT.findall(report):
                if name not in constants:
                    constants.append(name)
            if before == str((types, constants)):
                return report


def check(plugin: str, code: Path, rule: str) -> tuple:
    if code.suffix != ".c":
        return [], "the checker only reads C"
    report = read_code(plugin, code)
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
