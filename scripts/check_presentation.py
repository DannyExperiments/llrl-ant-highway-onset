"""Check the paper, offline guide and relative documentation links in a fresh checkout."""
import hashlib
import json
import re
import zipfile
from pathlib import Path
from urllib.parse import unquote, urlsplit

root = Path(__file__).resolve().parents[1]
paper = root / 'paper'
receipt = json.loads((paper / 'BUILD_RECEIPT.json').read_text())
expected = {'manuscript.tex', 'references.bib', 'manuscript.pdf'}
assert set(receipt['sha256']) == expected
for name, digest in receipt['sha256'].items():
    if hashlib.sha256((paper / name).read_bytes()).hexdigest() != digest:
        raise ValueError(f'Rebuild the paper and renew its build receipt: {name}')
tex = (paper / 'manuscript.tex').read_text()
assert re.search(r'\\documentclass\[[^\]]*a4paper[^\]]*\]\{amsart\}', tex)
assert r'\bibliography{references}' in tex and r'\begin{abstract}' in tex
assert not re.search(r'\\author\s*\{[^}]+\}', tex)
assert (paper / 'manuscript.pdf').read_bytes().startswith(b'%PDF-')
for document in root.rglob('*.md'):
    if '.git' in document.parts:
        continue
    for href in re.findall(r'\]\(([^\s)]+)\)', document.read_text()):
        target = urlsplit(href)
        if target.scheme or not target.path:
            continue
        dest = (document.parent / unquote(target.path)).resolve()
        if root not in dest.parents or not dest.exists():
            raise ValueError(f'Broken link in {document.relative_to(root)}: {href}')
archives = list((root / 'visualization').glob('*explorer.zip'))
assert len(archives) == 1
with zipfile.ZipFile(archives[0]) as archive:
    assert archive.testzip() is None
    pages = [name for name in archive.namelist() if name.endswith('.html')]
    assert len(pages) == 1 and '/' not in pages[0]
    assert archive.read(pages[0]) == (root / 'visualization' / pages[0]).read_bytes()
print('Paper-source receipt, AMS manuscript, documentation links and offline explorer passed.')
