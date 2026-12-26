import re
from pathlib import Path
from xml.etree import ElementTree

root = Path(__file__).resolve().parents[1]
files = [node.text for node in ElementTree.parse(root / "resources.qrc").iter("file")]
assert len(files) == len(set(files))
assert set(files) == {p.relative_to(root).as_posix() for p in (root / "game_objects").rglob("*") if p.is_file()}
for source in (root / "source").glob("*.cpp"):
    for path in re.findall(r'":/([^"]+)"', source.read_text()):
        assert path in files, path

rows = (root / "game_objects/map_objects/map.txt").read_text().splitlines()[:20]
assert len(rows) == 20 and all(len(row) == 29 for row in rows)
cells = "".join(rows)
assert set(cells) <= set("01234pg")
assert [cells.count(c) for c in "pg2"] == [1, 4, 1]
pending = [divmod(cells.index("p"), 29)]
seen = set()
while pending:
    y, x = pending.pop()
    if (y, x) in seen or not (0 <= y < 20 and 0 <= x < 29) or rows[y][x] in "12":
        continue
    seen.add((y, x))
    pending.extend([(y - 1, x), (y + 1, x), (y, x - 1), (y, x + 1)])
assert all(divmod(i, 29) in seen for i, tile in enumerate(cells) if tile in "04")
print(len(files), "resources,", cells.count("0"), "dots,", cells.count("4"), "power pellets")
