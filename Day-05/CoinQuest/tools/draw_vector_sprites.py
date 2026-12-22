from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
RAW = ROOT / "assets" / "raw"
UI = ROOT / "assets" / "ui"

OUTLINE = (28, 36, 48, 255)
PLAYER = (46, 168, 196, 255)
PLAYER_DARK = (28, 112, 140, 255)
SKIN = (244, 214, 176, 255)
ENEMY = (214, 72, 78, 255)
ENEMY_DARK = (148, 40, 52, 255)
COIN = (242, 196, 64, 255)
COIN_DARK = (196, 140, 32, 255)
GROUND = (122, 84, 52, 255)
GRASS = (86, 168, 92, 255)
PLATFORM = (92, 132, 176, 255)
PLATFORM_TOP = (126, 176, 214, 255)


def new_canvas(size):
    return Image.new("RGBA", size, (0, 0, 0, 0))


def draw_player():
    img = new_canvas((72, 100))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle((18, 38, 54, 78), radius=10, fill=PLAYER, outline=OUTLINE, width=3)
    d.ellipse((20, 8, 52, 42), fill=SKIN, outline=OUTLINE, width=3)
    d.ellipse((30, 22, 36, 28), fill=OUTLINE)
    d.ellipse((40, 22, 46, 28), fill=OUTLINE)
    d.rounded_rectangle((22, 74, 34, 96), radius=4, fill=PLAYER_DARK, outline=OUTLINE, width=3)
    d.rounded_rectangle((38, 74, 50, 96), radius=4, fill=PLAYER_DARK, outline=OUTLINE, width=3)
    d.rounded_rectangle((8, 44, 20, 68), radius=5, fill=PLAYER, outline=OUTLINE, width=3)
    d.rounded_rectangle((52, 44, 64, 68), radius=5, fill=PLAYER, outline=OUTLINE, width=3)
    img.save(RAW / "player_idle.png")


def draw_enemy():
    img = new_canvas((72, 96))
    d = ImageDraw.Draw(img)
    d.polygon([(36, 6), (64, 34), (56, 78), (16, 78), (8, 34)], fill=ENEMY, outline=OUTLINE)
    d.line([(36, 6), (64, 34), (56, 78), (16, 78), (8, 34), (36, 6)], fill=OUTLINE, width=3)
    d.ellipse((20, 30, 32, 42), fill=(255, 236, 160, 255), outline=OUTLINE, width=2)
    d.ellipse((40, 30, 52, 42), fill=(255, 236, 160, 255), outline=OUTLINE, width=2)
    d.ellipse((24, 34, 29, 39), fill=OUTLINE)
    d.ellipse((44, 34, 49, 39), fill=OUTLINE)
    d.polygon([(28, 54), (36, 64), (44, 54)], fill=ENEMY_DARK, outline=OUTLINE)
    d.rounded_rectangle((18, 76, 30, 92), radius=3, fill=ENEMY_DARK, outline=OUTLINE, width=3)
    d.rounded_rectangle((42, 76, 54, 92), radius=3, fill=ENEMY_DARK, outline=OUTLINE, width=3)
    img.save(RAW / "enemy.png")


def draw_coin():
    img = new_canvas((48, 48))
    d = ImageDraw.Draw(img)
    d.ellipse((4, 4, 44, 44), fill=COIN, outline=OUTLINE, width=3)
    d.ellipse((12, 12, 36, 36), outline=COIN_DARK, width=3)
    d.ellipse((16, 14, 24, 22), fill=(255, 236, 170, 255))
    img.save(RAW / "coin.png")


def draw_ground():
    img = new_canvas((128, 32))
    d = ImageDraw.Draw(img)
    d.rectangle((0, 8, 127, 31), fill=GROUND, outline=OUTLINE, width=2)
    d.rectangle((0, 0, 127, 12), fill=GRASS, outline=OUTLINE, width=2)
    img.save(RAW / "ground.png")


def draw_platform():
    img = new_canvas((128, 32))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle((1, 6, 126, 30), radius=6, fill=PLATFORM, outline=OUTLINE, width=3)
    d.rounded_rectangle((1, 1, 126, 14), radius=6, fill=PLATFORM_TOP, outline=OUTLINE, width=3)
    img.save(RAW / "platform.png")


def build_font():
    font = ImageFont.truetype(r"C:\Windows\Fonts\arial.ttf", 22)
    chars = [chr(i) for i in range(32, 127)]
    chars += list("АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя")
    ascent, descent = font.getmetrics()
    line_height = ascent + descent + 2
    glyphs = []
    for ch in chars:
        bbox = font.getbbox(ch)
        width = max(1, bbox[2] - bbox[0])
        height = max(1, bbox[3] - bbox[1])
        glyphs.append((ch, bbox, width, height))

    atlas_w = 512
    x = 2
    y = 2
    row_h = 0
    placed = []
    for ch, bbox, width, height in glyphs:
        if x + width + 2 > atlas_w:
            x = 2
            y += row_h + 2
            row_h = 0
        placed.append((ch, bbox, width, height, x, y))
        x += width + 2
        row_h = max(row_h, height)
    atlas_h = y + row_h + 2

    image = Image.new("RGBA", (atlas_w, atlas_h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(image)
    lines = [
        'info face="Arial" size=22 bold=0 italic=0 charset="" unicode=1 stretchH=100 smooth=1 aa=1 padding=0,0,0,0 spacing=1,1 outline=0',
        f"common lineHeight={line_height} base={ascent} scaleW={atlas_w} scaleH={atlas_h} pages=1 packed=0 alphaChnl=0 redChnl=4 greenChnl=4 blueChnl=4",
        'page id=0 file="hud.png"',
        f"chars count={len(placed)}",
    ]
    for ch, bbox, width, height, gx, gy in placed:
        draw.text((gx - bbox[0], gy - bbox[1]), ch, font=font, fill=(255, 255, 255, 255))
        advance = int(round(font.getlength(ch)))
        yoffset = bbox[1]
        lines.append(
            f"char id={ord(ch):<4} x={gx:<5} y={gy:<5} width={width:<5} height={height:<5} "
            f"xoffset={bbox[0]:<5} yoffset={yoffset:<5} xadvance={advance:<5} page=0  chnl=15"
        )
    UI.mkdir(parents=True, exist_ok=True)
    image.save(UI / "hud.png")
    (UI / "hud.fnt").write_text("\n".join(lines) + "\n", encoding="utf-8")


def main():
    RAW.mkdir(parents=True, exist_ok=True)
    draw_player()
    draw_enemy()
    draw_coin()
    draw_ground()
    draw_platform()
    build_font()
    print("sprites and font ready")


if __name__ == "__main__":
    main()
