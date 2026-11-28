"""Build the eleven-cell minimizer animation with Pillow."""
import json

from PIL import Image, ImageDraw, ImageFont

from check_witnesses import ROOT, run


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
    build_gif()
