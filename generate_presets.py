"""Convert midnight94's three factory banks into preview and installable OP-XY presets."""
import argparse
import copy
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent


def choice(index, count):
    return (index + 0.5) / count


def settings(version, patch):
    a, b, c, tremolo, e, f, encoded, rate = patch["knobs"]
    if version == "32":
        # The extra models reuse the fourth rig code. Bit 6 selects the 140B.
        piano, mallet = (encoded >> 8) & 3, (encoded >> 10) & 3
        rig, stereo = (encoded >> 12) & 3, (encoded >> 14) & 1
        if rig == 3:
            rig = min(piano, 2)
            piano = 5 if encoded & 255 == 64 else 4
        touch, decay, speed = e / 32767, f / 32767, rate / 32767
    else:
        # Legacy Color, Strike, Bark, Tremolo are reordered for the shared controls.
        a, b, c = c, a, b
        piano, mallet = e >> 13, {8192: 1, 16384: 3, 24576: 2}.get(encoded, 0)
        rig, stereo, touch, decay, speed = 0, 1, 0.5, 0.5, 0.36
    return dict(bite=a/32767, voicing=b/32767, drive=c/32767, tremolo=tremolo/32767,
                piano=choice(piano, 6), mallet=choice(mallet, 4), rig=choice(rig, 3),
                motion=choice(stereo, 2), touch=touch, decay=decay, mechanics=0.5,
                rate=speed, edition=choice(("32", "17", "10").index(version), 3), velocity=0.79)


def convert(sdk):
    sys.path.insert(0, str(sdk.resolve()))
    from tooling.definitions import shift_preset_params
    template = json.loads((sdk / "tooling/default_preset.json").read_text())
    source = json.loads((ROOT / "upstream/factory.json").read_text())
    definition = json.loads((ROOT / "definition.json").read_text())
    definition["presets"] = {}
    files = {}
    for version, bank in source.items():
        for patch in bank:
            title = patch["name"].title().replace("Cp80", "CP80")
            if version != "32":
                title += " v" + version
            path = title.lower().replace(" ", "-") + ".json"
            values = settings(version, patch)
            if not files:
                for p in definition["parameters"] + definition["shift"]:
                    p["default"] = values[p["id"]]
            definition["presets"][title] = values
            device = copy.deepcopy(template)
            device.update(type="bark", octave=patch["octave"])
            device["engine"].update(params=[round(values[p["id"]] * 32767)
                                             for p in definition["parameters"]], bendrange=0,
                                    volume=patch["adsr"][7])
            envelope = dict(zip(("attack", "decay", "sustain", "release"), patch["adsr"][:4]))
            device["envelope"] = dict(amp=envelope, filter=envelope.copy())
            device["regions"] = [{"model": "fm slap", "params": shift_preset_params(definition, values)}]
            files[path] = device
    files["default.json"] = files["mk-v-open.json"]
    if len(files) != 27 or len(definition["presets"]) != 26:
        raise ValueError("Incomplete bank or duplicate preset name")
    return {ROOT / "definition.json": definition, **{ROOT / "presets" / k: v for k, v in files.items()}}


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--sdk", type=Path, default=ROOT.parent / "open-xy")
    cli.add_argument("--check", action="store_true")
    args = cli.parse_args()
    output = convert(args.sdk)
    for path, obj in output.items():
        if args.check:
            if obj != json.loads(path.read_text()):
                raise ValueError(f"{path.name} differs from factory settings")
        else:
            path.parent.mkdir(exist_ok=True)
            path.write_text(json.dumps(obj, indent=2) + "\n", encoding="utf-8")
    print("Bark / 26 factory sounds plus the Mk V Open default")
