import re
from collections import Counter
from pathlib import Path

SEMESTERS = [str(number) for number in range(1, 11)] + ["X"]
TYPES = ["INFO", "MINOR", "MAJOR", "FATAL"]
MAX_LINES = 30
EMOJIS = 4
SYMBOL = r"(?:[0-9#*]\ufe0f?\u20e3|[\U0001f1e6-\U0001f1ff]{2}|[\u00a9\u00ae\u203c-\ufe0e\U0001f000-\U0001f3fa\U0001f400-\U0001faff])[\ufe0f\U0001f3fb-\U0001f3ff]*"
EMOJI = re.compile(f"{SYMBOL}(?:\u200d{SYMBOL})*")


def simplify(text: str) -> str:
    return re.sub(r"[^a-z0-9]", "", text.lower())


def find_twins(names: list) -> list:
    return [name for name, count in Counter(names).items() if count > 1]


def find_problems(root: Path, data: dict) -> list:
    problems = []
    projects = {project["id"]: project["name"] for project in data["projects"]}

    for project in data["projects"]:
        if project["semester"] not in SEMESTERS:
            problems.append(f"{project['name']}: semester should be \"1\" to \"10\", or \"X\"")
        count = len(EMOJI.findall(project["emoji"]))
        if count != EMOJIS:
            problems.append(f"{project['name']}: the game sees {count} emojis instead of {EMOJIS}, type them again one by one")
    for style in data["styles"]:
        if style["type"] not in TYPES:
            problems.append(f"{style['name']}: type should be one of {', '.join(TYPES)}")

    for name in find_twins([project["name"].lower() for project in data["projects"]]):
        problems.append(f"{name}: this project is there twice")
    for name in find_twins([style["name"] for style in data["styles"]]):
        problems.append(f"{name}: this error is there twice")
    for day, name in find_twins([(function["day_id"], function["name"]) for function in data["functions"]]):
        problems.append(f"{day}: {name} is there twice")

    codes = [(projects.get(code["project_id"], code["project_id"]), code["code"]) for code in data["projectCodes"]]
    for name, code in codes:
        if simplify(name) in simplify(code):
            problems.append(f"{name}: a code contains the name of the project")

    codes += [(code["error_name"], code["code"]) for code in data["styleCodes"]]
    twins = find_twins([code.strip() for _, code in codes])
    for name, code in codes:
        if not code.strip():
            problems.append(f"{name}: a code is empty")
        elif code.strip() in twins:
            problems.append(f"{name}: a code is there twice")
        if len(code.splitlines()) > MAX_LINES:
            problems.append(f"{name}: a code is longer than {MAX_LINES} lines")

    for file in sorted(root.glob("*/*/*/examples/*")):
        allowed = [".c"] if file.is_relative_to(root / "coding-style") else [".c", ".cpp"]
        if file.suffix not in allowed:
            problems.append(f"{file.relative_to(root).as_posix()}: only {' and '.join(allowed)} files are allowed here")
    return problems
