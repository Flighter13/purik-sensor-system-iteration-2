"""Offline synthetic heartbeat replay; no devices or network are opened."""
import argparse
from dataclasses import asdict
import json
from pathlib import Path
from protocol.codec import decode_heartbeat


def replay(path: Path):
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip():
            continue
        try:
            row = json.loads(line)
            if row["source"] != "synthetic":
                raise ValueError("only synthetic fixtures are supported")
            yield {"source": "synthetic", **asdict(decode_heartbeat(bytes.fromhex(row["frame_hex"])))}
        except (KeyError, TypeError, ValueError) as exc:
            raise ValueError(f"fixture line {number}: {exc}") from exc


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fixture", type=Path)
    args = parser.parse_args()
    for record in replay(args.fixture):
        print(json.dumps(record, sort_keys=True))


if __name__ == "__main__":
    main()
