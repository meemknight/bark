"""Dry-run the Open-XY builder using the proposed Bark catalog attribution."""
import argparse
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
UPSTREAM = "https://github.com/midnightops94/open-field-midnight94"
DESCRIPTION = (
    "Turn a velvet Rhodes chord into a bark that cuts the mix. Six electric pianos come alive "
    "with different mallets, voicings, amp breakup and tremolo."
)


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def verify(condition, message):
    if not condition:
        raise ValueError(message)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=ROOT.parent / "open-xy")
    parser.add_argument("--entry", type=Path, default=ROOT / "publication/bark.json",
                        help="proposed entry, or catalog/machines.json from a future submission")
    parser.add_argument("--cxx", default="clang++")
    args = parser.parse_args()
    sdk = args.sdk.resolve()
    sys.path[:0] = [str(ROOT), str(sdk)]
    from generate_presets import convert
    from tooling import browser_kit, catalog
    from tooling.definitions import shift_q31
    from tooling.machines import machine_at

    for path, obj in convert(sdk).items():
        verify(read(path) == obj, f"Factory conversion drift in {path.name}")
    doc = read(args.entry)
    entries = catalog.validate(doc if "machines" in doc else {"schema": 1, "machines": [doc]})
    proposed, = [e for e in entries if e["id"] == "bark"]
    verify(proposed["kind"] == "synth" and proposed["maintainer"] == "midnightops94",
           "Check the Bark credit with the original author and the catalog maintainers")
    if "repository" in proposed:
        verify(proposed["repository"] == "https://github.com/meemknight/bark" and proposed["path"] == ".",
               "Catalog entry must point to the OP-XY port")
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    verify(UPSTREAM in readme and "midnight94" in readme and DESCRIPTION in readme,
           "Retain the original author, source link and Bark 32 description in the README")
    machine = machine_at(ROOT)
    verify(machine.sdk == (2, 0) and machine.name == "Bark", "Unexpected SDK or engine name")
    with tempfile.TemporaryDirectory(prefix="bark-") as scratch:
        kit = browser_kit.machine_entry(machine, read(sdk / "profiles/opxy-1.2.1.json"), {},
                                        Path(scratch), args.cxx)
    verify(kit["description"] == DESCRIPTION, "Website description differs from the original Bark 32 manual")
    verify(kit["shiftRow"] and kit["role"] == "synth" and kit["title"] == "Bark by midnight94 (OP-XY port)",
           "Missing Shift row, synth role or original author")
    # Use the builder's actual author lookup with the proposed field. No release is submitted.
    shifts = machine.definition["shift"]
    lookup = [[shift_q31(p, i) for i in range(128)] for p in shifts]
    result = subprocess.run(
        ["node", str(ROOT / "tests/builder.mjs"), (sdk / "builder/core.mjs").as_uri(),
         (sdk / "sdk/browser/engine.mjs").as_uri()],
        input=json.dumps({"kit": kit, "proposed": proposed, "lookup": lookup}),
        text=True, capture_output=True)
    verify(result.returncode == 0, result.stderr)
    report = json.loads(result.stdout)
    expected = {"content/presets/bark/" + path.name: read(path)
                for path in (ROOT / "presets").glob("*.json")}
    verify(report["author"] == "midnightops94", "Incorrect website credit")
    verify(len(expected) == 27 and report["files"] == expected, "Installed preset set differs")
    for path, preset in expected.items():
        verify(preset["engine"]["bendrange"] == 0, path + " pitch bend")
        verify(preset["envelope"]["amp"] == preset["envelope"]["filter"], path + " envelope")
    print("PASS / SDK 2.0 / proposed byline @midnightops94 / 26 presets + default installed "
          "and rendered in memory / pitch bend zero / matching envelopes")


if __name__ == "__main__":
    main()
