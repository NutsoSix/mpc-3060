# Changelog - MPC 3060

## 1.12.0 - 2026-12-24: disks on the main page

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

## 1.11.2 - 2026-12-24: black pages fixed, more Kurzweil programs

- **Fixed: the REF SYS page could turn into a black box inside a DAW.** They are now
  drawn the way their own windows always were.
- **New: Kurzweil programs that play sounds from other banks on the disc.** They are
  matched through the disc's own load lists (.MAC files), as on a K2000 / K2500.
- Programs in a bank that no load list names are still left out, and so are the
  K2000's built-in (ROM) sounds.

## 1.11.1 - 2026-12-24: more Kurzweil discs open

- **Fixed: some Kurzweil CDs gave an error when mounted.** Two more layouts are read, as
  .iso and as raw .bin: hard-disk images, where the Kurzweil disk is inside a partition,
  and ordinary computer CDs with .KRZ / .K25 / .K26 banks as files.
- Programs that use sounds from another bank on the disc are still left out. Their samples
  can be loaded.

## 1.11.0 - 2026-12-24: Anvil's sound controls on the pads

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

## 1.10.0 - 2026-12-23: one window, modes in one click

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

## 1.9.0 - 2026-12-23: finer velocity

- **Velocity finer than 127 steps.** When the DAW sends it (MIDI 2.0 keyboards,
  VST3 hosts with high-resolution velocity, or MIDI CC 88), the pads play it as
  it is, and the sequencer records and keeps it. Changing a note's velocity by
  hand sets a plain 1-127 value again. MIDI file export stays 1-127.
- Ordinary MIDI and existing sessions play as before.

## 1.8.0 - 2026-12-23: FORMANT and the pad controls work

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

## 1.7.2 - 2026-12-22: file windows open in front

- **Fixed:** file windows (samples, programs, NAM models, disk images, folders) now belong to the window they were
  opened from and come to the front. Before, one could open behind the DAW,
  and the plugin then looked frozen.
- A second click on the button shows the open file window again.
- The sound and saved sessions are unchanged.

## 1.7.1 - 2026-12-22: NutsoSix

- **Publisher is now NutsoSix** (was Noizefield) in the plugin, the installer
  and the manual. Plugin IDs are unchanged, so sets and automation keep
  working, and an upgrade installs over 1.7.0 in place. No sound changes.

## 1.7.0 - 2026-12-21: REF SYS

- **REFERENCE SYSTEM on the master.** The new **REF SYS ↗** chip (under
  LIBRARY ↗) opens a window that plays the whole mix on an ultra-high-end
  hi-fi rig in a listening room, just before the limiter: full-range towers
  near the front wall, linear monoblocks, low-loss cabling. The same house
  model as Aether NAM 0.15.0's Cab stage and SECTOR 3060 1.6.0's REF SYS.
- Controls **Room** (early reflections, 7 to 27 ms), **Stage** (width with a
  locked centre), **Wall Bass** (0 to +5 dB at 90 Hz) and **Mix**, plus the
  ON switch. Zero latency, no compression, no added distortion. Off by
  default, so old sessions sound as before.
- Five new host parameters, appended after the sequencer ones (`ref_on`,
  `ref_room`, `ref_stage`, `ref_wall`, `ref_mix`); every earlier parameter
  keeps its place.
- **Fixed:** LIBRARY ↗ opened the SEQUENCE window instead of the LIBRARY
  (1.6.0). It also reopens with the session now.
- **License: GNU AGPLv3**, like SECTOR 3060 (which is built from MPC 3060's
  code). Until 1.6.0 the installer and release folder showed another
  product's EULA by mistake. The source is now public:
  https://github.com/NutsoSix/mpc-3060 (LICENSE.txt, THIRD_PARTY_LICENSES.md).

## 1.6.0 - 2026-12-14: Live Exchange

- **Every Ableton Live file type reads in:** Drum Racks and instrument racks
  (.adg), Simpler / Sampler / Drum Sampler presets (.adv), clips (.alc), whole
  sets (.als) and grooves (.agr).
  - Pads keep Live's settings: sample start / end, transpose + detune, volume,
    pan, reverse, choke groups. Drum Rack pads land by note (C1 = A01).
    Simpler slices become one pad each.
  - Clips and sets: the MIDI notes become sequences (the first in the current
    sequence, then the next empty ones), with bars, time signature, tempo,
    velocity and probability. In a set, drum tracks' clips come in; their
    Drum Rack becomes the kit.
  - Grooves set SWING and the grid (8ths / 16ths). Live's MPC grooves read at
    the 96 PPQ step they really sit on (57 % reads 56.25 %).
  - Live 12's new binary format (about half of Live's own .agr grooves, a
    handful of .adv) cannot be read yet: MPC 3060 says so.
- **Drop Live files anywhere:** the main pads, the PROGRAM window's pads (as a
  kit from that pad), the SEQUENCE window (notes + kit) and the SWING window
  (grooves).
- **LIBRARY window** (LIBRARY ↗ chip, or from any pop-out window):
  - Sources: Ableton's Core Library, User Library and Packs (found
    automatically), your own folders, and sampler disk images.
  - Search across every source, audition (AUTO PLAY), and load to a chosen
    program and pad: a sample to one pad, a rack or disk program as a kit, a
    clip or set as kit + notes, a groove as the swing, a .mid into a track.
  - MANAGED SAMPLES: what is in this project, what is not used here (move to
    the Recycle Bin), and pads missing their file (RELINK finds them by name).
  - HISTORY: every import this session, each with UNDO for the pads it
    replaced.
- **SECTOR-9 disk images merged in:** Akai S900 / S1000 / S3000 (floppy, HFE,
  CD / hard disk), Ensoniq EPS / ASR (.img .ede .efe .gkh), Roland S-50 / S-550
  / S-7xx (.out .s50 .s55 .s33 .w30, CD), E-mu III / E4 CDs, Kurzweil (.krz,
  CDs). Mount a disk, browse its programs and samples, load a program as a
  kit (drum programs by key, others by key range) or a sample to a pad.
  Disk samples are copied once into `Documents\MPC3060\Library\DiskCache`.
- **Joined program names:** a kit or disk program loaded into a program that
  still has other samples adds its name ("808 CORE KIT + S1000 DRUMS");
  into an empty program it becomes the name. Program names now hold 48
  characters.
- Tests: Live reader checks on synthetic and real Core Library files, 19 disk
  image formats (73 / 73 samples load with their rate, root and length), and
  a processor smoke test for disk → Live kit → disk program, the joined name,
  history, undo and search (654 + 30 checks).

## 1.5.0 - 2026-12-14: CLASSIC SEQ

- **Programs and sequences, split the old MPC way.** 4 programs × 64 pads;
  64 sequences × 16 tracks, 1–99 bars, any time signature, tempo, loop. Each
  track picks its program. P1 is the existing kit.
- **Three windows** that open beside the plugin: SEQUENCER (STEP pads, GRID,
  SONG, PERFORM), SWING (groove + per-track TIMING CORRECT) and PROGRAM.
- **Follows the DAW** (default) or runs on its own clock; SONG mode chains
  sequences; NEXT SEQUENCE switches at the end of the pass.
- **Recording:** REC (one pass, then OVERDUB), OVERDUB, ERASE hold, count-in,
  click, 64-step undo / redo.
- **TIMING CORRECT** per track, non-destructive: note value, swing 50–75 %,
  shift, strength, window, humanize, accent; APPLY bakes it in. Tracks can
  follow the GROOVE page instead.
- **Per-note** probability, nudge, roll, flam, accent; **NOTE REPEAT**
  following swing; **16 LEVELS** (velocity / tune / decay / filter).
- **MIDI:** drag a sequence or one track out as .mid (grid or swing); drop a
  .mid in to load it. MIDI notes 52–99 now play banks B–D.
- **8 separate stereo outputs** (Out 2–9), set per pad; mute groups 1–16.
- **17 new automatable parameters:** `seq_number`, `track_mute_1..16`. The
  15 existing IDs are unchanged.
- Tests: 104 new sequencer checks (522 total) and a processor smoke test
  (DAW-locked playback, own clock, overdub + undo, mutes, next sequence,
  state round trip, MIDI export).

## 1.4.0 addendum - 2026-12-14: MPC groove for DAW MIDI

- **SWING now works on notes from the DAW.** The odd step of each pair moves
  to SWING % of the pair, the MPC 60 / 3000 way. Checked against the "Swing MPC
  3000" grooves that ship with Live (16ths 54 %: 0.2709 beats; 71 %: 0.3542).
  Note-offs move with their notes.
- **GROOVE page** (right-click the SWING knob): SWING, GRID (8ths / 16ths /
  32nds), STEPS (free / whole % / classic 50-54-58-62-66-71-75), 96 PPQ timing
  grid, ACCENT on swung notes, EARLY (off / 25 ms lookahead / centred swing),
  LIVE (swing played pads while the DAW is stopped), LAYOUT (Classic / Hats
  only / Laid back for the bank) and TO LIVE (drag an .agr into Live's
  Groove Pool).
- **Per-pad groove in PAD EDIT:** SWING (follow / own % / off), NUDGE (±12
  ticks at 96 PPQ; early needs EARLY) and 96 PPQ (follow / on / off). The
  SWING knob in PAD EDIT sets the pad's own swing.
- EARLY reports 25 ms of extra latency to the host; off by default.

## 1.4.0 addendum - 2026-12-14: imported samples + Ableton

- **DECAY works on imported samples.** Imported pads hold at full sustain, so
  DECAY and the matrix ENV DECAY route did nothing on them. Now DECAY at or
  above its 380 ms default plays the whole slice; below it the sample fades
  out at that fraction of its own length. A pad whose sustain was lowered in
  ENV keeps the absolute decay in ms.
- **Knobs move a sample while it plays.** TUNING, FORMANT, PUNCH and STRETCH
  (and their NAM matrix routes) used to be read only when a pad was hit. Pads
  without captured memory now follow them live; captured pads keep their own.
- **Drag to Ableton.** Pull a pad out of the window to drop it, rendered as
  played (voice + MPC bus, without the NAM model), onto a Live track, the
  browser or a Drum Rack. Pull a bank chip (A-D) out to drop all 16 pads; a
  Drum Rack spreads them over its pads. Files go to
  Documents\MPC3060\Export\<date time>\, one new folder per drag.
- **Drop from Ableton.** Drop a Live Drum Rack (.adg), Simpler/Sampler (.adv)
  or clip (.alc) preset onto a pad: its samples load, keeping the Drum Rack
  note layout (C1 = pad 1). Several audio files dropped at once fill pads
  from the one they land on.

## 1.4.0 - 2026-12-10 "XL"

More accurate machine sound and the new XL console look.

- **Stock clock = original pitch.** The DAC clock was measured against
  44.1 kHz for both engines, so the MPC60 at its stock 40 kHz played every
  sample 1.7 semitones flat. The clock is now tape speed against the engine's
  own rate (MPC60 40 kHz, MPC3000 44.1 kHz). Lower the clock and the pitch
  still drops like before.
- **12-bit non-linear storage per sample.** The MPC60's 12-bit non-linear
  word (documented by Roger Linn as quieter than 12-bit linear) is now applied
  to each stored sample as it is read at the DAC clock, not to the mixed bus.
  Quantisation noise follows each pad's level and pitch the way it does on
  stored samples. The µ-law curve remains an approximation: the real curve is
  not published. The MPC3000 stores 16-bit linear. The bus stage is now the
  16-bit output DAC (MPC60: Burr-Brown PCM54HP).
- **Factory kit is sampled by the machine.** The built-in kick / snare / hat /
  perc voices are held at the DAC clock and stored in the machine word, so the
  default kit sounds like the machine too.
- **MPC3000 reads through an interpolating (oversampled-style) DAC** instead of
  the MPC60's stair-step hold.
- **Output stage matches the documented bandwidth.** MPC60: 4-pole
  reconstruction low-pass at 18 kHz (the documented response), following the
  clock down (0.45 x clock), plus light op-amp saturation; the old 9 kHz
  darkening blend is gone. MPC3000: open through 20 kHz, clean, slight low-end
  weight (voicing).
- **XL look (design map v3, plate 80 x 44).** Dark glass top deck with a
  neon signal-flow screen, LED level columns, a knob strip with coloured value
  rings, brushed-silver bottom deck, one centre pad block holding all four
  banks (A magenta, B cyan, C amber, D blue: the pad rims glow in the active
  bank colour, hits flash brighter for harder velocity), and the AMOUNT knob as
  a chrome jog wheel. Same controls and native functions as 1.3.
- Tests: 377 checks (pitch at stock clock, 18 kHz response, clock-following
  reconstruction, non-linear vs linear noise, sampled factory voices).

## 1.3.1 - 2026-12-08 "Long Play fix"

Bug-fix patch for the shipped 1.3.0 UI and DSP, plus a stronger MPC60/MPC3000
output signature.

- **ENV edits now save.** `commitEnvelope()` referenced a variable that only
  existed inside the waveform binder, so every ENV drag threw on pointer-up and
  never called `setPadState`. Decay, attack, sustain and release now commit.
- **WARP no longer stops after ENV.** The same exception skipped the drag-reset
  block, leaving `envDrag` latched forever. A later WARP drag then edited the
  envelope instead of a pin. The release path now clears drag state in a
  `finally` block, so an error can never poison the next gesture.
- **Per-pad ADSR decay reaches the voice.** `triggerVoice()` was multiplying the
  live DECAY knob by the legacy kit multiplier and ignored the captured
  `padDecayMs`, so the ENV D handle had no audible effect after capture. A
  captured pad now uses its absolute decay; uncaptured sampled pads follow the
  live knob and factory voices keep the kit multiplier. The ENV DECAY matrix
  route still scales captured pads.
- **WARP starts from real pad state.** Selecting WARP with no loaded pad detail
  now loads it instead of creating a blank pad that could overwrite the trim.
- **Engine mode re-seats the clock.** Switching to MPC3000 now sets the DAC
  clock to 44.1 kHz and back to 40 kHz for MPC60, matching the parameter spec.
- **Stronger MPC60 and MPC3000 sonics.** A new post-NAM `EngineTone` stage
  stamps the machine character back on the output: MPC60 is darker, denser and
  more saturated; MPC3000 has more low-end weight, an open top and a cleaner
  top end. The choice stays audible even with a NAM model loaded.
- Test harness extended to 366 checks with spectral checks that the two engine
  signatures stay distinct and bounded.

## 1.3.0 - 2026-12-06 "Long Play"

Feature release that gives every pad its own ADSR and fixes long samples being
cut off after the decay time.

- **Per-pad ADSR.** Each of the 64 slots stores attack (0–2000 ms), decay
  (20–4000 ms), sustain (0–100 %) and release (1–4000 ms). Sampled pads default
  to 100 % sustain so the whole trimmed file plays; factory synth voices keep
  0 % sustain and their one-shot drum shape.
- **Long samples play to the trim end.** The old envelope freed a voice when it
  crossed −80 dB, so anything longer than the 2 s decay (4 s through the matrix)
  went silent early. A voice now ends only at the trim end, the end of release,
  a choke, a steal or all-notes-off.
- **ENV editor.** A third chip beside TRIM and WARP opens an ADSR page on the
  waveform canvas. Drag the A, D, S and R handles; the info line shows the exact
  milliseconds and sustain percentage. `padDecayMs` is the stored decay.
- **MIDI note-off releases.** Pad clicks stay one-shot, but a note-off now starts
  the pad's release ramp instead of being ignored. All-notes-off still fades
  held voices. Release is applied after the voice envelope and before the bus.
- **Per-pad memory includes ADSR.** Alt-click captures attack, sustain, release
  and decay along with stretch, formant, punch, matrix and pitch. Shift-right-
  click clears the memory and the pad follows the live rig again.
- **State format v3.** Pads store `envAttackMs`, `envSustain` and
  `envReleaseMs`. v1.0–v1.2 projects load; a pad that already references a
  sample migrates to 100 % sustain, synth pads keep the one-shot default.
- No host parameters were added: the frozen 15-parameter, 15-ID contract is
  unchanged. `decay` keeps its range and now means ADSR decay toward sustain.
- Test harness extended to 361 checks with long-sample sustain, ADSR stage,
  note-off release, one-shot synth and raised-sustain cap coverage.

## 1.2.0 - 2026-11-29 "Neural Matrix"

Feature release that turns the NAM Matrix into the centre of the instrument and
retires the step sequencer.

- **Per-destination amount memory.** The seven matrix destinations each keep the
  amount the user last dialled. Switching destination restores that value, and
  the table saves with the project. The frozen `matrix_dest` / `matrix_amount`
  parameters still carry the live value, so host automation is unchanged.
- **Per-pad NAM and envelope editing.** Right-click the NAM chip to toggle PAD
  EDIT. The matrix page, DESTINATION flip and the TUNE / DECAY / STRETCH /
  FORMANT / PUNCH / AMOUNT knobs then edit the selected pad's own settings.
  Each pad stores its own destination and a separate amount for every
  destination, re-routed from its own base values so switching destination
  never compounds.
- **Factory voices are warpable.** Generated kick, snare, hat and perc voices
  now read through the same trim, warp-pin and stretch map as samples. The
  synth runs in warped virtual source time, so `timestretch`, formant, punch
  and the matrix all move the default kit.
- **NAM Matrix page replaces the sequencer.** The SEQ chip is now the NAM chip.
  Left-click opens a seven-slot bipolar matrix page on the waveform canvas;
  click a slot to select it, drag to set its amount. The internal sequencer,
  bank patterns, step grid, transport and `mpcPattern` state are removed.
  `swing` stays in the frozen parameter list but is dormant.
- **State format v2.** Projects store the matrix amount table and per-pad
  amount arrays. v1.0.x / v1.1.x projects load; old pattern data is ignored.
- Test harness updated to 334 checks with matrix memory, per-pad routing, warpable synth voices and
  non-compounding re-route coverage.
- **Documentation.** Added `Documentation/NAM-SONICS.txt`: the NAM signal
  flow, every control explained, all seven matrix destinations, per-pad
  memory behaviour, model architecture families, capture types on drums, gain
  staging, factory defaults and recipes.

## 1.1.0 - 2026-11-23 "Linn Hybrid"

Feature release merging the MPC60 and MPC3000 hardware character.

- **Blank icon fixed.** A reproducible icon generator
  (`Assets/make-icon.ps1`) now renders the charcoal MPC60 chassis, cream
  MPC3000 faceplate, green LCD strip and large `3060` numerals to
  `icon.ico` plus 1024/256/128/64/48/32/16 px PNGs. CMake wires the 256/32
  PNGs into the VST3/Standalone and the installer embeds `icon.ico`.
- **Hybrid chassis styling.** The plate is now MPC3000 cream with MPC60
  charcoal control panels, brass accents, grey rubber pads, and a recessed
  green NAM Matrix screen. The UI map geometry and DOM contract are
  unchanged.
- **Editable bank sequencer.** Each bank A-D keeps its own 16-step pattern.
  Right-click the SEQ chip to enter step-edit mode; the waveform canvas
  becomes a 16-step grid for the selected pad, click or drag to toggle
  steps, and the current step follows playback. Left-click SEQ still
  starts/stops. Pattern edits and all four banks persist with the project,
  including backward-compatible loading of v1.0.x single-pattern projects.
- **Per-pad elastic / NAM memory.** A pad can now remember its own
  timestretch ratio, formant, punch, matrix destination and amount, pitch
  and decay. Alt-click a pad to capture the current global rig into that
  pad; Shift-right-click to clear it. Pads with memory show an `M` badge
  and play with their stored values instead of the live knobs. This is in
  addition to the existing per-pad trim, warp pins, tuning, decay, gain,
  pan, choke, reverse and velocity curve, and it saves with the project.
  (DRIVE and CUTOFF remain bus-global because they process the converter /
  NAM bus, not a single voice.)
- **Punch actually punches.** Replaced the fixed 8 ms gain with a
  fast/slow transient shaper: the attack is lifted by up to ~3x while the
  sustain stays at the dry level, so the control is audible on drums and
  leaves sustained tones alone.
- **Long imports.** The import cap is now 15 minutes (was 120 s) and the
  dropped-file base64 limit is 384 MB, covering long 16/24-bit stereo WAVs.
- **More NAM / warp mods.** Per-pad matrix memory (above) joins the
  v1.0.1 full-range matrix routing, NAM input drive and post-model cutoff,
  and per-pin source-to-target warp mapping. Roadmap items that need new
  parameters or DOM controls (warp tension handles, per-pin curve types,
  16 Levels mode) are deferred to keep the frozen 15-parameter contract.
- Test harness expanded to 340 checks (bank sequencer independence,
  per-pad memory, punch transient behaviour).

## 1.0.1 — 2026-11-20

Bug-fix patch.

- **NAM Matrix amount no longer goes dead early.** Each destination now moves
  from its current value to that destination's own limit across the full
  −100…+100 % range. The old fixed-delta routing clamped at +13 % for cutoff
  (14 kHz → 20 kHz), +35 % for punch and +50 % for stretch, so the top of the
  knob did nothing.
- **Elastic stretch stays responsive to 300 %.** The matrix timestretch route
  now sweeps 25 %…300 % instead of multiplying and clamping at 3× (which made
  the STRETCH knob stop responding at 150 % with amount at +100 %).
- **ASIO support in the Standalone.** JUCE ASIO is enabled; the audio device
  selector now offers ASIO alongside WASAPI and DirectSound.
- **Warp pins now shape playback.** Each pin's source position is mapped to its
  dragged output target through a monotonic piecewise-linear map, so the
  granular engine reads the right part of the sample at the right time while
  keeping pitch. Pins compose with `timestretch` and work on trimmed pads.
- **Warp editor is clearer.** Drag a pin to move its target, Alt-click to
  delete, dashed line = source, solid line = target.
- **Real NAM inference.** `.nam` files now run through the vendored
  NeuralAmpModelerCore (WaveNet/A2, LSTM, ConvNet, Slimmable, Sequential),
  with band-limited sample-rate conversion, dual-mono chains, reported model
  latency, automatic level matching and project-path persistence. The badge
  reports LOADING / LOADED / LOAD FAILED truthfully.
- **Matrix reaches the model.** DRIVE now pushes the NAM input and CUTOFF
  shapes the post-model signal; the matrix tooltips say so.
- **Friendly NAM loading.** Drag a `.nam` file onto the NAM badge or the
  LOAD .NAM button. Dropped models are copied to `Documents\MPC3060\Models`
  and then loaded on the worker thread.
- **Warp pins stay ordered.** New pins are inserted in source order and their
  targets are clamped between neighbouring pins, so the dashed/solid lines and
  the drag limits stay consistent while editing.

## 1.0.0 — 2026-11-19

Initial Windows release.

- 16 pads × 4 banks (64 slots) with per-pad sample, trim, warp pins, tuning,
  decay multiplier, gain, pan, choke group, reverse and velocity curve
- Switchable converter: MPC 60 mode (12-bit µ-law, 40 kHz nominal) and
  MPC 3000 mode (16-bit linear, 44.1 kHz nominal, 2× oversampling)
- Variable DAC clock (8–48 kHz) with bounded clock jitter and zero-order hold
- Analog input drive, µ-law companding, 2-pole resonant lowpass and a
  lookahead limiter with a −0.3 dBFS ceiling
- Elastic warp editor: trim, up to 8 warp pins, two-grain triangular OLA
  stretch (bypassed at exactly 100 %)
- Formant body tilt (±12 st) and transient punch
- NAM Matrix with seven destinations; `.nam` model name is remembered, the
  stage runs the native saturator and the badge reports `APPROX` (no WaveNet
  inference in v1)
- 16-step sequencer with host sync or internal clock, swing, and a demo pattern
- Sample import: WAV, AIFF, FLAC, OGG (MP3 intentionally disabled)
- Copy-managed sample library under `Documents\MPC3060\Samples`
- MIDI notes 36–51 trigger pads 1–16 of the active bank
- Scalable WebView2 plate, fixed 64 × 44 cell contract, resizable with
  aspect lock
- Formats: VST3 + Standalone (Windows x64)

### Known limitations

- Time-domain OLA stretch is not a phase vocoder; large ratios show granular
  artefacts.
- Formant is a resonant body tilt, not spectral-envelope preservation.
- NAM models are labelled and routed but not inferred.
- The v1 plate exposes transport for the sequencer, not a step grid.
- The four proposed parameters (`aliased_pitch_drop`, `multi_band_pitch_lock`,
  `master_gain`, `nam_mix`) are fixed internal constants, not shipped
  parameters.
