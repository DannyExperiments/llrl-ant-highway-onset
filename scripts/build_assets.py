"""Build the proof PDF and animated trace. Requires Pillow and ReportLab."""
import json
import re
from html import escape
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont
from reportlab.lib import colors
from reportlab.lib.styles import getSampleStyleSheet
from reportlab.platypus import Paragraph, SimpleDocTemplate, Spacer

from check_witnesses import ROOT, run


def build_pdf():
    style = getSampleStyleSheet()
    style["BodyText"].fontSize = 10
    style["BodyText"].leading = 14
    style["Heading2"].textColor = colors.HexColor("#184968")
    pdf = SimpleDocTemplate(str(ROOT / "paper/manuscript.pdf"), title="Three exact onset minima for the LLRL ant",
                            author="", creator="DannyExperiments", subject="Finite-support starts for the period-384 highway",
                            invariant=1, topMargin=45, bottomMargin=47)
    content = [Paragraph("Three exact onset minima for the LLRL ant", style["Title"]),
               Paragraph("Computational proof · Private review manuscript · 28 November 2026", style["BodyText"]),
               Spacer(1, 12)]
    source = (ROOT / "proof/PROOF.md").read_text()
    for block in re.split(r"\n\n+", source):
        if block.startswith("# "):
            continue
        heading = block.startswith("## ")
        block = block.removeprefix("## ").strip()
        simple = re.sub(r"\[([^\]]+)\]\(([^)]+)\)", r"\1", block)
        simple = escape(simple)
        simple = re.sub(r"\*\*(.*?)\*\*", r"<b>\1</b>", simple)
        content.append(Paragraph(simple, style["Heading2" if heading else "BodyText"]))
    content.extend([Spacer(1, 10), Paragraph("Sources and scope", style["Heading2"])])
    for caption, url in [
        ("Gajardo, Lutfalla and Rao, Ants on the highway, arXiv:2409.10124.", "https://arxiv.org/abs/2409.10124"),
        ("Lutfalla, GL_Ant, archived March 2025 release.", "https://zenodo.org/records/15034623"),
        ("V3R1T4S benchmark and public draft through g(5).", "https://github.com/elder-plinius/V3R1T4S/pull/709"),
        ("Public draft establishing the six-cell row.", "https://github.com/elder-plinius/V3R1T4S/pull/924"),
    ]:
        content.append(Paragraph(f'<link href="{url}" color="#184968">{caption}</link>', style["BodyText"]))
    content.append(Paragraph("Budgets seven and eight remain open in this packet. The 10- and 11-cell witnesses are derivable from the 2025 preset. The new claims are the global optima and their uniqueness. The result is computational and has no formal proof-assistant certification.", style["BodyText"]))

    def page(canvas, document):
        canvas.setFont("Helvetica", 8)
        canvas.setFillColor(colors.HexColor("#436073"))
        canvas.drawString(72, 31, "LLRL ANT  /  EXACT HIGHWAY ONSET")
        canvas.drawRightString(document.pagesize[0] - 72, 31, str(document.page))

    pdf.build(content, onFirstPage=page, onLaterPages=page)


def build_gif():
    _, onset, seed = json.loads((ROOT / "claim/seeds.json").read_text())[0]
    width, height = 760, 460
    shades = ["#e9eef0", "#4890ad", "#e4a648", "#bd6790"]
    frames = []
    font = ImageFont.load_default(size=25)
    small = ImageFont.load_default(size=17)
    for time in sorted(set(range(0, 241, 4)) | {onset - 1, onset}):
        board, (x, y, heading), history = run(seed, time)
        image = Image.new("RGB", (width, height), "#f6f5ef")
        draw = ImageDraw.Draw(image)
        draw.text((26, 18), "LLRL ant · 11-cell minimiser", font=font, fill="#172b36")
        status = "Transient" if time < onset else "Certified highway"
        draw.text((28, 50), f"{status}  /  {time} updates completed  /  onset at 8", font=small, fill="#314753")
        scale, cx, cy = 27, width // 2, 255
        for a in range(-12, 13):
            for b in range(-6, 7):
                l, t = cx + scale * a, cy + scale * b
                draw.rectangle((l, t, l + scale - 1, t + scale - 1), fill=shades[board.get((x + a, y + b), 0)])
        points = [(cx + (a - x) * scale + scale // 2, cy + (b - y) * scale + scale // 2)
                  for a, b, _ in history[-30:] if abs(a - x) <= 12 and abs(b - y) <= 6]
        points.append((cx + scale // 2, cy + scale // 2))
        if len(points) > 1:
            draw.line(points, fill="#223e51", width=2)
        draw.text((cx + 5, cy - 1), ("↑", "→", "↓", "←")[heading], font=font, fill="#101517")
        draw.text((28, 434), "Ant-centred view   ·   east →   ·   south ↓   ·   colours 0 to 3", font=small, fill="#314753")
        frames.append(image)
    frames[0].save(ROOT / "visualization/highway.gif", save_all=True, append_images=frames[1:],
                   duration=[650, 330, 300, 850] + [110] * (len(frames) - 4), loop=0, optimize=True)


if __name__ == "__main__":
    build_pdf()
    build_gif()
