#!/usr/bin/env python3
"""Draws assets/progress.svg and assets/progress-dark.svg: every unit of the game and every library, by bytes of code.

    python3 assets/progress.py

The sizes are the ranges of .init and .text in config/G2FE78/splits.txt. zlib is part of the unit resources; its share comes
from symbols.txt. Which kind a unit is counted under (KINDS) is our choice.
"""

import re
from collections import Counter
from pathlib import Path
from typing import Dict, List, NamedTuple, Tuple

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config" / "G2FE78"
WIDTH, HEIGHT, TOP = 1024, 576, 40
FONT = "-apple-system, 'Segoe UI', 'Noto Sans', Helvetica, Arial, sans-serif"

KINDS = {
    "Gameplay and menus": "game actors actor_search dead_mode telescope_state cameras stick_camera menus".split(),
    "Graphics": "models renderer world_effects distortion debug_draw movie_player fmv_queue".split(),
    "Scripts": "script_natives actor_scripts creature_scripts level_scripts register_natives".split(),
    "Engine": "collision sound resources rigid_body runtime console engine zones matrix paths geometry math_util debug_windows "
    "voice_over_db copied_bezier_path".split(),
}
LIBRARIES = {
    "dolphin": "Dolphin SDK",
    "bink": "Bink",
    "libc": "libc",
    "libsn": "libsn",
    "libm": "libm",
    "libgcc": "libgcc",
    "xml": "XML",
    "zlib": "zlib",
}
FILLS = {  # colour of the tiles, colour of the text on them
    "Gameplay and menus": ("#2e67b1", "#ffffff"),
    "Graphics": ("#c39630", "#14181d"),
    "Scripts": ("#22a086", "#14181d"),
    "Engine": ("#b2521e", "#ffffff"),
    "Libraries": ("#66707c", "#ffffff"),
}
THEMES = {"progress.svg": ("#ffffff", "#1f2328", "#59636e"), "progress-dark.svg": ("#0d1117", "#f0f6fc", "#9198a1")}


class Rect(NamedTuple):
    x: float
    y: float
    w: float
    h: float


def code_sizes() -> Dict[str, int]:
    """Bytes of code of each unit and each library."""
    sizes: Counter = Counter()
    name = ""
    for line in (CONFIG / "splits.txt").read_text().splitlines():
        if line.endswith(":") and not line.startswith((" ", "\t")):
            path = line[:-1]
            name = Path(path).stem if path.startswith("game/units/") else path.split("/")[0]
        elif match := re.match(r"\s+\.(?:init|text)\s+start:(\w+) end:(\w+)", line):
            sizes[name] += int(match[2], 16) - int(match[1], 16)
    functions = re.findall(r"(?m)^(\w+) = \.text:(\w+); // type:function size:(\w+)", (CONFIG / "symbols.txt").read_text())
    address = {name: int(at, 16) for name, at, _ in functions}
    for name, at, size in functions:
        if address["adler32"] <= int(at, 16) <= address["zcfree"] and not name.startswith("Compress__"):
            sizes["zlib"] += int(size, 16)
    sizes["resources"] -= sizes["zlib"]
    sizes["dolphin"] += sizes.pop("Runtime")  # two functions of CodeWarrior's runtime, 152 bytes, that the SDK uses
    return dict(sizes)


def squarify(items: List[Tuple[str, int]], area: Rect) -> Dict[str, Rect]:
    """Squarified treemap (Bruls, Huizing, van Wijk) of items sorted from large to small."""
    placed: Dict[str, Rect] = {}
    items = sorted(items, key=lambda item: -item[1])
    x, y, w, h = area
    while items:
        scale = w * h / sum(size for _, size in items)
        side = min(w, h)

        def worst(count: int) -> float:
            row = [size * scale for _, size in items[:count]]
            depth = sum(row) / side
            return max(max(depth * depth / a, a / (depth * depth)) for a in row)

        count = 1
        while count < len(items) and worst(count + 1) <= worst(count):
            count += 1
        depth = sum(size for _, size in items[:count]) * scale / side
        at = 0.0
        for name, size in items[:count]:
            length = size * scale / depth
            placed[name] = Rect(x, y + at, depth, length) if w >= h else Rect(x + at, y, length, depth)
            at += length
        x, y, w, h = (x + depth, y, w - depth, h) if w >= h else (x, y + depth, w, h - depth)
        items = items[count:]
    return placed


def inset(rect: Rect, by: float) -> Rect:
    return Rect(rect.x + by, rect.y + by, max(rect.w - 2 * by, 1), max(rect.h - 2 * by, 1))


def tile(rect: Rect, name: str, size: int, fill: str, ink: str) -> str:
    """A tile with its name in the largest font that fits, on two lines if need be, and its size if there is room."""
    title = f"<title>{name}: {size:,} bytes of code</title>"
    out = f'<g fill="{ink}"><rect x="{rect.x:.1f}" y="{rect.y:.1f}" width="{rect.w:.1f}" height="{rect.h:.1f}" rx="2" fill="{fill}">{title}</rect>'
    head, _, tail = name.partition("_")
    for font, lines in [(16, [name]), (12, [name]), (12, [head + "_", tail]), (10.5, [name]), (10.5, [head + "_", tail])]:
        height = len(lines) * (font + 3)
        if all(lines) and max(map(len, lines)) * font * 0.6 + 8 <= rect.w and height + 6 <= rect.h:
            for i, line in enumerate(lines):
                out += f'<text x="{rect.x + 6:.1f}" y="{rect.y + 3 + font + i * (font + 3):.1f}" font-size="{font}" font-weight="600">{line}</text>'
            if height + 22 <= rect.h:
                out += f'<text x="{rect.x + 6:.1f}" y="{rect.y + height + 16:.1f}" font-size="11">{size / 1024:,.0f} KB</text>'
            break
    return out + "</g>"


def draw(sizes: Dict[str, int], background: str, ink: str, muted: str) -> str:
    groups = {kind: [(unit, sizes[unit]) for unit in units] for kind, units in KINDS.items()}
    groups["Libraries"] = [(name, sizes[library]) for library, name in LIBRARIES.items()]
    totals = {kind: sum(size for _, size in items) for kind, items in groups.items()}
    total = sum(sizes.values())
    if sum(totals.values()) != total:
        raise SystemExit(f"progress.py: KINDS and LIBRARIES leave out {set(sizes) - {u for units in KINDS.values() for u in units} - set(LIBRARIES)}")
    out = [
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {WIDTH} {HEIGHT}" width="{WIDTH}" height="{HEIGHT}" role="img" font-family="{FONT}">',
        f"<title>The {total:,} bytes of code in main.dol by unit and library; all of it is built from source</title>",
        f'<rect width="{WIDTH}" height="{HEIGHT}" fill="{background}"/>',
    ]
    x = 2.0
    for kind, size in totals.items():
        share = f"{100 * size / total:.0f}%"
        out.append(f'<rect x="{x:.0f}" y="10" width="14" height="14" rx="2" fill="{FILLS[kind][0]}"/>')
        out.append(f'<text x="{x + 20:.0f}" y="22" font-size="14" fill="{ink}">{kind} <tspan fill="{muted}">{share}</tspan></text>')
        x += 20 + (len(kind) + len(share) + 1) * 8 + 20
    out.append(f'<text x="{WIDTH - 2}" y="22" font-size="14" text-anchor="end" fill="{muted}">{total / 1024:,.0f} KB of code, 100% from source</text>')
    for kind, area in squarify(list(totals.items()), Rect(0, TOP, WIDTH, HEIGHT - TOP)).items():
        for name, rect in squarify(groups[kind], inset(area, 2)).items():
            out.append(tile(inset(rect, 1), name, dict(groups[kind])[name], *FILLS[kind]))
    return "\n".join([*out, "</svg>", ""])


def main() -> None:
    sizes = code_sizes()
    for file, (background, ink, muted) in THEMES.items():
        (ROOT / "assets" / file).write_text(draw(sizes, background, ink, muted))


if __name__ == "__main__":
    main()
