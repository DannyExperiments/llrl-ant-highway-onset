# Manuscript

[Read the paper PDF](manuscript.pdf). The typeset source of the mathematical text is [PROOF.md](../proof/PROOF.md). The [PDF build source](../scripts/build_assets.py) lays out the proof and adds the bibliography and review scope. Regenerate the authorless deterministic PDF and GIF from the repository root with Pillow and ReportLab available.

```sh
PYTHONDONTWRITEBYTECODE=1 python3 scripts/build_assets.py
```

The [LaTeX companion](manuscript.tex) contains the complete proof outline and scoped bibliography. The pinned manuscript workflow checks a clean PDF build with `latexmk -pdf manuscript.tex` from this directory. The checked-in PDF is produced by the documented Python build.
