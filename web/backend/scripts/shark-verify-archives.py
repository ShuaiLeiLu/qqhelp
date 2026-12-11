"""Verify the SPZs and unpacked inputs used by the Shark parity reports."""

import hashlib
import json
from collections import Counter
from pathlib import Path
from zipfile import ZipFile


def verify(root):
    unpacked = root / "_shark"
    catalog = json.loads((unpacked / "rea-inventory.json").read_text(encoding="utf-8"))
    files = 0
    for pkg in catalog["artifacts"]:
        path = root / "shark-plugins" / pkg["file"]
        if hashlib.sha256(path.read_bytes()).hexdigest() != pkg["sha256"]:
            raise ValueError(f"SPZ digest mismatch: {path}")
        directory = unpacked / path.stem
        expected = Counter((e["path"], e["kind"], e["size"]) for e in pkg["entries"])
        with ZipFile(path) as archive:
            actual = Counter((i.filename.rstrip("/"), "directory" if i.is_dir() else "file", i.file_size)
                             for i in archive.infolist())
            if actual != expected or len(archive.infolist()) != pkg["entryCount"]:
                raise ValueError(f"Archive members differ from inventory: {path.name}")
            members = {i.filename for i in archive.infolist() if not i.is_dir()}
            tree = {p.relative_to(directory).as_posix() for p in directory.rglob("*") if p.is_file()}
            if tree != members:
                raise ValueError(f"{path.name}: extracted only {tree - members}, archived only {members - tree}")
            for name in members:
                if archive.read(name) != (directory / name).read_bytes():
                    raise ValueError(f"Extracted content differs: {path.stem}/{name}")
            files += len(members)
    print(f"Verified {len(catalog['artifacts'])} SPZ archives and {files} extracted files.")


if __name__ == "__main__":
    verify(Path(__file__).resolve().parents[3])
