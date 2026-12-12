#!/usr/bin/env python3
"""Summarize a full local strict audit of the current build and optionally draw its chart."""
import argparse
from collections import Counter
import csv
from datetime import datetime, timezone
import json
from pathlib import Path

from reference_bindings import markers
from strict_oracle import Context, ROOT

BAR_WIDTH = 512


def bar(y: int, title: str, ratio: float, value: str, detail: str) -> str:
    return (f'  <text x="24" y="{y}" fill="#f4f4f5" font-family="sans-serif" font-size="13" font-weight="600">{title}</text>\n'
            f'  <text x="536" y="{y}" fill="#f4f4f5" text-anchor="end" font-family="monospace" font-size="13">{value}</text>\n'
            f'  <rect x="24" y="{y + 8}" width="{BAR_WIDTH}" height="12" rx="6" fill="#3b4058"/>\n'
            f'  <rect x="24" y="{y + 8}" width="{BAR_WIDTH * ratio:.2f}" height="12" rx="6" fill="#9b6de3"/>\n'
            f'  <text x="24" y="{y + 37}" fill="#c8cad2" font-family="sans-serif" font-size="12">{detail}</text>\n')


def svg(rows: list[dict], boundaries: dict) -> str:
    exact = [row for row in rows if row["result"] == "exact"]
    sizes = {address: int(row["size"], 0) for address, row in boundaries.items()}
    exact_bytes = sum(sizes[row["target_address"]] for row in exact)
    total_bytes = sum(sizes.get(row["target_address"], 0) for row in rows)
    byte_ratio = exact_bytes / total_bytes if total_bytes else 0.0

    with (ROOT / "config/function-origins.csv").open(newline="") as stream:
        classified = {int(row["address"], 0) for row in csv.DictReader(stream)
                      if row["disposition"] in {"authored", "exclude", "indeterminate"}}
    compared = {row["target_address"] for row in rows if row["result"] in {"exact", "mismatch"}}
    reviewed = len(compared & classified)
    review_ratio = reviewed / len(boundaries) if boundaries else 0.0
    label = (f"TH16 reconstruction progress: annotated bytes {byte_ratio:.2%} exact, provisional inventory, "
             f"origin and boundary review {review_ratio:.2%}")
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="560" height="176" role="img" aria-label="{label}">\n'
            '  <rect width="560" height="176" rx="8" fill="#1f2335"/>\n'
            '  <text x="24" y="28" fill="#f4f4f5" font-family="sans-serif" font-size="16" font-weight="600">TH16 reconstruction progress</text>\n'
            + bar(52, "Exact bytes", byte_ratio, f"{byte_ratio:.2%} · provisional",
                  f"{len(exact):,} / {len(rows):,} functions · {exact_bytes:,} / {total_bytes:,} bytes")
            + bar(116, "Origin/boundary reviewed", review_ratio, f"{review_ratio:.2%}",
                  f"{reviewed:,} / {len(boundaries):,} candidates · {len(boundaries) - reviewed:,} pending")
            + "</svg>\n")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--report", type=Path, default=Path(".analysis/reference-audit.json"),
                        help="full audit JSON (default: .analysis/reference-audit.json)")
    parser.add_argument("--svg", type=Path, help="write the README progress chart to this path")
    args = parser.parse_args()
    path = ROOT / args.report
    try:
        report = json.loads(path.read_text())
    except FileNotFoundError:
        raise SystemExit(f"No audit report at {path}; run scripts/audit-reference.py first.")
    context = Context()
    if report["input_identity"] != context.before:
        raise SystemExit("The strict report is stale; rerun scripts/audit-reference.py.")

    annotations = markers()
    expected = {row["address"] for kind in ("FUNCTION", "SYNTHETIC", "LIBRARY")
                for row in annotations[kind]}
    rows = report["functions"]
    if not expected or len(rows) != len(expected) or {row["target_address"] for row in rows} != expected:
        raise SystemExit("The strict report must cover all current annotations once; run a full audit without --address.")
    counts = Counter(row["result"] for row in rows)
    if counts.keys() - {"exact", "mismatch", "incomplete"}:
        raise SystemExit("The strict report contains audit errors or unknown results; inspect it before updating progress.")
    build_date = datetime.fromtimestamp(context.receipt["timestamp_unix"], timezone.utc).date().isoformat()
    context.finish()
    if args.svg:
        path = ROOT / args.svg
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(svg(rows, context.boundaries))
    print(json.dumps({"local_strict_results": dict(counts), "annotated_candidates": len(rows),
                      "build_date_utc": build_date, "factory_acceptance": "not-submitted",
                      "source_origin_review": "open"}, indent=2))


if __name__ == "__main__":
    main()
