# Bark QA

**Local checks passed. Hardware validation and publication are pending.** Record the release commit, SDK revision, target OS, build profile and any other machines in the build when testing on hardware.

## Automated coverage

- The SDK 2 machine test builds the browser preview and checks memory, graphics bindings, stereo output bounds, voice lifecycle and pitch ownership. The native Blackfin module also compiles with standard memory.
- [Sound regression](tests/sound.cpp) checks v32 reference signatures for 144 combinations, A4 tuning, stereo routing, rapid retriggers, pitch changes and parameter extremes.
- [Publication check](tests/publication.py) validates the proposed catalog name, all 27 installed files and each preset's audio onset and release through the SDK browser engine. See [the README](README.md) for commands.
- [Port details](UPSTREAM.md) give the additional source comparisons and the scope of the audio checks.

## On the OP-XY

- [ ] Cold boot the candidate and load Bark on a new synth track. Confirm Mk V Open, v32, DI, original contact, stereo tremolo and centered mechanics.
- [ ] Load all ten v32, eight v17 and eight v10 sounds. Check instrument, volume and octave. Check pitch bend range 0 and matching amp and filter ADSR. Save a project, change sounds, reload and verify the edition, Shift values and sound.
- [ ] Play low, middle and high notes on all six models. Listen for dropouts, harsh high notes, stuck sound, clicks and overload. Test repeated notes, quick releases, a held chord, eight voices and stealing on the ninth note.
- [ ] Sweep Bark, Voicing, Drive, Tremolo, Touch, Decay, Mech and Rate. Check Mech below, at and above center on both attack and release. Test Strike at its extremes. Check response to playing dynamics separately from the saved excitation strength.
- [ ] Try all four mallets and three rigs. Compare mono and stereo tremolo on headphones at high depth. Change piano and edition with notes held and check the new sound on the next note.
- [ ] Recall Steel Rebound v17 and Rebound Bass v10. Compare steel and rubber attacks. Check each Felt Room patch with the track dry and with optional external reverb.
- [ ] Press each encoder with Shift off and on. Check all labels and cabinet images in color and grayscale, including CP80, long model names, edition and midnight94. Check that note flashes stop with reduced motion.
- [ ] Profile the pinned commit using the [hardware guide](https://github.com/etcetc000/open-xy/blob/staging/docs/profiling.md). Include high mechanics, new attacks, fast release and voice stealing. Record average block and worst observed peak CPU, including the workload that caused the peak. Investigate either figure above the 3.5% recommendation.

## In the builder

- [ ] Check the byline reads **midnightops94** and links to the original author's profile. Check the original Bark 32 description against the manual and the OP-XY port notice in the title. Check that the distribution includes the license and upstream link.
- [ ] Preview the published revision and install Bark with presets. Verify all 26 named files and the default under `content/presets/bark/`. Confirm preset recall and the saved Shift row on hardware.
