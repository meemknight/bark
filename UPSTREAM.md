# Original work and port details

Copyright © 2026 midnight94. [Original Bark for OP-1 Field](https://github.com/midnightops94/open-field-midnight94). This modified port has no claim of official endorsement. Free redistribution of the covered materials requires retaining [the license](LICENSE), visible attribution and a link to the original project. The [Open-Field MIT notice](LICENSES/Open-Field-MIT.txt) accompanies the source.

## Inputs

| Edition | Pinned source | Material used |
| --- | --- | --- |
| 32 | [4.0 stable release](https://github.com/midnightops94/open-field-midnight94/tree/e9fe3ec0b177d27cbf07bb06160f8c5095d0c4ed) | Published Bark pack, original tables, piano artwork, ten presets and manual |
| 17 | [Stable source tree](https://github.com/midnightops94/open-field-midnight94/tree/e9fe3ec0b177d27cbf07bb06160f8c5095d0c4ed/source/main/src/bark) | Four legacy families, spring steel contact and eight presets |
| 10 | [Earlier source tree](https://github.com/midnightops94/open-field-midnight94/tree/979aa590ac0442e63cfddaa15cb0a925eb6625e6/src/bark) | Earlier contact, tremolo and gain behavior and eight presets |

The stable release ships Bark 32 while the editable source in that tree is Bark 17. The source for the current six-model engine in this repository is a translation of the released pack's fixed-point routines into portable C++. The original 426,312-byte pack has SHA-256 `af894ba95a0a4fb784429884d12ccc187beb1bafd6ec032e3f3e8451deba4406`. The OP-XY build needs no Field runtime, executable or firmware.

## Implementation

- `tone/` holds the translated tine, reed and string routines, transients and original data tables. `legacy/` shares the common parts of the two older source versions.
- `engine.cpp` handles note starts and releases per voice. It translates a block of OP-XY pitch increments into the single step used by the Field routines. Each callback synthesizes 128 stereo frames at 88.2 kHz. Adjacent pairs are averaged with 6 dB of headroom to deliver 64 frames at 44.1 kHz. The device mixer compensates with 6.02 dB of engine gain after the render stage. The workbench uses its own audition gain.
- `display.cpp` and both panel fragments adapt the six original cabinet drawings, key geometry and control symbols to the OP-XY header and screen. The note animation is a visual strike indicator. Reduced motion hides it.
- `generate_presets.py` maps [the original settings](upstream/factory.json) to both the workbench and the device. Source engine words use the original order where possible. Legacy words are reordered. The Shift row uses the SDK's 7-bit fields and 101-step continuous controls. Host pitch bend and ADSR follow the OP-XY bank settings described in the README.
- Runtime dependencies come from [Open-XY](https://github.com/etcetc000/open-xy/tree/a77247ab0a5bfff934ecf32e180072799e126f76). The machine requests `^2.0` and uses definition schema 2.

## Comparison scope

During porting, a separate evaluation of the released v32 rendering routines was compared with the raw stereo buffer before sample-rate conversion. The tests covered 144 model, mallet, rig and tremolo-mode combinations over 52 blocks each, including release. An additional ten combinations of strike, mechanics and touch per case also matched. For each older edition, 80 model, contact and pitch cases matched its original C++ renderer over 260 blocks each.

The checked-in host test retains v32 reference signatures and exercises all three editions. These comparisons cover the tested inputs. The host envelopes, keyboard response, effects, final gain, hardware timing and complete device signal path still need an OP-XY listening test.
