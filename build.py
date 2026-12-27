import contextlib
import io
import json
import sys
from pathlib import Path
from check import find_problems
from EpidleFileParser import FileSystemConnector

root = Path(__file__).parent
target = Path(sys.argv[1]) if len(sys.argv) > 1 else root / "result" / "data.json"
output = io.StringIO()

try:
    with contextlib.redirect_stdout(output):
        database = FileSystemConnector(root)
        data = {
            "projects": database.get_all_projects(),
            "projectCodes": database.get_all_project_codes(),
            "days": database.get_all_pool_days(),
            "functions": database.get_all_functions(),
            "styles": database.get_all_coding_styles(),
            "styleCodes": database.get_all_coding_style_codes()
        }
except ValueError as error:
    sys.exit(str(error))

problems = output.getvalue().splitlines() or find_problems(root, data)
if problems:
    sys.exit("\n".join(["Some things need a fix:", *problems]))

target.parent.mkdir(exist_ok=True)
target.write_text(json.dumps(data), encoding="utf-8")
print(", ".join(f"{name} {len(values)}" for name, values in data.items()))
print(f"Promos to complete ({len(database.unknown_promos)}): {', '.join(sorted(database.unknown_promos))}")
