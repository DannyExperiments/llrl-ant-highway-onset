"""Detect personal filesystem paths, private chat links and common secret formats."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PATTERNS = {
    "personal path": rb"(?:[/]Users[/]|[/]home[/]|[A-Z]:[\\\\]Users[\\\\])[A-Za-z0-9._-]{2,}",
    "private chat": rb"https?://(?:chatgpt[.]com/c/|claude[.]ai/chat/)[a-f0-9-]{16,}",
    "credential marker": rb"(?:gh[pousr]_[A-Za-z0-9]{25,}|sk-(?:proj-)?[A-Za-z0-9_-]{30,}|-----BEGIN (?:RSA |EC |OPENSSH )?PRIVATE KEY-----)",
    "personal mailbox": rb"[A-Za-z0-9._+-]+@(?:gmail|outlook|hotmail|yahoo|icloud)[.]com",
}
errors = []
for path in sorted(ROOT.rglob("*")):
    if not path.is_file() or ".git" in path.relative_to(ROOT).parts or path == Path(__file__):
        continue
    if path.suffix == ".bin" or "__pycache__" in path.parts:
        continue
    data = path.read_bytes()
    for key, expression in PATTERNS.items():
        if re.search(expression, data, re.IGNORECASE):
            errors.append(f"{path.relative_to(ROOT)}: {key}")
if errors:
    raise SystemExit("\n".join(errors))
print("Privacy pattern review passed; matches are reported by path and type only.")
