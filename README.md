# Bark for OP-XY

**Bark was created by [midnight94](https://github.com/midnightops94).** The original OP-1 Field engine, artwork and factory presets come from [midnightops94/open-field-midnight94](https://github.com/midnightops94/open-field-midnight94).

This is an unofficial, modified port for OP-XY SDK 2. See [source details](UPSTREAM.md) and the [midnight94 Pack License](LICENSE).

> Turn a velvet Rhodes chord into a bark that cuts the mix. Six electric pianos come alive with different mallets, voicings, amp breakup and tremolo.

From [midnight94’s Bark 32 manual](https://github.com/midnightops94/open-field-midnight94/blob/e9fe3ec0b177d27cbf07bb06160f8c5095d0c4ed/manuals/bark/manual.md). The same description appears in the Open-XY machine metadata.

Bark starts on **Mk V Open**. Play a chord, bring up Bark and Drive, then switch to **Mk V Suitcase** for stereo tremolo. Try **140B Radio** for a reed sound and **CP80 Studio** for strings. The six current models are Rhodes Mk I, Wurli 200A, Pianet T, CP80, Rhodes Mk V and Wurli 140B.

## Playing

Press any encoder to switch between pages. Hold Shift to reach the second set of controls. In the local tester, click **Shift** to show these knobs and **Press** to switch the highlighted row.

| Page | Encoder 1 | Encoder 2 | Encoder 3 | Encoder 4 |
| --- | --- | --- | --- | --- |
| Main | Bark | Voicing | Drive | Tremolo depth |
| Press | Model | Mallet | Rig | Mono or stereo tremolo |
| Shift | Touch | Decay | Key mechanics | Tremolo rate |
| Shift + Press | Edition | Strike strength | | |

In v32, choose Original, Felt, Wood or Metal for the contact and DI, Suitcase or Combo for the rig. The middle of Mech gives the factory balance. Turn it up for key-down and release noise. Play a new note after changing the edition, piano or strike strength.

The **v17** and **v10** sounds use the earlier four instruments, Rhodes, Wurli, Pianet and CP70. In these editions Voicing sets Color and Drive sets the original Strike intensity. The fourth contact selects spring steel in v17 and rubber in v10. The extra model positions repeat Rhodes and Wurli. Rig, tremolo mode and the first Shift row are specific to v32.

## Presets

The [device bank](presets) contains 10 current sounds, 8 v17 sounds and 8 v10 sounds. The additional default file recalls Mk V Open. Each OP-XY preset has a pitch bend range of **0**, identical filter and amp ADSR values, the original octave and the original volume word. The Shift controls travel with each preset in the SDK's sample-free region format. The tester lists the 26 named sounds.

The OP-XY voice API leaves incoming velocity to the host. Shift + Press exposes a saved Strike strength from 1 to 127 for v32 and the v17 steel exciter. The default is 101. The two older Felt Room patches used the Field's external Spring effect. Those patches play dry here. The original effect settings remain in [the source bank](upstream/factory.json).

## Run locally

Use the [Open-XY SDK](https://github.com/etcetc000/open-xy) with SDK 2 support, Python, Clang with wasm-ld and Node. From this folder, with the SDK next to it, run

```sh
python tester.py --sdk ../open-xy
```

Pass the actual SDK folder if it lives elsewhere. The launcher builds a temporary preview, opens the local workbench and gives the screen more space by showing the Shift knobs on demand. Ctrl+C stops it. The SDK files stay untouched. To run the stock workbench independently, use

```sh
python ../open-xy/sdk.py preview --machine . --out ../bark-preview --cxx clang++
python ../open-xy/tools/serve_harness.py --preview ../bark-preview
```

## Verification and release

```sh
python ../open-xy/sdk.py test --machine . --host-cxx clang++ --cxx clang++ --firmware
python generate_presets.py --sdk ../open-xy --check
python tests/publication.py --sdk ../open-xy
```

The first command requires the SDK's pinned Blackfin tools. Omit `--firmware` for preview and host checks only. The publication test runs the builder's preset export and author lookup locally, decodes the saved Shift row, then plays and releases a note on every exported preset through the browser engine. To regenerate the banks, run the second command without `--check`.

The [proposed catalog entry](publication/bark.json) uses **midnightops94** for the website byline. This template does not reserve an ID or submit a release. See the [submission notes](publication/README.md) and [device checklist](QA.md) before publishing.
