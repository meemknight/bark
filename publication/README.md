# Bark catalog handoff

The original author is [midnight94](https://github.com/midnightops94/open-field-midnight94), GitHub **midnightops94**. Use **Bark** as the device name. Keep the title, visible author credit, upstream link, license and modified-port notice with the published machine.

Keep the description from [the Bark 32 manual](https://github.com/midnightops94/open-field-midnight94/blob/e9fe3ec0b177d27cbf07bb06160f8c5095d0c4ed/manuals/bark/manual.md) verbatim in `machine.json`. Ship the complete `presets/` directory, including the default. The release test checks that the builder includes all 26 named sounds with their saved controls, zero pitch bend range and matching filter and amp envelopes.

The Open-XY builder reads the author byline from the catalog's `maintainer` GitHub handle. The machine title and description are additional visible credit. [bark.json](bark.json) is a proposed reservation for this machine only. It has no effect on the live site until the catalog accepts an entry. Because the field also identifies the maintenance contact, confirm that arrangement with the author and catalog team before submitting it. Keep the author designation separate from the owner of the eventual port repository.

1. Complete [QA](../QA.md) on the exact candidate revision. Use the SDK hardware profiler to measure average and peak load and retain its complete `cpu` record.
2. Follow the [Open-XY catalog procedure](https://github.com/etcetc000/open-xy/blob/staging/docs/catalog.md#submit-a-machine). Set `repository` to `https://github.com/meemknight/bark`, `path` to `.` and `maintainer` to `midnightops94`. Use the release tag and full commit of the tested OP-XY port.
3. Before submission, run the following command from the machine root against the proposed catalog file. The check fails for a changed byline, missing presets, changed preset values, bend range or envelope mismatch, or an unplayable preset.

```sh
python tests/publication.py --sdk ../open-xy --entry ../open-xy/catalog/machines.json
```

After acceptance, verify the live site shows the correct author, credit and profile link. Install the complete preset set in the builder and verify the edition and Shift controls after recalling each saved sound.
