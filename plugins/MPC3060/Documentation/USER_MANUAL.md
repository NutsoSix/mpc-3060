# MPC 3060 — User Manual

Version 1.12.0 · Windows VST3 + Standalone · Built with Audio Plugin
Coder (APC)

MPC 3060 is a vintage-style drum sampler: 16 pads × 4 banks, a switchable
12-bit µ-law / 16-bit linear converter driven by a variable DAC clock, a
per-pad elastic warp editor, a NAM Matrix routing stage and a dedicated NAM
Matrix page. The chassis merges the MPC3000 cream faceplate with MPC60
charcoal panels, brass accents and the green NAM Matrix screen. It is an
original instrument. It is not affiliated with, endorsed by or licensed from
Akai Professional.

---

## 1. Installation

### Requirements

- Windows 10 or 11, 64-bit
- Microsoft Edge WebView2 Runtime (pre-installed on current Windows 10/11;
  the installer does not download it)
- A VST3 host (for the plugin) or nothing else (for the Standalone)

### Installer

Run `MPC3060-1.3.1-Windows-Setup.exe` and follow the prompts. The installer
offers these components:

| Component | What it installs | Default location |
| --- | --- | --- |
| VST3 Plugin | `MPC 3060.vst3` | `C:\Program Files\Common Files\VST3\MPC 3060.vst3` |
| Standalone Application | `MPC 3060.exe` + Start Menu/Desktop shortcut | `C:\Program Files\MPC 3060\` |
| Factory Presets | Preset folder | `C:\ProgramData\MPC3060\Presets\` |
| Documentation | This manual, license, changelog | Inside the VST3 bundle and the Standalone folder |

The installer requires administrator rights for the VST3 location. It shows the
license before installing. Uninstalling removes the application and plugin but
leaves your samples in `Documents\MPC3060\Samples\`.

### Manual install

Copy `MPC 3060.vst3` into your VST3 folder and/or copy the Standalone folder
anywhere you like. The UI is embedded in the binary; there are no external
resource files to keep together.

---

## 2. Quick start

1. Open the plugin in your DAW, or launch **MPC 3060** from the Start Menu.
2. Click a pad to audition its built-in synth voice. The default bank A maps
   kick, snare, hats and percussion to the 16 pads.
3. Drag a WAV/AIFF/FLAC/OGG file onto a pad, or select the pad and press
   **LOAD** in the sample pool. The file is copied into the managed library and
   attached to that pad.
4. Use the converter and filter controls to colour the kit. The LCD shows the
   active engine, clock and bank.
5. Press **▶ NAM MATRIX** to open the NAM Matrix page. Click a destination slot
   and drag its bar to set the amount; each destination keeps its own value.

---

## 3. Interface

**One window.** SEQUENCE, SWING, PROGRAM, ANVIL, LIBRARY, and REF SYS open inside the
plugin window. The tabs along the top go from page to page, and **PADS** goes
back to the faceplate. **OWN WINDOW** (top right), or a right-click on the
page's button on the faceplate, opens the page as a separate window instead.
Resize the plugin from the PADS page; the other pages follow its size.

The plate is fixed-aspect (64 × 44 cells) and scales as one unit. Drag the
gripper in the bottom-right corner to resize; the layout is never reflowed.
The faceplate is MPC3000 cream with MPC60 charcoal control panels, brass
accents and a green NAM Matrix LCD.

| Area | Purpose |
| --- | --- |
| **Vintage LCD** | Engine, clock, selected pad, bank and sample count |
| **AD7548 Converter & DAC** | Engine mode, DAC sample-clock fader, drive, companding and jitter |
| **2-pole LPF** | Cutoff and resonance after the converter |
| **Elastic / Pitch / Envelope** | Global tune, decay, stretch, formant and punch |
| **NAM / NAM Matrix** | LOAD .NAM, BYPASS, matrix destination and amount |
| **Elastic Warp Editor** | Waveform, TRIM/WARP/ENV modes, warp pins, per-pad load |
| **NAM Matrix page** | Seven destination slots with per-destination amounts and per-pad edit |
| **16 Velocity Pads** | Current bank's pads, keyboard labels, MIDI 36–51, memory badge |
| **Sample Pool** | Per-bank load count, LOAD and CLEAR ALL |
| **Disk list** | Sampler disks: listen and load onto the pads (below) |
| **REF SYS** | The master's reference system window (Room, Stage, Wall Bass, Mix; see section 12) |

### The disk list (v1.12.0)

**MOUNT DISK** opens a sampler disk image or CD (section 11.3 lists the kinds). The disks
are the same ones as on the LIBRARY page.

- Click a disk to open it, **◀ DISKS** to go back. Type in FIND to narrow the list.
- **Click a sample** to hear it. **Double-click** it, press **→ PAD**, or drag it onto a pad to load it.
- **A program** loads as a kit, from the selected pad on.
- Arrow keys walk through the list and Enter loads.

### Mouse and keyboard

- **Pad click** — plays the pad. Click position sets velocity (top soft, bottom
  hard). Clicking a pad also selects it for the editor. A pad click is
  one-shot: a short click still plays a long sample to its trim end.
- **Alt-click pad** — captures the current global timestretch / formant / punch /
  matrix / pitch / decay and the pad's ADSR into that pad as its elastic memory.
  An `M` badge appears.
- **Shift-right-click pad** — clears that pad's elastic memory; it follows the
  live knobs again.
- **Right-click pad** — clears the sample from that pad.
- **Computer keyboard** — pads 1–16 are `Z X C V`, `A S D F`, `Q W E R`,
  `1 2 3 4`. Hold nothing else; modifiers are reserved.
- **Knobs** — drag vertically; hold `Shift` for fine adjustment. Use the mouse
  wheel for small steps. Double-click resets to the default.
- **Destination** — click to see every target and pick one. **Engine** — click to
  switch. On both, the mouse wheel steps forward and back, and shift-click steps back.
- **TRIM / WARP / ENV chips** — choose the waveform editor page. ENV shows the
  selected pad's ADSR curve.
- **▶ NAM MATRIX** — left-click opens/closes the NAM Matrix page; right-click toggles
  per-pad edit so the page and its knobs edit the selected pad instead of the
  global rig.

---

## 4. Parameters

All 15 parameters are host-automatable and saved with the project. Values and
defaults are exact; the IDs are the stable VST3 parameter IDs.

| Parameter | ID | Range | Default | Notes |
| --- | --- | --- | --- | --- |
| Engine Mode | `engine_mode` | MPC 60 / MPC 3000 | MPC 60 | MPC 60 = 12-bit µ-law, 40 kHz nominal; MPC 3000 = 16-bit linear, 44.1 kHz nominal. Selecting a mode re-seats the DAC clock to the engine nominal. |
| DAC Sample Rate Clock | `master_clock` | 8 000 – 48 000 Hz (250 Hz steps) | 40 000 Hz | Changes both the playback rate and the zero-order-hold stair-step rate. |
| Analog Input Drive | `drive` | 0.0 – 20.0 dB | 6.0 dB | Pre-gain into the saturator; clearly nonlinear above ~8 dB. |
| AD7548 Companding | `compand` | 0 – 100 % | 55 % | 55 % is the stock machine. Above it the quiet part of a hit comes up (thicker), below it the quiet part drops (drier). MPC 60 engine only. |
| DAC Clock Jitter | `dac_jitter` | 0 – 100 % | 12 % | Clock/rail ripple. Limited to ±1 % of the hold interval, so pitch does not drift at 100 %. |
| Lowpass Cutoff | `filter_cutoff` | 1 000 – 20 000 Hz | 14 000 Hz | Logarithmic 2-pole resonant lowpass. |
| Filter Resonance | `resonance` | 0.5 – 10.0 Q | 2.5 | Does not self-oscillate. |
| 960 PPQ Swing | `swing` | 50 – 75 % | 54 % | MPC swing applied to incoming DAW MIDI (§9). Right-click the knob for the GROOVE page. |
| Pad Pitch Tuning | `tuning` | −24 – +24 st | 0 st | Global transpose. Per-pad tuning is added on top. |
| Envelope Decay | `decay` | 50 – 2 000 ms | 380 ms | ADSR decay toward the sustain level. Per-pad decay multiplier is applied on top; each pad can also store its own ADSR. |
| Elastic Stretch Ratio | `timestretch` | 25 – 300 % | 100 % | 100 % bypasses the stretcher and plays the original sample. |
| Formant Shift | `formant` | −12 – +12 st | 0 st | Moves the vocal character (the formants) up or down. Pitch, length and level stay. |
| Transient Punch | `punch` | 0 – 100 % | 65 % | Fast/slow transient shaper: lifts the attack by up to ~3× and leaves the sustain at the dry level. |
| NAM Matrix Target | `matrix_dest` | 0–6 | 0 | 0 Timestretch · 1 Formant · 2 Punch · 3 Pitch · 4 Cutoff · 5 Drive · 6 Decay. |
| NAM Matrix Amount | `matrix_amount` | −100 – +100 % | +35 % | Bipolar depth into the selected destination. |

### How the sound path works

```
pad hit → voice (pitch, trim, reverse, punch, ADSR)
        → drive → converter (µ-law or linear, N-bit)
        → NAM model (or native saturator)
        → engine tone → 2-pole LPF → limiter
```

Every voice has its own ADSR. The envelope is applied before the bus, so the
converter and NAM model hear the shaped hit. A voice ends at the trim end, the
end of its release, a choke, a steal or all-notes-off — never because the
envelope crossed a threshold.

The converter runs on the sum bus, as in the hardware being referenced, not per
voice. The master limiter has 1 ms lookahead, a −0.3 dBFS ceiling and reports
its latency to the host.

The **engine tone** stage sits after the model so the selected machine keeps its
signature even when a NAM model is loaded. MPC 60 is darker, denser and more
saturated; MPC 3000 has more low-end weight and an open, cleaner top. Switching
the engine in the UI also re-seats the DAC clock: 40 kHz for MPC 60 and 44.1 kHz
for MPC 3000.

At low pitches in MPC 60 mode the effective bit depth drops with the pitch; this
is fixed internal behaviour (the proposed "aliased pitch drop" switch is not a
shipped parameter).

---

## 5. Pads and banks

- 16 pads per bank, four banks: **A**, **B**, **C**, **D** = 64 slots.
- Bank switching is immediate; each bank has its own samples and pad settings.
- Pad settings stored per slot: name, source file, trim, warp pins, tuning,
  decay multiplier, attack / sustain / release, gain, pan, choke group, reverse,
  velocity curve, plus the optional elastic memory described below.
- **Per-pad elastic / NAM memory** — a pad can store its own timestretch ratio,
  formant, punch, matrix destination, one amount per matrix destination, pitch
  and decay, plus its ADSR. Alt-click the pad to capture the current global rig;
  Shift-right-
  click to clear it. A pad with memory shows an `M` badge and plays its stored
  values; turning a main knob moves it from there. DRIVE and CUTOFF stay bus-global because
  they process the converter / NAM bus rather than a single voice. Memory saves
  with the project.
- **Per-destination amount memory** — the seven matrix destinations each keep
  the amount you last set. Switching destination restores that destination's
  amount instead of carrying one value across all seven. This memory is stored
  in the project and is separate from the host-automatable `matrix_amount`
  parameter, which always carries the live value.
- A pad with no sample plays a built-in synth voice (kick, snare, hat or perc),
  so the instrument is playable before any samples are loaded. These factory
  voices are warpable: trim, warp pins, `timestretch`, formant, punch and the
  matrix all shape them, not just imported samples.
- Choke groups cut the previous hit: hats are group 1 by default.
- Bank state and pad settings are saved in the plugin state, so a project
  recalls the kit. The audio data itself lives in the managed library.

### MIDI

- MIDI notes **36–51** trigger pads 1–16 of the **active bank**.
- MIDI notes **52–99** play pads 17–64 of the active program (banks B, C, D in
  order), whatever bank is showing. MIDI written by the sequencer uses
  note = 36 + pad, so it plays back the same way.
- Note-on velocity (1–127) is mapped through each pad's velocity curve.
- Note-off starts the pad's release ramp. A short note therefore chokes a long
  sample at the release time; a pad click stays one-shot.
- All-notes-off / all-sound-off releases active voices.
- With **16 LEVELS** on, notes 36–51 play the source pad at 16 levels (see §10).
- The internal sequencer is CLASSIC SEQ (§10). The **SEQ** chip under the pool
  opens the sequencer; the **NAM** chip opens the NAM Matrix page.

---

## 6. Sample import

### Accepted formats

**WAV, AIFF, FLAC, OGG.** MP3 is deliberately not enabled in v1 and is rejected
with a message.

### How to load

- **Drag and drop** a file onto a pad or onto the sample-pool status line.
- Or select a pad and press **LOAD** (in the warp editor or the pool).
- Imports up to **15 minutes** per pad. Dropped files up to 384 MB are accepted,
  which covers long 16/24-bit stereo WAVs.

### Where files go

Imported audio is copy-managed into:

```
Documents\MPC3060\Samples\<8-char md5>.<ext>
```

The project stores the reference name, not the audio. Copy the
`Documents\MPC3060\Samples` folder when moving a project to another machine. If
a referenced file is missing, the pad is marked and falls back to its synth
voice instead of going silent without explanation.

**CLEAR** in the sample pool clears every pad in the instrument. Right-clicking
a single pad clears only that pad.

---

## 7. Elastic warp editor

The waveform shows the selected pad's trimmed region.

- **TRIM** mode — drag either edge to set the playback start and end.
- **WARP** mode — click the waveform to add a warp pin (maximum 8). Drag a pin
  to move its **target time**; the source position stays where you clicked.
  **Alt-click** a pin to delete it, or use **DEL** for the last one.
- **ENV** mode — draw the selected pad's ADSR curve. Drag the **A** handle to set
  attack (0–2000 ms), **D** for decay (20–4000 ms), **S** vertically for sustain
  (0–100 %) and **R** for release (1–4000 ms). The info line shows the exact
  values. Sampled pads start at 100 % sustain; synth voices start at 0 %.
  Until a pad has its own memory, D follows the live DECAY knob; the first D
  drag captures the pad (an `M` badge appears) so the new decay sticks. A, S and
  R are always per pad and do not capture the rest of the rig.
- The dashed pink line is the source position; the solid amber line and dot are
  the output target. Moving the target later stretches the material before it
  and compresses the material after it (and vice versa).
- Pins work with or without `timestretch`; when a pin exists the pitch-
  preserving granular path runs even at 100 % stretch.
- **LOAD** opens the file chooser for the selected pad.
- The hint line shows the current mode and pin count.

The `timestretch` parameter applies a two-grain triangular overlap-add stretch.
With no warp pins and exactly 100 % stretch the stretcher is bypassed and you
hear the original zero-order-hold playback. This is time-domain OLA, not a
phase vocoder: large ratios and extreme pin moves on tonal material will show
granular artefacts. That character is intentional for a 12-bit sampler.

Factory synth voices use the same editor. They have no waveform to draw, but
warp pins, trim, `timestretch`, formant and punch still apply: the generated
voice is read in warped virtual source time, so a kick or snare can be stretched
and reshaped like a sample. The canvas shows **SYNTH VOICE — WARPABLE** when the
selected pad has no sample.

Formant finds the spectral envelope of the hit (linear prediction) and moves it
up or down by ±12 semitones. The pitch, the length and the level stay.

The selected pad can freeze its own timestretch, formant, punch, matrix, pitch,
decay and ADSR values with **Alt-click** (see §5). Press Shift-right-click to
let it follow the live knobs again. A captured pad still answers the main knobs:
it moves by as much as you turn them, starting from its captured values.

---

## 8. NAM Matrix

The Matrix routes a bipolar amount into one of seven destinations. The
destination list is:

`0` Timestretch · `1` Formant · `2` Punch · `3` Pitch · `4` Cutoff ·
`5` Drive · `6` Decay.

**Real neural inference:** a selected `.nam` file is parsed and run on the
vendored NeuralAmpModelerCore (WaveNet/A2, LSTM, ConvNet, Slimmable and
Sequential are supported). The model runs at the host sample rate through a
band-limited converter when needed, as two independent mono chains for left and
right. Model latency is reported to the host.

| State | Badge |
| --- | --- |
| No model | `NAM: NO MODEL — NATIVE DSP` |
| Loading | `NAM: <MODEL> · LOADING` |
| Loaded | `NAM: <MODEL> · LOADED` |
| Failed | `NAM: <MODEL> · LOAD FAILED` (hover for the reason) |
| Cleared | `NAM: BYPASSED · NATIVE DSP` |

The matrix destinations feed the model directly where it matters:

- **DRIVE** — pushes the voice bus into the NAM input (0–24 dB), so the model
  responds like an amp being driven harder.
- **CUTOFF** — the resonant filter after the model, shaping its output.
- **PITCH / DECAY / PUNCH / FORMANT / TIMESTRETCH** — per-voice controls before
  the model.

A pad with elastic memory uses its stored matrix destination, amount, pitch and
decay instead of the live matrix knobs, so a kit can carry several NAM/timestretch
characters at once. Alt-click a pad to capture; Shift-right-click to clear.

### The NAM Matrix page

Press **▶ NAM MATRIX** to replace the waveform with the
matrix page. The page shows the seven destinations as vertical bipolar slots:

```
STR  FRM  PCH  PIT  CUT  DRV  DEC
```

- **Click a slot** to select that destination. The DESTINATION flip and AMOUNT
  knob follow it, and the slot's remembered amount is restored.
- **Drag inside the page** to set the selected slot's amount from −100 % to
  +100 %. The amount is remembered per destination.
- **Right-click NAM MATRIX** to toggle **PAD EDIT**. While PAD EDIT is on, the
  matrix page, the DESTINATION flip and the TUNE / DECAY / STRETCH / FORMANT /
  PUNCH / AMOUNT knobs edit the selected pad's own stored settings. The page
  header shows `PAD EDIT` in pink; click a pad to switch which pad is being
  edited.
- **Left-click the NAM chip again** to return to the page you came from (TRIM, WARP or ENV). The
  destination and amount knobs keep working in either view.

**LOAD .NAM** opens the chooser. You can also **drag a `.nam` file onto the NAM
status badge or the LOAD .NAM button**; the file is copied into
`Documents\MPC3060\Models` and loaded from there, so the project keeps working
after the original download is moved. **BYPASS** clears the selected model and
returns to the native saturator. Without a model the native DSP path remains
available and the badge says so. Files without loudness metadata are level-
matched automatically; a missing model file on session restore leaves the
native path in place and reports the error.

---

## 9. MPC groove, imported samples and Ableton (v1.4.0)

### Finer velocity (MIDI 2.0)
Velocity finer than the 127 steps of MIDI 1.0 is played as sent and recorded by
the sequencer, when your DAW passes it to the plugin (or a controller sends
CC 88). There is nothing to switch on. A velocity you set by hand in STEP or GRID
is a plain 1-127 value.

### MPC swing on DAW MIDI

SWING now moves the notes your DAW sends, the way the MPC60 and MPC3000 do:
notes on the even steps stay put, and the odd step of each pair moves to
SWING % of the pair. 50 % is straight, 54–62 % is the classic hip-hop range,
66 % is a triplet feel. The timing matches the "Swing MPC 3000" grooves that
ship with Ableton Live. Only notes on (or near) a grid step are swung, so
flams and fills keep their timing. Note-offs move with their notes.

**GROOVE page** — right-click the SWING knob (right-click it again, or click
TRIM / WARP / ENV / NAM, to leave). Click a cell to see its modes and pick one, or turn the mouse wheel
over it; cells with only ON and OFF switch with one click. Drag up/down on
SWING and ACCENT.

| Cell | Function |
| --- | --- |
| SWING | Global swing amount (same as the knob). |
| GRID | Swing 8ths, 16ths or 32nds. |
| STEPS | FREE, 1 % (whole percents, like the machines) or CLASSIC (50/54/58/62/66/71/75). |
| 96 PPQ | Snap notes to the MPC's 96-ticks-per-beat timing grid. |
| ACCENT | −30 … +30 % velocity on swung notes. |
| EARLY | OFF · 25 MS (25 ms lookahead, reported as latency, so notes can also move earlier) · CENTRE (the same swing split around the grid). |
| LIVE | Swing pads played live while the DAW is stopped (the beat counts from your first hit after two bars of silence). |
| LAYOUT | Apply to the current bank: CLASSIC (all pads swing), HATS ONLY (hats/percussion swing, the rest straight), LAID BACK (snares 3 ticks late). |
| TO LIVE | Drag into Ableton Live's Groove Pool to get an `.agr` of the current swing. |

**Per-pad groove** — in PAD EDIT (right-click the NAM chip) the right side of
the screen shows PAD GROOVE:

- **SWING**: click to pick FOLLOW (global), OFF (straight) or OWN; drag to
  set the pad's own %. The SWING knob also sets it while PAD EDIT is on.
- **NUDGE**: drag to move the pad ±12 ticks (96 PPQ). Moving earlier needs EARLY.
- **96 PPQ**: FOLLOW / ON / OFF for this pad.

Pad groove does not capture the pad's sound settings.

### Imported samples follow the controls

- DECAY at or above its 380 ms default plays an imported sample whole; below
  that the sample fades out at that fraction of its length. A pad whose ENV
  sustain was lowered uses the absolute decay in ms.
- TUNING, FORMANT, PUNCH and STRETCH (and their NAM matrix routes) change a
  pad while it is playing. A pad with captured memory (Alt-click) moves by the
  same turn, from its own captured value.

### Ableton Live

- **Drag out**: drag a pad out of the window to drop it onto a Live track, the
  browser or a Drum Rack. Drag a bank chip (A–D) to drop all 16 pads; a Drum
  Rack spreads them over its pads. Pads are rendered as played (voice + MPC
  bus, without the NAM model) to `Documents\MPC3060\Export\<date time>\`.
- **Drop in**: drop a Drum Rack (`.adg`), Simpler/Sampler (`.adv`) or clip
  (`.alc`) preset onto a pad. Drum Rack pads keep their layout (C1 = pad 1).
  Several audio files dropped at once fill pads from the one they land on.

The old step sequencer was removed in v1.2.0; the **NAM** chip opens the NAM
Matrix page (§8). Projects from v1.1.x still load.

---

## 10. CLASSIC SEQ (v1.5.0)

An MPC-style sequencer with the old split between **programs** (the sounds)
and **sequences** (the notes), on three pages. Open them from the chips under
the screen: **SEQ**, **SWING**, **PROGRAM**. Each can also be its own window (§3),
for example on a second screen; those remember their place and reopen with the
project.

### Programs and sequences

- There are **4 programs**, each a kit of **64 pads** (banks A–D). The main
  panel shows the active program. P1 is the kit you had before v1.5.0.
- There are **64 sequences**, each with **16 tracks**, 1–99 bars, its own
  time signature (any n/2, n/4, n/8, n/16), tempo and LOOP switch.
- Each **track** picks a program, so the same notes can play another kit.
  Tracks have a level, mute, solo, name and their own TIMING CORRECT.
- Notes keep: velocity, length (from the key / pad release), probability
  (0–100 %), nudge (±48 ticks), roll (2–8 hits across the note), flam
  (grace note 1–24 ticks early) and accent. 96 ticks per beat.

### Clock: follow the DAW

- **FOLLOW DAW** (default): the sequence plays when the DAW plays, locked to
  its position. Sequence bar 1 is DAW bar 1; a 2-bar sequence loops every 2
  bars. Looping and jumping in the DAW are followed.
- **FREE**: the window's PLAY / STOP run the sequencer on its own clock at
  the sequence tempo (standalone, or with the DAW stopped).
- **SEQ ON** switches the sequencer off without touching the notes.
- **SONG** mode chains sequences (sequence + repeats per step, LOOP SONG);
  the chain follows the DAW from bar 1.

### Recording

- **REC** records over what the playhead passes for one pass, then switches
  to OVERDUB. **OVERDUB** adds notes. Play the pads (window or main panel)
  or MIDI keys; notes go to the **record track** (click a track's name).
- **COUNT IN** gives one bar of click before the own clock starts. **CLICK**:
  off / during REC / always, with its own level.
- **ERASE** (hold): removes the notes of the held pads as they pass, or of
  every pad if none is held. Works while playing, armed or not.
- **UNDO / REDO** (Ctrl+Z / Ctrl+Y): 64 steps; a recording pass is one step.
- Space = play / stop, R = REC, O = OVERDUB.

### The SEQUENCER window

- **STEP** – the old way: pick a sound on the top 16 pads (bank A–D), then
  the 16 pads below are the steps (1/8 … 1/32T per step, pages for long
  sequences). Click = note on / off, the click height sets the velocity;
  wheel = velocity, Ctrl + wheel = nudge, right-click = note editor.
- **GRID** – piano-roll for drums: rows = this bank, used pads or all 64.
  Click / drag to paint, Alt-click to delete, Shift-drag a note for velocity,
  zoom, snap. **SWING GHOSTS** draws where each note really plays. Lane under
  the grid: velocity, probability or nudge.
- **SONG** – the song list.
- **PERFORM** – 64 NEXT SEQUENCE buttons (a click while playing switches at
  the end of the pass), 16 track mutes (right-click / Shift = solo), the
  pads with **NOTE REPEAT** (1/8 … 1/32T, follows swing; hold a pad) and
  **16 LEVELS**.
- **BARS** panel: copy bars (over or inserted, with copies), insert blank,
  delete, DOUBLE, HALVE, clear, copy the sequence or a track elsewhere.
- **MIDI**: the drag buttons give a .mid to drop in the DAW, **GRID**
  (straight) or **SWING** (timing written in). Each track has its own drag
  button. Drop a .mid file on the window to load it (its tracks become
  sequence tracks; notes 36–99 map to pads 1–64; other notes are skipped).

### TIMING CORRECT and swing (the SWING window)

Notes stay where they were played. TIMING CORRECT moves them as they play, so
every change can be undone by changing it back.

- Each track either **FOLLOWS GROOVE** (the GROOVE page settings, same as
  DAW MIDI and the per-pad swing) or has its **OWN TIMING CORRECT**.
- OWN: NOTE VALUE (off, 1/8, 1/8T, 1/16, 1/16T, 1/32, 1/32T), SWING 50–75 %
  (only 1/8 and 1/16 swing, as on the MPC 60 / 3000), SHIFT TIMING (±24
  ticks), STRENGTH (how far a note moves to the grid) and WINDOW (how far
  from the grid a note may be and still be moved).
- HUMAN TIME / HUMAN VEL add a little random timing and velocity, different
  each pass; ACCENT sets how loud accented notes are.
- **APPLY** writes the timing into the notes and sets the track's timing to
  off (undoable). COPY TO ALL TRACKS gives every track the same settings.
- The picture at the bottom shows the grid, the swung grid and bar 1 of the
  selected track.

### The PROGRAM window

- P1–P4 tabs, name, MAKE ACTIVE (the main panel and MIDI play it), USE ON
  RECORD TRACK, copy / clear, SAVE (`Documents\MPC3060\Programs\*.mpcprog`)
  and LOAD.
- All 64 pads: click to select and hear, drop an audio file on a pad to load
  it, drag **PAD .WAV** into the DAW.
- Per pad: name, MUTE GROUP (1–16; pads in a group cut each other), OUTPUT,
  TUNE, LEVEL.
- **16 LEVELS**: the 16 pads play the source pad at 16 velocities, tunings
  (−12 … +10.5 st), decays or filter settings. Recorded notes keep their level.

### The ANVIL page

The sound controls of the Anvil drum synth, for each of the 64 pads of the
active program. Open it with **ANVIL** on the faceplate or its tab. It opens on
the pad selected on the faceplate.

- Click a pad to play and select it. **ANVIL ON / OFF** switches the controls on
  for that pad; turning a knob switches them on too. Pads that use them show
  ANVIL. Off, the pad plays as it always did and the settings are kept.
- **START FROM** loads Anvil's own settings for a kind of drum (KICK, SNARE,
  CLAP, CLOSED HAT, OPEN HAT, TOM, RIM, FM PERC, MODAL). SAMPLE adds the drive,
  steel and snap and leaves the pitch alone; NEUTRAL puts every knob at rest.
- **PITCH**: the hit starts DROP semitones away and lands on the pad's pitch in
  TIME.
- **BODY + NOISE**: BLEND goes from the pad's sound to noise, NOISE sets how loud
  that noise is. NOISE does nothing while BLEND is at 0.
- **FILTER + STEEL**: CUTOFF is the filter and the pitch the steel resonators
  ring at, RESO the resonance and how much the steel rings. LP, BP, HP or NOTCH.
- **DRIVE + FOLD**: DRIVE is saturation and also brings in a wavefolder; MIX goes
  from clean to driven. OVERSAMPLE off is Anvil's own sound; 2x and 4x take the
  harshness out of high drive and use more CPU.
- **TRANSIENT**: ATTACK for more or less snap, SUSTAIN for more or less body.
- **VELOCITY TO**: how hard you play moves PITCH, DECAY, CUTOFF, DRIVE and SNAP,
  up or down. A medium hit (64) changes nothing.
- **COPY**, **PASTE** and **TO WHOLE BANK** carry the settings to other pads.
- Knobs: drag up or down (Shift for fine), scroll, double-click for the default,
  or click the number and type.

A pad with ANVIL on always has a little of its steel ring and a short click, as in
Anvil, even in NEUTRAL. The pad's TUNE, LEVEL, MUTE GROUP, OUTPUT and decay
work as before; ANVIL sits after the pad's PUNCH and before its LEVEL. DROP,
BLEND, NOISE, and VELOCITY to PITCH and DECAY are taken at each hit, the other
knobs also move a sound that is playing. These settings are not DAW automation
parameters.

### Separate outputs

The plugin has 8 extra stereo outputs, **Out 2 … Out 9**, off until the DAW
uses them. Set a pad's OUTPUT in the PROGRAM window. A pad on a separate
output plays dry: without the master drive, DAC, NAM and limiter. It is
delayed by the plugin latency so it stays in time with the main out. In
Ableton: on an audio track set *Audio From* to the MPC 3060 track, then pick
the output.

---

## 11. Ableton Live and the LIBRARY (v1.6.0)

### 11.1 Live files

| File | What comes in |
| --- | --- |
| `.adg` Drum Rack | One pad per chain, by note (C1 = A01): sample, start / end, transpose, detune, volume, pan, reverse, choke |
| `.adg` / `.adv` Simpler, Sampler, Drum Sampler | The sample on one pad; in Slice mode each slice on its own pad |
| `.alc` clip | Notes into a sequence (bars, time signature, tempo, velocity, probability) + the clip's kit |
| `.als` set | Every drum track clip into sequences (arrangement order) + the first Drum Rack as the kit |
| `.agr` groove | SWING % and grid (8ths / 16ths); a picked track on its own TIMING CORRECT takes it too |

Where to drop them:

- **Main pads:** racks, presets, clips and sets load as a kit from that pad's
  bank; grooves set the swing.
- **PROGRAM window pads:** a kit into that program, starting at that pad.
- **SEQUENCE window:** clips and sets load the notes into this sequence (the
  next clips into the next empty sequences) and the kit into the record
  track's program.
- **SWING window:** grooves.

Samples are looked up where Live keeps them (the file's folder and Live
project, User Library, Packs, Core Library). If one is not found the pad stays
empty and its name says MISSING: RELINK in the LIBRARY can fix it later.

Live 12 saves some files in a new binary format (about half of Live's own
.agr grooves). MPC 3060 cannot read those yet and says so; resave from an
older Live or use another file.

### 11.2 The LIBRARY page

Open it with the **LIBRARY** chip under the pool, or from the tabs and
buttons of any other page.

- **Sources (left):** Ableton (Core Library, User Library, Packs — found
  automatically), your **folders** (+ FOLDER) and **disk images** (+ DISK, or
  double-click an image in a folder). ✕ removes a source; the files stay.
- **Browse / search (centre):** click selects (and plays with AUTO PLAY);
  double-click loads it the usual way. Search covers every source and the
  mounted disks; the kind buttons narrow it.
- **Load to (right):** pick the program and pad. Single samples step on one
  pad after each load, so you can fill a bank quickly.
- **MANAGED SAMPLES:** your `Documents\MPC3060\Samples` folder — what this
  project uses, what it does not (tick and move to the Recycle Bin; other
  projects may still use them), and pads whose file is missing (RELINK
  searches the sources by name, then a folder you pick).
- **HISTORY:** every import this session. UNDO puts back the pads that import
  replaced (notes: use the SEQUENCE window's UNDO).

### 11.3 Sampler disks (SECTOR-9)

| Machine | Files |
| --- | --- |
| Akai S900 / S950 / S1000 / S3000 | floppy `.img`, `.hfe`, CD / hard disk `.iso` `.bin` |
| Ensoniq EPS / EPS-16+ / ASR-10 | `.img` `.ede` `.efe` `.gkh` |
| Roland S-50 / S-550 / S-330 / W-30 / S-7xx | `.out` `.s50` `.s55` `.s33` `.w30`, CD `.iso` |
| E-mu Emulator III / E4 | CD `.iso` |
| Kurzweil K2000 / K2500 / K2600 | `.krz` `.k25` `.k26`, CD |

Mount the disk, then browse its PROGRAMS or SAMPLES. A program loads as a
kit: when every zone is one key between C1 and D#6 it maps by key (a drum
program); otherwise each zone takes the next pad, with its tune from the key
it was played at. The top velocity layer is used. Samples are written once to
`Documents\MPC3060\Library\DiskCache` as WAV files.

### 11.4 Program names

A kit or disk program loaded into an empty program (or one it replaces
completely) names the program. Loaded into a program that still has other
samples, its name is added: `808 CORE KIT + S1000 DRUMS`. Names hold up to 48
characters; rename in the PROGRAM window.

---

## 12. REF SYS: the reference system (v1.7.0)

**REF SYS** (under ANVIL) opens a small panel. It plays the whole
MPC 3060 mix on an **ultra-high-end hi-fi rig
in a listening room**: tall full-range towers near the front wall, high-power
monoblocks behind a very linear preamp, low-loss cabling. It is the same house
model as Aether NAM 0.15.0's Cab stage and the StemDrive Reference System; no
product is measured or named. It sits on the master, just before the limiter.

| Control | What it does |
| --- | --- |
| **REFERENCE SYSTEM ON / OFF** | Off by default; old sessions sound as before |
| **Room** (30 %) | Early reflections from the side and back walls: 8 taps, 7 to 27 ms, crossed between the channels, each darker than the last |
| **Stage** (50 %) | Width with a locked centre (the sides' lows under 120 Hz stay narrow), sides 0.85x to 1.35x |
| **Wall Bass** (50 %) | Boundary bass from the front wall: low shelf at 90 Hz, 0 to +5 dB |
| **Mix** (100 %) | Dry / reference system |

The voicing stays fixed: deep extension (18 Hz, 4th order), +0.6 dB at
180 Hz, -1 dB at 2.8 kHz so a loud midrange never shouts, +1.5 dB of air above
11 kHz. No compression, no added distortion, **zero latency**. All five are
host parameters (`ref_on`, `ref_room`, `ref_stage`, `ref_wall`, `ref_mix`),
saved with the session and automatable. The LIBRARY audition and the metronome
click play after the limiter, so they are not on the reference system.

## 13. Automation and state

- The 15 parameters in §4 are automatable in the host and have stable IDs.
- **v1.5.0 adds 17**: `seq_number` (1–64: the sequence to play; while playing
  it changes at the end of the pass) and `track_mute_1` … `track_mute_16`.
  Automate them for song arrangements and drop-outs from the DAW.
- Per-pad settings, bank selection, the seven matrix amounts, per-pad elastic
  memory, NAM model name and absolute model path are stored in the plugin state
  (not host parameters). This is deliberate: 64 pads × 15 settings would be
  unmanageable as VST3 parameters.
- The limiter reports 1 ms latency. If your host does not compensate it, use
  the host's delay compensation or nudge the track.
- GROOVE → EARLY adds 25 ms of reported latency while it is on.
- Groove settings (global and per pad) are saved with the project.
- Programs, all 64 sequences, the song, mutes, window settings and the open
  windows are saved with the project. A v1.4 project opens with blank
  sequences and its kit in P1.

---

## 14. Troubleshooting

| Symptom | Check |
| --- | --- |
| Plugin does not appear | Confirm `C:\Program Files\Common Files\VST3\MPC 3060.vst3` exists, then rescan VST3 in the host. |
| Blank or missing UI | Install/repair the Microsoft Edge WebView2 Runtime. |
| Pad plays the wrong sound after reopening a project | The sample library was moved. Restore `Documents\MPC3060\Samples` or reload the file. |
| Import refuses a file | Only WAV, AIFF, FLAC and OGG are supported; MP3 is intentionally disabled. Imports are capped at 15 minutes and dropped files at 384 MB. |
| Stretched material sounds granular | Expected: time-domain OLA. Return `timestretch` to 100 % and remove extreme warp pins for the untouched sample. |
| NAM badge says LOAD FAILED | Hover the badge for the reason. Check the file is a standard `.nam` model and still exists at the saved path. |
| No NAM character | Load a `.nam` file with **LOAD .NAM**; with no model the native saturator is used. |
| NAM costs too much CPU | NAM runs two mono chains for stereo. Use BYPASS to return to the native path. |
| Punch seems weak on a sustained pad | Punch is a transient shaper. It lifts attacks and leaves sustains at the dry level, so it is subtle on pads with no sharp attack. |
| Sequence does not play in the DAW | Check SEQ ON, FOLLOW DAW and that the DAW transport runs. In FREE mode the DAW is ignored until the window's PLAY. |
| A pad is missing from the main mix | Its OUTPUT is set to Out 2–9. Set it to MAIN or route that output in the DAW. |
| Output seems quiet | The limiter ceiling is −0.3 dBFS. Raise `drive` or the source pad level. |

---

## 15. Files and locations

| Path | Contents |
| --- | --- |
| `C:\Program Files\Common Files\VST3\MPC 3060.vst3` | VST3 bundle (UI embedded) |
| `C:\Program Files\MPC 3060\MPC 3060.exe` | Standalone application |
| `Documents\MPC3060\Samples\` | Managed sample library |
| `Documents\MPC3060\Models\` | Copied `.nam` models |
| `Documents\MPC3060\Export\` | Pads dragged out to the DAW (one folder per drag) |
| `Documents\MPC3060\Export\MIDI\` | Sequences dragged out as .mid |
| `Documents\MPC3060\Programs\` | Saved programs (.mpcprog) |
| `Documents\MPC3060\Grooves\` | `.agr` grooves dragged into Ableton |
| `Documents\MPC3060\Library\library.xml` | Your library folders and disks |
| `Documents\MPC3060\Library\samples.xml` | Where each managed sample came from |
| `Documents\MPC3060\Library\DiskCache\` | Samples copied off sampler disks |
| `C:\ProgramData\MPC3060\Presets\` | Factory presets |

---

## 16. Credits and license

Designed and built with Audio Plugin Coder (APC) and JUCE.

MPC 3060 is an original product. "MPC" is a trademark of its owner; this
instrument uses the name as a working product name only and claims no
affiliation.

See `LICENSE.txt` for the end-user license agreement.

© 2026 NutsoSix — https://github.com/NutsoSix/mpc-3060
