# MPC 3060

[![CI](https://github.com/NutsoSix/mpc-3060/actions/workflows/ci.yml/badge.svg)](https://github.com/NutsoSix/mpc-3060/actions/workflows/ci.yml)

<img src="docs/icon.png" width="96" align="right" alt="">

A vintage-style drum sampler and sequencer for Windows (VST3 and a standalone
app with ASIO): 16 pads x 4 banks, a switchable 12-bit non-linear / 16-bit
linear converter at a variable DAC clock, per-pad elastic warp and ADSR, a NAM
Matrix, CLASSIC SEQ and Ableton Live import. It is an original instrument, not
affiliated with Akai Professional. Its successor
[SECTOR 3060](https://github.com/NutsoSix/sector-3060) adds the complete
SECTOR-9 disk sampler engine.

![MPC 3060](docs/main.png)

## Download

Get **MPC3060-1.12.0-Windows-Setup.exe** from the
[latest release](https://github.com/NutsoSix/mpc-3060/releases/latest).
It installs the VST3 instrument, the standalone app and the manuals. The full
source is on the same page.

Requirements: Windows 10/11 x64 and the Microsoft Edge WebView2 Runtime, which
comes with current Windows.

## New in 1.12.0: disks on the main page

- **New: a disk list on the main page.** Mount a sampler disk, click a sample to hear it,
  double-click it or drag it onto a pad to load it. Programs load as a kit. The disks are the
  same ones as on the LIBRARY page.
- **More room for the wave and the NAM MATRIX page:** they now use the whole screen.
- Smaller knobs with their values under them, and all NAM controls together on the right.
- BYPASS lights up while the NAM model is bypassed.
- **Fixed: the wave follows the pad's sample.** It could stay empty after a sound was loaded from
  a disk or the LIBRARY page, until the pad was clicked again.
- **Fixed: on a busy computer the pad selected before could come back for a moment** after a click
  on another pad or bank, and the next load went to it.

## New in 1.11.2: black pages fixed, more Kurzweil programs

- **Fixed: the REF SYS page could turn into a black box inside a DAW.** They are now
  drawn the way their own windows always were.
- **New: Kurzweil programs that play sounds from other banks on the disc.** They are
  matched through the disc's own load lists (.MAC files), as on a K2000 / K2500.
- Programs in a bank that no load list names are still left out, and so are the
  K2000's built-in (ROM) sounds.

## New in 1.11.1: more Kurzweil discs open

- **Fixed: some Kurzweil CDs gave an error when mounted.** Two more layouts are read, as
  .iso and as raw .bin: hard-disk images, where the Kurzweil disk is inside a partition,
  and ordinary computer CDs with .KRZ / .K25 / .K26 banks as files.
- Programs that use sounds from another bank on the disc are still left out. Their samples
  can be loaded.

## New in 1.11.0: Anvil's sound controls on the pads

- **New: the ANVIL page.** The sound controls of the Anvil drum synth, on every pad:
  PITCH (DROP, TIME), BLEND and NOISE, FILTER (LP, BP, HP, NOTCH) with Anvil's steel
  resonators, DRIVE with its wavefolder, TRANSIENT (ATTACK, SUSTAIN), and VELOCITY TO
  PITCH, DECAY, CUTOFF, DRIVE and SNAP. They work on samples and on the factory voices.
- **START FROM** sets a pad up as Anvil's own KICK, SNARE, CLAP, HAT, TOM and so on.
  COPY, PASTE and TO WHOLE BANK carry a pad's settings to others.
- With OVERSAMPLE off, the strip gives the same output as Anvil's. 2x and 4x take the
  harshness out of high drive.
- The settings are kept with the pad: in the session, in saved and copied programs, and
  in pads dragged out as WAV.
- **Off on every pad until you switch it on.** Pads without it, and existing sessions,
  sound as before.
- The page buttons on the faceplate are a little narrower to make room for ANVIL.

## New in 1.10.0: one window, modes in one click

- **Everything in the main window.** SEQUENCE, SWING, PROGRAM, LIBRARY, and REF SYS
  open in the plugin window, with tabs along the top to go between them and back to
  the PADS. The plugin window keeps its size.
- **OWN WINDOW** (top right), or a right-click on a button of the panel, still opens a page
  as a separate window, for example on a second screen. Closing that brings it back to
  the main window the next time you open it. Sessions with open windows reopen them.
- **Pick a mode instead of stepping round to it.** A click on the NAM MATRIX target,
  GRID, STEPS, EARLY, LAYOUT, or a pad's SWING or 96 PPQ shows every mode with the
  current one lit; one more click sets it. Esc or a click elsewhere leaves it as it was.
- **The mouse wheel steps through the modes** in both directions, on these and
  on the engine switch. It stops at the last one. Shift-click steps back.
- **LAYOUT** changes the bank's pads, so it is only applied when you click its name.
- **Fixed:** a mode could jump back for a moment, or stay on the old one, after quick
  changes.
- The NAM chip goes back to the page you came from (TRIM, WARP or ENV), not always TRIM.
- **Fixed:** a stray character in the names of the Ableton libraries (LIBRARY).
- Switches with two positions still change with one click.

## New in 1.9.0: finer velocity

- **Velocity finer than 127 steps.** When the DAW sends it (MIDI 2.0 keyboards,
  VST3 hosts with high-resolution velocity, or MIDI CC 88), the pads play it as
  it is, and the sequencer records and keeps it. Changing a note's velocity by
  hand sets a plain 1-127 value again. MIDI file export stays 1-127.
- Ordinary MIDI and existing sessions play as before.

## New in 1.8.0: FORMANT and the pad controls work

- **Fixed:** on a captured pad (**M** badge: Alt-click, or any pad opened in PAD
  EDIT) the TUNE, DECAY, STRETCH, FORMANT and PUNCH knobs and the NAM matrix did
  nothing. A captured pad now keeps its own values and moves with the knobs from
  there. Knobs you do not touch leave it exactly as captured.
- **New FORMANT:** a real formant shift. It moves the vocal character up or down
  and leaves the pitch, length and level alone. Before it was a mild tone bump
  around 900 Hz, hard to hear and almost gone behind a NAM model. A session that
  uses FORMANT will sound different; at 0 st nothing changes.
- **Fixed:** COMPANDING could not be heard. 55 % (the default) sounds as before;
  above it the quiet part of a hit comes up, below it drops. Sessions with
  another setting will sound different.
- **Fixed:** capturing a pad while the NAM matrix was on STRETCH, FORMANT or PUNCH
  applied the matrix twice, so the pad changed when it was captured.

## New in 1.7.2: file windows open in front

- **Fixed:** file windows (samples, programs, NAM models, disk images, folders) now belong to the window they were
  opened from and come to the front. Before, one could open behind the DAW,
  and the plugin then looked frozen.
- A second click on the button shows the open file window again.
- The sound and saved sessions are unchanged.

## New in 1.7.0: REF SYS

The new **REF SYS ↗** chip (under LIBRARY ↗) opens a window that plays the
whole mix on an **ultra-high-end hi-fi rig in a listening room**, just before
the limiter: full-range towers near the front wall, linear monoblocks,
low-loss cabling. It is the same house model as Aether NAM 0.15.0's Cab stage
and SECTOR 3060's REF SYS; no product is measured or named.

- **Room**: early reflections from the side and back walls (7 to 27 ms).
- **Stage**: width with a locked centre, so the speakers "disappear".
- **Wall Bass**: boundary bass from the front wall, 0 to +5 dB at 90 Hz.
- **Mix**, plus the ON switch. Off by default, so old sessions sound as before.

Zero latency, no compression, no added distortion. Also in 1.7.0: LIBRARY ↗
opens the LIBRARY window again (it opened SEQUENCE in 1.6.0), and MPC 3060 is
now free software under the GNU AGPLv3.

## What it does

- 4 programs of 64 pads (4 banks of 16). Every pad has trim, an elastic warp
  editor, ADSR, punch, formant, stretch and mute groups.
- **MPC 60 / MPC 3000 engines**: 12-bit non-linear or 16-bit linear storage,
  a variable DAC clock (8-48 kHz), stair-step or smoothed reading, and the
  analog output stage of each.
- **Bus**: drive, converter, jitter, a **NAM** model (`.nam`) or native
  saturator, a resonant lowpass, REF SYS and a limiter. The NAM Matrix lets
  the model's level move stretch, formant, punch, pitch, cutoff, drive or
  decay.
- **CLASSIC SEQ**: a built-in sequencer with 16 tracks per sequence, step,
  grid, perform and song views, timing correct, swing and `.mid` drag in and
  out, in its own windows.
- **Ableton Live files**: drop `.adg`, `.adv`, `.alc`, `.als` and `.agr` files
  in. Drum Racks load as kits, sets load as sequences.
- **LIBRARY**: one browser for Ableton's libraries, your sample folders and
  sampler disk images (Akai, Ensoniq, Roland, E-mu, Kurzweil), with history
  and undo.

The full manual is in [docs/USER_MANUAL.md](docs/USER_MANUAL.md); a guide to
the sound is in [docs/SOUND-AND-USE.txt](docs/SOUND-AND-USE.txt). Both are also
installed with the plugin.

## Build from source

The full source is in this repository; see [BUILD.md](BUILD.md). You need
Visual Studio 2022, CMake and JUCE 9.0.1. Every release also carries the same
source as `MPC3060-x.y.z-source.zip`. GitHub Actions builds it and runs the
tests on every push.

## License

GNU AGPLv3, see [LICENSE](LICENSE). JUCE is used under its AGPLv3 option.
The source of every release is attached to it. Third-party components are
listed in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

MPC, Akai, Roland, Ensoniq, E-mu, Kurzweil and Ableton are trademarks of their
owners. MPC 3060 is not affiliated with, endorsed by or licensed from them.
