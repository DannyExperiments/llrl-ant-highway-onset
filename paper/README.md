# Build the manuscript

The checked-in [paper PDF](manuscript.pdf) is typeset from the [AMS article source](manuscript.tex) and [bibliography](references.bib). From a clean copy of this directory with TeX Live and BibTeX installed, run

```sh
latexmk -pdf -interaction=nonstopmode -halt-on-error manuscript.tex
```

An offline Tectonic installation with a compatible TeX bundle can also build the paper and process the bibliography in one pass. Check the final log for undefined references, missing citations and overfull boxes. The repository's PDF workflow runs a clean LaTeX build.

The animation of the eleven-cell seed can be regenerated separately from the repository root with Pillow and `PYTHONDONTWRITEBYTECODE=1 python3 scripts/build_assets.py`.
