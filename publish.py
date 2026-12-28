import json
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

VERSIONS_KEPT = 20

root = Path(__file__).parent
target = Path(sys.argv[1]).resolve()


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=root, capture_output=True, encoding="utf-8", check=True).stdout


def build(commit: str) -> dict | None:
    with TemporaryDirectory() as folder:
        place = Path(folder) / "epidle"
        output = Path(folder) / "data.json"
        git("worktree", "add", "--detach", str(place), commit)
        try:
            result = subprocess.run([sys.executable, "-B", "build.py", str(output)], cwd=place, capture_output=True)
            if result.returncode == 0 and output.exists():
                return {"commit": commit, **json.loads(output.read_text(encoding="utf-8"))}
        finally:
            git("worktree", "remove", "--force", str(place))
    return None


(target / "versions").mkdir(parents=True, exist_ok=True)
versions = []
for line in git("log", f"-{VERSIONS_KEPT}", "--first-parent", "--format=%H%x09%cI%x09%s").splitlines():
    commit, date, title = line.split("\t", 2)
    data = build(commit)
    if data:
        versions.append({"commit": commit, "date": date, "title": title})
        (target / "versions" / f"{commit}.json").write_text(json.dumps(data), encoding="utf-8")
        if len(versions) == 1:
            (target / "data.json").write_text(json.dumps(data), encoding="utf-8")

if not versions or versions[0]["commit"] != git("rev-parse", "HEAD").strip():
    sys.exit("The last commit has a problem, nothing is published")

(target / "versions.json").write_text(json.dumps(versions), encoding="utf-8")
print(f"{len(versions)} versions ready")
