from collections import deque
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
ASSETS = ROOT / "assets"
RAW = ASSETS / "raw"
UI = ASSETS / "ui"
SRC = Path(r"C:\Users\mox\.grok\agent-host-daemon\projects\C-Users-mox-OneDrive-Desktop-proverka\assets")
SKIN = Path(r"C:\Users\mox\OneDrive\Desktop\proverka\_tools\uiskin")


def is_checker(pixel):
    r, g, b, a = pixel
    if a < 8:
        return True
    return r >= 210 and g >= 210 and b >= 210 and abs(r - g) <= 18 and abs(g - b) <= 18


def knock_out_background(image: Image.Image) -> Image.Image:
    image = image.convert("RGBA")
    width, height = image.size
    pixels = image.load()
    seen = [[False] * width for _ in range(height)]
    queue = deque()

    def push(x, y):
        if 0 <= x < width and 0 <= y < height and not seen[y][x] and is_checker(pixels[x, y]):
            seen[y][x] = True
            queue.append((x, y))

    for x in range(width):
        push(x, 0)
        push(x, height - 1)
    for y in range(height):
        push(0, y)
        push(width - 1, y)

    while queue:
        x, y = queue.popleft()
        pixels[x, y] = (0, 0, 0, 0)
        push(x + 1, y)
        push(x - 1, y)
        push(x, y + 1)
        push(x, y - 1)

    bbox = image.getbbox()
    if bbox:
        image = image.crop(bbox)
    return image


def save_sprite(src_name, dest_name, size):
    image = knock_out_background(Image.open(SRC / src_name))
    image.thumbnail(size, Image.Resampling.NEAREST)
    canvas = Image.new("RGBA", size, (0, 0, 0, 0))
    x = (size[0] - image.width) // 2
    y = size[1] - image.height
    canvas.paste(image, (x, y), image)
    canvas.save(RAW / dest_name)
    print(f"saved {dest_name} {canvas.size}")


def build_font():
    font_path = Path(r"C:\Windows\Fonts\arial.ttf")
    font = ImageFont.truetype(str(font_path), 22)
    chars = [chr(i) for i in range(32, 127)]
    chars += list("АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя")
    padding = 2
    glyphs = []
    for ch in chars:
        bbox = font.getbbox(ch)
        width = max(1, bbox[2] - bbox[0])
        height = max(1, bbox[3] - bbox[1])
        glyphs.append((ch, bbox, width, height))

    atlas_w = 512
    x = padding
    y = padding
    row_h = 0
    placed = []
    for ch, bbox, width, height in glyphs:
        if x + width + padding > atlas_w:
            x = padding
            y += row_h + padding
            row_h = 0
        placed.append((ch, bbox, width, height, x, y))
        x += width + padding
        row_h = max(row_h, height)
    atlas_h = y + row_h + padding

    image = Image.new("RGBA", (atlas_w, atlas_h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(image)
    lines = [
        'info face="Arial" size=22 bold=0 italic=0 charset="" unicode=1 stretchH=100 smooth=1 aa=1 padding=0,0,0,0 spacing=1,1 outline=0',
        f"common lineHeight=28 base=22 scaleW={atlas_w} scaleH={atlas_h} pages=1 packed=0 alphaChnl=0 redChnl=4 greenChnl=4 blueChnl=4",
        'page id=0 file="hud.png"',
        f"chars count={len(placed)}",
    ]
    for ch, bbox, width, height, gx, gy in placed:
        draw.text((gx - bbox[0], gy - bbox[1]), ch, font=font, fill=(255, 255, 255, 255))
        advance = int(round(font.getlength(ch)))
        lines.append(
            f"char id={ord(ch):<4} x={gx:<5} y={gy:<5} width={width:<5} height={height:<5} "
            f"xoffset={bbox[0]:<5} yoffset={bbox[1]:<5} xadvance={advance:<5} page=0  chnl=15"
        )
    image.save(UI / "hud.png")
    (UI / "hud.fnt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"font atlas {atlas_w}x{atlas_h}, glyphs {len(placed)}")


def main():
    RAW.mkdir(parents=True, exist_ok=True)
    UI.mkdir(parents=True, exist_ok=True)
    (ASSETS / "images").mkdir(parents=True, exist_ok=True)
    save_sprite("player_idle.jpg", "player_idle.png", (64, 96))
    save_sprite("enemy.jpg", "enemy.png", (64, 96))
    save_sprite("coin.jpg", "coin.png", (32, 32))
    for name in ("uiskin.json", "uiskin.atlas", "uiskin.png"):
        data = (SKIN / name).read_bytes()
        (UI / name).write_bytes(data)
    build_font()


if __name__ == "__main__":
    main()
