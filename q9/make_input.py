import json
import sys
from pathlib import Path

root = Path(sys.argv[1])
for row in json.loads((root / "Q9-parity-seeds.json").read_text()):
    print(*row["words"])
rows = json.loads((root / "Q9-optimal-classes.json").read_text())["classes"]
print(len(rows))
for row in rows:
    print(*row["words"], row["aut"], row["P4"], row["C4"])
