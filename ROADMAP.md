# Roadmap

From the October 2026 review ([docs/review-2026-10/REVIEW.md](docs/review-2026-10/REVIEW.md)): keep the model,
sequencer and storage; rewrite the sound to match the HTML, rebuild HOME as an instrument. One phase at a time.

## Next: the second core (2026-11-10)

The product owner, 2026-11-10: now that the second core can be used, can we let go where we throttled? Found: most
of what was cut for the chip (no divide per sample, silence, the reverb's tail, the ramps) changed no sound, so there
is nothing to let go there; what the second core buys first is room, for the worst case (its heaviest block 4.9 ms
of the 5.8 by instruction count, docs/RULES.md asks under 2.9) and for -Os should USB-MIDI need it. Whatever is let
go must still play on one core: some FM-1s cannot run the second (DECISIONS "The second core"). Agreed the same
evening, in this order:

- [x] H1. The ground: X0X's HAL as SLOOP 2.8.3 has it (0.5-f107); CORE 2, started at power-on with a self-test
      when ON, one core otherwise, OFF by default (0.5-f108; ON since 0.5-f143); GLOBAL > SYSTEM, the switch and
      what runs (0.5-f109). Nothing moves to core 1 yet. Checked in fm1-emu 0.3.0 only.
- [x] H2. The chords on core 1: rendered dry into a chunk of their own while core 0 renders the rest; the duck,
      the level, the mutes and the sends after (0.5-f110, 0.5-f111). The same output bit for bit with one core or
      two (cpu1_split's double of core 1; on fm1-emu a check build's 1009 chunks). The heaviest block in the worst
      case 86.5% -> 79.8% (fm1-emu 0.3.0).
- [x] H3. The drums too (0.5-f112: STUTTER's memory of the music written by core 0, the drums waiting for it where
      a short loop reads this chunk's). The worst case 87.7% on one core, 65.3% on two (3.8 ms). Then the reverb's
      network (0.5-f113: split at its pre-delay line, with PRE at least a chunk; the same to the sample): 53.7% on
      two (3.1 ms), just over 2.9.
- [ ] H6. Oliverb (the product owner, 2026-11-11: preferred, as long as there is room; on the second core, and the
      reverb as it is when the FM-1 has one): Parasites' Oliverb in fixed point at the network's 22.05 kHz, in the
      reverb's own memory (0.5-f115); on the second core, V3 on one and from the chunk after it is lost (0.5-f116);
      its memory and V3's lines 24-bit, DECAY in seconds (0.5-f117 to f119); its loop's high-pass without a dead
      band (0.5-f121); its own knobs, FX > REVERB OLIVERB: DIFFUSE, SWING, RATE, SHIMMER (0.5-f122); A/B renders
      for the product owner to hear; fm1-emu's CPU 2.
- [ ] H7. Clouds' looping delay, timed as the delay is now (DIV): the tape-like glide (GLIDE, 0.5-f123), the
      pitch shifter and the diffuser on its repeats (PITCH, DIFFUSE, 0.5-f124), FREEZE (and REVERSE: REV,
      0.5-f125), on FX > DELAY LOOP (0.5-f126), its arithmetic lighter (0.5-f127, f128), into the reverb (DELAY
      ROUTE, 0.5-f129), lighter again and its reads on the second core (0.5-f130..f133); A/B renders and the load
      (every one on: 2.86..2.90 ms in steady play, 2.92 in PLAY's first second).
- [ ] H4. Letting go, each with the product owner's yes and only what one core still carries: POLY as a new
      project's chords; per sample where an A/B shows a difference (the 4-sample control step, the 16-sample
      coefficients); -Os as the fallback build should USB-MIDI babble with -O2.
- [ ] H5. On a real FM-1 (docs/mello/HARDWARE_VALIDATION_CHECKLIST.md): the boot with CORE 2 ON, CPU with it on
      and off, a save while playing, an update, the watchdog, a unit that misreads. The default ON since 0.5-f143,
      on Star Distroyer's hour on the product owner's FM-1 (DECISIONS "On a real FM-1").

## Next: everything open, in one order (2026-11-03)

The product owner's worry, 2026-11-03: the list grows, and the instrument must not get messy. So first the rules
every change is checked against (G1-G8), then every open item from every list in this file and from the
conversations since 2026-10-28 (F1-F24, with where each came from), then one order of work in waves. A wave is a
set of items that touch the same keys, screens or parts, done together so a rule is changed once. Each item still
lands as its own commit, test and package; DECISIONS.md gets each rule when it is applied.

### The rules (G1-G8)

Proposed 2026-11-03 from the rules decided 2026-10-31 (C2) and what playing 0.5-f46 showed. "Decide" marks a choice
for the product owner.

- **G1. B0 switches what the page plays.** On every page that has a part or a lane, B0 is its ON: BASS, CHORD (or
  SUB MELLO), DRUMS, SAMPLE, EVOLVE, LOOP CYCLE, SLOT SEQ as now, and DOT for the picked matrix (today B0 is empty
  there and the matrix cannot be switched off). Pages without one (SOUND, FX, KEY, GLOBAL, MIX, RANDOM, SLOTS)
  keep their own first key.
- **G2. A part's first page is enough to hear it.** What turns a part on and makes it play sits on its first
  layer: BASS's PLAY gets SEQ (the bass sequencer on or off) on B1, in place of STEP, which only repeats what the
  white keys do (a white key on BASS already turns a BASS SEQ step on or off).
- **G3. REC records the part on screen.** The panel's REC, today used only in HOME's KEYS, arms recording for the
  page's part on every page with a sequence: HOME and STEP the lead, BASS the bass line, CHORD (or SUB MELLO) the
  chain, DRUMS the drums. The white keys are then a keyboard in the key now (OCT- / OCT+ move it); stopped, each key
  writes the next step, playing, the step under the clock; one UNDO takes the take back; REC again or PLAY's stop
  ends it. Decided 2026-11-03: yes, REC records the page's part directly; stopped it is step by step, never the
  note under the clock, and the playing take should be smoother than HOME's is today (to look at with F5: a note
  just before a step lands on it, a held key ties). DRUMS: white keys 1-4 are KICK, SNARE, HAT and GLITCH, the next keys the hit's locks (accent, ratchet,
  pitch down / up). HOME's EDIT > REC stays as it is (it cycles SEQ, BASS, CHORD).
- **G4. Performance in one place.** Decided 2026-11-03: B5 becomes PERF. Tapped, the PERFORM page opens with its own screen
  and the white keys are 16 performance actions until PERF or a page button is pressed; held, the same for as long
  as it is held. Every action acts on every part (E2). Proposed keys: FILL, REVERSE, REPEAT 1 / 2 / 4 / 8 beats,
  MUTE LEAD / BASS / CHORDS / DRUMS (latched), MUTATE, RESTART, TRANSPOSE - / +, two left free. B6 is MUTATE on every
  page (always one press away); B7 and B8 go to the pages' own keys. HOME's own keys then: decide which of - + MUT RST
  CLR stay there (they are all in PERFORM).
- Decided 2026-11-03 as well: the order of the waves below.
- **G5. The lights (E8).** Lit = now, active or held; glow = set or there; dark = nothing. The same on the white and
  the black keys and on every page.
- **G6. K1-K4 (E12).** A voice's first layer is K1 CUT, K2 RES, K3 DECAY or ENV, K4 LEVEL; WAVE and the rest on the
  next layer. The sampler, which has no filter, keeps LEVEL first.
- **G7. The screen (E3, chosen).** One line on top (the path, the key now, the count); the picture with the 18 px;
  K1-K4; the black keys' strip at the bottom; the readout over K1-K4 and the strip.
- **G8. A rule is a test.** The control contracts (control_authoritative_mapping, rotary_mapping_parity,
  ui_glossary) hold G1-G6 page by page, so a new page or key cannot break them unnoticed.

### Everything open (F1-F24)

Done since the 2026-11-02 list: E1 (the key), E4 (the chords' defaults), E7's naming (LENGTH and RETRIG), E9 (the bass
an octave lower), the screen chosen (E3's B and the readout at the bottom).

| | Item | From |
|---|---|---|
| F1 | DOT: B0 is the picked matrix's ON (G1) | 2026-11-03, 1 |
| F2 | BASS: SEQ on the first page's B1 (G2) | 2026-11-03, 2 |
| F3 | The performance keys act on every part: drums, bass line, chords (E2). Done 2026-11-03 (0.5-f52) | 2026-11-02, 2; 2026-11-03, 4 |
| F4 | PERFORM: one key opens the white keys as 16 actions, its own screen; MUTATE always on B6 (G4). Done 2026-11-03 (0.5-f52) | 2026-11-03, 6 |
| F5 | REC on every page with a sequence, the drums included (G3). Done 2026-11-03 (0.5-f53), a late key heard while playing | 2026-11-01 (D14 did HOME); 2026-11-03, 5 |
| F6 | SUB MELLO in place of the chord synth, its code kept behind the flag (E6). Done 2026-11-03 (0.5-f48: BROKEN and WALK); then both, POLY on B2 picking per project (0.5-f49) | 2026-11-02, 6 |
| F7 | Room without a change to sound: the key scan's LED pulses, the chord config's copies (E6). Looked at 2026-11-03: nothing sets the glow or backlight layers yet, so the pulse loop never runs (fm1-emu's hot PCs are the main loop's polls); it will with G5's glow, so it is measured and made cheap in wave 4. The config copies would give ~0.35 KB with 6.6 KB free: left. Found with F8: each of the 64 pattern slots held a copy of the FX config that nothing read (3.5 KB); gone (0.5-f50: RAM 91.7 -> 89.2 KB with the sends). | 2026-11-02, 6 |
| F8 | Sends per part to reverb and delay; the bass out of the lead's filter (E11). Done 2026-11-03 (0.5-f50): MIX's DELAY and REVERB layers | 2026-11-02, 11 |
| F9 | Delay divisions: 32N, 16D, 2T, 2D, 1 BAR, ping-pong, and an honest limit (E11). Done 2026-11-03 (0.5-f51) but ping-pong (F25): half rate to 2.97 s, "~" past it | 2026-11-02, 11 |
| F10 | LO CUT where it is found (E11). Done 2026-11-03 (0.5-f51): on at 120 Hz on a new project; its silence bug fixed | 2026-11-02, 11 |
| F11 | K1-K4 the same on every voice (E12, G6). Done 2026-11-03 (0.5-f54) | 2026-11-02, 12 |
| F12 | The screen in its new order (E3, G7). Done 2026-11-03 (0.5-f54) | 2026-11-02, 3 |
| F13 | The lights by one rule (E8, G5). Done 2026-11-03 (0.5-f55); the glow costs 2 points of the chip | 2026-11-02, 8 |
| F14 | EVOLVE, DOT and the LFO seen moving: a second thumb on the modulated value (E7 (2)). Done 2026-11-03 (0.5-f56) | 2026-11-02, 7 |
| F15 | GROOVE, a second MUSICAL: rolls, ties, ghost notes, rests (E10). Done 2026-11-03 (0.5-f58) | 2026-11-02, 10 |
| F16 | The reverb's noise confirmed or found (E5): a recording from the emulator, then the FM-1. Found 2026-11-04 in the emulator's renders (0.5-f81): the reverb's modulation was unsigned, its lines jumped; fixed, with SIZE gliding (DECISIONS "The reverb glides"); the FM-1 still to hear | 2026-11-02, 5 |
| F17 | Music units on the remaining pages (Phase 3). Done 2026-11-03 (0.5-f57): KEY's ROOT a note (C4), a LOOP slot's KEY a pitch class (D); the other bare numbers are counts | 2026-10-29 |
| F18 | HOME's own black keys once PERFORM exists (G4). Done 2026-11-03: - + RST CLR stay, MUT went to B6 | 2026-11-03, 6 |
| F19 | DOT's picture: "much better than the HTML" was asked; it kept its own body in C3. Looked at 2026-11-03 on the new screen: it holds (the grid fills the taller body, the read position, trail and route numbers show); no redraw. The UI map's DOT shots were all empty matrices, stopped; a playing shot with cells on (dot-playing) is in the README's tour | 2026-10-29 (h3) |
| F20 | The output level: as quiet as the HTML (about -10 dB RMS); MASTER or an outer gain, a product choice. Done 2026-11-03 (0.5-f61): +11 dB ahead of the limiter, MASTER moved before it (the product owner: as loud as it should be, below clipping, the HTML aside) | Phase 2 |
| F21 | RAM: the stack's high-water mark, the 60 B event, UNDO as one packed slot (B4). Done 2026-11-03 (0.5-f59): stacks measured (tools/emu_stack.sh: user 3.2 of 23.75 KB, system 1.1 of 7.75 KB), the event 60 B -> 44 (2 KB back); UNDO left as it is (1.1 KB, little to gain) | 2026-10-31 |
| F22 | Storage: CC 113 on channel 16 can clear a sample slot; a save erases 10 sectors (a stall) (Phase 1, P2). Done 2026-11-03 (0.5-f60): CLEAR only straight after a QUERY of the slot; a save erases a sector a poll; NOSAVE in red on the header was already there | review |
| F23 | CI: the 80 / 100 MHz emulator smokes the old build script ran (Phase 0). Done 2026-11-03 locally: tools/emu_smoke.sh and `make emu` (fm1-emu, not the web emulator); the budget report was already build.py's. In CI still to do: the shared workflow needs fm1-emu, and a workflow change needs the push token's workflow scope | review |
| F24 | On the FM-1, when there is one: first flash, the hand checklist (C4), E5, E8's levels, Big screen | Phase 1 |
| F25 | The delay's ping-pong: the echoes left and right in turn (one line, read at the time and twice it, the feedback from the second at its square). Done 2026-11-03 (0.5-f63): PING on B2 of the FX pages, saved (SEC_FX v5) | 2026-11-02, 11 |
| F27 | STYLE: RNDMZR rolls the band in a style, eight of them and ANY (DECISIONS "STYLE"). Done 2026-11-04 (0.5-f68); fourteen, and ACID's 303 in the bass (0.5-f69); the kit's, the bass's and (held back) the lead's sound in a style, one part at a time on RNDMZR held (0.5-f70); GLITCH (0.5-f71) | 2026-11-04 |
| F26 | Gain compensation where a drive is turned (asked 2026-11-03 with F20). Done 2026-11-03 (0.5-f62): the kit's DRIVE/FOLD and a sample's DIST; the kick's TONE and the bass's DRIVE measured and already level (DECISIONS "Distortion keeps its level") | 2026-11-03 |
| F28 | A length per voice in the drums (KICK 16, SNARE 16, HAT 12, GLITCH 7), restarting at every bar (BAR) or running free until RESET, start or stop (DECISIONS "A length per voice"). Done 2026-11-04 (0.5-f72): V.LEN on KIT, RESTART on DIST, saved (SEC_DRUMS v3) | 2026-11-04 |
| F29 | The workshop's plan (2026-11-04), five waves: 1 the tempo never rolled, a roll on the one, the manual's defaults (0.5-f73); 2 the styles' levels (TRIM), LP + HP a band-pass (0.5-f74); 3 part locks, three rolls back, kept in a slot (0.5-f75); 4 swing per part, a direction per drum voice (0.5-f76), 32 steps per drum voice (0.5-f77); 5 ROLLS PLAYING, melody first (0.5-f78), an overview (0.5-f79), one struct per style (0.5-f80). Done 2026-11-04 | 2026-11-04 |

### The order (waves)

1. **The rules first** (G1-G8 into CONTROL_GRAMMAR.md and the contracts, nothing changes yet), then the two small
   ones they show: F1, F2. Quick, and every later wave is checked against them. Done 2026-11-03 (0.5-f47): the
   rules table in CONTROL_GRAMMAR, G1 and G2 applied and tested (verify_g1_g2), F1 and F2 done.
2. **The parts**: F6 SUB MELLO (it decides which parts there are), F7, then F8-F10 (a send per part needs the part
   list), then F3, F4 and F18 together (the performance actions on every part, the PERFORM page, MUTATE, HOME's keys;
   one change to the black keys, not three). Done 2026-11-03 (0.5-f48 .. f52): SUB MELLO and POLY per project, F7 looked at
   (and 3.5 KB found), the sends per part, the delay's reach, PERFORM on every part; F25 (ping-pong) left.
3. **Record**: F5 on every sequence page, drums included, on the same keyboard and UNDO as HOME's REC. Done
   2026-11-03 (0.5-f53).
4. **The screen and the hands**: F11, F12, F13 and F14 as one UI round (they all move the same zones and lights), F17
   with them; screens, UI_MAP and the README once at the end. Done 2026-11-03 (0.5-f54 .. f57).
5. **Music**: F15 GROOVE; F19 if the new screen leaves DOT's picture behind. Done 2026-11-03: GROOVE (0.5-f58); DOT's
   picture holds, a playing shot added.
6. **Room and safety**: F21, F22, F23; F20 decided by ear. Done 2026-11-03 (0.5-f59 .. f62), with F26.
7. **On the device**: F24 and F16.

The 2026-11-02 list below keeps each item's findings and work in full.

## Next: the 2026-11-02 list (E1-E12)

Twelve points from playing 0.5-f43 in the emulators, some raised before and lost on the way. Each says what was
heard, what the code does (checked 2026-11-02), and the work. "Decide" marks a choice for the product owner before
the work starts. Order of work at the end.

**E1. Key, root and transpose: one system that always holds.** Done 2026-11-03 (key_system, package 0.5-f44). Heard: on LOOP CYCLE, ROOT+ and TRANS do the same
thing; a changed root is not shown anywhere; the bass cannot be transposed within the key.
Found: `current_loop_context` (mello_engine.c) adds ROOT+ (`root_offset`) to the root and TRANS (`pitch`) to the
finished note: both are plain semitones on the result, so they sound the same for the lead, the bass and the chords.
TRANS and BASS TR are chromatic, so a +1 leaves the key. The bass adds two scale offsets (the loop's SUB tone and the
step's tone) as semitones, which can land off the scale (6th + 3rd in C minor is B). The header, KEYS' quantize and
the scale LEDs read `project.root_note` and `project.scale` only, never the loop step's KEY / ROOT+ / SCALE.
Work:
- one "key now" (root and scale, the loop step's KEY / ROOT+ / SCALE applied) that the lead, bass, chords, KEYS,
  record, the scale LEDs and the header all read;
- the global KEY page's root and scale lead; a loop step changes them only where its KEY or SCALE is not FOLLOW,
  and ROOT+ moves the key (the tonic and the scale together); the screen shows the key that is sounding ("D MINOR"
  while a loop step plays in D);
- TRANS and BASS TR stay in semitones and the result is always rounded into the key now, in the direction of the
  transpose (+1 in C minor: C to D, Eb to F; -1: D to C), so no two notes a semitone apart collapse into one and a
  transposed line never leaves the key; CHROMATIC: semitones, unrounded;
- the bass's tone sums become scale-degree sums, and every note that leaves the engine (lead, bass, drone, chord
  tones, HARMONY's FOLLOW, the chord's SUB root) passes one final quantize to the key now, unless CHROMATIC;
- a test that walks every scale, root, ROOT+, TRANS and BASS TR and finds no note off the key, and that ROOT+ and
  TRANS differ.
Decided 2026-11-02: always rounded into the key; the global key and root lead unless CHROMATIC or a loop step that is not FOLLOW.

**E2. The performance keys act on every part.** Heard: REVERSE, FILL and the others should take everything with them.
Found: FILL, REVERSE and REPEAT act on the lead's sequence only (its pulse history, `perf_hist`); the drums, BASS SEQ
and the chord chain run on their own clocks and do not hear them. SUB MUTE is the bass only, as named.
Work: each part's step goes into the history with the lead's pulse, and REVERSE / REPEAT replay all of them (drums,
bass, chords); FILL: the drums get their rolls and every step's hit, the bass every step, the chords re-strike;
letting go lands every part where it would have been, as the lead already does. Test: a held REPEAT 4 loops the
drums' and the bass's events too, and the parts are in step after release.

**E3. The screen, top to bottom: where you are, the picture, K1-K4, then the black keys.** Wanted: the black keys'
strip at the very bottom (nearest the keys), K1-K4 above it, the key and the count at the top.
Found: today header, body, black-key strip, K1-K4, status line ("C MINOR 15/32") last. The key went from the header
to the status line in R2 (DECISIONS "One thread"): this reverses that part.
Work: the header carries the path and, on the right, the key now and the count (BPM moves to GLOBAL's CLOCK picture and
the readout); then the body, K1-K4, and the strip last. Every page and layer moves with it: the zones' geometry,
the paced repaint for Big screen, `make screens`, UI_MAP.md, the README. Sketches sent 2026-11-02 (A: two lines on top, the
status line moved up; B: one line on top, path and key, tempo and save state off the main screen, the picture 18 px
taller). Chosen 2026-11-03: B, one line on top. Measured over the 71 pages and layers: the line has 30 characters;
the key in short form ("C#DOR", 5) and the count ("7.13/8", 6) leave 16 for the path, so the printed button leaves
the line (the lit panel button says it, E8), PAGE > LAYER shows where it fits (56 of 71) and the layer alone where it
does not (the other 15, longest "REVERB RETURNS", 14), the page's colour still saying which page. Tempo goes to
GLOBAL's CLOCK picture and the readout, the save state to SAVE's page and a short flash on the line.
The body's 18 px go to the pictures (HOME's bars, the wave and filter curves, air between the chord rows), drawn at
their new height, not to more rows. Chosen 2026-11-03 with it: the readout (a knob's large name, value and slider,
1.2 s after a turn) covers K1-K4 and the strip at the bottom, not the body, so the picture it changes stays in view;
name and value on one large line with the slider under, the name small above the value where both do not fit
("PULSE WIDTH 54%"). Sketch sent 2026-11-03 (HOME, SOUND OSC/FILT, CHORD PLAY, FX DISTORTION).

**E4. The chords sit behind.** Heard: too loud and too open by default; they should comp in the background.
Found: LEVEL 32%, CUT ~1 kHz opened to ~2.8 kHz by ENV 38% at every chord, SPACE 100% (all of it to the delay and
the reverb, which makes them bigger still), CHORUS 60%.
Work: new defaults about 3 dB down (LEVEL 32% -> 23%), CUT ~800 Hz, ENV 38% -> 22%, SPACE 100% -> 60%; rendered
against the lead before and after (RMS and the spectrum above 1 kHz) and by ear. Projects saved earlier keep theirs.
Done 2026-11-03 (0.5-f46): LEVEL 18% (lower than proposed: the chords hold, the lead is short, so at 23% they still
measured level with it), CUT ~800 Hz, ENV 22%, SPACE 60%. Default project with the default chords, 100 BPM: the
chords went from 3.8 dB over the lead to 2.0 dB under it, their energy above 1 kHz from 11.7% to 6.3%.

**E5. Noise in the reverb (heard in the emulators, not on an FM-1 yet).**
Found: the reverb itself is clean where time does not matter. Rendered on this computer (one note, WET 0 / 24% /
100%), the tail decays smoothly to -97 dBFS, the 16-bit lines' last bit, when the send stops. 0.5-f43 in fm1-emu's
batch run (`--wav`, PLAY at 1.6 s, STOP at 3.6 s, the default WET 24%) is the same: no jumps, no rising noise, the
tail at -67 dB 0.3 s after STOP, -92 dB at 1.4 s. What differs in the live emulators is real time: the emulator's
README says an interpreted run "may not" keep up with heavy firmwares and the sound then stutters, and the reverb is
the second most costly part of the worst case (20.6%, make bench). So the noise is most likely the live emulator
falling behind while the reverb runs. To confirm: a recording of the noise from the emulator it was heard in, and the
same with WET at 0 and with fm1-live at `--mhz 160`; on the FM-1 at the first flash (C4).
Work if that is the cause: nothing in the firmware has to change for the device, but E6's savings help the emulator
too, and the reverb's network can rest when its WET and tail are silent (it does) and run lighter at low WET. If a
recording shows noise in the firmware's own output: the tail's last bits (dither, or wider lines in the pool).

**E6. Room: CPU and RAM, and what to do with the chords.** Asked: obvious savings that do not change sound or
function; willing to drop or simplify the chord layer for a "sub mello" that plays chord tones as arpeggios,
picked by rules, with the delay making it chord-like.
Found (make bench, worst case 25.3 ms a second of audio here; on the chip 72.6% by instruction count, the budget
60%): the drums 27%, the reverb 21%, the lead 20% (unison 10, OSC 2 7), the chords 18.5% (their chorus 7), the
bass 8%, the follower 7%. The chord layer holds ~2 KB of RAM (four copies of its 176 B config, 768 B of voices, the
0.5 KB chorus line); RAM is 6.6 KB free, the pool 1.3 KB.
Work, no change to sound or function: the key scan's LED pulses (~5% of the chip while playing, a HAL file:
`fm1_input_tick`'s 4 us spin per dim LED); the chord config's undo and pending copies (~0.5 KB); a voice's chorus
only while it sounds. Then the choice:
- (a) keep the chords, cheaper: two voices' filters shared, the chorus off by default (7% back);
- (b) recommended: replace the chord synth with SUB MELLO, one voice like the follower: it plays the chord chain's
  tones as arpeggios and broken chords chosen by rules (up, down, the top note held, chord tones on the beats,
  passing tones between), through the delay; the harmony engine stays (the chain, progressions, NEXT, FOLLOW,
  DRIFT, the bass on the chord's root). About 12-15% of the worst case and ~1.5 KB back; the pads are gone.
Decided 2026-11-02: (b), SUB MELLO; the chord synth's code stays in the repository behind
MELLO_FEATURE_CHORD_MACHINE, off in the build, in case it is useful later. Changed 2026-11-03: both, one per
project (B2 POLY), DECISIONS "SUB MELLO, or the four voices".

**E7. EVOLVE: what GATE does, and seeing what it moves.** Heard: EVOLVE seems to make ratchets; it should show it is
working on what it moves (routed to NOISE FM, the GRIT picture should move).
Found: EVOLVE's GATE route is on by default (35%) and, as in the HTML, turns a step's gate into MULTI (a new attack
on every pulse of the step) when the register's bit is set, SINGLE when it is not: on steps with several pulses
that is heard as ratchets, and it also plays rests. Nothing modulated is shown anywhere: no value travels back from
the audio to the screen.
Work: (1) say what it does: the route is RETRIG on the screen, and the EVOLVE picture marks the steps it re-gates;
Proposed 2026-11-02 (the product owner heard GATE as the note's length): GATE becomes LENGTH, the
register's value making each note shorter or longer (gate time 25-100% of the step, at DEPTH), on by default at 35%,
so EVOLVE's default is heard as phrasing and never adds an attack; RETRIG (the HTML's re-gate, MULTI / SINGLE) is
its own route, off by default. A departure from the HTML. Accepted to try 2026-11-03 and done (package 0.5-f45):
K1 on ROUTES picks GATE OFF / LENGTH / RETRIG / BOTH, DEPTH's GATE is LENGTH's reach and RETRIG's chance, neither
plays a rest (DECISIONS "EVOLVE's GATE: LENGTH and RETRIG", test evolve_gate). (2), done 2026-11-03 as F14 (DECISIONS
"Modulation seen moving"): The modulation made visible: the audio keeps each
destination's current offset (11 x 2 bytes, written once a block), the UI reads it ~30 times a second, and a
modulated value's slider shows a second, moving thumb (the GRIT layer's NOISE FM row, CUT on OSC/FILT, the drums'
D.TUNE ...), on every page where that value is.

**E8. The keys' lights: one rule.** Heard: after PLAY all the steps light, then after a round the playing step is
marked by going dark; it must be consistent.
Found: every page uses on / off only and marks the playhead by flipping its key (`calc_key_leds`): it goes dark on a
lit step and lights on a dark one, so it reads differently from step to step. The black keys are never lit (but in
KEYS). The HAL has three levels (lit, glow, backlight) that the UI does not use.
Work, one rule on every page, where the light says what a key is (sketch sent 2026-11-02): lit = now, active or
held (the playhead, a function that is on, the note being played, the root in KEYS); glow = set or there (a step that
plays, a key that has a function, a scale tone in KEYS); dark = nothing. The
emulator shows the levels; checked on the FM-1 at the first flash.

**E9. The bass an octave lower.** Done 2026-11-03 (package 0.5-f44). Heard: too bright, even at OCT -1.
Found: OCT -1 puts the bass one octave under the key's root: C3, 131 Hz, at the default root C4; the follower
sub is one octave under the lead (up to C5).
Work: the bass voice (BASS, BASS SEQ, DRONE) sounds an octave lower inside the synth, with the same OCT values on the
screen: OCT -1 = C2, 65 Hz; the floor stays at MIDI 12. The follower is the lead's sub-oscillator, an octave under
the lead with its own OCT (-2 .. 0), and stays. Projects saved earlier drop an octave,
which is the point. ROLL on BASS keeps its notes in reach of the new range.

**E10. MUSICAL with more rhythm, or two MUSICALs.** Wanted: rests, several hits on a step, more complexity.
Found over 300 rolls of 16 steps: rests 41%, HOLD 8%, MULTI 4%, ratchets 4.6%, slides 5.5%; never a step of more
than one pulse, never a chance note (PRB is not in the default mask, so MUSICAL's chance notes never appear).
Work: MUSICAL as it is, and a second one, GROOVE (RANDOM's INT, after MUSICAL): ratchets as rolls into the phrase's
ends and on offbeats (15-25% of notes), ties over two pulses, ghost notes as chance notes whatever the mask says,
a rest that answers each figure; the test measures each figure's share, as random_musical does now. Done
2026-11-03 (F15, DECISIONS "GROOVE", test random_groove).

**E11. Sends per part, and a delay that keeps time.** Heard: everything goes to the effects, or nothing; each part
needs its own reverb and delay send; the delay's divisions are lacking; the delay needs a low cut.
Found: the lead, the bass and the samples are one bus through the lead's filter and distortion, and that bus is sent
with one WET to the delay and one to the reverb: the bass cannot be kept out of the reverb. The chords and the
drums have one SPACE each, to both effects at once. The delay is mono, 1.49 s at most: at 80 BPM 2N (1.5 s) is cut
short without a word, and 4D at under 61 BPM; there is no 16D, 32N, 2D, 2T or a bar. LO CUT exists (FX > DELAY
SEND, K3, 12 dB an octave, OFF by default), so the work there is to find it (and perhaps on by default at 120 Hz).
Work: REV and DLY per part (LEAD, BASS, CHORD or SUB MELLO, DRUMS, SAMPLE) on MIX's second layer, the effects' own
WET as their return; the bass leaves the lead's filter and distortion (it has its own filter and DRIVE since BASS's
FILTER layer; HOME's CUTOFF stops sweeping the bass: a change from the HTML, into DECISIONS); the delay: 32N, 16D,
2T, 2D and 1 BAR, a ping-pong option, and a division that does not fit says so (shown dim and played as the longest
that fits) or the line runs at half rate (2.97 s, its tone filter already cuts what that loses). A test per send.

**E12. K1-K4: the same place for the same thing.** Wanted: CUTOFF where people expect it, K1, on every part.
Found: CUT is K3 on the lead's OSC/FILT, K2 on BASS's TONE (with RES on another layer, FILTER), K1 on CHORD's
FILTER; the drums' TONE is K3; WAVE takes the lead's K1.
Work: every voice's first layer is the same: K1 CUT, K2 RES, K3 the envelope's DECAY or ENV, K4 LEVEL (lead,
bass, chord or SUB MELLO, the drums' voice with TONE as its cut; the sampler has no filter and keeps LEVEL first); WAVE and the rest go to the second layer;
the control contracts (tests) hold the rule. With E3 and E8, one UI round: screens, UI_MAP, README after it.

Order of work: replaced 2026-11-03 by the waves above (E1, E4, E7's naming and E9 done in this order first).

## Now: one thread, and room to run (2026-10-31)

The 0.5 feedback round added a lot fast: drums, BASS SEQ, MIX, chords' NEXT, glitch, swing. Two weaknesses came with it.
There is no common thread in navigation, keys and design. And the room is gone: RAM 800 bytes free, a full storage
bank that silently stops saving, CPU never measured on the chip since 0.5-f3. In this order:

**A. What can lose work (first)**
- [x] A1. Storage: 64 full slots with their grit and MOD entries need 42.4 KB, more than the 40 KB bank. A save is then
      refused (SAVE_TOO_LARGE) and nothing on the screen says so. Done 2026-10-31: the flash map had 48 KB unused
      between the banks and the sample staging area, so the banks are 64 KB (0x98000..0xB7FFF); a save that still
      does not fit says FULL in red where SAVED stands; the old layout's record is read at boot and the first save
      after an upgrade goes under it; a save erases only the sectors it needs. storage_full_slots: 64 slots back
      after a power cycle. DECISIONS.md "Room to run".

**B. Measure, then make room**
- [x] B1. CPU on the chip's model again (fm1-emu): done 2026-10-31 with tools/emu_cpu.sh (two runs, silence then
      PLAY, so the splash does not dilute it) and mello_engine_stress, the worst case (everything on at once).
      0.5-f19, playing: the default pattern 77 M instructions/s = 32% of the chip, the worst case 179 M/s = 75%;
      0.5-f27 (after B3's second round): 75.9 M/s = 32% and 169.6 M/s = 71%, silence 4.8 M/s = 2% (f19: 60).
      0.5-f40 (HARMONY, the kick, DUCK, the chord routes): 76.7 M/s = 32.0% and 174.2 M/s = 72.6%, silence 4.9 M/s.
      0.5-f43 (record, Big screen with no viewer: the emulator has no USB MIDI): the same figures.
      In silence the interrupts took 60 M/s more: 55 of them were the render running through the silence (its
      early return compared two arrays' addresses, never equal; fixed in f24, silence costs ~5 M/s = 2%: the
      timer with the key scan, 2.5 in silence and ~12 while playing with LEDs lit). The emulator
      counts instructions, not cycles: a divide is one there. The 60% budget stands for the worst case; it is not
      met on instruction count, and the chip's own cycles are read on GLOBAL now (CPU nn%, B5). The main loop spins
      in the emulator (its idle instruction does not sleep there), so its share says nothing.
- [x] B2. Where the audio's time goes: make bench (tests/bench/cpu_bench.c), the worst case with one part out at a
      time, on this computer: the drums 21%, the lead's grit and OSC 2 13% (unison 6, OSC 2 5), the chords 13%
      (chorus 2), the sub with BASS SEQ 5%, the MOD lanes 3%, the LFO 2%; reverb, delay and distortion cost
      little here. On the chip: mello_audio_render had 233 hardware divides, some 70 a sample (a divide by a
      constant is a divide for this toolchain); its 64-bit multiply is one instruction, no libcall.
- [x] B3. Done 2026-10-31 for what B2 showed: the per-sample path has no divide (Q12 gains, Q15 depths, worked out
      when the config or the note changes), the reverb runs on its own tail only, the drums' modulation is read
      every 16 samples. Renders: the parity table within 0.1 dB. Then (the same evening): the render's early
      return for silence never fired (two arrays' addresses compared), 55 M/s with the sequencer stopped, fixed;
      the modulators' offsets at a control rate (every 4 samples), the ramps and mutes stepped only while they
      move, the sample voices called only when on. Left: the key scan's LED pulses (fm1_input_tick, a HAL file:
      ~12 M/s while playing with LEDs lit; a 4 us spin a tick where a dim LED is).
- [x] B4. RAM, 2026-10-31: 800 B free -> 7456 B. The table (tests/bench, sizes): the engine 60 KB, of it the 64
      slots 49.7 KB, its event queue 3.8 KB, UNDO's copies 1.2 KB; the audio 21.9 KB -> 16.3 (its event queue 8 KB
      -> 4, the chorus line 2 KB -> 0.5); dinghy.c's synced copies and default project 1.2 KB -> 0. Left: the stack's
      high-water mark (painted stack, read in fm1-emu); the 60 B MelloEvent (both queues); UNDO as one packed slot.
- [x] B5. Guards, 2026-10-31: the build fails under 2 KiB of free RAM (tools/build.py); tools/emu_cpu.sh reports a
      package's load; GLOBAL shows the chip's measured audio load (CPU nn%: the worst block of each second).

**C. One thread through navigation, keys and design**
- [x] C1. A map of all 18 pages: panel button, section, pages, layers (hidden ones marked); what B0-B10 and the white
      keys do on each; the words and units each value uses. The deviations marked. Built from the code's own tables,
      as a page to review. docs/mello/UI_MAP.md (generated), the review page with the deviations (A-L) and the
      proposal (R1-R7) handed over 2026-10-31.
- [x] C2. Rules, decided by the product owner 2026-10-31 (the proposal as revised for the printed panel). The frame: the M-VAVE FM-1's panel is printed (OCT-,
      OCT+, FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC; SELECT, ALGORITHM, PRESETS, K1-K4) and
      the firmware cannot rename a button, so the printed name is the section's name. Proposals:
      - the printed button is the section (SEQ, ENV, LFO, FX, ARP, SEL, GLO) and pressing it again goes to the
        section's next page; ALGORITHM is the page, SELECT is always the layer; no hidden layers (dimmed instead);
        the header shows BUTTON > PAGE > LAYER; OCT-/OCT+ are the octave on every page; held keys open the deep
        pages (RNDMZR, SAVE).
      - B0 is ON for the page's part wherever there is one; B9 UNDO and B10 RNDMZR stay; the keys between in a fixed
        order (pick, then toggles, then actions).
      - white keys: one meaning on every page (for example: tap toggles a step, EDIT + tap picks it).
      - one word per thing (LENGTH, DECAY, ACCENT ..., a glossary), levels in %, times in ms or s, pitch in semitones,
        unused knobs blank; one strip style.
      - one body grammar: the part's picture on top, its four values below as sliders, the section's colour.
- [x] C3. Applied 2026-10-31 in six commits (R5 words and units, R2 the header, R1 the sections, R3 the black keys,
      R4 / R6 the white keys, SEL and EDIT); locked in ui_glossary (words, units) and the control contracts (every
      page's strip, the sections' order, the encoders' roles). The body grammar (R5's "one body") 2026-10-31, in
      part: every parameter layer (SOUND, FX, GLOBAL, the ENV panel) is the part's picture on top, drawn from its
      values, and its four values as rows below; the pictures: the wave and its filter, the LFO's swing, the
      follower's wave under the lead's, master and lead, grit's grains, OSC 2 over OSC 1, the filter's mode and the
      saturation, the MOD envelope, key tracking, the distortion's curve, the echoes, the tail, the clock's ticks
      (with the measured CPU load), the groove. Then the rest: every page's four knobs as the same one-line rows
      under its own picture (STEP, SEGMENT, LOOP, SLOT SEQ, SLOTS, KEY, BASS SEQ, CHORD, DRUMS, SAMPLE); the 2 x 2
      of values is gone. HOME, MIX, DOT, EVOLVE and RANDOM keep their own bodies (DECISIONS.md "One body").
- [ ] C4. A short hand checklist on the FM-1 (with the first flash, below).

**D. Ins and outs (2026-11-01)**
- [x] D1. Samples from the computer. The firmware took them over USB-MIDI since the sample engine (CC 110-114 on
      channel 16, poly aftertouch for the data) but nothing on the computer spoke it. `tools/fm1_samples.py` sends a
      WAV into a slot (mono, 22 050 Hz, IMA ADPCM, the record with its CRCs, ACKs after START and END; `--no-ack`
      for the emulators), and `sample_transfer_roundtrip` is the transfer's first test: 33 dB SNR back, a power
      cycle, a flipped digit refused, the Python encoder against the C decoder.
- [x] D2. MIDI IN on the TRS jack, from Dinghy 0.4 as a cherry-pick (midi_uart.c, its hunks in platform.c): clock,
      transport and notes from the jack land in the same ring as USB. Parser tested on the host
      (`midi_uart_parser`), and the jack in fm1-emu, whose MIDI input is UART1: a whole sample transfer sent as
      `--keys 'T:midi:...'` landed in slot 1 (staging erased and written, the slot erased, copied and read back,
      seen in FM1_FLASH_TRACE). The web emulator's MIDI in is the jack too, so SkurkyMello hears it from f28 on.
      The pins themselves (PH8, the TRS wiring) are proven on hardware by upstream only.
- D3. Room for samples, as it stands: flash 4 x 32 KiB slots + 32 KiB staging (0xB8000..0xDFFFF), the pool 17 KiB
      free with the four slots' compressed data in it, RAM 7.3 KiB free. A fifth slot would need 32 KiB of pool
      (the delay line is 128 KiB for 1.49 s) and a flash sector range: 0xE5000..0xFC000 is unlisted in Felucca's
      map and not to be touched without a unit to try it on.
- [x] D4. The manual pictured. `tools/screens.py` (`make screens`) walks every page and layer in the host build on a
      scripted tour of the panel and writes 77 PNGs to `docs/screens/`; the UI map gets a `Screen` column keyed on
      its Page and Layer, and the README opens with a first tour in nine of them. The host keeps the splash up for
      1.5 s like the target, so it is pictured too. Regenerate with the map after any UI change.
- [x] D5. HOME's knobs are yours: EDIT held on HOME is MACROS, each of K1-K4 picks what it turns from 26 live
      parameters (none a black key's or an encoder's); saved with the project in SEC_MACROS. The status line counts
      the beats before RESET, not the sequence's steps.
- [x] D6. Black ground (DECISIONS "Black ground"): the palette, the zones, HOME's body, and every page's card gone;
      sliders with grey tracks and thumbs in the value's colour. Kept from the old body: the four value rows under
      the picture (the mockups' footer-only idea leaves some layers empty). Package 0.5-f30.
- [x] D7. MUSICAL v2 (DECISIONS "A melody, not a walk"): a contour with a climax, cells that head for a target with
      leaps answered by a step back, A' and B' as developments, the whole range and the octave above. Span 4.9 to
      7.1 scale steps, distinct notes 3.8 to 4.8, over 300 rolls. v2.1: forms with A back late or not at all,
      developments by sequence, inversion or displacement, syncopated answers; span 8.3, notes 5.4, the second
      half never the first again. Package 0.5-f32. v2.2: rhythm motifs from a library (3+3+2 figures, offbeat
      answers), cross-rhythm accents, more ratchets, slides and chance notes, octave leaps. Package 0.5-f33.
- [x] D8. ROLL on BASS (DECISIONS "A bass line that fits"): a BASS SEQ line under the sequence as it is, roots and
      fifths or the lead's chord tones on the beats, walks and octave jumps between, an octave down, never
      sporadic, undoable. Package 0.5-f34.
- [x] D9. RESET resets everything (DECISIONS): at the reset the drums, the bass line and the chord chain start over
      with the sequence; FREE leaves them on their own clocks. Package 0.5-f35.
- [x] D10. The chords move too (DECISIONS): C.CUT and C.LEVEL as modulation destinations for DOT's MOD lanes and
      EVOLVE's routes; a negative depth inverts, so the chords answer the lead. Package 0.5-f36.
- [x] D11. A kick with weight (DECISIONS): a driven sine falling from 3.5x over 90 ms, decaying up to 1.5 s, the
      snare's body doubled, the kit at 80%, and DUCK (the kick's sidechain) on the DIST layer. Package 0.5-f37.
- [x] D12. Progressions with a function (DECISIONS): MUSICAL walks the chord chain through tonic, subdominant and
      dominant on the scale's own degrees, 3 to 8 chords, deceptive cadences, open endings, sevenths and sus
      chords, long-short holds; HOLD 8 in place of the default 2. Package 0.5-f38.
- [x] D13. Harmony as the spine (DECISIONS): CHORD > HARMONY with FOLLOW (the lead's notes on the beats, or all of
      them, moved to the chord sounding), DRIFT (one chord changes each pass round the chain, within DEPTH, home
      kept) and DEPTH; MED and HIGH roll progressions too; a rolled progression runs on the clock chain and the
      chain restarts with RESET, so the chords land on the one. Package 0.5-f39.
- [x] D14. Record it yourself (DECISIONS): the key rule (a note off the scale rounds to the nearest on it, the
      keyboard lit by the scale) and REC in KEYS cycling SEQ, BASS, CHORD: step record stopped, on the clock
      playing, one UNDO. Package 0.5-f41; rests on SEL, long keys, held notes and inversions in 0.5-f43.
- [x] D15. Big screen (DECISIONS): the screen over USB MIDI to FM-1 Mirror, in its MIT protocol and encoder, the
      rows taken at the LCD, a paced repaint through the UI's dirty flags, checked pixel for pixel on the host.
      Unverified on the device. Package 0.5-f42.

Order: A1, B1, C1 (and C2's decisions), then B2-B4 and C3 in turns, B5, D1-D2, first flash and C4.

## Earlier: feedback from playing 0.5 (2026-10-30)

In the order to do them; each is the next work before Phase 3 / 5's open items.
- [x] **Playback stops by itself and the last note hangs for ever**: a HOLD step over several pulses sent its
      NOTE_OFF tagged with its last pulse, and mello_audio (which releases a note only on its own OFF, for legato)
      ignored it, so the note sounded until another came: over rests, for ever, as if playback had stopped. The OFF
      now carries the ON's pulse; a HOLD that REVERSE / REPEAT or an edit would leave open is ended
      (hold_release_regression).
- [x] **A modulation nobody set** (heard in the web emulator, not in offline renders of the same engine): the
      emulator could not keep up. HOME's performance keys (0.5-k1) searched the black keys' notes on every input:
      the main loop ran 116 M instructions an emulated second against 0.4-h6's 70 M (52% idle, h6 71%), and the
      emulator's audio broke up into what sounded like ratchets and modulation. A table now (0.5-f3: 70% idle).
      OSC 2 is OFF by default.
- [x] **The randomizer ruins the sound and there is no way back**: by default RNDMZR rolls the first nine targets
      (PIT .. SKP), not WAVE / CHORD / SMP / PRB (a roll left the saw in only 20% of cases, square / pulse 4-6 dB
      louder); SOUND's INIT (press twice) restores the default sound, and UNDO undoes it (ui_sound_init). A project
      saved earlier keeps its mask: turn WAVE off on the RANDOM page.
- [x] **Randomizer EDIT**: on the RANDOM page, EDIT sets how much each target is rolled: a key picks the target, K1
      its amount, the chance a roll changes a step (0-100%, 100 by default = as before); drawn as a bar under each
      pill (random_amounts).
- [x] **Noise too strong**: NOISE's 100% is the first version's 30% (added noise -21 / -15 / -9 dB under the saw at
      25 / 50 / 100%), NOISE FM's 100% the first version's 15%; the noise has a low cut (two one-pole highpasses at
      ~450 Hz, 12 dB an octave): nothing of it under 200 Hz.
- [x] **SUB: a DRONE mode**: SUB's MODE has DRONE after TM: one sub note from START to STOP at its full LEVEL, through
      rests and skips; KEY, OCT and the 5SEQ's tones move it (GLIDE), SUB MUTE fades it out and back (sub_drone).
- [x] **Segments are confusing and hard to adjust**: on SEGMENT a step key cuts (a segment starts there) or joins (where
      one starts already); B0-B5 pick A-F, B7 EVEN spreads them; one layer: REPEAT, ORDER (FWD / REV / P-P / RND), SKIP,
      LENGTH (the ones after keep theirs). A new LEN keeps their proportions. A new project has 4 x 4, once forward each:
      it plays as one of 16 (segment_edit).

### More feedback (2026-10-30, evening)

- [x] **UNDO / REDO**: the key toggles: UNDO, then REDO, back to UNDO when an edit leaves nothing to redo; its label says
      which it will do. Done: REDO on the key after an UNDO; an edit then leaves nothing to redo (the key dims until
      the next roll); an edit after a roll keeps UNDO (undo_redo).
- [x] **Reverb crackles in the highs.** Found: the reverb runs at half rate, and went in by averaging two samples and out
      by linear interpolation: a 15 kHz partial (hats, CRUSH, noise, distortion) reached it only 6.8 dB down, folded
      to an inharmonic ~7 kHz the tone filter cannot take out, and its output imaged above 11 kHz. Now a 31-tap
      half-band filter each way: 64.9 dB down, and the return above 16 kHz -62 dB (was -59, -23 before the tone
      filter). No clipping in the network even with the drums and distortion full. To confirm by ear.
- [x] **EVOLVE longer than 8 steps**: the page shows 8 lanes, windowed on the selected step, so the playing one goes
      out of sight. Show the whole register (up to 32), the one playing always in view. Done: a lane a step across the
      width (7 px each at 32), the playing one framed white, step numbers every fourth where the lanes are narrow.
- [x] **Delay: LO CUT and HI CUT** on its return, to shape it (ask: "pre dist"). Done: DELAY is WET, FDBK, LO CUT
      (12 dB an octave, 20 Hz .. 2 kHz, on the return and in the feedback, so each repeat is thinner; OFF by default),
      HI CUT (the HTML's TONE); LEVEL moved to DELAY CONFIG, D.LEVEL to RETURNS. PRE-DIST (FX's B0, off by
      default): the delay before the distortion, so its filtered echoes are driven too.
- [x] **The black keys' strip**: use the whole width, each label over its key, so it is plain which key does what.
      Done: eleven cells across the width in the keys' order, the keyboard's groups apart, a free key a short dim cell,
      the room left shared out; where there is no room for frames (HOME, SEGMENT, DRUMS), plain tinted cells a pixel
      apart; on = filled.
- [x] **RANDOMIZE WAVE per step**: with WAVE in the mask a roll gives each step its own wave (never OFF).
      STEP's NOTE layer shows and sets it (K4 WAVE; DECISIONS.md "RANDOM: WAVE per step").
- [x] **The bass sequencer: 16 steps** instead of 5-SEQ: length 1-16, per step tone, octave, glide and more; its own
      clock, not stopped by the main sequence's skipped or held steps unless asked to follow them. BASS SEQ on the SUB
      page (DECISIONS.md "BASS SEQ").
- [x] **More delay times**: DIV is now 16T, 16N, 8T, 8N, 4T, 8D, 4N, 4D, 2N (shortest first; the stored numbers keep
      the HTML's four).
- [x] **A MUSICAL randomizer**: as now, and a setting to roll musically instead of at random (rhythmic, in phrase),
      so fewer rolls are needed before tweaking. INT's fourth step, MUSICAL (DECISIONS.md "RANDOM: MUSICAL").
- [x] **More parameters for the bass synth**, if there are any under the hood: RES, ENV, E.DEC and ACCENT (SUB's
      FILTER layer).
- [x] **A simple 16-step drum machine**: minimal, classic voices, "Aphex Twin meets Richard Divine": the sonic
      differences come from per-step modulation and the randomizer. Its own clock as the bass's.
      Done (DECISIONS.md "Drums"): DRUMS after SUB and CHORD on BASS; KICK, SNARE, HAT, GLITCH; per step PITCH, DECAY,
      CRUSH, RATCH and accent; CHANCE, SWING, ROLL, FEED (RNDMZR rolls them too); a step every pulse, or with FOLLOW
      the sequence's steps (drum_machine). Since then: MIDI out for the drums (GM notes on channel 10) and the LFO,
      DOT and EVOLVE routes to them (D.TUNE, D.DECAY, D.CRUSH, D.DRIVE; drum_routes).

## Phase 0: clean ground (done in this repo)

- [x] Stop WP-E3 (Reverb V3). It tuned towards a target the HTML never had.
- [x] Plain source on a Dinghy fork, no base64/xz layers or build-time patch scripts.
- [x] Mello host tests and Dinghy host mode run with `make test` / `make host`, on Linux and macOS.
- [x] clang-format, with compiled code proven unchanged.
- [x] One CI workflow through `zvenson/fm1-build`.
- [x] First target build from this tree, on a Mac with Colima: `./build.sh --release 0.1-dev` gives a package
      byte-identical to the A.1 package (SHA-256 86a4dbec…b813), identity FM-1_970, budgets pass.
- [x] Carry over the checks that only the old `ci/build_target.sh` ran: the RAM/pool budget report
      (`inspect_target_build.py`) and the 80/100 MHz emulator smokes. 2026-11-03 (F23): the budgets are
      tools/build.py's (every build); the smokes are tools/emu_smoke.sh on fm1-emu (`make emu`), run by hand; in CI
      once the shared workflow has fm1-emu.

## Phase 1: safe on hardware

Each fix has a regression test in `tests/mello/` that failed before it; `make test` and `make sanitize` pass.

- [x] P0: ladder filter and LFO->AMP `q15mul` overflow latched -21903 DC (`audio_overflow_regression`).
- [x] P1: reverb DC kept the tail guard armed, so autosave, SAVE and sample upload never ran
      (`audio_silence_regression`).
- [x] P1: step, sound and FX edits were never marked dirty; storage now detects any change itself
      (`storage_autosave_regression`).
- [x] P1: a firmware rollback could erase the newer firmware's project (`storage_rollback_regression`).
- [x] P1: Chord Machine settings were not saved; new section SEC_CHORD (`storage_chord_regression`).
- [x] P1: sample decoding in the audio callback was unbounded; now at most 20 blocks per call
      (`sample_decode_regression`).
- [ ] First install on a real FM-1: [docs/mello/FIRST_FLASH.md](docs/mello/FIRST_FLASH.md).
- Left for later (P2 in the review): MIDI CC113 on channel 16 can clear a sample slot; every save erases 10 sectors
  (0.5–4 s main-loop stall); the screen does not say when saving is off after a rollback. All three done 2026-11-03
  (F22, DECISIONS "A save without a stall, a clear on purpose").

## Phase 2: sound = the HTML

The reference is in place: `make reference` renders `reference/skurkymello.html`'s chain with Tone.Offline
(tools/tone-ref, Tone 14.9.17), `make parity` holds the C engine against it (tests/golden/parity.json).

- [x] Main filter: two biquads, Q in dB (tone on the filter stimuli 4.5-11.7 -> 0.2-1.5 dB)
- [x] Tone envelopes for the lead (exponential decay/release, shared with the sub)
- [x] Always-on waveshaper and the HTML's gain staging (level +10..14 dB -> within +-1.3 dB)
- [x] Follower sub: level squared, no glide
- [x] Reverb: Tone.Reverb's RT60, flat loop, x1.05 return (RT60 6.0 -> 2.3 s vs the HTML's 2.4)
- [x] FX tone filters -24 dB/oct; rounded biquads (no DC limit cycle)
- [x] Transport lookahead (0/107 late notes vs 107/107)
- [x] PolyBLEP saw/square/pulse, interpolated sine
- [x] Reverb: slow delay modulation on the FDN lines, allpass-interpolated (per-note level spread 2.5-3.0 -> 1.6-1.8 dB,
      Tone.Reverb 1.5-1.7; neighbouring notes jumped up to 12.7 dB, now 6.1)
- [x] Distortion gain compensation across AMT (a departure from the HTML: docs/mello/DECISIONS.md)
- [x] Audio LFO as the HTML: PITCH +-(80 + 620 depth) cents, FILTER linear in Hz, AMP on the whole mix, PWM symmetric;
      AMP and PWM swing around the base, as applyLfoRouting's comments intend (DECISIONS.md)
- [x] Tone's pulse width: duty (1 + width) / 2
- [x] Portamento as a straight line in pitch; overlapping notes play legato (Tone cancels the pending release)
- [x] Knob changes ramp as the HTML's rampTo (cutoff, levels, sends, feedback; delay time read between samples)
- [x] Limiter as Tone.Limiter(-1) instead of a hard clip at -1 dBFS
- [x] Sub filter Q 0.8 in dB; sample envelopes with Tone's decay/release curves
- [x] Saw and square at Web Audio's normalized level (-1.43 dB): this was most of the "aliasing at res 0.5"
- make parity (16 stimuli): level -0.2..0.0 dB on most, tone 0.2-2.0 dB; by design drive_dry/drive_high sit ~10 dB
  under the HTML (gain compensation). Left: lfo_pwm 4.8 dB (Tone's pulse is not band-limited and aliases),
  reverb_click 5.3 dB (the tail's low end, and a ~1 LSB floor the float HTML does not have), lead_pluck -0.7 dB level.
- CPU (fm1-emu, default pattern, 1.5 s): 68.0 M ISR instructions/s, 27.9% of the chip (0.2-p1: 58.0). The main loop
  sleeps between interrupts, so the web emulator skips ~56% of the cycles at 240 MHz.
- Not done: the chord layer's envelope (the chord is not in the HTML: nothing to match).
- Note: the output is as quiet as the HTML (about -10 dB RMS vs 0.2-p1). Raise MASTER, or decide on an outer gain as a
  product choice. Decided 2026-11-03 (F20): +11 dB at the output, DECISIONS "The output level".

## Phase 3: feel = the HTML

PERFORM HOME (docs/review-2026-10/02_ux.md §5): white keys toggle steps, K1–K4 fixed to CUTOFF/DECAY/SPACE/DRIVE,
black keys for RANDOM/UNDO/MUTATE/FILL..., EDIT makes the keys a playable keyboard, REC records steps. At most two
levels; honest help texts; autosave everything.

The instrument is an iceberg (2026-10-29): it must be very easy to make something good and cool from HOME, and possible
to dig deeper, but never impossible or unintuitive to find your way. Today there are many parameters on many pages,
it is hard to find things, and at times hard to see on screen what you are adjusting.
The layout is [docs/mello/UI_ICEBERG.md](docs/mello/UI_ICEBERG.md) (approved 2026-10-29); the look follows screenshots
of the HTML (`tools/tone-ref/shoot.mjs`).
- [x] The readout: what a knob moves, its value and where you are, large for 1.2 s; full names and music units.
- [x] DOT matrix: its read position moves on screen again (DOT was redrawn on edits only).
- [x] PERFORM HOME: K1-K4 = CUTOFF / DECAY / SPACE / DRIVE; hold a step + turn edits it, a tap mutes it; step LEDs
      with the playhead; SELECT / ALGORITHM / PRESETS = TEMPO / RANDOM intensity / PATTERN.
- [x] The black-key strip in the keyboard's groups: RND, UNDO (redo), MUT, transpose -/+, MASK, CLR2 (undoable).
- [x] Page buttons open the first layer and step layers on re-press; MOD = LFO / DOT / EVOLVE; SAMPLE under GLO.
- [x] Switches by direction (no flip per detent), acceleration, the HTML's colours and dark-green ground, the key in
      the header, SAVE short = save / held = SLOTS, SAVED / UNSAVED / SAVE OFF on the status line, true help texts.
- [x] KEYS (EDIT): the keys play the lead (stopped), set the root (playing), step-record (REC).
- [x] The HTML's visual expression: text on its real background (no black boxes), HOME's steps as the HTML's lanes
      (gradient bars, note letters, the playing step brighter), SOUND / MOD LFO / FX / GLOBAL as the HTML's synth panel
      (spaced titles, label/value rows, green ring sliders, pills), rounded frames everywhere, the readout as a panel.
- [x] The same treatment for STEP, SEGMENT, LOOP, SLOT SEQ, SLOTS, SUB, CHORD and SAMPLE: a panel with a spaced
      title and the layer, the page's picture (strip, segments, slot cards, 5-SEQ, chord, sample) with pills, and
      K1-K4 two by two under it (sliders where a value has a range); sub, chord and sample times in ms.
- [x] The performance keys on HOME: FILL, SUB MUTE, REVERSE, REPEAT (+ white key = length), RESTART; REVERSE and
      REPEAT keep time; RNDMZR moved to the last black key on every page (DECISIONS.md "Performance keys").
- [ ] Note names in HOME's step bars as the HTML's lanes; the remaining pages' bodies in music units.
      The first half is done (checked 2026-10-31): HOME's bars carry the note's letter and a dot for a sharp, as the
      HTML's lanes (NOTE_NAMES, no octave). Still open: a page-by-page pass for music units.
- [x] Randomizer "skyline": its length and bar width follow the sequence length.
- [x] A splash screen with the SKURKYMELLO wordmark (it left the header): at boot, while storage and the samples
      load, for 1.5 s at least (mello_ui_draw_splash; ui_splash).

## Phase 5: deeper sound and modulation (2026-10-29 wishlist)

Beyond the HTML: decide each one in docs/mello/DECISIONS.md, keep the defaults sounding as now, and keep the surface
simple (Phase 3's iceberg).
- [x] Synth: optional "grit", inspired by the Access Virus: noise mixed in, noise FM of the pitch, unison voices with
      detune. The default stays a plain saw, as now. SOUND / GRIT; NOISE, NOISE FM and DETUNE are LFO targets
      (DECISIONS.md "Grit"). DOT and EVOLVE reach the grit too (below).
- [x] More of the Virus (DECISIONS.md "Virus layer"): OSC 2 with hard sync and FM, SAT into the filter, filter modes
      LP / HP / BP / NOTCH, a MOD envelope (cutoff, pitch, OSC 2, FM, noise, res); the LFO reaches RES, OSC 2, FM, SAT.
- [x] DOT and EVOLVE to the sound (DECISIONS.md "DOT and EVOLVE routes"): DOT's MOD 1 / MOD 2 lanes with TARGET and
      an AR / ASR SHAPE, DOT's own EVOLVE, EVOLVE's SOUND routes; evolution waits for the loop's one.
- [x] Modulation: generally more parameters as modulation targets. Done: the LFO's 11, the MOD envelope's 6, DOT's
      and EVOLVE's 11; velocity and key tracking (SOUND / TRACKING, DECISIONS.md "Velocity and key tracking").
- [x] Randomizer: route to several destinations at once, and an invert option per route, so one parameter mirrors
      another inverted.
      Done as links to the pitch, + or - per target (RANDOM / LINKS; DECISIONS.md "Randomizer links").
- [x] DOT orders: P-PONG, SPIRAL, DIAG, BOUNCE, WALK, and REV for any of them (DECISIONS.md "DOT orders").
- [x] Chord mode: unusable as it is. Redesign it, both the sound and how it is played, so it is usable and makes
      musical sense (see DECISIONS.md "Harmonic layer" for the earlier candidates).
      Done, the sound and the sight (DECISIONS.md "The chord voice"): ADSR per voice, a resonant filter with its own
      envelope, a Juno-style stereo chorus, SPACE, LINK to HOME's CUTOFF, voice leading (VLEAD), STRUM; the chain as
      chord names, the voices lit as they sound, PATTERN's playhead, the chord on HOME (chord_voice).
      Then the playing (DECISIONS.md "The chord chain"): MOTION's NEXT moves the chain by TRIG (as before), STEPS
      (HOLD in sixteenths, on its own clock) or SEG (chord k for segment k); B1 SUB puts the sub on the chord's root
      (chord_chain).

## Phase 4: validate, then grow

`docs/mello/HARDWARE_VALIDATION_CHECKLIST.md` on a unit. Dinghy 0.5's FM-1 parts are in since 2026-11-08
(docs/mello/DINGHY_0_4.md; later, as needed: `LCD_IDLE`, the OTA and loader host tests). Then: Undo Last Random, new engines. The package identity is `FM-1_987` since 0.5-f98 (970 was in zp12's range on the Firmware Hub:
docs/mello/PRODUCT_IDENTITY.md); re-check it there before each tagged release.
