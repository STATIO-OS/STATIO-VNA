# statio/

The STATIO VNA interface: renderer, palettes, analysis, screens, fonts, the
NanoVNA-F port and a desktop simulator. How it fits into the firmware and how
to build it is in [docs/BUILD.md](docs/BUILD.md).

| Path | What it is |
|---|---|
| `src/` | The interface itself. It only talks to the firmware through `src/sv_port.h`. |
| `port/nanovna_f/` | The port onto NanoVNA-F and the HW3.2 knob decoder. |
| `sim/` | Runs the same interface code on a desktop and writes every screen to `sim/out/`. |
| `tools/` | Font sources and `gen_fonts.py`, which writes `src/sv_fonts.c`. |
| `docs/` | Build notes, the firmware specification, and the flash and bench test guide. |
