import struct
import zlib
from pathlib import Path

OUT = Path(__file__).resolve().parent


def write_png(path, width, height, pixel):
    raw = bytearray()
    for y in range(height):
        raw.append(0)
        for x in range(width):
            raw.extend(pixel(x, y))

    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b"")
    path.write_bytes(png)


# 64×96, персонаж смотрит вправо. Pivot снизу по центру: ноги у нижнего края.
W, H = 64, 96
SKIN = (232, 186, 140, 255)
HAIR = (46, 32, 24, 255)
SHIRT = (48, 110, 210, 255)
PANTS = (36, 48, 92, 255)
SHOE = (28, 28, 32, 255)
OUTLINE = (22, 24, 32, 255)


def blob(x, y, cx, cy, rx, ry):
    return ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1.0


def paint(x, y, bob=0, leg=0, arm=0, tuck=False):
    y = y + bob
    if y < 0 or y >= H:
        return (0, 0, 0, 0)

    cx = 32
    head_c = 22
    torso_top, torso_bot = 34, 62
    hip = 64

    head = blob(x, y, cx, head_c, 11, 12)
    hair = head and y < head_c + 2
    eye = blob(x, y, cx + 4, head_c - 1, 2.2, 2.2)
    torso = abs(x - cx) <= 9 and torso_top <= y <= torso_bot
    arm_y = torso_top + 8 + (2 if tuck else 0)
    arm = abs(y - (arm_y + arm)) <= 3 and (cx + 6) <= x <= (cx + 18)
    # Ноги: одна уходит вперёд (вправо), другая назад.
    front = abs(x - (cx + 4 + leg)) <= 3 and hip <= y <= hip + 22 - abs(leg) // 2
    back = abs(x - (cx - 4 - leg)) <= 3 and hip <= y <= hip + 22 - abs(leg) // 2
    shoe_f = abs(x - (cx + 6 + leg)) <= 5 and (hip + 20 - abs(leg) // 2) <= y <= (hip + 24)
    shoe_b = abs(x - (cx - 6 - leg)) <= 5 and (hip + 20) <= y <= (hip + 24)

    if hair:
        return HAIR
    if eye:
        return OUTLINE
    if head:
        return SKIN
    if arm:
        return SKIN
    if torso:
        return SHIRT
    if shoe_f or shoe_b:
        return SHOE
    if front or back:
        return PANTS
    return (0, 0, 0, 0)


frames = {
    "Idle_0": lambda x, y: paint(x, y, bob=0, leg=0, arm=0),
    "Idle_1": lambda x, y: paint(x, y, bob=2, leg=0, arm=1),
    "Run_0": lambda x, y: paint(x, y, bob=0, leg=8, arm=-3),
    "Run_1": lambda x, y: paint(x, y, bob=1, leg=2, arm=0),
    "Run_2": lambda x, y: paint(x, y, bob=0, leg=-8, arm=3),
    "Run_3": lambda x, y: paint(x, y, bob=1, leg=-2, arm=0),
    "Jump_0": lambda x, y: paint(x, y, bob=-4, leg=6, arm=-6, tuck=True),
    "Fall_0": lambda x, y: paint(x, y, bob=2, leg=-4, arm=4),
    "Death_0": lambda x, y: paint(x, 70 + (y // 3), bob=0, leg=10, arm=0),
}

for name, fn in frames.items():
    write_png(OUT / f"{name}.png", W, H, fn)
print("frames", len(frames))
