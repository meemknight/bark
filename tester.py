"""Launch Bark in the Open-XY Workbench. All build products stay outside both source trees."""
import argparse
from pathlib import Path
import sys
import tempfile
import webbrowser

ROOT = Path(__file__).resolve().parent

# Keep the instrument readable on laptop screens. Shift selects the alternate
# controls. The original workbench handles input, page switching, graphics and audio.
LAYOUT = b"""
.instrument:has(#shift-hold[aria-pressed=false]) #controls > :nth-child(n+9),
.instrument:has(#shift-hold[aria-pressed=true]) #controls > :nth-child(-n+8) { display:none; }
@media (min-width:960px) and (min-height:600px) {
  .instrument { --screen-min:238px; overflow-y:auto; }
  aside { max-height:100%; overflow-y:auto; padding-right:6px; }
  #controls { grid-template-columns:repeat(8,minmax(0,1fr)); gap:10px; }
  .instrument:has(#shift-hold[aria-pressed=true]) #controls { grid-template-columns:repeat(6,minmax(0,1fr)); }
  #controls .dial { width:clamp(42px,6.6vh,70px); height:auto; margin:3px auto; }
  #controls output { margin:1px auto; }
  #controls label { font-size:clamp(10px,1vw,12px); }
  .presets button { font-size:12px; padding:5px 6px; }
  h1 { font-size:23px; }
}
@media (min-width:960px) and (max-height:760px) {
  header { padding-block:5px; }
  main { padding-block:6px; }
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=ROOT.parent / "open-xy")
    parser.add_argument("--port", type=int, default=8966)
    parser.add_argument("--cxx", default="clang++")
    parser.add_argument("--preview", type=Path, help="Reuse an SDK-verified preview instead of compiling")
    parser.add_argument("--no-open", action="store_true")
    args = parser.parse_args()
    sdk = args.sdk.resolve()
    sys.dont_write_bytecode = True
    sys.path[:0] = [str(sdk), str(sdk / "tools")]
    import serve_harness
    from tooling import preview
    from tooling.machines import machine_at

    with tempfile.TemporaryDirectory(prefix="bark-workbench-") as tmp:
        folder = args.preview or Path(tmp) / "preview"
        if args.preview is None:
            preview.build(args.cxx, machine_at(ROOT), folder)
        bundle = serve_harness.load_bundles(folder.resolve(), None)
    # This additional style is served from memory for this preview only.
    css = (sdk / "harness/style.css").read_bytes()
    bundle["/harness/style.css"] = ("text/css; charset=utf-8", css + LAYOUT)
    with serve_harness.PreviewServer(("127.0.0.1", args.port), serve_harness.Handler) as server:
        server.preview = bundle
        url = f"http://127.0.0.1:{server.server_port}/"
        print(f"Bark by midnight94 / {url} / Ctrl+C to stop", flush=True)
        if not args.no_open:
            webbrowser.open(url)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
