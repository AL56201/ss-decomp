#!/usr/bin/env python3
"""Compare this fork's progress with upstream zeldaret/ss and write PROGRESS.md.

Usage (from the repo root, after `ninja`):
    build/tools/objdiff-cli report generate -o build/report.json
    python tools/compare_upstream.py [--report build/report.json] [--out PROGRESS.md]

Upstream numbers come from decomp.dev (the same data as the progress badge on
zeldaret/ss). Units newly marked Matching are found by comparing configure.py
with the upstream commit decomp.dev reports (fetched as `origin/main` if needed).
"""

import argparse
import json
import re
import subprocess
import urllib.request
from datetime import datetime, timezone

UPSTREAM_API = "https://decomp.dev/zeldaret/ss.json"


def num(v):
    return float(v) if v is not None else 0.0


def pct(m, key):
    total = num(m.get("total_" + key))
    matched = num(m.get("matched_" + key))
    return 100.0 * matched / total if total else 0.0


def fetch_upstream():
    req = urllib.request.Request(UPSTREAM_API, headers={"User-Agent": "ss-decomp-progress"})
    with urllib.request.urlopen(req, timeout=30) as r:
        return json.load(r)


def matching_units(configure_text):
    out = set()
    for m in re.finditer(r'(?:Object|Rel)\(\s*Matching,\s*"([^"]+)"(?:,\s*"([^"]+)")?', configure_text):
        out.add(m.group(2) or m.group(1))
    return out


def git(*args):
    return subprocess.run(["git", *args], capture_output=True, text=True, encoding="utf-8").stdout


def row(name, up, ours):
    cells = [name]
    for key, label in (("code", "Code"), ("data", "Data"), ("functions", "Functions")):
        a, b = pct(up, key), pct(ours, key)
        cells.append(f"{a:.3f}% → **{b:.3f}%** ({b - a:+.3f})")
    a = int(num(up.get("complete_units")))
    b = int(num(ours.get("complete_units")))
    cells.append(f"{a} → **{b}** ({b - a:+d})")
    return "| " + " | ".join(cells) + " |"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", default="build/report.json")
    ap.add_argument("--out", default="PROGRESS.md")
    args = ap.parse_args()

    ours = json.load(open(args.report, encoding="utf-8"))
    up = fetch_upstream()
    up_sha = up["commit"]["sha"]

    lines = [
        "# Progress compared with upstream zeldaret/ss",
        "",
        f"Generated {datetime.now(timezone.utc):%Y-%m-%d %H:%M} UTC by `tools/compare_upstream.py`.",
        f"Upstream: [zeldaret/ss@{up_sha[:8]}](https://github.com/zeldaret/ss/commit/{up_sha}) "
        f"({up['commit']['timestamp'][:10]}), numbers from [decomp.dev](https://decomp.dev/zeldaret/ss).",
        f"This fork: `{git('rev-parse', '--abbrev-ref', 'HEAD').strip()}` @ "
        f"`{git('rev-parse', '--short=8', 'HEAD').strip()}` (local `build/report.json`).",
        "",
        "Matched code/data/functions: upstream → **this fork** (difference in percentage points).",
        "",
        "| Category | Code | Data | Functions | Complete units |",
        "| --- | --- | --- | --- | --- |",
        row("**All**", up["measures"], ours["measures"]),
    ]
    up_cats = {c["id"]: c for c in up.get("report_categories", [])}
    for c in ours.get("categories", []):
        u = up_cats.get(c["id"])
        if u:
            lines.append(row(c.get("name", c["id"]), u["measures"], c["measures"]))

    # Units this fork matched that upstream has not.
    base_cfg = git("show", f"{up_sha}:configure.py") or git("show", "origin/main:configure.py")
    if base_cfg:
        new = sorted(matching_units(open("configure.py", encoding="utf-8").read()) - matching_units(base_cfg))
        lines += ["", f"## Units matched here but not upstream ({len(new)})", ""]
        lines += [f"- `{u}`" for u in new] or ["- (none)"]

    open(args.out, "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
    print("\n".join(lines[:16]))


if __name__ == "__main__":
    main()
