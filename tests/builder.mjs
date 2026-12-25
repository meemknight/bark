// Run from publication.py. Use the same files the browser builder would install.
import { readFileSync } from 'node:fs';
import { strict as assert } from 'node:assert';
const { machineAuthor, presetFiles } = await import(process.argv[2]);
const { PreviewEngine } = await import(process.argv[3]);
const { kit, proposed, lookup } = JSON.parse(readFileSync(0, 'utf8'));
const author = machineAuthor({ ...kit, source: { maintainer: proposed.maintainer } });
const files = presetFiles(kit);
const module = new WebAssembly.Module(Buffer.from(kit.preview.wasm, 'base64'));
for (const [path, patch] of Object.entries(files)) {
  const values = patch.engine.params.map(word => word * 65536);
  const packed = patch.regions[0].params.reduce((v, w, n) => v | (BigInt(w) << BigInt(15*n)), 0n);
  for (let i=0; i<8; ++i) {
    const field = Number((packed >> BigInt(7*i)) & 127n);
    values.push(lookup[i]?.[field] ?? 0);
  }
  assert.equal(lookup[4].indexOf(values[12]), path.endsWith('-v10.json') ? 2 :
    path.endsWith('-v17.json') ? 1 : 0, path);
  const engine = new PreviewEngine(module, 44100, values);
  assert.equal(engine.outputChannels, 2);
  const left = new Float32Array(8192), right = new Float32Array(8192);
  const key = 60 + patch.octave * 12;
  assert.ok(engine.noteOn(key));
  engine.render(left, right);
  for (const channel of [left, right]) {
    assert.ok(channel.every(Number.isFinite) && channel.some(x => Math.abs(x) > 0.00001), path);
  }
  engine.noteOff(key);
  engine.render(left, right);
  assert.ok(engine.voices.every(voice => !voice.active), path);
}
process.stdout.write(JSON.stringify({author, files}));
