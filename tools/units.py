"""The original source files of the game: src/game/units/NAME.cpp includes the parts of one, in the order of their addresses.

config/G2FE78/units.tsv says where retail has the sections of each. A unit is converted when splits.txt has an entry for it
instead of its parts; until then its parts are compiled one by one.
"""

import csv
import re
from pathlib import Path
from typing import Dict, List, Tuple

UNIT_DIR = "game/units"
# -fno-weak puts vtables and inline functions in the middle of .rodata and .text, where the original has them.
UNIT_CFLAGS = ["-O2", "-ffast-math", "-fno-weak", "-DWHOLE_UNIT", "-I include", "-I src"]


def game_sources(splits: Path) -> List[str]:
    """Files of the game that splits.txt gives a place, in its order."""
    return re.findall(r"(?m)^(game/\S+):$", splits.read_text(encoding="utf-8"))


def retail_ranges(table: Path) -> Dict[str, Dict[str, Tuple[int, int]]]:
    """Range of each section of each unit. Only .text and .rodata are certain for a unit that is not converted."""
    ranges: Dict[str, Dict[str, Tuple[int, int]]] = {}
    with open(table, encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            ranges.setdefault(row["unit"], {})[row["section"]] = (int(row["start"], 16), int(row["end"], 16))
    return ranges
