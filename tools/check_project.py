#!/usr/bin/env python3
"""Check the v12 sources and timing tables without compiling or rendering."""
import csv
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def rows(name):
    with (ROOT / "timing" / (name + ".csv")).open(encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def check_sources():
    base = {p.name: p for p in (ROOT / "src").glob("*") if p.is_file()}
    for take in "ABCDEF":
        files = base.copy()
        overlay = ROOT / "takes" / take
        if take != "C":
            require((overlay / ("cuts.h" if take == "A" else "whorl.h")).is_file(),
                    f"Missing variant {take}")
        files.update({p.name: p for p in overlay.glob("*") if p.is_file()})
        pending = ["film.cpp"]
        seen = set()
        while pending:
            name = pending.pop()
            if name in seen:
                continue
            require(name in files, f"Missing include in take {take}: {name}")
            seen.add(name)
            source = files[name].read_text(encoding="utf-8")
            pending.extend(re.findall(r'^\s*#include\s*"([^"]+)"', source, re.M))


def check_timing():
    up, down = rows("ascent"), rows("stars")
    require(len(up) == len(down) == 22, "Expected 22 stars")
    for i, (a, b) in enumerate(zip(up, down), 1):
        require(a["star"] == b["star"] == str(i), f"Star order at {i}")
        require(float(a["take_s"]) < float(a["arrival_s"]) < float(b["contact_s"]),
                f"Event order for star {i}")
        require(a["splash_s"] == b["contact_s"], f"Landing mismatch for star {i}")
        require(round(float(a["arrival_s"]) * 60) == int(a["arrival_frame_60"]),
                f"Arrival frame for star {i}")
        require(round(float(b["attack_s"]) * 60) == int(b["frame_60"])
                == round(float(b["contact_s"]) * 60), f"Piano cue for star {i}")
    for name, seconds, frame in [
        ("bubbles_A", "onset_seconds", "frame_at_60fps"),
        ("bubbles_B", "onset_seconds", "frame_at_60fps"),
        ("bubbles_high", "aligned_seconds", "frame_at_60fps"),
        ("treble", "time_s", "frame_60fps"),
    ]:
        cues = rows(name)
        require(cues, f"Empty cue sheet: {name}")
        for i, cue in enumerate(cues, 1):
            require(abs(60 * float(cue[seconds]) - int(cue[frame])) <= 0.50001,
                    f"Frame mismatch in {name}, cue {i}")


if __name__ == "__main__":
    check_sources()
    check_timing()
    print("OK · six source variants, six timing tables, 22 paired stars")
