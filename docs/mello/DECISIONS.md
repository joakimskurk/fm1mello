# DECISIONS

## Product and scope decisions

### Randomizer is core

The randomizer is a central creative function, not a secondary utility. Architecture, UI and testing decisions must preserve its ability to generate inspiring musical starting points.

### Step 4 intensity semantics

Use three musical depth modes:

- `LOW`: conservative changes around current material.
- `MED`: current/default behavior as closely as practical.
- `HIGH`: broader structural and timbral movement while staying useful.

Intensity is not a global probability knob. It changes target-specific mutation ranges/depth.

### MED is the compatibility anchor

Where practical, preserve the original randomizer code path and RNG consumption order for `MED`. If exact parity is impossible, document the difference explicitly and prove that the creative range has not been weakened.

### Target mask is independent

Changing intensity must never silently enable, disable, add or remove random targets. `WAVE` remains a standalone independent target.

### Functionality preservation

Do not remove working musical functionality merely to simplify the interface. Prefer reorganizing related functions under a coherent interaction grammar. Removal/default-hidden/compile-out decisions require explicit product-owner approval.

### User audition can reopen technical acceptance

A technically green feature is not product-complete if hands-on audition exposes a meaningful musical or interaction defect. Keep measurements/regressions, but reopen product acceptance when necessary.

This rule currently applies to Reverb V2: its technical baseline is preserved, but perceptual product acceptance is reopened because metallic/ring-mod-like character remains audible.

## Locked decisions from the 2026-10-25 product workshop

The product owner approved all workshop recommendations on 2026-10-25. The following are now requirements, not proposals. The WP-D default below was subsequently revised by the product owner on 2026-10-28 and supersedes the workshop's original `1 BAR` default.

### Main-sequence timing

- Main sequence uses a bar-locked musical default.
- Default is **`2 BAR`**, meaning reset after two 4/4 bars.
- Explicit choices are `1 / 2 / 4 / 8 / 16 BAR / FREE`.
- A BAR choice is a musical duration, not a fixed raw processed-pulse count; changing sequence pulse division must not change the selected number of bars.
- `FREE` remains an explicit option for natural/polymetric sequence length.
- Main-sequence bar reset is distinct from Loop Cycle `SYNC / FREE`, Slot/Chain hold length and external MIDI/transport sync.

### REC and EDIT

- `REC` is reserved for actual recording/capture semantics.
- REC must not be the generic page-specific action button for REROLL, TAP, RESET or CLEAR.
- `EDIT` is reserved for edit focus/state/lock semantics.
- EDIT must not be a hidden modifier for unrelated or destructive actions.
- Page-specific actions move to explicit visible contextual actions.

### Black-key contextual action rail

The black keyboard keys will be prototyped and then standardized as a contextual action rail where useful.

Rules:

- every active black-key action is visible on screen;
- prefer stable verb placement across pages;
- destructive actions are visually distinct and require suitable hold/confirmation behavior;
- manual note-entry modes keep musical black-key behavior when required;
- do not consume a black key unless the page has a useful contextual action for it.

### Modulation family

- LFO and DOT are grouped conceptually under `MOD`.
- LFO remains a continuous cyclic modulation source.
- DOT remains a discrete matrix modulation source.
- Turing belongs to the broader generative/modulation family while retaining its evolving-register identity.
- Grouping must not flatten these into one algorithm or hide their different time models.

### Rotary mapping single source of truth

R1-R4 labels and actual rotary handlers must not be separately maintained mappings that can drift. Wherever practical, display label, formatter, legal range, acceleration and handler come from the same page/layer mapping definition.

### Reverb V3 is a defining Mello quality gate

Reverb is a defining part of Mello, not a utility effect. Reverb V2 measurements remain regression evidence, but Reverb V3 must pass perceptual listening criteria in addition to objective DSP tests.

Reverb V3 is not accepted merely for being stable, dense, decorrelated or efficient. It must be clearly preferred to V2 on representative Mello material and remove the metallic/ring-mod-like pitched tail that reopened V2. Persistent metallic pitch, obvious comb repetition/flutter, grainy sparse echoes, uncontrolled LF buildup, brittle HF hang, live-edit zipper/clicks or detached dry/wet integration are hard rejects.

The controlled A/B protocol and detailed criteria in `docs/WP_E_AUDIO_AUDIT.md` are authoritative for WP-E3. Objective metrics are guardrails; a failed listening result cannot be overruled by green numbers.

### Distortion range

Distortion gains an intentionally extreme upper range. The lower range must remain controllable, and gain compensation/headroom must prevent the feature from becoming only a loudness increase.

### Ratchet parity

Ratchet audibility is treated first as a parity/timing/envelope-retrigger task. The original HTML behavior, with envelope retrigger for every sub-trigger, is the reference before any musical redesign.

### Synth evolution

- Preserve the current engine as first-class `ANALOG` mode.
- Add a curated, immediate `FM` mode after stabilization gates are green.
- Do not expose generic operator complexity unless it proves musically useful on FM-1.
- Add `SOUND` as an independent randomizer target.
- Add per-step timbre locks/modulation after reliability/control/audio stabilization.
- Per-step timbre must be realtime-safe and must not allocate or rebuild audio objects on each step.

### Harmonic layer

Current Chord Machine remains regression-protected as a prototype until a successor wins by audition.

First prototypes to build and compare:

1. scale-aware `HARMONY` derived from lead/sub/key context;
2. soft filtered `PAD`.

Then compare as needed:

- `SUB HARMONY`;
- `CHORD V2` with filter/envelope/voicing;
- default-hidden/compile-out if no concept earns its space.

### Splash screen

A splash/boot identity screen is required before final product-polish acceptance.

## Deliberate departures from the HTML's sound

- **Distortion gain compensation (2026-10-29).** The HTML's Tone.Distortion gets louder as AMT goes up: a -8 dBFS
  sine ~11 dB at AMT 100, quiet tails up to ~16 dB, and its -1 dB limiter barely touches that. The FM-1 scales the
  distortion curve so the -8 dBFS reference sine keeps its AMT 0 mean level at every AMT
  (`build_main_dist_curve`, `MAIN_DIST_MAKEUP_REF`): AMT changes the character, LEVEL changes the loudness. So
  `drive_dry` in `make parity` is ~9 dB below the HTML by design; its tone still matches.

- **Audio LFO on AMP and PWM swings around the base (2026-10-29).** In the HTML, Tone's `connectSignal` sets
  `mix.gain` and the pulse `width` to 0 before the LFO drives them, so AMP swings the gain around 0 (silent at depth
  0, the polarity flipping every half cycle) and PWM swings the width around 0 (a square), not around 0.58 and the
  set width as `applyLfoRouting`'s comments intend. The FM-1 does what the comments say; the reference renderer
  (tools/tone-ref/chain.js) does the same, so `make parity` measures against the intent.

## Beyond the HTML (Phase 5)

- **Grit (2026-10-30).** The lead gets optional grit, after the Access Virus: noise, noise FM and unison. The HTML has
  none of it; all of it is off by default, and then the lead is sample for sample the HTML's plain saw
  (`audio_grit_smoke`, `make parity` unchanged). SOUND / GRIT:
  - **NOISE**: white noise mixed with the oscillator before the filter, so cutoff and resonance shape it, through a
    low cut (two one-pole highpasses at ~450 Hz, 12 dB an octave) so it stays out of the low register. Linear; at
    100% about half the saw's RMS (-9 dB). History: first squared and at most the saw (35% inaudible behind the
    default cutoff), then linear to 1.7x the saw (too much from 20-30%), now the latter's 30% at full.
  - **NOISE FM**: lowpassed noise (~900 Hz) moves the oscillators' frequency, through zero (the Virus's FM source
    "noise"), by up to ~70 Hz RMS at full: an absolute deviation, so that a bass note gets as rough as a high one;
    squared. History: +-100% of the note's frequency (inaudible on bass), then ~3 kHz RMS (usable only up to 15%),
    now that 15% at full.
  - **UNISON** 1-4 oscillators, **DETUNE** spreads them up to +-60 cents (squared). The level is 1/sqrt(n), so more
    voices are wider, not louder. The extra oscillators run free from spread phases (never a flanged attack). Mono:
    the FM-1's lead path is mono up to the reverb.
  - All three are LFO targets (NOISE, NOISE FM, DETUNE), swinging around the knob's value as PWM does.
  - Saved in their own section (SEC_GRIT, only when some sound has grit), for the working sound and each slot; an
    older build skips it and plays a plain saw.
- **Virus layer (2026-10-30).** More from the Access Virus, for those who turn far enough; all off by default, then the
  lead is the HTML's (`audio_virus_smoke`, `make parity` unchanged). SOUND's layers are OSC / FILTER, OSC 2,
  CHARACTER, GRIT, MOD ENV, then the HTML's AMP ENVELOPE, FOLLOWER SUB and LEVEL.
  - **OSC 2**: WAVE, SEMI (+-24), FINE (+-50 cents, 7 by default so it thickens when mixed in) and MIX (0 = OSC 1
    only, 100% = OSC 2 only). MIX 0 is "off"; there is no OFF wave. One oscillator, not unison.
  - **CHARACTER**: SYNC (OSC 2 restarts with OSC 1's cycle, at the matching fraction of its own), FM (OSC 1 modulates
    OSC 2's frequency, linear through zero, up to 4x; squared knob), SAT (soft clipping into the filter, up to +24 dB
    of drive, squared knob, level kept within ~2 dB), FILTER LP / HP / BP / NOTCH. Turning SYNC or FM up with OSC 2's
    MIX at 0 brings OSC 2 in at 50%: otherwise they would do nothing audible.
  - The filter modes share the lowpass table's poles (cutoff and resonance as the HTML's) and change only the zeros.
    BP is 0 dB at the cutoff, so it is quiet below a high cutoff, as on the Virus.
  - **MOD ENV**: a second envelope, restarted with each note: AMT (-100..+100%), ATK (0-2 s, linear), DEC (5 ms-5 s,
    to -60 dB), TARGET CUTOFF (full range) / PITCH (+-24 st) / OSC 2 (+-48 st: the sync sweep) / FM / NOISE / RES.
  - The LFO also reaches RES, OSC 2 (+-12 st), FM and SAT.
  - Saved with the grit in SEC_GRIT, version 2 (26 bytes an entry); version 1 entries are still read.
- **DOT and EVOLVE routes (2026-10-30).** DOT and EVOLVE reach the sound's new parameters, both can keep a pattern
  moving by itself, and both change only at the loop's one (asked for: "in sync with the one after the sequence").
  - **DOT's MOD lanes.** The HTML's FILTER matrix is MOD 1; MOD 2 is new (a fifth matrix: DOT's tabs ACC, MOD 1,
    MOD 2, RATCH, SUB). A MOD lane's amount is its DEPTH, in permille of its target's range: 24% (240) by default,
    the HTML's filter dot at 100%. Each lane has a SHAPE layer (SELECT after the lane): TARGET (cutoff, res, decay,
    pitch +-12 st, OSC 2 +-24 st, FM, noise, noise FM, sat, detune, PWM), ATK, REL and HOLD: HIT (each lit cell rises
    in ATK, then falls in REL: AR) or GATE (lit cells in a row hold, an unlit one releases: ASR). Defaults: MOD 1 on
    CUTOFF, MOD 2 on NOISE, 20 ms / 140 ms HIT: the HTML's filter dot. Departures: a hit starts from where the lane
    is, not from 0, and an unlit pulse no longer snaps the lane to 0 (both clicked); a lit cell shapes the sound
    whether or not a note plays on that pulse.
  - **DOT's EVOLVE** (K4, per matrix; FOLLOW moved to a black key, FLW): at the loop's one each lit cell moves to a
    free neighbouring cell with a chance of EVOLVE / 3, so a pattern drifts without thinning out or filling up.
  - **EVOLVE's timing.** The HTML mutates its registers on every pulse. Now, by default (black key LOOP, lit), the
    same amount of mutation, one per pulse of the loop, happens at the loop's one: the loop plays as it is, and the
    next one is a variation. LOOP off is the HTML's.
  - **EVOLVE -> sound.** A fourth layer, SOUND: two routes, DEST A / B (any of the MOD targets) and DEPTH A / B
    (+-100%): the register value at each pulse, held, as the HTML's FILTER route does.
  - The loop is the master length (`loop_pulse_length`), 2 bars by default.
  - Saved in SEC_MOD (40 bytes a working pattern or slot, only when it differs from the defaults). MOD 1's amount
    stays in SEC_WORKING / SEC_SLOTS with the HTML's meaning (1000 = depth 240); SEC_MOD carries the exact depth.

## The reverb's way in and out (2026-10-30)

Feedback: "the reverb crackles in the highs". The network runs at fs / 2; it was fed the average of two samples and
its output linearly interpolated. The average lets most of 11-22 kHz through (a 15 kHz partial only 6.8 dB down),
folded below 11 kHz as inharmonic tones the reverb's tone filter cannot remove; the hats, CRUSH, the noise and the
distortion are full of it. Now a 31-tap half-band filter (Kaiser 7.5; flat to 8 kHz within 0.03 dB, -48 dB from
14 kHz) on the way in and on the way out (polyphase: 17 multiplies a sample in all). A 15 kHz partial now reaches the
network 64.9 dB down. Parity moves a little both ways (HOT FX level 0.0 dB from -0.4; REVERB CLICK's low band +19.3 dB
from +17.6, its tone 6.5 from 6.1, RT60 2.86 s from 2.88 against the HTML's 2.69); tests/golden/parity.json updated.

## Drums (2026-10-30)

A small drum machine, the FM-1's own (the HTML has none): "minimal, classic, Aphex Twin meets Richard Divine; the
sonic differences come from modulation and the randomizer". Four synthesized voices on a 16-step pattern.

- Voices, each with TUNE, DECAY, TONE, LEVEL: KICK (a sine falling from four times its pitch in ~25 ms; TONE drive),
  SNARE (two body tones and high-passed noise; TONE the snap), HAT (noise and two ring-modulated squares, high-passed;
  TONE noise .. metal, DECAY closed .. open), GLITCH (FM at an inharmonic ratio, its index falling fast; TONE the ratio).
- Per step, per voice: the hit, an accent (ACC), and locks: PITCH +-24, DECAY (up to 4x shorter or longer), CRUSH
  (sample and hold up to 16x and up to 11 bits dropped, on top of the voice's CRUSH), RATCH 1..4 (the later hits of a
  roll softer).
- Per voice CHANCE; for the kit LENGTH, SWING (the odd steps up to half a step late), SPACE (its send), LEVEL.
- The clock: a step every engine pulse, whatever the sequence skips, holds or REVERSE / REPEAT play; FOLLOW steps with
  the sequence's steps instead. It starts on the one at START.
- Rolls: ROLL (B6) rolls the drums as much as ROLL says: each step's hits by voice (the kick likely on the one and the
  third beat, the snare on the backbeat), accents and locks; the kick always on the one. FEED (B7): RNDMZR rolls them
  with the pattern. Both are undone by UNDO. They draw from their own random stream, so the other rolls stay as they
  were.
- The page (BASS: SUB, CHORD, DRUMS): four rows in the voices' colours (coral, gold, cyan, purple), the picked one lit,
  its picked step framed, accents bright, rolls as dots, locks marked, the playing step's column framed; the white keys
  are the steps (a key toggles the picked voice's hit there and picks the step), B0-B3 pick the voice, B4 ON, B5 ACC.
  Layers: VOICE, STEP (the picked step's locks), VARY (CHANCE, CRUSH, SWING, ROLL), KIT (LENGTH, FOLLOW, SPACE, LEVEL).
- The sound: past the lead's filter and distortion, a little over the lead at LEVEL 70%. Cost: up to about 20% more
  audio render with all four voices on every step (about 5% of the chip). Since the redesign below, up to 31%.
- The default beat (feedback: "that one sounded very good"): a full ROLL of the first kit with SWING 30% and CRUSH 40%,
  kept as it came out; GLITCH has no hits in it. The drums are off until ON.
- The kick tightened (2026-10-31: "it eats the bass's room, a long release and pitch changes; more percussive than
  tonal"). The default beat had ten kicks a bar, each ringing ~580 ms (one step at 120 BPM is 125 ms; a lock made one
  1.7 s). Its steps' PITCH moved it -4..+4 semitones, outside the key, against the sub. Now the beat has six kicks
  (steps 1, 5, 7, 12, 13, 15). DECAY is ~190 ms, the drive is halved, and the pitch falls in ~25 ms, not ~40. No
  step's PITCH or DECAY makes the kick longer or retunes it. ROLL keeps it so: it never rolls the kick's PITCH, never
  rolls a DECAY longer than the voice's, and lays a little fewer kicks (22%, not 28%). With a MUSICAL roll over it, the
  mix has 7.5 dB less at 30-90 Hz and 4 dB less at 90-250 Hz, and the same above.
- The voices redesigned (2026-10-31: "the drums should sit more; now they sound very 8-bit and flat"). The 8-bit
  came from CRUSH at 40% on every voice and on many steps, from sines read from the 256-point table without
  interpolation, and from snare and hat noise open to 22 kHz. The flatness came from a kick with no attack, one level
  for every part of a voice, and everything in mono. Now:
  - KICK: an interpolated sine whose pitch falls twice, a click from 7x in ~6 ms and a body from 1.7x in ~60 ms. Its
    level is held up to 12 ms before it falls, which gives the punch. A short burst of noise above ~2 kHz rides on the
    click.
  - SNARE: a body sine falling from 1.5x in ~25 ms, with a mode at 1.59x. The noise is band-passed (~900 Hz up; TONE
    sets 4-10 kHz down) and twice as loud for its first ~25 ms (the snap).
  - HAT: six square waves at the TR-808's ratios, summed and band-passed (two high-passes ~5 kHz, a low-pass ~10 kHz).
    TONE goes from noise to metal.
  - GLITCH: as it was.
  - Kick and snare share a soft cubic saturation (x - x^3/3 on 1.5x), so their peaks lean on each other. The hat sits a
    little right and the glitch a little left.
  - CRUSH is 0 on every voice and step of the default beat. It stays as an effect.
  At the default kit a hit is within 1 dB of its old level (the kick +1.9 dB RMS from its hold). Cost: up to +31% audio
  render with all four voices ringing all the time, against +16%, so about 4% more of the chip. The kick's click and
  the snare's body stop computing once they are down 60 dB.
- The default beat is BROKEN (2026-10-31, chosen from five: rolled, electro, broken, halftime, techno). It has a
  syncopated kick (steps 1, 4, 8, 11, 14), a snare on the backbeat with a ghost at step 10, sixteenths of hat with gaps
  and a roll of four at step 16, and three glitches that jump in pitch. It is straight: SWING 0, because the sequence
  has no swing. At 200, the drums' odd steps came 10% of a step late (12.5 ms at 120 BPM, 19 ms at 80), and a lead or
  sub note on the same odd step flammed against them. A MUSICAL roll plays about a third of its odd steps.
- SWING is global (2026-10-31, "let's try"). It is the same control, on the drums' VARY layer, but it now moves
  everything an odd sixteenth plays: the lead, the sub, the chords, the samples and the drums all come equally late,
  so nothing flams. It works on the engine's pulse grid. Everything a pulse queues is shifted together
  (`queue_push`), so a note keeps its length, and a NOTE_OFF that lands in the next pulse is still its own note's
  (`mello_audio` releases only on a note's own OFF). The loop's wrap and the slots' changes stay on the grid. At 0 it
  renders sample for sample as before (the HTML has no swing). tests/mello/swing_global.c checks it.
- The glitch kit (2026-10-31: "the drum design sounds very 16-bit FM; I want something modern and glitchy: Richard
  Devine, Aphex Twin, glitch music"). The voices were classic synthesized drums: a sine kick, a snare of sines and
  noise, an 808 hat and an FM glitch. That is how a 16-bit console makes drums. Glitch music builds them from other
  things: noise through resonant filters that sweep, micro-sounds and clicks, the music itself cut into loops, rolls
  that rise, every hit somewhere else. Now:
  - KICK: as before (a short punch, a two-stage pitch fall, a click).
  - SNARE: noise through a state-variable band-pass that sweeps down from 4x its TUNE (0.9-3 kHz) in ~18 ms, with a
    short falling body under it, driven. TONE goes from a broad crack (Q 0.7) to a resonant zap (Q 12). Its tail is
    gated: at -18 dB it falls four times as fast.
  - HAT: noise high-passed and ringing at 5-9 kHz (TUNE). TONE crosses it with a tick, a sine burst there gone in ~4 ms
    (the Ikeda click).
  - GLITCH: TONE picks the kind, in quarters, and the page names it. BLEEP is the old FM, its ratio x2-7 within the
    quarter. CHIRP is a sine falling from 8x in ~12 ms, ring-modulated. CRACKLE is noise held for longer and longer
    (digital rain). STUTTER loops the last 6-46 ms (TUNE) of the music and the drums. It is the default: the drums cut
    up the sequence itself. PITCH shortens the loop.
  - The hat and the glitch scatter: each hit lands up to 60% to either side. Kick and snare stay in the middle,
    through the glue.
  - A roll (RATCH) rises 2 semitones a hit and tightens 15 DECAY a hit, as drill'n'bass rolls do. The kick's rolls
    don't rise.
  The drums now render every sample while ON (STUTTER keeps listening, a 2048-sample memory, 4 KB). Cost: +36% audio
  render with all voices ringing all the time, against +32% for the kit before.
- DIST and FEED+ (2026-10-31: "some optional dist on this would be good, and RNDMZR playing into the parameters").
  - DIST: a fifth layer with DRIVE and FOLD on the whole kit, after the glue. DRIVE is up to 8x into a soft clip.
    FOLD adds up to 4x more and crosses it with a fold, where the wave turns back past full scale (a triangle, worked
    out without a loop). Both are 0 by default: off, and nothing computed. The level comes down as the drive rises,
    but the tails come up, as in any distortion: at 40% the kit is ~6 dB louder (RMS) and the mix with the default
    lead ~4 dB (MIX's PERC takes it back). They are saved in SEC_DRUMS's spare word, in percent, so the version stays 1
    and older files read as 0.
  - FEED+: B7 now goes OFF, FEED (RNDMZR rolls the pattern), FEED+ (and the sound), OFF. FEED+ shows as "FED+",
    because the strip has no room for one more letter. With FEED+, a roll (ROLL's or RNDMZR's) also draws each voice's
    TUNE, DECAY and TONE, each with ROLL's chance, within what suits the voice. The kick stays a kick: TUNE 25-60%,
    DECAY up to 25%, TONE up to 35%. GLITCH's TONE can pick any kind. FEED+ is in SEC_DRUMS's flags (bit 3).

## One thread through the UI (2026-10-31)

ROADMAP "Now: one thread, and room to run", C. The map of every page (docs/mello/UI_MAP.md, generated) showed the
same bevegelse meaning different things from page to page. The rules, decided 2026-10-31, and how far each is:

- **R5, one word per thing, fixed units** (done). The footer's and the panels' labels are full words: LENGTH,
  DECAY, ATTACK, SUSTAIN, RELEASE, ACCENT, MUTATE, ROTATE, INTENS, CHORDS (the chain's count; NEXT is how it moves).
  The filter envelope is the one abbreviation kept, F.ATK and F.DEC, since ATTACK and DECAY on the same page are the
  amp's. A layer is never named as an installing (SUB's TRIG layer is PLAY). Units: every 0..1000 level or amount
  reads in % (SUB, CHORD, SAMPLE and EVOLVE's depths were bare numbers); every time in ms, or s above a second (the
  drums' DECAY shows the time it is, per voice; MIDI's fixed length too); every CUT in Hz (the sub's 40 x 55^x, the
  chord's 60 x 107^x, as the lead's already was); pitch locks in ST; relative locks signed with their unit (+0%). An
  unused knob has no label and "-". tests/mello/ui_glossary.c renders every page and layer and holds this.
- **R2, the header says where you are** (done). The top line reads BUTTON > PAGE > LAYER: the printed panel button
  dim, the page in the section's colour, the layer bright ("ARP > DRUMS > KIT", "ENV > SOUND > GRIT"); a page named
  as its button shows once ("FX > DELAY"). HOME keeps its own line (segment, KEYS / REC, the chord sounding). The
  readout's "where" line is the same path. The layer's name left the body (ui_section's right side, the parameter
  panels' title line), so it stands in one place. The key ("C MINOR") moved from the header to the status line, with
  the step of the length (12/16, or "16 ST" stopped), the slot and the save state (SAVED / EDITED / NOSAVE). Layer
  names were shortened to fit 24 characters (OSC/FILT, AMP ENV, LFO, FOLLOWER, LEVEL, MAIN, PITCH, TRIM, SHAPE 1).
- **R1, the printed button is the section** (done). The FM-1's panel cannot be renamed, so the section is the button
  and pressing it again goes to the section's next page, from anywhere else to its first; ALGORITHM turns the same
  pages (it duplicated SELECT before), SELECT is the layer everywhere. The sections (UI_ICEBERG.md): SEQ (STEP,
  SEGMENT, LOOP CYCLE, SLOT SEQ), ENV (SOUND, SAMPLE: a sound source, not a global), LFO (LFO, DOT, EVOLVE: the LFO is
  a page of its own now, not a layer ENV steps over), FX (DISTORTION, DELAY, REVERB: the five layers in three pages,
  DELAY with SEND and CONFIG, REVERB with ROOM and RETURNS), ARP (CHORD first, since the arpeggiator is its modes,
  then BASS, then DRUMS), SEL (KEY / SCALE), GLO (MIX, GLOBAL). The SUB page is BASS, and so are MIX's fader and the
  keys that name it. No layer is hidden: CHORD's GRID and PATTERN are always there, their title says GRID OFF / PTN
  OFF when they are not in use, so SELECT's count is the same every time. OCT- / OCT+ stay what they were (the step
  bank on HOME and STEP, the keyboard's octave in KEYS): that is established on the panel and the proposal to make
  them the octave gave way to it.
- **R3, the black keys have fixed places** (done). On every page: B0 is ON for the page's part where there is one
  (BASS, CHORD, DRUMS, SAMPLE, EVOLVE, LOOP CYCLE, SLOT SEQ); B1-B4 are the page's own, in the order pick, toggles,
  actions; B5-B8 are the four performance keys, FILL, BASS MUTE, REVERSE and REPEAT, held, on every page (they were
  HOME's alone), drawn as one-letter cells in their own colours, F B < R, with the full name on the strip while held;
  B9 UNDO, B10 RNDMZR. The strip has room for about 13 letters of page labels beside these, so: HOME - + MUT RST
  CLR; SEGMENT EVEN A B C D (E and F by SEL + white key, R6); RANDOM NONE ALL CLR; DRUMS ON VOX (the next voice,
  in its colour) ACC ROLL, with FEED moved to a knob on VARY (where SWING was; SWING is GLOBAL's GROOVE); MIX LD BS
  CH DR. INIT (SOUND) and PRE-DIST (FX) moved from B0 to B1, since B0 is ON. MIX's fourth part is DRUMS, as the page.
- **R4 and R6, the white keys, SEL and EDIT** (done). A white key's tap toggles what sits on it and picks it: a step
  on or off (HOME, and now STEP too), a segment cut or joined (SEGMENT), a target (RANDOM), a cell (DOT), a bit
  (EVOLVE), a BASS SEQ step (BASS), the voice's hit (DRUMS). Where there is nothing to toggle it picks (LOOP, SLOT
  SEQ, SLOTS, CHORD, SAMPLE). **SEL held + a white key only picks**, on every page: a step without changing it, the
  segment the step is in (so E and F are reached again), a RANDOM target to EDIT. **EDIT is the page's edit mode**,
  one per page, with the EDIT LED lit while it is on: HOME, KEYS (the keyboard); STEP, the keys set the picked step's
  pitch (this was SEL + key); RANDOM, the amounts; EVOLVE, the lock; SAMPLE, per step. The strip says what the mode
  does ("EDIT: A KEY SETS THE PITCH"). Leaving a page ends its mode.

## The splash (2026-10-31)

The wordmark left the header for the key ("C MINOR"). It is now on a splash at boot: sixteen steps drawn as HOME
draws them, a phrase rising and falling in the four segments' colours, a line, SKURKYMELLO in the HTML's green (large),
and "FM-1" with the version under it. dinghy.c draws it first, before storage and the samples load, and keeps it up
for 1.5 s at least (not in host mode). tests/mello/ui_splash.c checks that it fits.

Its skyline plays (2026-11-06, asked for: "litt bevegelse i splash, kanskje i skyline"). While dinghy.c waits out
the 1.5 s, a playhead walks the sixteen steps, one every 90 ms (once over in 1.44 s). The step it hits jumps 12 px
with HOME's bright top line and a brighter body, and falls back over 320 ms (level^2: fast, then soft). A bar's look
is a function of the time alone. mello_ui_splash_frame redraws only the bars whose look changed since the last frame,
each column from the sky's top down, so nothing flickers and nothing is kept between frames. A frame goes out every
30 ms, three or four bars of 9 x 80 px, well under the panel's 12 MHz. On the device the storage and the samples load
first, behind the still splash, and the playing starts after them: a long load cuts the pass short, it does not
lengthen the boot. ui_splash.c checks that the frames draw inside the sky, that a hit jumps, and that frames 33 ms
apart end where one frame straight there does.

## The chord chain (2026-10-31)

ROADMAP: "HOLD in steps rather than triggers; chords that follow the segments; the sub on the chord's root".
- **NEXT** (MOTION's K4) decides how the chain moves on:
  - TRIG, as before: after HOLD triggers. A skipped step is no trigger, and a long step is one.
  - STEPS: after HOLD sixteenths on its own clock, whatever the sequence skips, holds or plays backwards. Turning
    STEPS on sets each chord's HOLD to 16 (a bar), since a count of triggers means nothing in sixteenths. HOLD now
    goes to 64 (four bars).
  - SEG: chord k plays for segment k (modulo the chain's length), in whatever order and with whatever repeats the
    segments play. HOLD shows SEG and does nothing.
  In STEPS and SEG, HOLD mode's chord sounds as soon as it is due (chord_chain_clock), not at the next step that
  plays. STAB, the arpeggios and PATTERN play the current chord at their own triggers, as before.
- **SUB ROOT** (CHORD's B1, lit when on) moves the sub by the chord's root, the nearest way (-5 .. +6 semitones):
  in C minor, VI takes it down 4, iv up 5 and v down 5. It applies to every sub note: the sub's MODE, BASS SEQ and
  DRONE. It follows the chord that sounds (or the chain's place before one has).
- **Storage.** SEC_CHORD 3 adds NEXT and SUB ROOT (2 bytes). TRIG and off are the defaults, so a version 2 file plays
  as before. tests/mello/chord_chain.c checks it.

## RANDOM: WAVE per step (2026-10-31)

Feedback: "with WAVE on, the randomizer should give a wave PER STEP if possible; OFF is not one of them". Each step
now has a wave (MelloStep.wave). 0 means the sound's WAVE, as before, and 1-5 are SAW, SQUARE, TRIANGLE, SINE and
PULSE.
- **The NOTE_ON carries it, and the lead plays it** in place of the sound's WAVE for that note. Unison, OSC 2, FM and
  the rest are as they were. PULSE uses the sound's PWM. The sound's WAVE OFF still silences the lead.
- **WAVE rolls the steps' waves, never the sound's.** Each step is rolled with WAVE's EDIT amount:
  - MED uses the old distribution (saw 35%, square 25%, triangle 20%, sine 12%, pulse 8%).
  - LOW moves a step one wave up or down from its own (or from the sound's).
  - HIGH picks any other wave.
  - MUSICAL gives each cell one wave, so the timbre repeats with the phrase.
  The sound's WAVE and PWM stay as they are.
- **MED's compatibility.** With WAVE in the mask, MED's RNG order differs from before (the wave is drawn in each step,
  not once at the end). The default mask has no WAVE, so a default roll is drawn exactly as before.
  random_wave_overview_smoke now checks the new rule.
- **It costs nothing.** The field sits in MelloStep's padding (still 16 bytes) and in the slot format's spare bits
  (extras 4-6), so neither RAM nor the snapshot grew.
- **On the page.** STEP's NOTE layer had ACC twice (FLAGS has it too). Its K4 is now WAVE: SND, SAW, SQR, TRI, SIN,
  PLS.

## BASS SEQ (2026-10-31)

Feedback: "a 16-step bass sequencer instead of 5-SEQ: length 1-16, per step tone, octave, glide and more; its own
clock, not stopped by the main sequence's skipped or held steps unless asked to follow them", and "more parameters
for the bass synth, if there are any under the hood".

- **The sequence.** 16 steps, LENGTH 1-16. Each step has ON, TONE (ROOT .. 7TH, OCT, in the key as 5-SEQ's were),
  OCT -2..+2, GLIDE and ACCENT. It has its own clock: a step every pulse, whatever the sequence skips, holds or
  REVERSE / REPEAT play. FOLLOW steps it with the sequence's steps instead, as 5-SEQ did. While it is on, it decides
  the sub's notes, and the sub's MODE (STEP, EUCLID, ..) waits. SUB MUTE silences it. It is global, as the drums are
  (SEC_BASS 10, 42 bytes), not per slot.
- **Glide and accent, as a 303's.** A gliding step's note is held past the next step's start. If the next step
  plays, that note slides there (GLIDE's time, or 60 ms at 0) without a new attack. A glide into a rest does nothing
  but hold. An accent is velocity 127 (others 114, the sub's): louder by up to half again (ACCENT), and it opens the
  filter by up to 2 octaves more. Outside BASS SEQ, the sub glides as the HTML's always did. The events carry
  ratchet_index 1 + the step, which tells mello_audio they are BASS SEQ's and tags each step apart.
- **The voice: a FILTER layer.** RES (Q 0.7 to ~17), ENV (up to 4 octaves over CUT, falling to -60 dB in E.DEC,
  20-2000 ms) and ACCENT. Once RES or ENV is above 0, the sub's filter becomes two state-variable low-passes, the
  second resonant, with the frequency worked out every 16 samples. At 0 it is the HTML's two biquads, exactly.
  Rendered alone, the default line with RES 65%, ENV 60% and E.DEC 250 ms has 21 dB more at 200 Hz-2 kHz than
  without.
- **The page.** SEQ (ON, LENGTH, FOLLOW, GATE), STEP (the picked step's TONE, OCT, GLIDE, ACCENT), FILTER. A white key
  toggles its step and picks it, as on DRUMS; B4 toggles the picked one. The steps are drawn as 16 gold columns:
  height for the tone, blue marks for an octave, accents white, glides drawn on to the next step, the playing step
  framed gold.
- **The default line**, for when it is turned on: root (accented) on 1, root on 4, an octave on 7 sliding down to the
  fifth on 8, root (accented) on 11, third on 14, seventh on 15 sliding home on 16.
- **RAM.** The first build of it did not link: .bss 288 bytes over the FM-1's 96 KiB. The audio and dinghy.c kept
  whole copies of the drums' and BASS SEQ's configs, patterns and all, four of each, where the audio needs only their
  sound. They now keep MelloAudioDrumKit and MelloAudioBassVoice, which saves about 1.1 KB. 832 bytes are left: the
  next feature that needs RAM needs a saving first. The engine (61 KB, most of it the slots) is where one is.
- **5-SEQ** stays in the engine and the snapshot (the HTML's, per slot). Turning SEQ on in a project whose 5-SEQ is on
  moves 5-SEQ's steps into BASS SEQ, FOLLOW on, so it plays as it did.

## MIX (2026-10-31)

Feedback: "we need a mixer now; K1-4 lead, sub bass, chords/arp, perc". GLO opens it first, then GLOBAL, then
SAMPLE. It has four faders in their parts' colours (LEAD green, SUB gold, CHORD violet, PERC coral), dimmed when the
part is off.
- K1 LEAD is new: the lead and its follower sub alone, before the filter (MelloSoundConfig.lead_level, 100% by
  default, ramped). It is saved with the sound in SEC_GRIT 4, so it belongs to the slot as the rest of the sound does.
- K2 SUB is the dedicated sub's LEVEL, K3 CHORD the chord voice's, K4 PERC the drums': each is the same value as on its
  own page.
- The name: CHORD, the same as the page. The arpeggio is the chord's PATTERN mode, so "chords/arp" is one part.
- Mutes (2026-10-31): B0-B3 mute LEAD, SUB, CHORD and PERC. A key is lit while its part plays, and a muted fader is
  dimmed and reads MUTE. The audio glides each part to 0 or back in ~10 ms, as SUB MUTE does, so a mute never
  clicks; delay and reverb tails ring on. Like the performance keys, mutes are not saved (MelloPerf.mix_mute).
  tests/mello/mix_mute.c checks them.
- SWING has a home on GLOBAL too: a third layer, GROOVE, has it on K1. It is the same value as DRUMS VARY's, since it
  swings everything.
- Saved in SEC_DRUMS (9).
- MIDI out and modulation (2026-10-31).
  - **MIDI out.** With NOTE OUT on in MIDI MASTER, as for the lead, each hit is a General MIDI note on channel 10:
    kick 36, snare 38, closed hat 42, GLITCH as a clap, 39. It carries the hit's velocity and is 50 ms long (or LEN
    FIXED's MS). Its OFF is always scheduled, so drum notes are not counted with the lead's and the sub's. STOP sends
    an OFF for the four notes. The channel is fixed at 10, as drum machines expect: GLOBAL MIDI has no room for a
    knob.
  - **Modulation.** Four destinations for DOT's MOD lanes and EVOLVE's sound routes, and the same four as LFO
    targets: D.TUNE (every voice's pitch, +-12 semitones), D.DECAY (up to 4x shorter or longer), D.CRUSH (up to 100
    on the CRUSH a hit gets) and D.DRIVE (the kit's DRIVE). TUNE, DECAY and CRUSH are read when a hit starts, and
    DRIVE all the time. They are summed with the LFO into MelloAudio.drum_mod (8 bytes), and only while the drums are
    on. tests/mello/drum_routes.c checks them.

## The chord voice (2026-10-30)

Feedback: the chords' harmony is good, their sound is not as good as the rest, and nothing moves on the page while a
pattern plays. The chord layer is not in the HTML, so this is the FM-1's own; it is built as a Juno's pad (one
oscillator a voice, one filter, a chorus), which sounds good and is cheap.

- Voices: six to play from (a chord's four and two more, so a new chord does not cut the last one's release); a voice
  of the same note is taken again from where it is, else a free one, else the quietest releasing, else the oldest.
- AMP: ATTACK, DECAY, SUSTAIN, RELEASE per voice (one-pole curves, an attack aimed at 1.3 as an analog one; worked out
  every 16 samples and ramped between).
- FILTER: a resonant 12 dB state-variable low-pass on the layer, CUT 60 Hz .. 6.4 kHz, RES up to just short of
  whistling, ENV up to +48 semitones from a filter envelope (MOTION's F ATK, F DEC) that every note restarts, LINK: HOME's
  CUTOFF moves it as far as the lead's. The old fixed 3.5 kHz low-pass is gone; the ~120 Hz high-pass stays (the bass is
  the sub's).
- TONE: WAVE; CHORUS (one 23 ms delay line read at 3.5 ms +- up to 1.8 ms, left and right swung against each other by a
  0.45 .. 0.85 Hz triangle, up to half wet): the layer's width; SPACE: its own send to the delay and reverb (100% = the
  lead's, as before); LEVEL.
- VLEAD (voice leading, off by default so the chords stay as written): a new chord in the inversion, an octave down,
  as written or up, whose voices move least from the last chord's, with a cost that grows with the square of its
  distance from where it is written, so a progression does not climb or sink.
- STRUM 0..60 ms: each voice of a chord after the one under it (HOLD, STAB), the whole note moved so its OFF never
  comes first.
- Layers: PLAY (MODE, TRIG, CHAIN, GATE), CHORD, VOICING (INV, SPREAD, VOICES, VLEAD), GRID only with TRIG GRID,
  PATTERN only with MODE PATTERN, TONE, FILTER, MOTION (F ATK, F DEC, STRUM), AMP.
- The page: the chain as chord names in the key ("Cm7", "G#M7", "Bo", "C+", "Fsus4", "E5"), the one sounding
  underlined; the voices of the chord sounding, lowest left, each lit while it sounds (the transport keeps each voice's
  NOTE_ON and NOTE_OFF due times; the engine puts the voice in the event's ratchet_index); PATTERN's columns with the
  one playing framed and its voices lit; AMP and MOTION as envelope graphs. HOME shows the chord sounding after its name.
- Defaults (a new project, or one saved before, whose chords keep their notes): CUT ~1 kHz opened to ~2.8 kHz by the
  envelope, RES 18%, ATTACK 40 ms, DECAY 900 ms, SUSTAIN 75%, RELEASE 900 ms, CHORUS 60%.
- Cost: the layer on adds about 28% to the audio render (the old one 13%) with a release overlapping the next chord;
  the audio interrupt was 27.9% of the chip (ROADMAP, fm1-emu), so about 4% more of it. Measured on the host; to be
  confirmed in fm1-emu.

## Segments made easy (2026-10-30)

The HTML sets segments with a count and absolute split steps, each split only from the segment it starts, and its
splits start at 8, 10, 12, 14, 15: a second segment is 8 + 8, a fourth 8 + 2 + 2 + 4. On the FM-1 that was two layers
(PLAY, STRUCT) with REPEAT and SKIP on both, and hard to follow. The FM-1 departs from it on the SEGMENT page only; the
project's fields, the engine's playing and the stored format are the HTML's.

- Where: the white keys are the steps (as on HOME and STEP, in the step bank). A key cuts: a segment starts at that step,
  the new half with the old one's settings, and is picked. Where one starts already, it joins the one before, which
  keeps its settings. Step 1 never cuts; a seventh segment is not made (the key picks the segment the step is in).
  The keys are lit where segments start, the playhead flips its key.
- Which: B0-B5 pick A-F (dim where there is none); B7 EVEN spreads the segments as near equal as they go.
- What, one layer: K1 REPEAT 1-4, K2 ORDER (the HTML's DIR and MODE in one: FWD, REV, P-P, RND; a P-P backwards from
  the HTML still plays and shows as P-P R), K3 SKIP, K4 LENGTH: the segment's end moves, the ones after keep their
  lengths as far as the sequence lets them, the last giving way; the last segment's LENGTH moves its start.
- LEN: a new sequence length scales the segments with it (16 to 8 steps: 4 x 4 becomes 4 x 2), where the HTML clamps
  them at the end.
- The picture: each segment's letter, and its order where it is not forwards (<, <>, ?), over its steps; a white cut
  where one starts; a skipped one struck through in red; under them a pill each with letter, length and x repeats.
- A new project has four segments of four, once forward each (the HTML has one of sixteen): it plays the same, and is
  ready to change. Projects saved before keep theirs.

## SUB DRONE (2026-10-30)

A fifth sub mode, after TM: the sub as a drone, sounding from START to STOP. The engine sends one SUB NOTE ON at the
first step and no OFF until STOP, SUB off or another mode; the pitch is worked out at every step as in the other modes
(KEY, OCT, transpose, the 5SEQ's tone and octave), and a new pitch sends the old note's OFF and the new ON in the same
tick (MIDI out never hangs), which the voice plays as a glide (GLIDE) from where it is. The 5SEQ's off steps do not stop
it. The voice holds the attack's full level instead of decaying to 24%: LEVEL is the drone's level, DECAY does nothing,
RELEASE is its tail after STOP. SUB MUTE fades it out and in as any bass. The HTML has no drone.

## The randomizer and the sound (2026-10-30)

Feedback: the randomizer ruined the synth sound and there was no way back. The HTML's default mask rolls everything;
the FM-1's now rolls the first nine targets (PIT, PUL, RAT, GAT, OCT, ACC, SUB, SLD, SKP), the pattern: WAVE, CHORD,
SMP and PRB are off until switched on (a departure from the HTML). SOUND has INIT (black key 1, press twice within 3 s,
as CLR2): the sound back to the defaults, undoable. OSC 2 is OFF by default and has OFF as a wave; turning its WAVE, MIX,
SYNC or FM up brings it in (SAW, mix 50%).

## Randomizer amounts (2026-10-30)

RANDOM's EDIT (the EDIT button, lit): a white key picks a target, K1 sets its amount in 5% steps, drawn as a bar under
each pill. The amount is the chance that a roll changes a step's value (for WAVE and CHORD, the sound's), so 30% pitch
re-rolls about a third of the notes and keeps the rest. The mask still says what is rolled at all; links act only
where the roll reached. 100% draws nothing extra, so default rolls are exactly what they were. Saved in SEC_MOD
version 3 (57 bytes an entry); versions 1 and 2 are read as 100%.

## Randomizer links (2026-10-30)

The randomizer (RNDMZR, the RANDOM page) rolled each target on its own. Now a rolled target can be linked to the step's
pitch, the skyline the RANDOM page draws: **+** follows it, **-** mirrors it (asked for: "one parameter mirrors another
inverted"), so a roll comes out as one musical gesture rather than unrelated noise. RANDOM's second layer, LINKS
(SELECT): a target's key steps free -> + -> - -> free, and linking a target rolls it.
- The source is the pitch after the roll (0 the lowest the scale and span allow, 1 the highest). Linkable: pulses and
  ratchets (1-4 by it), chance (30-100%), and accent / sub (up to 70% likely), slide (60%), skip (40%), drawn with it,
  so a roll stays a roll but leans with the melody. Pitch is the source; gate, octave, sample, chord and wave stay free.
- Every intensity (LOW, MED = the HTML's, HIGH) applies the links after its roll; nothing is linked by default.
- Saved in SEC_MOD version 2 (44 bytes an entry); version 1 is still read.
- The skyline already takes the sequence's length (bars as wide as 224 px / steps).

## RANDOM: MUSICAL (2026-10-31)

Feedback: "a setting to roll musically instead of at random; I often press RANDOM many times and then tweak". INT (K1
on the RANDOM page) now goes LOW, MED, HIGH, MUSICAL. LOW, MED and HIGH are untouched (MED keeps its RNG order).
MUSICAL writes a phrase, not a roll:

- **Form.** The sequence is four cells in a form: A A' A B, A B A B', A A A B or A B A C (35/30/15/20%). At 16 and 32
  steps it is two half-length cells (A A' or A B) 40% of the time. Each cell is drawn once and repeated, so the loop
  has a motif and an answer. A length that is not 8, 12 .. 32 is one cell.
- **Rhythm.** In a cell, the first step and every fourth are strong (they play 85%, A's first step always), even steps
  medium (60%), odd steps weak (35%); a roll is sparse, as is or busy (-15 / 0 / +15%). Accents go mostly on strong
  steps, staccato (MULTI) and the occasional ratchet, ghost note (70%) and octave jump on weak ones. A note before a
  rest may be held, and a weak note after one may slide. Pulses stay 1 and nothing is skipped, so a bar stays a bar.
- **Pitch.** It walks by scale steps (mostly one, sometimes two, a repeat or a leap to a chord tone) around the root's
  octave. Strong steps land on a chord tone (root, third, fifth). A' and a middle B end on the fifth, and the last
  cell ends on the root, so the loop resolves where it starts. SUB goes mostly on roots.
- **Mask.** The mask and EDIT's amounts still decide what changes. PITCH alone keeps the rhythm, for example. Steps
  past the length repeat the phrase, so a longer sequence later still plays it. WAVE rolls as MED does. CHORD rolls a
  progression in the scale (i VI iv v, i iv v i, i VI III VII, i VII VI VII, i iv i v, I V vi IV), all triads or all
  sevenths, each chord as long as the first was.

INT is not saved, as before: it starts at MED after a power cycle. tests/mello/random_musical.c checks 300 rolls. On
average a MUSICAL melody moves 1.8 scale steps per note, against MED's 4.7.

## Velocity and key tracking (2026-10-30)

SOUND / TRACKING, after MOD ENV. The FM-1's velocities are the HTML's: a plain step 91 (0.72), an accent 121 (0.95);
MIDI and KEYS notes can be anything. Tracking counts from the plain step, so a plain step sounds as in the HTML
whatever the knobs, and the defaults change nothing (`make parity` unchanged).
- **VEL > CUTOFF** (-100..+100%): an accent opens the filter by up to 30% of its range (closes it, negative).
- **VEL > LEVEL** (0..200%): how far an accent's level is from a plain step's; 100% is the HTML's (+2.5 dB), 0 none.
- **KEY TRACK** (0..100%): the cutoff follows the note from C4; 100% is one to one (an octave up, the cutoff an
  octave up), so high notes stop sounding duller than low ones.
- **VEL > MOD ENV** (-100..+100%): an accent's MOD envelope up to twice as deep (or none).
- Saved with the grit in SEC_GRIT, version 3 (34 bytes an entry); versions 1 and 2 are still read.

## DOT orders (2026-10-30)

Beyond the HTML's HORIZ, VERT, SNAKE and RANDOM, five routes; the chord trigger grid gets them too (one routine,
`dot_route`):
- **P-PONG** there and back without doubling the ends (2 x LEN - 2 long, so it drifts against the sequence and meets
  it again); **SPIRAL** from the outside in (LEN 12 is the outer ring); **DIAG** the diagonals, one more cell each
  then fewer; **BOUNCE** down a row each read while bouncing side to side, 12 reads long against 16 steps;
  **WALK** each read to a random neighbour, so it wanders but stays near where it was.
- LEN is the route's first cells; for BOUNCE and WALK it is the cells they may visit (1..LEN).
- **REV** is a direction, not a route: a black key on the DOT page runs any route backwards (WALK and RANDOM have
  none to reverse). It is saved in bit 7 of the mode byte, which older builds read as HORIZ.
- On screen the route is numbered in its cells (the first time it reaches each; REV counts from the end), and MODE is
  one pill by name: eight pills would not fit, and the numbers show the route before it is heard.

## Performance keys (2026-10-30)

HOME's black keys, in the keyboard's groups: `- + MUT | FL SB | << RP |< | CL UNDO | RNDMZR`. RNDMZR is the last key
(F#5) and UNDO the one before it on every page, so the key that is always there sits where it is easy to find. Eleven
labels fit 240 px only in two letters each (the font is 8 px); a held key's full name and what it does replaces the
strip while it is held (`REPEAT 4  WHITE KEY = LEN`).
- FILL, SUB MUTE, REVERSE and REPEAT act while held, RESTART on the press. They are performance, not editing: nothing is
  saved, undone or marked as changed, and they act on HOME only (not in KEYS, not with a step held).
- **FILL**: every step plays (chance and rests aside; skipped steps stay out of the sequence), ratchets doubled.
- **SUB MUTE**: no new bass notes (also on MIDI), and the sounding bass, dedicated and follower sub, fades in ~10 ms.
- **REVERSE**: what was heard, backwards, from the press (the last 64 pulses, round and round). **REPEAT**: the last
  pulses round and round, 4 (a beat) unless a white key held with it says 1-16.
- Both keep time: the sequence's own place moves on underneath, and letting go lands where it would have been, so
  the 2-bar loop, DOT and EVOLVE (which evolve at the loop's one) stay in step. They play the history of pulses, so
  they work whatever the segments do (ping-pong, random).
- **RESTART**: the first step and the loop's one at the next pulse (16th); Loop Cycle and the slot sequence stay.

## Sequence overview

HOME, STEP, SEGMENT and RANDOM keep a compact 4..32-step visual overview. Do not reintroduce visual paging. At 16 steps the overview must be comfortably readable, while 17..32 must still remain visible and retain meaningful pulse/event information.

## Step boundaries

Finish and verify Step 4 before implementing later product expansion. A P0 reliability defect may be fixed earlier only if it blocks meaningful Step 4 testing. Undo Last Random stays separate from Step 4.

## One body (2026-10-31)

C2's last rule, "one body grammar: the part's picture on top, its four values below as sliders, the section's
colour", applied to the parameter layers. The ENV panel had it (the envelope's curve, A D S R under it); every
layer drawn by draw_param_panel has it now: a 40-pixel picture at the top of the panel, drawn from the layer's
values with fills alone (draw_layer_picture), then the four knobs as rows of 22 pixels, label and value on the
line and the slider under. The pictures say what the knobs do: OSC/FILT the wave and the filter it goes into (the
cutoff's corner, the resonance's bump, the mode's shape), LFO the swing as deep as DEPTH, FOLLOWER the sub's wave
under the lead's, LEVEL master and lead as bars, GRIT the wave with its grains and unison's copy, OSC 2 over OSC 1
as mixed, CHARACTER the filter's mode and the saturation squaring the wave, MOD ENV the rise and fall (hanging down
for a negative amount), TRACKING the cutoff against the key, DISTORTION the curve a wave goes through, the delay's
echoes a TIME apart and FEEDBACK of each other, the reverb's tail after PRE as long as DECAY, the clock's sixteenths
with the beats lit (and the chip's measured audio load beside, B5), GROOVE's odd ticks late by SWING. The ENV
panel's "ENVELOPE" title went the way of the others (R2: the layer's name is in the header).

The same evening, the rest: every page draws its four knobs with draw_value_rows, one line each from y = 100
(the knob's label as the footer has it, its slider, its value; a list's value in a pill), 17 pixels apart, and the
page's own picture lives in the 66 pixels above: STEP's strip, title (with the step's sample), flags and pulses;
SEGMENT's letters, strip and pills; LOOP's eight cards; SLOT SEQ's and SLOTS' sixteen; KEY's keyboard alone (the
root, scale, octave and span were texts over it, now its rows); BASS SEQ's sixteen columns (LEN in the title);
the chord chain's names and notes, grid or masks; the drums' four rows; the sample's slots and trim. The
parameter layers' rows are the same rows, so their pictures grew to 58 pixels. Not rows: HOME (the sequence is the
page), MIX (its faders are its values), DOT and EVOLVE (the matrix and the register fill the body; their knobs are
in the footer), RANDOM (its targets and skyline). draw_knob_grid, the 2 x 2 of values, is gone.

## Room to run (2026-10-31)

The 0.5 feedback round left 800 bytes of RAM, a storage bank that silently stopped saving, and a CPU figure from
0.5-f3. Measured first, then made room (ROADMAP A1, B1-B5).

- **How the chip is measured.** fm1-emu runs the package (tools/emu_cpu.sh): 1.6 s of the splash and silence,
  then 5.6 s with PLAY at 1.6 s; the difference is four seconds of playing, in audio-interrupt instructions per
  second against the chip's 240 M. A -DMELLO_STRESS build plays mello_engine_stress at boot: every part on and busy
  at once (ratchets, unison 4 with OSC 2, FM, noise and SAT, the LFO on the filter, BASS SEQ with RES and ENV, four
  held chord voices with chorus, the drums on every step with rolls, ratchets, STUTTER and DRIVE, delay, reverb,
  distortion, both MOD lanes). 0.5-f19: the default pattern 32% of the chip, the worst case 75%, and 25% in
  silence (the early return that never fired, below); 0.5-f27: 32%, 71% and 2%. The emulator
  counts instructions and not cycles (its ISA notes say so: cycle counts unverified), so a divide is one
  instruction there and a widening multiply one: it cannot see what the next decision gains. The chip can:
  dinghy.c times every render block and GLOBAL shows the worst block of each second as CPU nn% (B5).
- **No divide in the per-sample path.** The toolchain emits a hardware divide for a divide by a constant too, and
  mello_audio_render had 233 of them, some 70 a sample (levels and sends in permille, modulation depths over
  32767). No core divides in a cycle. The levels' gains are Q12 now (4096 = 1: the ramps, LEVEL and SPACE of the
  drums and the chords, the fixed 0.58 / 0.84 / 0.672), the modulation depths Q15 (the LFO's, KEY TRACK, OSC 2's
  mix), each worked out once when the config changes (apply_pending) or at the note (lead_tracking: VEL > CUTOFF,
  VEL > MOD ENV); the LO CUT coefficient and OSC 2's pitch ratio are cached. mul_q12 truncates towards zero as a
  divide does: a floor held a -1 LSB in every tail for ever (audio_silence_regression). The parity table moved by
  0.1 dB at most; on the emulator the default pattern costs 2.5% more instructions, as expected (one became three).
- **The reverb keeps its own tail.** Its network ran whenever the delay's tail guard was armed, WET 0 or not; it
  runs while WET is up or its own tail (reverb_live, the decay time after the last input) is alive.
- **Silence costs nothing now.** The render's early return for silence compared the two event-lane arrays'
  addresses (`q_head == q_tail`), never equal, so the whole loop (filters, delay, reverb, distortion, limiter) ran
  through every silent block: 55 M instructions/s, 23% of the chip, with the sequencer stopped. Found by building
  a firmware without the render call (fm1-emu: 60 -> 5 M/s in silence). It returns early when every lane is empty,
  nothing sounds and no MOD lane is still moving; the mutes' gains settle on that path too.
- **Where the time goes** (make bench, the worst case on this computer, one part out at a time): drums 21%, the
  lead's grit and OSC 2 13%, the chords 13%, the sub with BASS SEQ 5%, the MOD lanes 3%, the LFO 2%. The reverb,
  delay and distortion cost little here. In the default pattern (a sampling profile): the reverb 21%, the ten
  biquads (main filter, the three tone filters) 16%, the per-sample control and mixing 21%.
- **The control step** (later the same day). The LFO and every offset the modulators put on the cutoff, the
  resonance, the lead's pitch and pulse width, the grit's amounts, OSC 2's pitch and FM are worked out every 4
  samples (11 kHz) and read ready-made by the samples between; the main filter's coefficients, recomputed on
  every change of cutoff, now change at most every 4 samples under the LFO. What moves a sample at a time stays per
  sample: the envelopes, the slides, the MOD lanes, the MOD envelope. The parity table is unchanged (the LFO
  stimuli within 0.1 dB). With it: the thirteen ramps and the mutes' gains are stepped only while one moves, the
  sample voices are called only when on, and the LFO runs on through silent blocks as the HTML's free-running
  one does. Not done: the key scan's LED pulses (the HAL's fm1_input_tick, ~12 M instructions/s while playing
  with LEDs lit, 2.5 in silence).
- **RAM** 800 B free -> 7456 B: the audio's event queue 128 -> 64 entries (16 a lane keep 300 BPM with 8 ratchets,
  chords, sub and samples in order), the chorus line 1024 -> 256 samples (it reads back 234 at most), dinghy.c's
  second copies of the configs (the audio's pending_* are the same thing) and its static default project gone. The
  table: the engine 60 KB (the 64 slots 49.7, the event queue 3.8 with 60-byte events, UNDO 1.2), the audio 16.3
  KB. The build fails under 2 KiB free (tools/build.py).
- **Storage: 64 KiB banks.** 64 full slots with their grit and MOD entries are 42.4 KiB; the banks were 40 and the
  save was refused with nothing on the screen. The flash map had 48 KiB unused between the banks and the sample
  staging area, so the banks are 64 KiB (0x98000..0xB7FFF). A project that still does not fit says FULL in red
  where SAVED stands. The old layout's second bank (0xA2000) lies across the new banks: boot still reads a record
  there (as bank 0's), the first save after an upgrade goes under it in bank 0 when it fits, and a save erases only
  the sectors its record needs (fewer erases, less wear), so the old record outlives it.

## Samples over MIDI, and the TRS jack (2026-11-01)

- **Samples go in as channel messages, not SysEx.** The transfer (mello_sample.c) uses CC 110-114 on channel 16 for
  START / END / ABORT / CLEAR / QUERY, CC 120 / 121 back as ACK / ERROR, and poly aftertouch for the data: two
  7-bit digits a message, eight digits to seven bytes. Dinghy's usb.c assembles SysEx only up to the six-byte soft
  keys and drops the rest, so SysEx would have meant changing a Dinghy file and a second parser; channel messages
  reach the app through the ring that already exists, from USB and (now) the jack alike, and an emulator's MIDI
  input carries them too. The cost: channel 16 must be free of other gear while a sample goes in. The payload is
  the flash record exactly as it will lie in the slot, so the device verifies it with the CRCs it checks at boot
  anyway, and writes it to the staging area first: a cut transfer leaves the old sample.
- **The host tool is plain Python.** tools/fm1_samples.py needs only mido (the installer's dependency) and the
  standard library: WAV in (8 to 32-bit, stereo mixed down), a box filter and linear interpolation down to
  22 050 Hz, the IMA encoder matching mello_sample_decode_block nibble for nibble, 16 messages then 1 ms of pause
  so the device's 256-byte page writes keep up with the 64-packet ring. A pluck of 2.3 s is 14 825 messages, 33 dB
  SNR back (4-bit ADPCM). The test feeds the tool's own record through the firmware's parser.
- **TRS MIDI IN as a cherry-pick from Dinghy 0.4, not a merge.** 0.4 is 2 000 lines: the SMK-37 board, blobs and
  slots, the loader's screen, store.h; none of it is wanted here, and dinghy.c is wholly ours. Taken: midi_uart.c
  as upstream has it, FELUCCA_UART 1 and its five hunks in platform.c (include, the 2 kHz poll the timer owes,
  the init before TIMER5, midi_get's 2 for cable 1). The app did not change: the transport already follows F8 /
  FA / FB / FC in SLAVE; notes in are not played (the sequencer is the player, as in the HTML). Proof: the parser
  on the host (midi_uart_parser), and the whole UART path in fm1-emu: its MIDI input is the jack (UART1 at
  31250 baud, `--keys 'T:midi:bf6e01'`), and a 2 976-byte sample record sent that way, 1 706 messages 2 ms
  apart, was erased into staging, written, copied into slot 1 and read back (FM1_FLASH_TRACE). The web emulator
  feeds MIDI the same way, so f28 is the first package to hear MIDI there. Before f28 the emulators' MIDI never
  reached SkurkyMello: it had only the USB ring. The pins (PH8) are proven on hardware by upstream's units
  (Felucca Salt, 0.4). RAM: +192 B (the 128-byte ring and the parser's state).
- **Room for samples.** Flash: slots 0xC0000..0xDFFFF (4 x 32 KiB), staging 0xB8000..0xBFFFF, the project banks
  0x98000..0xB7FFF; the OTA area 0xE0000..0xE4FFF and the settings sector 0xFC000 are Dinghy's. Pool (336 KiB):
  delay 128 KiB, reverb 48 KiB, the four slots' compressed data 128 KiB, canvases; 17 KiB free. RAM .data+.bss
  91040 of 98304. A fifth slot needs 32 KiB of pool (the delay's 1.49 s is the only thing that size) and flash
  that no map lists (0xE5000..0xFC000 is unlisted in Felucca's): not without a unit.

## Big screen (2026-11-01)

The user asked for "big screen": FM-1 Mirror (Patrick F. Kellogg, github.com/pfkellogg/fm1-mirror) shows the FM-1's
1.54-inch screen large on a computer, tablet or phone, for anyone who cannot read it, if the firmware sends its
screen over the USB MIDI connection it already has. The protocol is his and MIT licensed, so the right thing was to
speak it exactly rather than invent another: the app sends `F0 7D 'F' 'S' 00 F7` about once a second (`01`: and
send everything), the FM-1 answers each painted row as `F0 7D 'F' 'S' 01 row col {count colour}... F7`, row and
column as two 7-bit bytes, each run a count of at most 127 and the RGB565 colour in three 7-bit bytes, a message at
most 70 bytes, and it stops 3 s after the last hello. His firmware-neutral encoder (`screen_mirror.c`, MIT, with a
section attribute and a `sm_pending()` added under the same licence) is in the tree as it is; the glue is ours:

- **Where the rows come from.** This firmware has no framebuffer (the UI draws dirty regions through a small
  canvas), so the rows are taken where the LCD gets them: `lcd_fill` and `lcd_blit` hand every write to
  `mirror_fill` and `mirror_blit_swapped`, which turn the byte-swapped canvas back into native colours a row at a
  time. With nobody asking the hooks return at once. This is a change to Dinghy's `lcd.c`, two lines, said so in
  the commit.
- **Where the hello comes from.** The USB's SysEx parser (usb.c, in the 2 kHz USB interrupt) sets a flag for the
  main loop, which `platform_poll` turns into the mirror's hello; the hello is not an updater frame. The rows go
  out through the updater's SysEx ring (`usb_mirror_send`, non-blocking: "busy" when the ring is short of room or
  the updater is sending), which the USB interrupt drains ahead of note output, as the updater's frames do.
- **Room, and pacing.** The queue is 16 KB in the pool (17 KB were free; RAM has 7 KB), and a page is more than
  that, so a repaint is paced: a full request paints one zone at a time (header, status, footer, body), each once
  the queue has drained, which the UI's own dirty flags make easy (`mirror_take_dirty` is OR-ed into them in the
  main loop). A row the queue cannot take waits up to 40 ms for the interrupt to take some; a row still lost asks
  for its zone again once the queue is empty. An app that stopped reading gets no waiting for a second. The
  wait is the one place the mirror can hold the main loop, and only with a viewer attached during a repaint
  that overflows 16 KB; the audio runs in its own interrupt.
- **The host.** tests/host.c has the same hooks and writes the SysEx to a file; `tests/mirror_check.sh` (in
  `make test`) decodes it back into a screen and compares with the screen shot at the same moment: 0 of 57600
  pixels differ after a hello, and after a page change and PLAY. `screen_mirror` tests the encoder and the pacing.
  The emulator has no USB MIDI, so the device itself and the time a full repaint takes are unmeasured until someone
  with an FM-1 and the app tries it; the message format is checked byte for byte against the reference's own test vectors.

## Record it yourself (2026-11-01)

The user: "we must be able to record steps into the main sequence, the bass and the chords by hand, with the full
keyboard: a record mode of its own. Free in chromatic, quantized within the set root and scale; in chromatic every
key is lit, in a key the keys that are not active go dark. It must be as good as it can be and break nothing in the
design." KEYS (EDIT on HOME) was already a chromatic keyboard with a step record for the sequence, so the mode grows
rather than a new page appearing:

- **The key rule, everywhere.** A note off the project's scale rounds to the nearest note on it, the smaller way,
  down on a tie; CHROMATIC leaves it as played. It is one function (`mello_scale_quantize`) and the keyboard shows
  it: the LEDs light the scale's keys in every octave and leave the others dark, and the strip draws the 27 keys as
  cells, lit or dark, the root in gold (red while recording), black keys short. Chords and the bass were never off
  the scale (they are degrees); the lead's steps are degrees too, so the rounding happens at the keys, before a
  note is written or sounded. Playing without REC a key is still the new root, any root.
- **REC cycles the target.** In KEYS, REC goes SEQ, BASS, CHORD, then off, and the header reads `REC > SEQ`,
  `REC > BASS` or `REC > CHORD` in red. One button, three parts, and the parts stay apart: the chords are their own
  thing and the bass has its own line, as the user wants it; nothing follows anything but the loop cycle. (The
  proposal said the target would follow the page you came from; KEYS is HOME's mode, so a cycle on REC is the
  honest version of that.)
- **Stopped: step record.** Each key writes the next step and moves on, from step 1, round the length. SEQ: the
  step's pitch and octave (a rest becomes a note). BASS: the step on, its tone (the scale's degree; in CHROMATIC
  through the minor scale's seven, since the sub's tones are diatonic) and its octave from the root. CHORD: the
  slot's degree and octave, and the chain is as long as you have played (a recording of three keys is three
  chords); a second key held over the first names the shape by its interval: a second is SUS2, a fourth SUS4, a
  fifth POWER, a seventh SEVENTH, a third the plain triad.
- **Playing: on the clock.** A key writes the step under the clock, or the next one once more than half a pulse
  has gone (the transport's next pulse deadline against now), for the sequence, the bass line (its own clock) and
  the chord sounding. The loop goes round, so you lay a line down pass by pass.
- **Rests, long keys, inversions (the same day).** Every key is a note here, so the rest is on SEL while REC is on
  (the proposal said a black key, which would have taken a note away): the sequence's step rests, the bass step goes
  off, and a chain of chords has no rests. Stopped, a key held 300 ms makes its step a held note (SEQ, gate HOLD) or
  a glide into the next (BASS). Playing, a key kept down carries on as the clock reaches each next step: the bass
  steps are tied by GLIDE, legato; the sequence's are the same note with gate HOLD and SLD, which the lead attacks
  again on each step, since a note in this sequencer cannot outlast its step without changing the step's
  PULSES and so the phrase's length. A chord's second key lower than the first is its inversion: a third under the
  root the first, a fifth the second, a seventh SEVENTH in the third. A third key's fifth over a third leaves the
  triad a triad.
- **One UNDO.** REC's first press takes the undo snapshot, so UNDO after a recording gives back the sequence, the
  bass and the chords as they were.
- **What did not change.** The black keys' places, OCT-/OCT+ moving the keyboard, the macros, saving. With REC off,
  KEYS is exactly what it was. Test: keys_record.

## Harmony as the spine (2026-11-01)

The user, after the progressions: "improve the chords much more deeply; they must talk with everything else, in all
directions, and it must stay as easy to make my own things. My favourite is MED or HIGH, randomize, complex loop
chains, long ambient melodic pieces that evolve for 10, 20, 30 minutes: we must not lose that." And: "the chords do
not quite follow the rest rhythmically, the ones." The chord machine already listened one way: the chain is resolved
in the loop cycle's key and scale, the sub and the BASS SEQ follow the chord's root (SUB ROOT), and the chords take
EVOLVE's and DOT's modulation (C.CUT, C.LEVEL). What it did not do was speak back to the melody, change over a long
run, or keep time with the bar. Three things, all on one new layer, CHORD > HARMONY, all off by default so nothing
saved sounds different:

- **FOLLOW** (OFF, BEATS, ALL). The lead's notes are moved to the nearest tone of the chord sounding, the smaller
  way: on BEATS only the notes on the beats (every fourth step), so the melody still walks between them and lands
  with the harmony; on ALL every note. It is applied where the note is resolved, so it holds for the sequence,
  for ratchets and holds and for the samples' pitch, and it reads the chord as voiced, so voice leading and
  inversions count. A chain of MED or HIGH chords under a MED or HIGH melody then sounds composed rather than
  coincident, and a hand-written melody over hand-written chords is untouched until you turn it on.
- **DRIFT** (0 .. 100%) and **DEPTH** (DEG, SHAPE, VOICE, ALL). Each time the chain comes round (its wrap, or the
  RESET that starts it over), with the chance DRIFT one chord changes within DEPTH: DEG swaps it for a degree of the
  same harmonic function (tonic i / VI / III, subdominant iv / ii / VI, dominant v / VII), so the progression keeps
  its sense; SHAPE gives it another shape (triad, seventh, sus2, sus4); VOICE another inversion, spread or octave;
  ALL one of the three. The first chord keeps its degree: home stays home while the rest wanders, which is what
  lets a progression run for half an hour and still be itself. DRIFT 30% on DEPTH VOICE is a slow shimmer; 70% on
  ALL is a progression that has become another one after ten minutes. UNDO does not follow DRIFT (it is the
  music moving, not an edit), and a save keeps the chain as it stands.
- **The ones.** A progression rolled over the chain's default (HOLD 2, by triggers, the arpeggio's) now runs on the
  clock chain (NEXT STEPS: HOLD counted in sixteenths), so a chord changes on the grid whatever the lead rests or
  holds, and the RESET that starts the drums and the bass over now also resets the clock chain's count, so the
  first chord falls on the one. The polymetric case the user liked, three chords over two bars, still works:
  a chain whose length does not meet the reset keeps its own round and realigns when it does.

**The default chain, the same day.** A chain made by hand started as the arpeggio's: HOLD 2 by triggers, so the
chords ran away from the bar unless you went to the GRID layer first. Now a fresh chain is four chords at HOLD 8 on
the clock chain: two chords a bar at 16 steps, on the one, whatever the lead rests. The arpeggio is still there
(MODE ARP, HOLD down to 2 if you want a chord a beat). Saved projects keep their chain; the progression roll still
treats a HOLD of 2 or less as "the old default" and sets 8. HOME's header reads `HOME > A` with the chord sounding
after the segment, in the chords' colour, instead of the chord in the segment's place.

MED and HIGH roll progressions too now, through the same walk MUSICAL uses (roll_progression), HIGH with more colour
and its voicings thrown wide: four random degrees with random holds was the one place the randomizer still threw
dice. LOW still nudges what is there. The pattern masks keep their own randomization. Stored in SEC_CHORD version
4; a version 3 record reads as FOLLOW OFF, DRIFT 0, DEPTH ALL. Test: chord_harmony.

## Progressions with a function (2026-11-01)

MUSICAL rolled the chord chain from six fixed progressions (i VI iv v, i iv v i, I V vi IV ...): the user, rightly,
"the most common pop progression ever made, a bit boring". Now the chain is walked, not looked up: three to eight
chords (four and eight most often; eight at HOLD 8 is a four-bar progression) through the three harmonic functions, tonic (degrees i, VI, III), subdominant (iv, ii,
VI) and dominant (v, VII, ii), with the transitions a harmony teacher would mark: tonic to subdominant most, to
dominant some; subdominant to dominant most; dominant home most of the time and once in six to the subdominant,
the deceptive cadence. The phrase starts on the tonic four times in five and ends there three times in four,
else open on the dominant; the tonic's substitutes (VI, III) take its place in the middle; no degree twice
running. The degrees are the scale's own, so a dorian roll has its major IV and a phrygian one its II, and the
colour comes from the scale rather than from a table. A roll draws how coloured it is: from plain triads to
sevenths, sus2 and sus4 with inversions. The holds are even, or long-short (12 and 4 of 16) two rolls in five,
and when the chain still stands on its default HOLD 2 (the arpeggio's) MUSICAL sets 8: two chords a bar at 16
steps, four over the 2 BAR reset. Settings the user has changed (a HOLD other than 2) are kept.

## A kick with weight (2026-11-01)

The user: "it all sounds very light and cheerful; I wish I had a much deeper, punchier EDM / techno kick; the drums
sound thin, light, bright; the music gets very arcade-game, and I wish it could sound like that sometimes but also
like a dark techno beat when wanted. Go over it deeply and adjust, without taking anything out." What was thin,
measured on one default kick hit rendered alone (drum_weight): peak 3411 of 32767, above -20 dB for 70 ms, and 147
of energy at the fundamental and its first two harmonics. The kick was a clean sine at 57 Hz with a short 1.7x
sweep and a 258 ms tail; a clean 57 Hz sine is what a small speaker cannot carry, and the sweep was over before
the ear heard it as a punch. Changed, without removing anything:

- **The kick.** The fundamental 38 .. 90 Hz (was 35 .. 90), its pitch falling from 3.5x over 90 ms (was 1.7x over
  60) under the 7x click, the sine always driven from 22% so the harmonics a speaker carries are there, TONE adding
  drive on top (it used to add all of it), the tail up to 1.5 s (was 1.2), the level held up to 14 ms. Default DECAY
  180 and TONE 25% (were 100 and 10%): 340 ms, driven. Now: peak 3901, 120 ms above -20 dB, low end 254.
- **The snare.** The body lasts half the hit (was a quarter) at twice its weight, and the noise's band-pass starts
  at 600 Hz (was 900) so a low TUNE gives a darker crack.
- **The kit.** LEVEL 80% by default (was 70): it sits with the lead, not behind it.
- **DUCK**, new on the DIST layer's third knob: the kick's sidechain. At each kick the lead, the sub and the chords
  dip by DUCK and come back over ~160 ms. 0 by default, so nothing saved sounds different; 40 .. 60% is the pump of
  a techno track. Stored in SEC_DRUMS version 2; a version 1 record reads as 0.

Dark versus cheerful is then a matter of settings, not of what the instrument can do: a long driven kick with DUCK
on, a low CUTOFF with SAT, a saw rather than a square, HOLD chords, a big dark reverb and 120 .. 130 BPM is the
one; a bright square lead over a short kick at 80 BPM the other. The sound examples of 2026-11-01 give both.

## The chords move too (2026-11-01)

The user: "the chord sound is very static; EVOLVE must be routable to it too, and preferably inverted from what
goes to the ordinary synth." The chord voice had its own filter and envelopes but nothing modulated them: the
modulation destinations (DOT's MOD lanes, EVOLVE's DEST A and B) were the lead's parameters and the drums'. Two
more: C.CUT, the chords' filter cutoff on CUT's own range, and C.LEVEL, their level from nothing to twice. The depth
of a route was already signed (-100% .. +100%), so the inversion asked for is a route with a negative depth: EVOLVE
A on CUTOFF at +50% and B on C.CUT at -50% opens the lead as it closes the chords, and the two parts answer each
other instead of standing still together. The audio keeps the chords' share of the modulation sum per block
(chord_mod_cut, chord_mod_level) and reads it in the filter coefficients and the mix. Stored routes with ids beyond
an older firmware's list fall back to OFF there (the sanitizer). Test: chord_routes.

## RESET resets everything (2026-11-01)

RESET (STEP > SEQ, 1 to 8 BAR, or FREE) used to reset the sequence's segment traversal alone: the drums, the BASS
SEQ line and the chord chain kept their own clocks, so a 12-step bass under a 16-step lead drifted against it
until their lengths met. The user: "it does not sound as if everything resets to 1 when the sequence has run its
course; that should always happen unless something is FREE." Agreed, and that is the rule now: at the reset the
drums, the bass line and the chord chain (its position, its hold count and the grid's tick) start over with the
sequence; FREE leaves every part on its own clock. The parts still have their own clocks between resets (a 12-step
drum pattern still turns over inside the two bars), which is what gives polymetric patterns their life, but they
all meet on the one. The transport's own start resets the same things, so a reset is a start. Test: reset_all_parts.

One exception, the same day: the chord chain starts over only at the resets that meet its own length (or when it
is no longer than the reset). A progression of eight chords at HOLD 8 is four bars; under a 2 BAR reset it used
to be cut off after the fourth chord every time ("the same progression all the way"), so now it starts over every
second reset, and a three-chord chain over two bars realigns every third.

## A bass line that fits (2026-11-01)

The user wanted to roll the bass as the drums roll: "not MUSICAL as such, but weighted towards something usable;
the bass is often an octave too high and very sporadic under the ordinary randomizer; with a melody in the main
sequence, a rolled bass line should fit it, more or less." So BASS gets ROLL on B2, beside ON and STEP, and
`mello_engine_bass_roll` writes a BASS SEQ line the way a bass player would under the sequence as it is:

- **The beats** (every fourth step) first: the one is the root, accented; the others a root or a fifth, or, where
  the lead has a chord tone on that step (root, third, fifth or seventh of the scale), the lead's degree itself, so
  the line moves with the melody.
- **The offbeats** are walks into the next beat (the seventh, second or fifth under a root; the fourth, sixth or
  root under a fifth), an octave jump before a root, the lead's note where it is a chord tone, or the beat's note
  again as a pulse; the "and" more often than the "e".
- **Never sporadic**: five to eleven notes of sixteen, the ands filled to five, the "e"s dropped past eleven. Three
  densities, as MUSICAL's.
- **An octave down**: every step at octave -1, the jumps at 0 (the sub's own OCT, -1 by default, still applies).
- **Glides** where a note runs into a different next note, three in ten; accents on the one, often on the three,
  and a few more.

ROLL turns BASS SEQ on, so the line is heard at once, and UNDO takes it back: the undo snapshot now keeps the bass
with the project, the sound, the chords and the drums. The test (bass_roll) checks 200 rolls for all of it.

## A melody, not a walk (2026-11-01)

MUSICAL (2026-10-31) rolled a phrase in a form (A A' A B ...) but walked each cell by random steps from a chord tone
and bounced off a range of one octave and a bit, and A' was a copy of A. The user: it plays safe, often repetitive,
within a few notes, within one octave. What the tunes people remember do instead, and what v2 does:

- **A contour.** The phrase has a shape: an ARCH that climbs to its climax in the answer and comes home, a RISE
  that keeps climbing, a WAVE that dips first, a FALL that opens high and settles. The contour gives every cell a
  register in scale degrees from home (B four to six up, C down), and the climax is the third or fourth cell, never
  the first.
- **A line towards a target.** In a cell the notes head for the next cell's register four times in five, mostly by
  step, a quarter of the time by a skip of a third, and now and then by a leap of a fourth to a sixth onto a chord
  tone, which the next note answers with a step back the other way (the oldest rule of melody). Never the same note
  three times, never straight back to the note before the last.
- **Development, not copies.** A' and B' are A and B moved along the contour: the same rhythm, flags and samples,
  the pitches shifted by scale degrees (a sequence), strong steps snapped back to chord tones.
- **The range.** The walk may use the whole pitch span, and a line pushed past it takes the octave field up rather
  than bouncing back; the climax cell starts an octave up in almost half the rolls.
- **What stays.** Strong steps on chord tones, the first step playing, the phrase ending on the root at octave 0,
  A back at step 9 in the four-cell forms, pulses 1 and nothing skipped, the mask and EDIT's amounts.

Measured over 300 rolls of 16 steps (random_musical): a phrase spanned 4.9 scale steps and used 3.8 distinct notes
and reached the octave above in 41 rolls; now 7.1, 4.8 and 135, while strong steps still play 95%, weak 40%, and the
melody moves 2.0 scale steps a note against MED's 4.65. The test holds the floor at a span of 7 and 4.5 notes.

**v2.1, the same day.** The user heard the sound examples as "a looped 8-step": with A A' A B, A B A B' and the
two halves A A', the first cell came back word for word at step 9 in most rolls and A' was a transposition, so
the two halves of the bar sounded alike. Now the forms are A A' B C, A B A' C, A B C A' (A late or not at all) and,
less often, A A' A B and A B A B'; two halves are always A B. A' and B' are developments in one of three ways: a
sequence (the line moved), an inversion (mirrored about its first note), or a displacement (the rhythm a step
later), so the answer is recognisably A and still not A again; and an answer cell may anticipate its middle beat
(a syncopation) when the step before it rests. Over 300 rolls A is back at step 9 in 75, the second half never
repeats the first, the span is 8.3 and the distinct notes 5.4; the test keeps the return between 30 and 150 and
the repeat at most 15. The bar itself still loops every 16 steps, as a bar does: a longer melody is LENGTH 32,
where MUSICAL writes four cells of eight.

**v2.2, the same day: "not complex enough".** What was plain was the rhythm: every note a sixteenth, rests by
chance, no figure to hold on to. Now a cell's rhythm is a motif from a library (bit a step): for cells of four
`x.xx`, `xx.x`, `x..x`, `xxxx`, `x.x.`, `xx..` for the motif and `.xxx`, `.x.x`, `.xx.`, `xxx.` among the
answer's; for cells of eight the 3+3+2 figures `x..x..x.`, `x.xx.xx.`, `xx.xx.x.`, `x.x.x.xx` and their offbeat
answers; sixteen is two eights. A weak step flips one time in ten, a busy roll adds a hit and a sparse one takes one
away, so the motif is a family, not a stamp. On top: a cross-rhythm of accents every third step in a third of the
cells, ratchets on weak steps twice as often, slides into weak steps four times in ten, chance notes on a quarter
of the weak and medium steps (60% and 75%) so the loop differs from round to round, and one leap in five an
octave. Measured: span 8.6, distinct notes 5.3, the octave above in 174 rolls, strong steps 77%, weak 53% (the
floor is now 65% weak), motion 2.2 against MED's 4.65. Cells of odd length (12 steps as three) keep the chances.

## Black ground (2026-11-01)

The user found the screen busy: the HTML's five green tones (ground #040E08, two panels, lines, dim and mid text)
sat under everything, so the frame competed with the sequence. The new rule: the ground is black (#000000), the
frame is grey, and a colour appears only where it means something. Labels #6E7470, standing figures and the status
line #8E948F, values #E1FFEE or the knob's colour; a card #101010 only where the content needs one; one hairline
#262626 between the zones (under the header at 29, over the strip at 171, over the footer at 188 with a hairline
between its columns, over the status at 220) instead of filled bands. The zones keep their geometry, so no drawing
routine moves; the body stops at row 170 and the footer's text rows are 189 and 205. The header reads the page in
white and the layer in the page's colour (HOME: `HOME > A` with the segment in its colour); the tempo is green only
while playing. The functional colours and the segment colours are untouched. HOME first: segment lines under the
letters, bars in their segment's full colour (the playing one white-capped and white-topped, the picked one framed),
the keys' strip as quiet cells with the label in its colour. Then every other page: the cards went (ui_section and
the parameter panels draw the title and the picture on the ground), the sliders' tracks are a grey hairline and
their thumbs take the value's colour (they were all green). The four value rows stay under each picture: the mockups
dropped them for the footer's numbers, but on the layers whose body is nothing but those values (GLOBAL MIDI, the
sample's trim) the body would be empty, and a slider is the one picture a value has. Mockups: the design canvas of
2026-11-01; the result is the manual's screens.

## HOME's knobs are yours (2026-11-01)

The HTML's four macros (CUTOFF, DECAY, SPACE, DRIVE) are HOME's K1-K4 by default, and they stay the default. But a
front screen is where you play, and what you want under your hand differs by set: the user asked to choose. EDIT
tapped on HOME is KEYS already, so EDIT held half a second is MACROS: each knob then picks, round a list, what it
will turn, and a tap of EDIT leaves (EDIT's tap waits for the release now, like SAVE's). The list is the live
parameters that make sense in a performance and are not already somewhere on the panel: nothing the black keys do
(transpose, MUTATE, RESTART, CLEAR, FILL, BASS MUTE, REVERSE, REPEAT, UNDO, RNDMZR), nothing the encoders do (tempo,
intensity, the slot). Picking turns nothing; the LFO comes on when its macro is first turned, since a silent knob
is worse than a switch flipped. The choice is the project's, in its own storage section (SEC_MACROS) so an older
firmware skips it and a record without it gives the four, and not a slot's: how you play, not what. The map's text
rows are kept by hand with the code, as every row is (the planned extractor was never written; the
mapping tests pin the rows instead), and `make screens` supplies the pictures.

## The status line counts beats, not steps (2026-11-01)

While playing, the status line used to read the sequence's step of its length (`15/16`). The user's point: a step can
take several clock pulses (PULSE), so the step number says nothing about where in the phrase you are, and what matters
is the place in the length before RESET. Now, with RESET set, it counts the beats of that length in clock pulses
(`21/32` for 2 BAR: the engine's pulse count modulo its loop length, the thing the reset itself is timed on), and the
step is left to the bright bar on HOME and the cursor on STEP. Past 99 beats (8 BAR) the field is six characters, so
it reads bar.beat/bars (`7.13/8`). With RESET on FREE there is no phrase to count, and the step of the length stays.
Stopped, the length in steps (`16 ST`) as before. The HTML has no master reset and no such counter: a firmware
decision.

## Pictures in the manual (2026-11-01)

The README's tour and every row of the UI map show the screen as a picture. The pictures are not photographs, not
drawings and not the HTML's: the firmware itself draws them, in host mode, on a scripted tour of the panel
(`tools/screens.py`, `make screens`). The script presses the buttons, turns SELECT and holds the keys the way a
player does, waits for the layer readout to clear, and takes the screen; the PNGs (240 x 240 doubled, ~8 KB each,
77 of them) go to `docs/screens/`, and the map gets a `Screen` column keyed on its Page and Layer names. So a picture
is always of the code it sits next to, and a UI change regenerates them in the same commit as the map. For that the
host keeps the splash up for 1.5 s like the target does (it used to skip it), which `make host`'s first default shot
now shows. Pillow is not needed: the PNG writer is zlib and struct.

## One key that always holds (2026-11-02)

The product owner, playing LOOP CYCLE: ROOT+ and TRANS did the same, a changed root showed nowhere, and the bass
could not be transposed within the key. Both added semitones to the finished note, so they were the same; TRANS and
BASS TR left the key; the bass added two scale offsets as semitones and could leave the scale. Decided: "always
rounded into the key; the global key and root lead, unless CHROMATIC or a loop step that is not FOLLOW."
- **The key now** (`mello_engine_key_now`): the KEY page's root and scale, the loop step's KEY and SCALE where they
  are not FOLLOW, ROOT+ moving the tonic. The status line's key, KEYS' rounding, its strip and the keys' lights read
  it; what KEYS records is the same place in the project's key, which the loop step moves as it moves the rest.
- **ROOT+ moves the key, TRANS the line within it.** TRANS and BASS TR stay in semitones, and the note they land on is
  rounded into the key now in their direction (+1 in C minor: C to D, Eb to F; -1: D to C), so no two neighbouring
  notes collapse into one and a line keeps its shape. The bass's summed tones and the chord's root shift take the
  nearest tone of the key. CHROMATIC: semitones, unrounded. The chord's POWER fifth stays a fifth.
- Test: key_system (exact notes, the key now, and a sweep of every scale, root and loop setting: about a million
  lead, bass and chord notes, none off the key; without the rounding 43% were).

## The bass an octave lower (2026-11-02)

"Too bright, even at OCT -1." OCT -1 put the bass one octave under the root (C3, 131 Hz at C4). The bass voice
(BASS's modes, BASS SEQ, DRONE) now sounds an octave lower with the same OCT values: OCT -1 is C2, 65 Hz. The floor
stays at MIDI 12. Projects saved earlier drop an octave too, which is the point. The follower (the lead's
sub-oscillator, with its own OCT) stays where it was.

## EVOLVE's GATE: LENGTH and RETRIG (2026-11-03)

The HTML's EVOLVE GATE route, on by default at 35%, sets a step's gate to MULTI (a new attack on every pulse) when
the register's bit is lit and to SINGLE when it is not, at DEPTH's chance. On steps of several pulses that is heard as
ratchets, and it also played steps that were rests or failed their probability. The product owner heard GATE as the
note's length. A departure from the HTML, accepted to try (ROADMAP E7):

- **LENGTH** (the old GATE bit, so a saved GATE ON plays LENGTH; on by default at 35%): the register's value shortens
  each note, at DEPTH 100% down to a quarter of its length, at 35% to about three quarters. It never adds an attack,
  never plays a rest and never silences a note. HOLD steps are ties and keep their length.
- **RETRIG** (a new route bit, off by default): the HTML's re-gate without its other half, a lit bit makes a playing
  step MULTI at DEPTH's chance; an unlit bit leaves the step as it is, and a rest stays a rest.
- On the screen, ROUTES' K1 is GATE: OFF, LENGTH, RETRIG or BOTH; DEPTH's GATE sets both.
- The sub's TM mode reads the register's bit whatever the routes (it read it only with GATE on).

Test: tests/mello/evolve_gate.c (the same notes as EVOLVE off, none longer, none under a quarter; RETRIG adds
attacks and plays no rest).

## The chords behind the lead (2026-11-03)

The chords' defaults were loud and open: LEVEL 32%, CUT ~1 kHz opened to ~2.8 kHz by ENV 38% at every chord, SPACE
100%. Rendered with the default project, the default chords were 3.8 dB over the lead. New defaults (ROADMAP E4):
LEVEL 18%, CUT ~800 Hz, ENV 22%, SPACE 60%; CHORUS, RES and the envelopes as they were. Measured the same way, the
chords now sit 2.0 dB under the lead, with 6.3% of their energy above 1 kHz (11.7% before). A held chord against a
short lead reads louder than its RMS, which is why LEVEL went below the proposed 23%. Projects saved earlier keep
their own values (but a save from the chords' first format, which held no voice, gets these); a new project gets
them.

## B0 is ON, and a part's first page plays it (2026-11-03)

CONTROL_GRAMMAR's G1 and G2, the first of the rules G1-G8 (ROADMAP "Next: everything open"). G1: on every page with a
part or a lane B0 is its ON. DOT had none (B0 was empty): B0 now switches the picked matrix, saved in bit 6 of its
mode byte (older builds read the mode as HORIZ, as with REV in bit 7). An OFF matrix keeps its route moving, so it
comes back in place, and sends nothing; the page draws it dimmed. G2: BASS's first page turns BASS SEQ on and off
on B1 (SEQ, lit when on), in place of STEP, which only repeated a white key. The strip's plain cells (pages too full
for frames) lost the pixel each kept beside its label and got a hairline between cells of a group instead, so DOT's
eleven keys fit. Tests: control_authoritative_mapping (verify_g1_g2), dot_orders (OFF sends nothing, the route
moves, OFF through a power cycle).

## SUB MELLO, or the four voices (2026-11-03)

Decided 2026-11-02 (ROADMAP E6, F6): SUB MELLO in place of the chord synth, the synth's code kept. Built that way
(0.5-f48, the synth behind a build flag), then decided again the same day: both, one per project, so a project
chooses its chord sound and the two always fit, since both read the same chain. The chord part's harmony (the chain,
its progressions, MOTION's NEXT, HARMONY's FOLLOW and DRIFT, B1 BASS on the chord's root, the routes to C.CUT and
C.LEVEL) is the same for both. B2 POLY on the CHORD page picks the sound, saved with the project (SEC_CHORD version
5; a project saved before it plays POLY, as it did):

- **SUB MELLO** (POLY off, a new project's): one voice, and one more for the last note's release, through the same
  filter, envelopes, high-pass and SPACE, with no chorus; a note as loud as one voice of a triad, so LEVEL means the
  same for both (default project, default part: 2.9 dB under the lead; the four voices were 2.0). The engine plays
  the chord's tones one at a time: BROKEN (low, high, middle, high of the voiced chord on every pulse; the default
  mode) and WALK (on every fourth note the chord tone nearest a step on, a scale step between, turning at the
  chord's ends), new; the arpeggios as they were; STAB the top tone, HOLD the top tone held (VLEAD moves it
  least), a PATTERN step its lowest tone. CHORUS and STRUM are blank on the screen and their knobs inert.
- **POLY**: the four voices with chorus and STRUM as before 0.5-f48. BROKEN and WALK play single tones here too.

Measured in fm1-emu (mello_engine_stress, instruction counts): the worst case without the chord part 64.7% of the
chip, with SUB MELLO 67.9% (3.2 points), with POLY 72.6% (7.9 points); the worst case stays POLY's. The default
pattern 32.2% (the part is off by default). RAM as before 0.5-f48 (both voices are built). Tests: sub_mello (one
note at a time in every mode, BROKEN's figure, WALK's beats and steps, every note in the key, two voices at most,
POLY's STAB together); storage_chord_regression (POLY through a power cycle); the four-voice tests set POLY.

## A send per part (2026-11-03)

ROADMAP E11 / F8. Before: the lead, the bass and the samples were one bus through the lead's filter (HOME's CUTOFF)
and distortion, sent to the delay and the reverb with the FX pages' WET; the chords and the drums each had one SPACE
to both. The bass could not be kept out of the reverb, and the lead's CUTOFF swept it. Now:

- MIX has three layers on SELECT: LEVEL (as before), DELAY and REVERB, each part's send (LEAD, BASS, CHORD, DRUMS;
  the samples go with the lead). The FX pages' WET stays, scaling every send of its effect; the chords send 800 /
  1000 of their share, as their SPACE did. SPACE left the CHORD (TONE) and DRUMS (KIT) pages: one place for sends.
- The bass leaves the lead's filter and distortion (a departure from the HTML, where Tone's chain filtered both):
  it has its own filter and DRIVE since BASS's FILTER layer. It enters the mix at the level the lead's path gave it at
  the defaults (measured: within 0.01 dB), still under the LFO's AMP and the kick's DUCK.
- A project saved before (FX section version 3 or older) gets the sends it played with: the lead and the bass all
  of theirs, the chords and the drums their SPACE. A new project: the lead 100%, the bass no delay and 20% reverb,
  the chords 60%, the drums 25% (their SPACE defaults).

Tests: fx_sends (the defaults; a part at 0 sounds as with the effects off, at 100% not; the lead's CUTOFF leaves the
bass alone; MIX's layers set the sends; saved). SEC_FX version 4.

The delay's reach (F9, F10): DIV gains 32N, 16D, 2T, 2D and 1 BAR (stored as 9..13, so the older numbers keep their
meaning; an older build reads them as 8N). The line holds 1.49 s; a time past it runs the line at half rate (every
second sample written, two averaged; the read point in half slots), so it reaches 2.97 s and 1 BAR fits from 81 BPM;
HI CUT already takes what half rate loses. A division past even that plays the longest the line holds and shows a
"~" after its name. LO CUT is on at 120 Hz on a new project (it was OFF, and hard to find); its one-poles keep their
state in Q8 with the output rounded, since in Q0 a few LSB stayed in the feedback for ever and the unit never
counted as silent (found when it became the default: audio_silence_regression). make parity: hot_fx loses its
delay's low end under 120 Hz (the HTML has no LO CUT; audio_html_parity sets it off), sub_dry its share of the
distortion's tone filter. Test: delay_reach (the echoes of 2N, 2D and 1 BAR on time, 1 BAR at 60 BPM at the reach).
A ping-pong option needs two read points and two filters' states: it is its own item (F25).

## Performance on every part, in one place (2026-11-03)

CONTROL_GRAMMAR's G4 (ROADMAP E2, F3, F4, F18). Before: B5-B8 were FILL, BASS MUTE, REVERSE and REPEAT, held, on every
page, acting on the lead's sequence only (the drums, BASS SEQ and the chord chain ran on their own clocks); MUTATE was
on HOME alone.

- **B5 PERF** opens PERFORM: tapped (let go within 0.4 s), until PERF again or a page button; held, while held. Its
  white keys, a 4 x 4 on the screen in the keys' order: FILL, REVERSE, REP 8 / 4 / 2 / 1 (pulses) while held;
  RESTART, MUTATE, TRANS - / + on the press; MUTE LD / BS / CH / DR latched (MIX's mutes). Keys 15-16 free.
- **B6 MUTATE** on every page; B7-B8 free for the pages; HOME's own keys lose MUT (- + RST CLR stay where they were).
  Where the strip is too full for frames, PERF and MUT show as P and M.
- **Every part**: the history keeps, with each of the sequence's pulses, the drums' and BASS SEQ's step and the chord
  chain's chord, arpeggio and pattern places; REVERSE and REPEAT replay them all, each part's own place moving on
  underneath, so letting go lands every part in time. FILL: a snare and glitch roll on every drum step (two hits at
  least, chance aside; since 2026-11-05 it builds, "FILL builds" below), every step of the bass line, the chords struck on every step (HOLD's again). A CHAIN TRIG
  chain moves by the triggers REVERSE / REPEAT replay.
- Holding an action no longer clears MIX's mutes (perf_poll built the state from nothing and set it whole).

Tests: perf_parts (REPEAT 4 loops the drums', the bass's and the chords' last four; REVERSE plays the drums backwards;
let go, every part in time; FILL), ui_perf_keys (PERF tapped and held, the white keys, the mutes kept, a page button
closes it, B6 MUT off HOME), the contracts' strips.

## REC where you are (2026-11-03)

CONTROL_GRAMMAR's G3 (ROADMAP F5). Before: recording was HOME's EDIT > REC only, REC cycling SEQ, BASS, CHORD; the
drums could not be recorded; a key played while recording on the clock was not heard, and stopped every key sounded
as the lead.

- REC on STEP, BASS, CHORD and DRUMS records that page's part, from its picked step, with HOME's KEYS > REC's own
  writing (the key rule, a held key's tie or glide, a second key's chord shape, SEL a rest, one UNDO). REC again,
  another page or PLAY's stop ends the take. The strip says what the keys do, in red; REC's LED is lit.
- DRUMS: white keys 1-4 a hit of KICK, SNARE, HAT, GLITCH where the cursor is (stopped; a key held with another, the
  same step) or the clock is (playing); 5-8 the last hit's ACCENT, RATCH (1-4 round), PITCH down, up.
- Heard: stopped, every key, in the part's own voice (the bass's, the chords', a drum's); playing and recording, a
  key that landed on the step already sounding (the clock had passed it, so the sequence will not play it this
  round). One that rounds to the next step is not, since the sequence plays it there in a moment.

Test: rec_pages (each page's take, its sound, UNDO, the ends of a take; the drums' voices, same-step keys and locks).

## K1-K4 the same on every voice (2026-11-03)

CONTROL_GRAMMAR's G6 (ROADMAP E12, F11). CUT was K3 on the lead's OSC/FILT, K2 on BASS's TONE (RES on FILTER), K1 on
CHORD's FILTER, and the drums' TONE K3. Now each voice's first sound layer is K1 CUT, K2 RES, K3 DECAY or ENV, K4
LEVEL, and the rest moves to the next:

- the lead: FILTER (was OSC/FILT) CUT RES DECAY LEVEL (the lead's level, MIX's LEAD); OSC (was LEVEL, now second on
  SELECT) WAVE PWM SLIDE MASTER;
- the bass: FILTER CUT RES ENV LEVEL; VOICE WAVE DECAY RELEASE DRIVE; TONE GLIDE OCT F.DEC ACCENT;
- the chords: FILTER CUT RES ENV LEVEL; TONE WAVE CHORUS LINK;
- the drums' voice: TONE (their cut) TUNE DECAY LEVEL; the sampler keeps LEVEL first (no filter).

Done as a table in front of the pages' own code (KNOB_MAPS in mello_ui.c): each knob of a mapped layer names the
layer and knob where the parameter's code is, and the footer, the knobs, the readout and the colours all go through
it. The layers' pictures are still drawn by their own index. Test: rotary_mapping_parity (labels and handlers),
ui_readout.

## The screen in its new order (2026-11-03)

CONTROL_GRAMMAR's G7 (ROADMAP E3, F12), as chosen from the sketches (B, and the readout at the bottom):

- One line on top: `PAGE > LAYER` where it fits in 16 characters, else the layer alone (the printed button left the
  line: the lit panel button says it); on the right the key sounding in short (`CMIN`, `C#DOR`) and the count. The
  tempo left the header (SELECT's readout on HOME, GLOBAL's CLOCK); NOSAVE or FULL show in red in the key's place.
  The status line is gone; the count it carried redraws the header.
- The picture 18 rows taller, K1-K4 under it, the black keys' strip at the bottom, nearest the keys.
- The readout (a knob's name, value and slider, 1.2 s) covers K1-K4 and the strip, not the body: name and value
  large on one line, else the name small beside a large value, else both small.

Done in the draw layer every page goes through (fit_fill / fit_text, FIT_ROWS): the pages still draw in their old
rows, and each zone is moved to its new place, the body stretched (fills grow; text keeps its size and moves). So
every page has its new height without its own code changing; the readout and the splash draw in the screen's own
rows. Two truncations it showed were fixed (a SEGMENT pill with 'A13x4', a cutoff of four digits in Hz now whole).
Tests moved to the new rows (the strip's, K1-K4's, the header's count); Big screen's mirror check is pixel-exact.

## The lights by one rule (2026-11-03)

CONTROL_GRAMMAR's G5 (ROADMAP E8, F13). Every page used on and off only and marked the playhead by flipping its key,
so it went dark on a step that plays and lit on one that does not; the black keys were never lit. Now three levels,
on every page and on both kinds of key: lit = now, active or held (the playhead, the step or cell in focus or held,
the read position, a switch that is on, PERF open, the root in KEYS); glow = set or there (a step that plays, a cell
that is on, a saved slot, a chain's chord, a scale tone, a black key that has a function); dark = nothing. The glow is
the HAL's existing layer (fm1_led_dim, FM1_GLOW_NS a frame), reached by a small helper in hal/fm1_input.h
(fm1_led_glow_key, Dinghy's file) and a key_glow draw op. Its cost, measured in fm1-emu: the default pattern playing
from 34.0% to 36.0% of the chip (instruction count: the timer's tick waits out the glow pulse where the shift is
shorter than it); a cheaper timing (no reads once the pulse is over) gave nothing and was not kept. How bright the
glow reads against lit is to be checked on an FM-1 (F24). Tests: ui_home_perform (steps glow, the playhead lit),
keys_record (scale tones glow, the root lit).

## Modulation seen moving (2026-11-03)

ROADMAP E7 (2), F14. EVOLVE, DOT and the LFO moved a value without the screen showing it. The audio now keeps what
modulation does to each destination at the end of a block (MelloAudio.mod_view, permille of the destination's range,
11 values, written once a block, never read back by the audio); the UI looks at it every 66 ms (~15 times a second,
paced by its own tick, so the UI's state does not depend on the clock) and redraws the body only when a thumb on the
page moved. A value row whose parameter is a modulation destination draws a second, white, thin thumb where the value
is now; none when nothing moves it, so a still page looks as before. Which row is which destination is found from
the row's label on the page (CUT, RES, NOISE, FM, ...), one table. Test: mod_view.

## Notes by name (2026-11-03)

ROADMAP F17 (Phase 3's music units). The KEY page showed ROOT as a MIDI number (60) and a LOOP slot's KEY as a pitch
class (0-11); both are named now (C4; D), as the step pages already named their notes. The other bare numbers on the
pages were looked at and are counts (HOLD 16, PULSES 6, SPAN 2) and stay numbers.

## GROOVE (2026-11-03)

ROADMAP E10, F15. Wanted: more rhythm than MUSICAL (rests, several hits on a step, more complexity). INT on the
RANDOM page now goes LOW, MED, HIGH, MUSICAL, GROOVE. GROOVE is MUSICAL's phrase (form, melody, contour, the end on
the root, MUSICAL's random order untouched) with a rhythm layer on each new cell, in this order:

- **Ties.** A note on a beat before a rest is held over two pulses (pulses 2, HOLD) and the rest after it skipped,
  so a bar stays a bar; now and then a tie swallows the weak note after it instead. A tie never crosses a cell.
- **Offbeat ratchets.** An odd step that plays doubles (ratchet 2), and the step after it rests more often than not:
  a figure and its answer.
- **A roll in.** A cell's last note three or four times, accented (40% of motifs, 60% of answers).
- **Ghost notes.** A weak rest between notes plays the note before it again, or a weak note becomes one: a chance
  note at 45%, unaccented, so the loop breathes from round to round. Ghosts are written whatever the mask says about
  chance (the default mask leaves chance alone); MUSICAL's own chance notes still follow the mask.

The mask still picks what changes: without PULSES no ties, without GATE no ghosts; a tie the mask cuts in two is
undone. Over 300 rolls of 16 steps (tests/mello/random_groove.c): 22% of the notes ratchet (MUSICAL 7%), a roll in
in two rolls of three, a tie in two of three, ghost notes in three of five; 115 of 158 offbeat ratchets answered by
a rest. INT is not saved, as before.

## The stacks measured, the event smaller (2026-11-03)

ROADMAP B4's leftovers, F21. **Stacks.** They lie outside the 96 KiB of .data/.bss (app.ld: the user stack 23.75
KiB, the system stack, where the interrupts run, 7.75 KiB, each under a 256 B guard band), so the build's RAM guard
never saw them. tools/emu_stack.sh runs a package for 11 s in fm1-emu (PLAY, RNDMZR three times, every page, SAVE,
a held step) and reads how deep each went: the emulator's RAM starts at zero, so the lowest word not zero is the
high-water mark (a frame of only zeros would hide: it can read a little short). 0.5-f59, the default pattern and the
worst case alike: user 3.2-3.4 KiB, system 1.1 KiB; neither guard band touched. The deepest is the main loop's (the UI),
not the audio. Room enough: no change. **The event.** MelloEvent held three enums of 4 bytes (type, voice, gate);
held in a byte each it is 44 B, not 60: both queues together 2 KiB back (RAM 89952 -> 87904 B of 98304). **UNDO** as
one packed slot was looked at and left: its copies are 1.1 KiB, and packing them costs a codec on every UNDO.

## A save without a stall, a clear on purpose (2026-11-03)

The review's P2 items (ROADMAP F22). **The stall.** A save (2 s after an edit while stopped, or SAVE) erased the
record's sectors at once, up to 11 for a project with every pattern slot full: each 4 KiB erase holds the main loop
~50-400 ms on the chip, so the screen and the keys froze 0.5-4 s, often in the middle of editing. mello_storage_poll
now erases one sector a call and writes the record once the bank is erased; PLAY half-way stops it (nothing is
written while playing, as before), and it goes on where it was, erasing nothing twice. The bank is always the one not
in use, so a save cut anywhere leaves the last project whole. The check that no bank holds a newer firmware's
project runs before the first sector, as before the first erase. A held key or a knob still waits out one sector.
Test: storage_save_steps. **The clear.** CC 113 on channel 16 (the sample tool's CLEAR) emptied a slot for any
controller that sent it while stopped. It is now taken only as the very next channel message after a QUERY (CC 114)
of the same slot; tools/fm1_samples.py clear sends both (the host tool is in tools/, Dinghy's directory). Realtime
bytes between do not count. Test: sample_transfer_roundtrip. **NOSAVE.** The third item, the screen saying nothing
when saving is off after a rollback, was already done: the header shows NOSAVE (or FULL) in red.

## The emulator smoke (2026-11-03)

ROADMAP Phase 0's last item, F23. The old ci/build_target.sh ran two smokes on the web emulator at 80 MHz: playing
while the encoders turned, the sound still alive after, and real-time margin. tools/emu_smoke.sh does the same on
fm1-emu, which this repository already measures with: 10.5 s, PLAY after the splash, every page, K1-K4 and SELECT
turned while it plays, a roll, REC; it fails if the run stops short, a stack guard trips, the sound is silent or the
last 2 s are under a tenth of the run's peak, or the audio interrupt passes 60% of the chip (85 for a MELLO_STRESS
build). 0.5-f60: 29.5%, the sound alive to the end. `make emu PKG=...` runs it and tools/emu_stack.sh. A first
version pressed PLAY during the splash, which drops keys: it heard one note die away and still passed; the tail check
is now relative to the run's peak, so that case fails. The budget report the old script had is tools/build.py's,
on every build. CI does not run the smoke yet: the shared zvenson/fm1-build workflow has no fm1-emu, and changing a
workflow file needs the push token's workflow scope.

## The output level (2026-11-03)

ROADMAP F20. A departure from the HTML, asked for: "as loud as it should be, in the upper range before it clips;
never mind the HTML here". Measured at the default MASTER over 8 s renders: the default pattern peaked at -15.8 dBFS
(RMS -32.8), twenty rolls with every part on at -12 .. -16, the worst case at -14.9. MASTER was applied after the
limiter, so even at its top the output could not reach the limiter's -1 dBFS. Now the mix goes through MASTER, then
a fixed +11 dB (OUTPUT_GAIN_Q12), then the limiter (-1 dBFS, as before), then out. The default pattern peaks at
-4.8 dBFS (RMS -21.8), rolls with every part on at -0.9 .. -3.4, the worst case at -3.9: nothing clips, the limiter
only takes what is turned up past that (DRIVE, MIX's levels up). The tail detector that keeps the effects running
(and lets SAVE in when they are done) looks for more than 8 LSB as before the gain: the reverb's last bits sit a few
LSB above zero for ever, and at +11 dB they would have kept it from ever being silent (audio_silence_regression
caught that). `make parity` renders with the gain at 0 dB (-DMELLO_OUTPUT_GAIN_Q12=4096), so it still compares the
engine with the HTML and not the FM-1's output stage.

## Distortion keeps its level (2026-11-03)

Asked for with the output level: gain compensation wherever a drive is turned ("fine on the main synth, missing on
the drums, among others"). The main DIST had it (its curve scaled so a sine at -8 dBFS keeps its AMT 0 level), and
so did the oscillators' SAT. Measured alone (tests/mello/drive_makeup.c, the output's gain at 0 dB so the limiter
hides nothing), against the same part with no drive, 25 .. 100%:

| drive | before | now |
|---|---|---|
| the kit's DRIVE | +5.5 .. +7.1 dB (its fixed -6 dB at full was not enough) | -0.2 .. -1.2 dB |
| the kit's DRIVE with FOLD 60% | +3.6 .. +6.9 dB | -0.6 .. -1.0 dB |
| the kick's TONE (its own drive) | within 0.2 dB | unchanged |
| the bass's DRIVE | -1.6 .. +1.1 dB | unchanged |

So the kit's DRIVE was the one that needed it, and a sample slot's DIST (soft_drive's up to 1.73x: a sample at -6
dBFS ~4.5 dB louder at full, worked out from the curve; no render test, as it needs a sample loaded). Both now have
a makeup worked out on the main loop when the config changes (the stage's mean |y| held to its level without the
drive) and the render only multiplies. The kit's DRIVE is modulated, so it is a table of 17 points over DRIVE (with
the config's FOLD), read with a multiply, no divide. A single sine did not fit the kit (its hits are transients, and
the tails are what a drive lifts most): its reference is a hit, a sine dying away from about a kick's peak. The
kick's TONE and the bass's DRIVE stay as they were; the test keeps them within 2 dB. The snare's fixed crunch has no
knob and stays part of its sound.

## ARP: BASS, DRUMS, CHORD (2026-11-03)

The product owner: "chord should not come first". ARP now opens BASS, then DRUMS, then CHORD (with the Chord Machine
compiled out, BASS and DRUMS). The rhythm section first, the colour after. The UI map, the README's tables and tour,
UI_ICEBERG and the screens tour follow; control_action_contract checks the order.

## PING (2026-11-03)

ROADMAP E11 / F25: the delay's ping-pong, on B2 of the FX pages (with PRE-DIST on B1), saved with the project (SEC_FX
v5; older saves load with it off). The line stays one channel: it is read at the time (left) and at twice it
(right, at FDBK), and fed back from the second tap at FDBK squared, so echo n comes at n times the time at FDBK^(n-1),
left, right, left ...: the same series as without PING, taking turns (tests/mello/delay_pingpong.c: L, R, L, R, each
6 dB under the last at FDBK 50%, as without). The second tap has its own LO CUT and HI CUT states; it costs a read
and those filters, only while PING is on. Its reach is half the line's (1.49 s, half rate past 0.74 s), as it reads
twice as far; past it the longest it can, as before. With PRE DIST the distortion is one channel, so both taps go in
together: the echoes keep their rhythm, in the middle.

## A label on its own box (2026-11-04)

A bug from the new screen (F12): the draw layer gives each text the colour of the fill it sits on (fit_bg), but a
rounded box's main fill leaves out its edge columns (ui_round_fill), so a label as wide as its box found no fill
under it and was drawn on black: a black band across PERFORM's cells, the strip's cells (RNDMZR's purple, a lit
cell's colour) hidden behind their labels, and the same on other pages' pills and cells. fit_bg now allows two
columns of slack each side. 78 screens change; most show the colour the code meant all along.

## PERFORM: performance only (2026-11-04)

The product owner: RESTART does not belong on the performance layer, only real performance things; the mutes stay,
as they are essential, but should come in more quantized; be creative (inspiration from a small pocket synth's
punch-in effects, no copying). PERFORM's sixteen white keys are now a row each, in the row's colour:

- **The sequence** (coral): FILL, ARP, REVERSE, ACCENT. ARP plays the step's note as an arpeggio, root, third, fifth,
  octave in the scale, a pulse each, every pulse (rests too); ACCENT accents every lead note (121, as a step's
  accent) and drum hit (127).
- **The repeats** (gold): REP 8, REP 4, REP 2, REP 1, as before.
- **The sound** (cyan): LP SWP and HP SWP, a state variable filter on the whole mix whose cutoff glides while held
  (low-pass 7.6 kHz to 200 Hz, high-pass 30 Hz to 2 kHz, closed in 1.5 s, back in a quarter of a second, a little
  resonance at the edge, out of the path when open); THROW, everything (half level) into the delay with its
  feedback raised towards 70%, WASH the same into the reverb, both sliding in and out over ~10 ms and working with
  the effects' WET at 0; their tails ring on (the tail guard is kept 3 s).
- **The parts** (red): LD OFF, BS OFF, CH OFF, DR OFF, the mutes (six letters fit a cell; MUTE LD ran into the
  next). Latched, MIX's mutes; stopped, at once; playing, asked for and turned on
  the next beat (every fourth pulse), framed bright until then; a second tap before the beat takes the ask back;
  one still waiting at STOP comes in then.

Gone: RESTART (the engine keeps it), MUTATE (always on B6), TRANS - and + (HOME's black keys). Never saved or undone,
as before. The sweeps cost CPU only while they move; THROW and WASH a few multiplies while held. Tests: perform_keys
(ARP's notes, ACCENT, a mute on the beat, the sweeps' highs and lows, THROW's and WASH's tails), ui_perf_keys.
dinghy.c (Dinghy's file) hands the engine's held effects to the audio, as it does the mutes.

## Bugs and resources looked at (2026-11-04)

Asked for: a look for bugs and at what the firmware uses. Found and fixed, each in its own commit: a label on a
box drawn on black (fit_bg, from F12: 78 screens), a mute asked for on PERFORM left waiting across STOP, and an
undefined left shift of a negative in the delay's LO CUT (make sanitize failed in nine tests on it; it passes
again). A stack-buffer-overflow ASan reported once came from editing a header during the run, and is not there in
a clean run.

Where it stands (0.5-f65, fm1-emu, instructions; the device's GLOBAL > CLOCK CPU nn% is the truth, F24):

| | |
|---|---|
| the default pattern | 37.5% of the chip |
| the worst case (every part, every effect, PING; mello_engine_stress) | 80.3% (72.7% in 0.5-f40) |
| RAM (.data + .bss) | 88128 B of 98304: 10.2 KB free, the build's guard at 2 KB |
| the stacks (tools/emu_stack.sh) | user 3.2 of 23.75 KB, system 1.1 of 7.75 KB |

The worst case now has PING on (the second tap's read and filters). PERFORM's held effects are not in it: the UI
writes the held keys over them on every input, so a stress build cannot hold them (a first try measured nothing);
they cost a few multiplies a sample (THROW, WASH) and two state variable filters a channel while a sweep moves, its
coefficient now worked out every 16 samples. Tried and measured: inlining the delay's read (0.1 point, not kept),
one multiply for the delay's return without PING (kept), caching the kit's DRIVE makeup (nothing measurable, not
kept). Where real room is, by the host bench (make bench, the worst case): the drums ~26%, the lead's unison ~19%
and OSC 2 ~16%, the reverb ~14%, the chords ~15%. Each would change how something sounds or is built, so none was
touched unasked; the glow LEDs' 2 points (F13) are the key scan's, in the HAL.

## Everything on at once, measured (2026-11-04)

Asked for: a run with everything active, modulation, the synth's parameters and the performance effects, its
CPU measured and its sound sent, on a GROOVE sequence. mello_engine_stress (the worst case) now also turns EVOLVE on
with every route and two sound routes (NOISE, FM); a MELLO_STRESS_GROOVE build rolls its sequence with GROOVE. The
held effects go through the real keys: tools/emu_cpu.sh takes more of fm1-emu's --keys in EMU_KEYS, and the run
taps B5 PERF and holds FILL, ARP, ACCENT, LP SWP, HP SWP, THROW and WASH together. fm1-emu, 0.5-f66:

| | the chip |
|---|---|
| everything on, GROOVE, nothing held | 76.9% |
| everything on, GROOVE, the seven effects held | 82.7% |
| the worst case (MULTI ratchets everywhere), the seven held | 81.6% |

The held effects cost ~6 points (FILL and ARP play every step; the sweeps and sends). With GROOVE they cost more
than the old worst case's sequence, as FILL fills GROOVE's rests and doubles its ratchets. 17 points under the
instruction-count ceiling; the device's CPU nn% (F24) is the measure that counts.

## A rolled bass where the default sits (2026-11-04)

The product owner: since the bass went an octave down, a rolled bass is often too deep, while the default line is
fine. ROLL on BASS ("A bass line that fits", 2026-11-01) wrote every step at octave -1 and its jumps at 0, from
when the voice itself sat an octave higher; the default line is at 0. Since "The bass an octave lower"
(2026-11-02) a rolled line sat a whole octave under the default, around C1 (33 Hz) at OCT -1. A roll now writes
the default line's octave, 0, and its jumps at +1. Test: bass_roll.

## The mix (2026-11-04)

The product owner: the mixer's levels should be better balanced, the chords down, the bass quite a lot up, the
drums a little up. Measured in the default project with every part on (BASS SEQ, the kit, the chords), each part
alone, 8 s, RMS:

| part | before | now | its default LEVEL |
|---|---|---|---|
| LEAD | -21.8 dBFS | -21.8 | 1000, as it was |
| BASS | -29.3 (7.5 dB under the lead) | -24.2 | 420 -> 750 |
| DRUMS | -21.1 | -19.6 | 800 -> 950 |
| CHORD | -25.4 | -28.3 | 180 -> 130 |

A new project gets these; a saved one keeps its own. All together the mix is 1 dB louder (RMS -16.2), and the
limiter's 3 ms attack (the HTML's) let 142 samples in 7.5 s through to full scale, hard clipped (1 before). The
attack is 1 ms now, and what still gets past -1 dBFS bends towards full scale (T + e H / (e + H)) instead of being
clipped: none reaches it, the peak is -0.2 dBFS. The divide runs only on those samples.

## FIT (2026-11-04)

The product owner: "the chords always play the same default chords whatever; they must be chords that fit over the
root; they often clash with bass lines; something smarter, or simpler to start with, that can easily be mutated by
hand or with a key". Why it clashed: a new chain was i VI iv v (Cm Ab Fm Gm in C minor) whatever played; BASS SEQ
and ROLL on BASS write the key's roots and fifths, not the chord's (SUB ROOT, which moves the bass with the chord,
is off by default); and RNDMZR leaves the chords alone unless CHORD is in its mask. Chosen of the proposals, A and B:

- **A. One chord to start.** A new project's chain is one chord, the tonic (every step's degree the tonic, so a
  longer chain starts neutral too). It fits whatever stays in the key. Saved projects keep their chains.
- **B. FIT** (B3 on CHORD). The chain made from what plays: a chord every eight sixteenths over the loop (the bass
  line's length, or the sequence's), each on the scale degree heard at its start, the bass line's first note in
  those eight steps (the lead's with the bass off; nothing heard, the tonic). The chords go on, on the clock chain
  (HOLD 8), and SUB ROOT off (the bass is their root already; moved by them as well it would move twice). Pressed
  again over the same notes it steps through variants: sevenths; colour (sus2 on the tonic and the fourth, sus4 on
  the fifth); the chord two degrees down in first inversion, whose third the bass note is; then the triads again.
  Over another bass it starts at the triads. In every variant the bass's note is one of the chord's
  (tests/mello/chord_fit.c plays them and checks each half bar). Undoable; the variant is not saved.

## STYLE (2026-11-04)

The product owner, after FIT: "it feels very oompah; I want electronica, ambient, Aphex Twin, Oneohtrix Point Never,
even techno or EDM", and then: "more styles, and part of the randomness, so it does not feel the same every press".
The oompah was the defaults working together: the chords' BROKEN is an Alberti figure (low, high, middle, high), a
rolled bass walked root and fifth on the beats, and the drums a rock beat.

STYLE, K2 on the RANDOM page: OFF, ANY (a new project's) or a style. With a style a tap of RNDMZR rolls the band in
it; ANY picks a style each time and never the one before. The style's name shows as the readout. Each style:

| | tempo | lead | bass | drums | chords | sound |
|---|---|---|---|---|---|---|
| AMBIENT | 76-92 | MUSICAL, few notes, each held, glides | DRONE under the chords' root | no kick, ticks that come and go | POLY pad (attack 0.9 s, release 3 s), a chord a bar or two, sus2 or 7 | long envelope, big reverb, ping-pong 4D delay |
| DUB | 112-122 | sparse and short | root on 1, long | four on the floor, off-beat hat | minor sevenths stabbed off the beat (grid), into the delay | 8D delay at 65%, ping-pong |
| TRIPHOP | 84-96 | MUSICAL, long and lazy | late, gliding | kick 1 and the "and", backbeat, swung hats | held sevenths, a chord a bar | reverb, 8N delay |
| TECHNO | 124-132 | GROOVE folded to a four-sixteenth motif, off-beat accents | off-beat eighths, sixteenths after | four on the floor, clap, hats on every off-sixteenth | sus4 or 7 stabs off the beat | short, 16D delay |
| ACID | 124-134 | a 303 line: nearly every sixteenth, the root most, slides, accents | a low pedal | four on the floor, hats | none | the lead's filter low and resonant |
| ELECTRO | 118-128 | GROOVE, staccato, the octave jumping | syncopated, the octave, a glide | electro kick, backbeat, hats on every sixteenth | none | dry, 16N delay |
| BREAKS | 128-140 | GROOVE | syncopated, the seventh | broken kick, backbeat with ghosts, eighths | held sevenths | room reverb |
| IDM | 120-160 | GROOVE with rolls of three and four, the octave either way | five to nine notes anywhere, leaps, glides | a broken beat, kicks off the grid, rolling hats, glitches | one voice up and down or walking the chord, sus2 or 7 | 16T ping-pong delay |

Every part has dice in it (a bass note moved or another tone, a ghost note, a roll, a second clap, which beat the
stabs keep), so no two rolls of a style are alike. The chords are read from the bass line as FIT reads them, so the
bass is in the chord (tests/mello/style_roll.c plays every style, six seeds, and finds no clash); AMBIENT walks a
progression and the drone follows its root. The lead keeps RANDOM's mask (empty, it is left alone); the rest is the
style's: the parts it uses go on (ACID and ELECTRO turn the chords off), and its tempo, the lead's envelope, the
delay and the reverb change with it. UNDO takes a roll back whole: the snapshot now keeps the effects and the sub
too, and UNDO gives the transport the tempo back (it did not re-time after an undone tempo before, a latent bug).
ROLL on BASS rolls the line of the style last rolled (or the one chosen); with STYLE OFF, the walking line.
Rendered from a new project, 10 s each, the styles sit within ~3 dB of each other (RMS -12 .. -17 dBFS; ACID and
AMBIENT the dense ones on top). INT is not used while a style is on (the style picks MUSICAL or GROOVE);
random_wave_overview_smoke tests INT with STYLE OFF.

**Six more, and ACID's bass (the same day).** The product owner, on the examples: "fantastic, but I miss an actual
acid bass on ACID; expand a bit more for versatility". ACID's 303 is now the bass: BASS SEQ on nearly every
sixteenth (the root most, the minor third, fifth, seventh, the octave), a quarter of them an octave up, glides and
accents by chance, the bass filter's resonance 78%, its envelope 75% and accents that open it (85%), a short decay;
the lead plays short stabs an octave up over it. And six styles:

| | tempo | lead | bass | drums | chords | sound |
|---|---|---|---|---|---|---|
| HOUSE | 120-126 | GROOVE, short, off-beat accents | off the beat, bouncing to the octave | four on the floor, clap, off-beat hat, sixteenths | sevenths pushed off the beat (3 6 10 13, or 3 6 11 14) | 8D delay |
| DEEP | 116-122 | MUSICAL, half held | round and long, the seventh gliding home | four on the floor, rim, swung hats | minor sevenths, long released, twice a bar | 8D ping-pong, chorus |
| MINIMAL | 124-130 | a few clicks of notes | three short ones | four on the floor, off-beat hat, glitch clicks | one sus4 stab a bar, or none | 16D ping-pong |
| JUNGLE | 164-176 | a slow held line | a drone under the pads' root | a chopped break, rolling ghost snares | slow pads, a chord every two bars | 8N delay, a long room |
| DRONE | 60-72 | very few notes, held, gliding | a drone | none | the slowest pads (1.8 s attack, 4 s release), sus2 | a 12 s reverb, a bar's ping-pong |
| OUTRUN | 96-112 | MUSICAL | eighths, root and octave | kick 1 and 3, backbeat, eighths | held triads | big room |

The listening examples: each style rolled three times (RNDMZR pressed and twice more), 8 s at 84, 105 and 128 BPM:
-13 .. -19 dBFS RMS, the three over a drone the loudest (a held note is a lot of energy).

## One part at a time, and the sounds in a style (2026-11-04)

The product owner, on the fourteen: "fantastic; I miss some variety in the drum sounds, and ACID could make the bass
channel more like an actual SH-101 in sound. Once the whole thing is rolled it should be simpler to roll only one
channel: play with holding RNDMZR and more choices, on the white keys." And then: "some roll on the lead's sound
too, held back, nothing crazy."

- **The kit's sound in a style.** A roll sets each drum voice's TUNE, DECAY and TONE, GLITCH's kind, the snare's and
  hat's CRUSH and the kit's DRIVE from the style's table, each moved by the dice (+-8%; IDM +-45% and sometimes
  FOLD): a long, driven TECHNO kick and a crisp clap, an ELECTRO boom with a ticking hat, a crushed TRIPHOP snare,
  a tight high JUNGLE snare.
- **The bass's sound in a style**, with its line: the wave, CUT, DRIVE, GLIDE. ACID is a SH-101: a saw (a square
  three times in ten) into a low cut with the line's 78% resonance and 75% envelope, a little drive, slides
  gliding (60 ms), a short decay and release; DUB and DEEP round sines, TECHNO and OUTRUN saws, ELECTRO a square,
  JUNGLE a driven saw for the reese under the pads, IDM a wave by the dice.
- **The lead's colour, held back**: one of two waves that suit the style, CUT +-5% and RES +-4% around the style's,
  DETUNE +-5% where there is unison to spread. Nothing else of the lead's sound moves.
- **One part at a time.** RNDMZR held a quarter of a second shows the parts on the screen and lights white keys 1-7:
  LEAD, BASS, DRUMS (the beat), KIT (the drums' sound), CHORDS, SOUND (the lead's colour and envelope, the delay,
  the reverb), TEMPO. A key rolls that part alone in the style that plays (with ANY, the last one rolled; with
  STYLE OFF too), and letting go does nothing more. A new bass takes the chords' degrees with it (their rhythm,
  colour and voice kept), so the bass stays in the chord. Undoable, each. Held half a second and let go with no key
  opens the RANDOM page, as the hold did before (it opened while held; now on letting go, so the parts can be
  shown). Tests: roll_parts (each part alone touches nothing else; the UI's hold, key and release), style_roll.

## GLITCH (2026-11-04)

The product owner: "now all that is missing is a Richard Devine mode, super complex and glitchy". A style named
for the sound, not the artist (as the others are), the most detailed of them: every part cut into microrhythms.

| | tempo | lead | bass | drums | chords | sound |
|---|---|---|---|---|---|---|
| GLITCH | 100-150 | GROOVE, short; rolls of 2-6 on 38% of the notes, notes stuttered from the one before, the octave thrown (+2 now and then), a wave per step, some steps only now and then (55-100%) | IDM's, busier (6-10 notes), on a loop of 11-15 steps against the 16 of the lead and the beat, pulse or square, resonant, gliding | kicks off the grid, some stuttering; a snare that moves, ghosts, a roll into the one climbing in pitch; hats on 70% of the steps; the glitch voice on 40%; per step and voice rolls of 2-4, pitch (hats +-12, glitch +-24), decay and crush locks | none | 16T ping-pong, 60% feedback, a small room; the kit +-30% by the dice, folded, crushed, the glitch's kind by the dice |

The lead's per-step wave and chance only within RANDOM's mask (WAVE, PROB), as everything of the lead. Test:
style_roll (rolls, glitch hits, pitched locks, FOLD, the bass's loop).

## A length per voice (2026-11-04)

The product owner: "each line in the drum sequencer an independent length: kick 16, snare 16, hat 12, perc 7; a
lovely polyrhythm, that can be reset at the next (global) one, or run free until the next reset, start or stop",
inspired by skurkybeats (jhf.no).

- **V.LEN** (DRUMS > LINE since wave 4; first on KIT's K3, where SPACE was): the picked voice's own LENGTH, 1-16, or KIT (the kit's LENGTH, as
  every voice of an old project). Each voice plays its own steps in its own length; the rows past it are dim, and
  each row has its own playhead. REC writes a voice's hits within its own length, at its own place.
- **RESTART** (DRUMS > LINE since wave 4; first on DIST's K4): BAR, every voice starts over at every bar's one (sixteen sixteenths from the
  start, whatever the kit's LENGTH or the sequence's); FREE (the default, as before) they run on and meet again
  where their lengths do, the least common multiple (16 16 12 7: 336 steps, 21 bars), until the project's RESET,
  start or stop, which start every part over as they always did.
- The engine counts the drums' steps from their start (each voice at the count modulo its length) up to the least
  common multiple, at most 16 15 13 11 = 34320, a uint16_t; REVERSE and REPEAT keep that count in their history.
- Saved: SEC_DRUMS v3, each voice's length and BAR as a flag; a v1 or v2 section reads as KIT, FREE.
- In the styles: GLITCH puts the hat on 10, 12, 14 or 15 and the glitch voice on 5, 7, 9, 11 or 13, BAR half the
  time; IDM sometimes the hat on 12 (threes against the fours) and the glitch on 7, BAR; every other style KIT.
  A drum ROLL rolls each voice over its own length. Test: drum_poly.

## The tempo is the player's; a roll lands on the one (2026-11-04)

From the workshop (a simulated one: musicians, users, a developer): a tap of RNDMZR in the middle of a set moved
the tempo from 128 to 96. The product owner: "the tempo shall never be rolled".

- **The tempo is never rolled**: not by a STYLE roll, not by a part (TEMPO is gone from the parts on RNDMZR held:
  six keys now), and UNDO leaves the tempo as it is (the snapshot still keeps the project; the tempo is put back
  after the swap). The styles' tempo ranges in the tables above are now what each style suits, not what it sets.
- **A roll lands on the one.** Playing, RNDMZR's roll (the band, a part, or the lead by INT) waits for the loop's one
  and lands there, as a slot does at the loop's end; the style it will be is chosen at the press and shown (ON THE
  ONE), and RNDMZR stays lit until it lands. (2026-11-10: it waited for the next bar's one, every 16th pulse, and
  the product owner heard it land "when the sequence is done in width, but before all the steps are done (32 by
  default)": at 16 of 32. Now the loop's one, where RESET starts it again and the header's count is back at 1, at
  most four bars apart, so RESET 128 and 256 every four bars; with RESET on FREE a bar's one; a bar 16 / DIV pulses,
  where it was 16 pulses whatever DIV said.) Another press before then
  replaces it; UNDO takes it back; a stop plays it at once. Stopped, at once, as before. Test: roll_on_the_one.
- The manual's defaults checked against the code (a dump of every page's K1-K4): BASS LEVEL 75%, CHORD PLAY BROKEN /
  STEP / one chord, CHORD LEVEL 13%, NEXT STEPS, the kit's LEVEL 95%, MIX; the install line (it named f55, and
  `make screens` takes the splash's version from it); the chords' notes out (on the lead's channel).

## The styles' level; LP and HP together (2026-11-04, the workshop's wave 2)

- **TRIM** (FX > REVERB RETURNS, K4, where nothing was): the whole output by -6..+6 dB in whole dB, on MASTER's
  ramp before the limiter (10^(dB/20) in Q12 from a table, outside the sample loop). Saved: SEC_FX v6 (older: 0 dB).
- **A STYLE roll of the band sets TRIM** so the styles sit at one level: measured with four seeds each at 120 BPM
  (8 s, the first 2 s left out), they spread from -10.6 (AMBIENT, IDM) to -15.3 dBFS (MINIMAL); with AMBIENT -2,
  TRIPHOP -1, ACID +1, ELECTRO -1, BREAKS +1, IDM -2, HOUSE +1, DEEP -1, MINIMAL +2, JUNGLE +1, DRONE +2 (the
  others 0) they sit at -12.6 .. -13.4. The mix's faders stay the player's: a roll never moves them. A part rolled
  alone leaves TRIM.
- **LP SWP and HP SWP held together** closed on each other into near silence. Now LP SWP's filter gives its band
  (the state variable filter's band output, by 4/5 for the damping's 1.25): a resonant band gliding down, while HP
  SWP opens out of the way; the change fades over ~10 ms each way. Held to the end, the mix is 8 dB under itself,
  not gone (perform_keys).

## Locks, three rolls back, kept (2026-11-04, the workshop's wave 3)

- **Locks.** RNDMZR held, B0-B5 lock LEAD, BASS, DRUMS, KIT, CHORDS, SOUND (the black key after each part's white
  key; lit when locked, the part's box dim with LOCK). A locked part is never rolled: not by a tap of RNDMZR, not
  alone, not by INT (the lead); locked chords do not follow a new bass (they may then clash; the lock is the
  player's word). A band roll with everything locked does nothing. Not saved: a performance state, as PERFORM's.
- **Three rolls back.** The band before each of the last three rolls (the sequence, sound, chords, drums, bass,
  effects, sub: 1408 B each, 4.2 KB of the 9.9 KB free) is kept. UNDO pressed works as before (the swap: the last
  roll or edit back, again forward); held, white keys 1-3 bring back the band before the last, the second last and
  the third last roll, the tempo kept, the swap left alone so UNDO again returns to where the player was.
- **Kept.** RNDMZR held and SAVE: the band as it plays into the first free pattern slot, named KEPT nn (the slots
  shown reach it); the readout says KEPT SLOT nn, or SLOTS FULL. Test: roll_locks.

## Swing per part, a direction per drum voice (2026-11-04, the workshop's wave 4)

- **Swing per part** (GLOBAL > GROOVE, K2-K4 beside SWING): LEAD (the lead, its chords and samples), BASS, DRUMS
  each GLOBAL (as SWING, the default: an old project plays as it did) or their own 0..100%. Turned down past 0%,
  GLOBAL; up from GLOBAL, from the global's value. The engine marks an odd pulse with its ticks and queue_push gives
  each event its part's share (drum hits the drums', the sub's notes the bass's, everything else the lead's); a
  straight hat under a swung bass, or the other way round. Saved: SEC_DRUMS v4 (with the drums, as SWING is).
- **DIR per drum voice**: FWD, REV (backwards over its length), PING (there and back, the ends once: a cycle of
  twice the length less two). On a new DRUMS layer, LINE, with V.LEN and RESTART (moved from KIT and DIST, where
  they had been since 0.5-f72, never pushed): what a voice's line does, together. The drums' count is 32 bits now
  (with PING the cycles' least common multiple can pass 65535). Saved: SEC_DRUMS v4. Tests: swing_global, drum_poly.

## 32 steps (2026-11-04, the workshop's wave 4)

- Each drum voice's line (and the kit's LENGTH) up to 32 steps: hits and accents in 32 bits, the locks for 32
  steps. 272 B more per copy of the drums (the engine's, UNDO's, the three rolls back): RAM about 1.4 KB more.
- The page shows 16 at a time: OCT- steps 1-16, OCT+ 17-32 (the header says which when a line is longer than 16);
  the white keys write in the bank shown; REC shows the bank it writes in; each row's playhead in its bank.
- A line made longer than 16 for the first time (its steps 17-32 empty) gets its first bar copied there, hits,
  accents and locks, so it plays on as it was and is changed from there (an Elektron habit).
- Saved: SEC_DRUMS v5 (hits and accents in 32 bits, 32 locks per voice); v1-v4 read as 16 steps. Test: drum_poly
  (a 32 against a 16, step 30 saved, the UI's banks and the copy).

## Melody first (2026-11-04, the workshop's wave 5)

The product owner (and Ida, at the workshop) play it without the drums and the chords. RANDOM's K3, ROLLS: ALL (as
before, a roll of the band sets every part, and turns on what the style plays) or PLAYING: a roll of the band rolls
only the parts that are on, so drums, chords or a bass that are off stay off; the lead, its sound and the effects
always roll. Still a roll of the band (a new style each time, its TRIM). Not saved (as STYLE). Test: roll_locks.

## An overview (2026-11-04, the workshop's wave 5)

Sara (a first-time user) lost her way among 75 pages and layers; Jonas: "not fewer functions, a map". A section
button held 0.4 s (SEQ, ENV, LFO, FX, ARP, GLO) shows that section's pages on the white keys (SEQ: STEP, SEGMENT,
LOOP, SLOT SEQ; ENV: SOUND, SAMPLE; LFO: LFO, DOT, EVOLVE; FX: DIST, DELAY, REVERB; ARP: BASS, DRUMS, CHORD; GLO:
MIX, GLOBAL), the one open lit; a white key goes there; letting go stays. A tap is as before (the next page). And
RNDMZR held: "NO KEY, LET GO: RANDOM" lights up gold once letting go would open RANDOM (half a second, no part).

## One struct per style (2026-11-04, the workshop's wave 5)

Kari (the developer): a new style meant nine tables side by side, each indexed by the style, kept in step by hand.
Now STYLE_DEFS holds one StyleDef per style: its name, the lead's keep, the beat and its swing, the kit, the bass's
sound, the lead's envelope with the reverb and the delay, the lead's colour, TRIM. What each style does beyond the
numbers (the lines, the dice) stays in the code by style. Proven the same: every style with eight seeds, the band
and each part alone (840 rolls, with and without the chords), hashed before and after: identical. style_roll
checks every style has an entry of its own.

## The reverb glides (2026-11-04)

The product owner, on the 0.5-f80 demo: "glitch in the reverb, definitely there". Found by rendering the reverb's
wet return alone and looking for lone spikes in its second difference: 52 in the 96 s, some repeating at a line's
length (a click going round). Two causes, both fixed:

- **The modulation's depth was unsigned.** RV3_MOD_DEPTH_Q8 is `20 * 256 / RV3_RATE_DIV` and RV3_RATE_DIV is `2u`,
  so `sn * RV3_MOD_DEPTH_Q8` was unsigned: with the sine below zero the swing came out near +512 samples, clamped to
  the line's longest, and back as the sine rose; a jump of 106-138 samples twice a cycle on each of the eight
  lines, since the modulation went in. With the modulation off: no clicks; with the cast: none. (Likely ROADMAP
  F16's "noise" too.) The lines now swing the +-10 samples meant.
- **SIZE changed while the tail rang** (every STYLE roll; a knob) moved every read at once: the tail broke. The
  lines now glide to their new lengths, 1/8 sample per 16 network samples (a bend of ~13 cents, a 400-sample change
  in ~2.3 s); the three diffusers (no fractional read) take theirs once the tail has died away; silent, at once.
  With the cast alone the style changes still clicked (3, at 24.8 s, and 4-13x the residual at each change).
- A correction of the interpolating allpass's state where the read crosses a whole sample was tried: no difference
  once the cast was in; left out.

Test: reverb_glide (no line's read moves more than 2 samples a millisecond through a SIZE change; within the swing of
SIZE's length after; no lone spike in the tail). fx_sends now measures what the bass's sends add (the difference of
two takes), not the sum's level, which a held low note's reverb can lower (it did by 0.03 dB with the lines right).

## RAM (2026-11-04)

Under 4 KB of the 96 KiB was left (94368 B at 0.5-f81). Measured from the ELF, symbol by symbol: the transport with
the engine 64.9 KB (the 64 pattern slots 47.1 KB of it, at 736 B each; the three rolls back 5.1 KB; the event queue
2.8 KB; the undo copies 1.6 KB), the audio 15.6 KB (STUTTER's buffer 4 KB, its queue 3 KB, the sample decode 2 KB,
the distortion curves 2 KB), the rest small (OTA's staging 2.7 KB, the MIDI and SysEx queues). The pool (the delay,
the reverb, the samples, the screen) is separate and as full (1.3 KB free).

- UNDO's project and the three rolls back keep the project in the compact form a slot keeps (227 B, not 596): lossless
  for a sanitized project, and a copy is sanitized before it is packed (the project is left alone). roll_locks
  proves every step's every field comes back.
- A slot's EVOLVE register is 32 bits, not 32 bytes (still a byte a step on the wire, so saves read as before).
- 3264 B: 91104 B used, 7.2 KB free (0.5-f82). The styles' fingerprint (840 rolls) is unchanged.
- The large one left: the pattern slots (47 KB) could live in flash, read when one is played and written with the
  project; it changes how a slot is saved, so it waits for the product owner's word and, best, an FM-1.
- **16 slots** (2026-11-05, 0.5-f86). The product owner: "we cut to 16 slots, then it adds up with the white keys".
  35 KB freed (the slots were 47 KB). VISIBLE goes 2-16, the SLOTS page has one bank, the slot sequence refers to
  1-16, PRESETS stops at 16. A project saved with up to 64 is still read: a slot (and its grit and MOD entries) past
  the 16 is read and left, not refused (the wire's limit stays 64); 32 or 64 visible read as 16. A full project is
  now ~12 KB, three sectors (storage_full_slots, storage_save_steps follow).

## Record it yourself, easily (2026-11-04)

The product owner: "we have had an extreme focus on generating music; it should be as easy to record your own ideas,
from scratch or over something generated. The function is there, but is it easy enough?" It was not: REC did
nothing on HOME until EDIT; there was no empty start (CLEAR gives the default scale run); no click or count-in; the
drums could only be recorded on their page; and a take was rolled away by the next RNDMZR, the chords not following
it. Now:

- **REC is a tap or a hold**, decided when it is let go. A tap on HOME goes straight into KEYS recording the
  sequence; in KEYS on to BASS, CHORD, DRUMS (new: the keys' first four white keys play the kit, as REC on DRUMS),
  then off (and, since 2026-11-10, out of KEYS again when REC's tap brought it there: rec_off_keys); on STEP, BASS,
  CHORD, DRUMS it records that page's part, as before.
- **REC held** a quarter of a second shows RECORD: white keys 1-4 pick the target (on HOME, the take going on: one
  UNDO), B0 turns the click on or off; held half a second and let go with neither, the take from empty: the
  sequence's steps rests, the bass line off (BASS SEQ and the sub on), the chords off until a key writes one, the
  drums' hits and locks gone (the kit's sound kept). "From empty" is the replace; a tap layers. (A first pass that
  replaced what it passed was weighed and left: it would have made adding a few notes to a generated line hard.)
- **The click** (on by default; B0 in RECORD): PLAY starting a take counts in a bar (four clicks; the sequence moves
  after it), and a take clicks on every beat while the drums are silent (off, or no hits). The click is the hat,
  short, higher on the one; through the drums' bus, so MIX's DR mute silences it too.
- **A take ends** (REC round to off, REC on a page, EDIT, another page, PLAY's stop on a page): every part it wrote is
  locked against RNDMZR (the locks of wave 3), and a bass take (or a lead take with no bass playing) fits the chords
  to it (FIT's triads), inside the take's one UNDO; the readout says TAKE LOCKED (, FIT).
- Not yet: MIDI notes in (they still are not played or recorded); a length that grows while recording from empty.
  Test: rec_easy; keys_record, ui_home_perform and control_action_contract follow REC's tap on letting go, DRUMS in
  the round and HOME's REC no longer inert.

## Step entry (2026-11-04)

The product owner: "a mode for recording is to have record while stopped: a punch-in step by step, and in this mode
K1-4 are parameters per step, so you can hold the note you push in and choose the most important parameters, like
how many pulses a step lasts. It must be thought through." And: SELECT, not ALGORITHM, moves between the steps.

- **When**: REC on HOME (KEYS) with the sequencer stopped. The header reads STEP, the target and the cursor
  (`STEP SEQ 3/16`; a chord chain's slot alone). Playing, nothing changes: K1-K4 the macros, SELECT the tempo, a
  key the step under the clock.
- **The keys are a keyboard**, F3-G5 (not a key a step): each writes its note at the cursor and the cursor moves on;
  SEL a rest. **SELECT** moves the cursor back or on (the step framed on HOME), to put a note right; a key there
  writes over it.
- **K1-K4 are the step's.** With the key just played still held: that step's, and what the next get. With none held:
  what the next steps get. What is set stays (PULSE 2: every note from there lasts two pulses until changed). SEQ:
  PULSE, RATCH, GATE (SINGLE, MULTI, HOLD; a rest is SEL), ACC SLD (-, ACC, SLD, both). BASS: GLIDE, ACCENT, and the
  held key's OCT. CHORD: HOLD (2, 4, 8, 16, 32), SHAPE, and the held chord's INV and OCT (the second-key shapes
  stay). DRUMS: the last hit's PITCH, DECAY, CRUSH, RATCH, held or not (keys 5-8 do as before).
- **A key held long no longer makes a held note or a glide** on HOME: it is held to turn the knobs, and GATE and
  GLIDE say it. (REC on the STEP, BASS and CHORD pages keeps it: there the page's own knobs edit the picked step.)
- Test: keys_record (PULSE and GATE on the held step, the next step the same, nothing held leaves the step before,
  SELECT back and over, the bass's GLIDE, the chord's HOLD and INV).

## Happy accidents, a clean slate, the right end (2026-11-04)

The product owner: "we don't need to show what genre it is when we randomize; I thought this was only under GROOVE";
"I feel I have lost some happy accidents when randomizing, especially on medium and high, because there are rules
underneath"; "sometimes you just want a clean slate: an INIT, a clear"; and the black keys' right end "UNDO -
RNDMZR - - P".

- **Happy accidents.** STYLE (RANDOM's K2) now rolls the band only with INT on MUSICAL or GROOVE; LOW, MED and HIGH
  roll the lead raw, as before the styles (and the drums with FEED). With LOW-HIGH, K2 reads "-". A part rolled
  alone (RNDMZR held and a white key) still uses the style. The default stays MED: a new project's tap is raw.
- **Less on the screen.** No style name when RNDMZR rolls (it was a readout); RNDMZR stays lit while a roll waits
  for the one. RNDMZR held reads ROLL ONE PART.
- **A clean slate.** HOME's CLR tapped twice (as before, armed then confirmed) empties the sequence's steps to rests
  (it gave the default scale run, the HTML's CLEAR; the loop cycle's steps reset as before). RANDOM's CLR stays the
  HTML's CLEAR (ui_control_parity pins it). CLR held a second is
  INIT (mello_engine_init_clean): the steps rests; the bass, the chords and the drums off and empty; the lead's sound
  and the effects (TRIM too) a new project's; the locks off. The tempo, the key, the length, the slots, the DOT and
  EVOLVE settings are kept; one UNDO takes it back (what UNDO keeps: DOT and EVOLVE are outside it, and so INIT
  leaves them). The readout says INIT, CLEAN SLATE.
- **The right end.** B8 UNDO, B9 RNDMZR, B10 PERF, the last key (they were B9, B10 and B5); B5 is free for the pages
  now, B6 MUTATE where it was. fm1-emu's key ids: UNDO k34, RNDMZR k36, PERF k39 (tools/emu_smoke.sh and
  emu_stack.sh, Dinghy-side tools, follow). Tests: clean_slate; the contracts' tables moved.

## PERFORM's black keys (2026-11-05)

The product owner: "for PERFORM, use the black keys too: stutter, tape stop, everything plucky; steal even more from
the OP-1's effects; maybe hold an effect and turn a K knob to work it; only imagination stops us", and of TAPE: "it
must be back fast when let go, instantly".

- In PERFORM, B0-B7 are eight effects while held (perf_poll; the page's own B0-B7 actions are off there), combined
  as held; B8 UNDO, B9 RNDMZR, B10 PERF stay. K1 while one is held turns the last held's amount (0..1000, kept for
  the next time, not saved); the strip says it ("TAPE STOP 300MS  K1"); a row along the top lights the held.
- **STUT** loops what comes in the division after the press (1/32, 1/16, 1/8, 1/4 at the tempo; heard as it is the
  first time round, then round and round with a 64-sample fade at the seam). **TAPE** reads the mix slowing to a stop
  over 150-1050 ms (silent as it stops; 100-500 until 2026-11-05, below); let go, it is gone in 3 ms. **WARP** reads the mix 15 ms back with the delay
  swinging (1.3 Hz and 6.5 Hz) up to 13.6 ms. The three read a record of the mix: stereo at half the rate, 6144
  frames (~0.28 s, 24 KB of the RAM the 16 slots freed); one at a time (TAPE, then STUT, then WARP), faded in over
  10 ms and out in 3. **CRSH**: the rate held 1-16 samples and up to 10 bits gone. **CHOP**: on for the first 60%
  of each 1/8, 1/16 or 1/32 from the press, 1 ms edges. **PLCK**: every note and hit dies in 400-30 ms (an
  envelope on the mix retriggered by each note), 1.5 ms up. **OCT- / OCT+**: the notes one or two octaves down or up
  at their note-on (the pitch alone: the tag and the chord voice's note stay as played, so a NOTE_OFF finds its note
  whatever is held by then); the drums stay.
- Nothing held: the take is the same to the sample (perform_black; the HTML parity tests unchanged). fm1-emu,
  0.5-f87: the default pattern 37.9%, with the eight held 38.2% (that all eight were on in the emulator is not
  confirmed: the estimate is 1-2% at most). RAM 81888 B. dinghy.c (Dinghy's) passes the black keys to the audio.

## The level, all of it (2026-11-05)

The product owner, after the PERFORM demo: "we must measure the effects and watch the level. That some levels can get
so high means to me that the rest is not loud enough either. A deep round on just this." Measured offline (the
engine as the FM-1 runs it, rendered on the host): K-weighted loudness (BS.1770, LUFS, gated), the peak before and
after the limiter, and what the limiter and the compressor take. 15 styles x 8 rolls (10 s each), RNDMZR's five
amounts x 6, and every PERFORM effect held 4 s against the same roll without it (6-8 styles x 2 rolls).

What it found, before:

- The mix was held back by its peaks, not its body: the styles sat at -12.1 LUFS on average (-14.8 .. -9.0) with
  peaks at -0.1 dBFS, 4.5 dB over the ceiling before the limiter. The peaks are the lead's attack on the beat on
  top of the kick (the lead alone: 11 dB from its loudness to its peak). The old limiter (1 ms attack, no look-ahead)
  let their edges through to the soft top.
- The effects jumped: STUT +4.1 dB on average at 1/32 (+8.2 at worst: a kick looped), +3.1 at 1/16; PLUCK -4 ..
  -6.4; CHOP -1.1 .. -1.5. And PLUCK's K1 did nothing below ~80%: its step towards silence was rounded in Q12, so
  every amount died alike in 93 ms (now Q24).
- One RNDMZR HIGH roll of the lead alone came out 7 dB over the others (a dense, held line).

Now:

- **The output stage**: MASTER, then +15 dB (was +11), then a bus compressor, then a look-ahead limiter at -1 dBFS,
  then the soft top as before for anything left. The compressor (glue, as OP-1's master): its ear is the mix's
  middle high-passed at ~100 Hz (so the bass and kick do not pump it), 10 ms up, 150 ms down, 2.5:1 above ~-10
  dBFS with a 6 dB knee, its gain worked out every 16 samples (a log2 and a 2^-x by 17-point tables) and ramped.
  The limiter looks 64 samples (1.45 ms) ahead: a sample's gain is held for that long and averaged over it, so it
  is down by the time the sample goes out, then lets go over ~60 ms. 1.45 ms more latency; 672 B of RAM.
- **The effects level-matched** (80% of what each took or added, measured, given back): STUT's loop -3.3 / -2.5 /
  -0.8 / -0.7 dB by division; PLUCK made up +0.8 .. +5.1 dB by its amount, and its amount now even to the ear
  (400 ms .. 30 ms by a ratio a step, 110 ms half-way, where 93 ms was); CHOP's open part +1.2 dB while held. The
  makeups slide in and out over ~6 ms. TAPE, LP, HP and OCT are left: going quiet, thin or dark is what they are.

| | before | now |
|---|---|---|
| styles, average (LUFS) | -12.1 | -10.6 |
| styles, quietest .. loudest | -14.8 .. -9.0 | -13.0 .. -8.7 |
| styles, spread (sd) | 1.2 dB | 0.9 dB |
| highest peak out | -0.1 dBFS | -0.9 dBFS |
| limiter, time-averaged | | -0.23 dB (worst roll -0.69) |
| compressor, average | | -1.3 dB (deepest -2.9) |
| STUT 1/32, 1/16 (dLUFS, the stage out) | +4.1, +3.1 | +0.8, +0.7 |
| PLUCK 0 .. 100% | -4.0 .. -6.4 (any amount alike) | -0.2 .. -1.3 |
| CHOP | -1.1 .. -1.5 | -0.3 .. +0.1 |

`make parity` and the tests that measure a part alone (-DMELLO_OUTPUT_GAIN_Q12=4096) have no compressor; the
limiter is in every build. fm1-emu, 0.5-f88: the default pattern 39.5% (37.9% before); RAM 82560 B. Not done, for the product owner to choose: the parts' balance within a style roll.
Measured alone, the chords sit 18 .. 25 dB under the lead in the styles (6.5 under in the default project, as "The
mix" set) and the bass 11 .. 17 dB under (2.4 in the default project): the styles' sounds (a sine or dark bass,
sparse chords) take them that far down.

## PERFORM: CRUSH and WARP come in, TAPE takes its time (2026-11-05)

The product owner, after the performance demo (RNDMZR pressed inside PERFORM, a black key held into the one): "CRUSH
and the one that bends the pitch should come in gradually, not straight to 100%, a little fade in. TAPE still takes
too long when it starts again. Its default slow-down can be slower too, so it takes a little longer."

- **CRUSH** comes in over 200 ms: its amount rises from none (the take as it is) to K1's, the rate held longer and
  the bits taken away step by step. **WARP**'s depth rises from none over 300 ms (the mix 15 ms late at once, the
  wavering growing). Both start again from none at the next press; letting go is as before.
- **TAPE** came back 3 ms after letting go already (measured in the demo: the take again within 50 ms of the
  release). What was heard was the wait: the default stop was over after ~350 ms and the rest of a one-second hold was
  silence. The stop is 150 .. 1050 ms now, 600 ms half-way (was 100 .. 500, 300), so a held beat or two is the tape
  slowing down, not silence. The reader falls behind the record by half the stop; the record holds ~0.28 s, so
  once the reader is a buffer behind, the record stops and the reader runs on into what it holds (a stop of up to
  ~1.2 s fits, no jump: perform_black).
- TAPE's and PLUCK's times are one function each in the engine (mello_perf_tape_ms, mello_perf_pluck_ms), read by
  the sound and the strip alike: the strip still said PLUCK's old 400 .. 30 ms line after f88's curve.

## FILL builds (2026-11-05)

The product owner, of the performance demo: the snare "hits incredibly fast; by default it can go a notch slower, and
during such effects things must change a little on the way, the snare higher and higher in pitch or so". FILL's
roll was two hits a step (1/32 at the tempo) from the first step, each step starting at the same pitch. Now it
builds while held: a hit a step (1/16) the first bar, two from the 17th step on; a semitone up a step (the roll's
own rise within a step on top), an octave at most from the 13th; soft to loud over the bar (velocity 67 .. 112,
accents still 127). Let go and pressed again, it starts from the bottom (perf_parts). The snare and the glitch alike;
the bass line and the chords as before.

## The band's balance (2026-11-05)

Left open by "The level, all of it" and asked for after the performance demo, where BS OFF and CH OFF could hardly be
heard. Measured each part alone over the 15 styles x 6 rolls, the output stage out, as RMS and as "active" RMS (the
50 ms windows within 20 dB of the part's loudest: the part while it plays, so a sparse dub bass is not held against
its rests). Against the lead, active:

| | before | the aim | now |
|---|---|---|---|
| the bass | -7 .. -14 dB (AMBIENT, JUNGLE, DRONE: -3 .. +7) | -3 ("The mix": 2.4 under in the default project) | -3.0 .. -3.8; DEEP -5.3 |
| the chords | -14 .. -23 dB | -7 ("The mix": 6.5 under) | -6.7 .. -7.2 |
| the drums | -6 .. +4 dB | (left) | as before |

- Each style sets the bass's and the chords' LEVEL as it rolls (StyleDef's bass_level, chord_level), from the
  measurement: the chords 290 .. 830 (they were all 130), the bass 1230 .. 2000 (750). The basses that carry the
  piece (AMBIENT, JUNGLE, DRONE) keep 750; the styles with no chords keep 130. A part rolled alone takes its style's
  level with it. They are LEVELs like any other: on MIX and BASS, turned, saved, undone.
- The bass's LEVEL goes to 200% (MELLO_SUB_LEVEL_MAX; samples went to 150% already): a sine or dark bass at 75% sat
  far under the rest, and 100% was 2.5 dB more. DEEP wanted 260%; at 200% it is 2.3 dB short of the aim. MIX's bass
  fader and the knob rings are scaled to 200%. A saved project keeps its levels; a new project is as it was (750,
  130).
- Through the output stage the styles come out 0.5 dB louder (-10.1 LUFS on average; K-weighting counts the bass
  little), the limiter -0.30 dB time-averaged (-0.23 before), the peak still -0.9 dBFS.

## Punch and air (2026-11-06)

The product owner: SkurkyMello sounds "less punchy and crisp than other firmwares ... a little tame, and thin at the
top and the bottom". Measured the 15 styles x 2 rolls through the output stage, against a typical spectral balance of
mastered electronic music (a rough curve: each band's share of the whole, in dB):

| | 20-60 Hz | 60-250 Hz | 250 Hz-1 kHz | 1-4 kHz | 4-20 kHz |
|---|---|---|---|---|---|
| the reference | -6.9 | -2.7 | -7.6 | -11.6 | -17.9 |
| before | -7.8 | -4.5 | -6.3 | -14.4 | -23.0 |
| now | -7.3 | -4.5 | -7.6 | -11.5 | -18.7 |

- The cause was the lead, the loudest part: the styles filtered it at CUT 350-560 (24 dB/oct at 0.55-1.5 kHz; the
  default is 700, 3.3 kHz), its resonance sitting on the fundamental, everything over 2 kHz 50-70 dB down: a sine
  in the mids, and it never moved. Each style's lead CUT is 150 higher (100 for AMBIENT and DRONE), and a style sets
  the MOD envelope on the cutoff, the note's snap (StyleDef's menv, menv_ms: 250-500 over 150-400 ms; none on
  AMBIENT and DRONE, which are pads). It is MOD ENV as on the page: turned, saved, undone.
- Opened, the lead lost the resonance's lift on its fundamental: 1-4 dB quieter by style (LUFS). The bass's and the
  chords' style LEVELs came down as much, so "The band's balance" holds to 0.1 dB (DEEP 1630 / 670 now). The drums
  were left: 1-4 dB more against the lead than before, which is the punch asked for.
- The HAT at 60% (it was 38%): the default kit, and a style's roll sets it (a project saved at 38% gets it there).
- Measured and left: the kick (its tune, a longer or deeper pitch fall, its level) only moved energy across 60 Hz;
  the band 60-250 Hz stays 1.8 dB under the curve, inside what the curve can say. The output stage: a gentler
  compressor (30 ms attack, a higher threshold, 2:1) came out louder but with less crest and less punch (the
  limiter worked harder); its 10 ms attack lets the hits through and takes the body down. As it was.
- Through the stage: punch (a hit's 5 ms peak over the 100 ms after it) 9.2 -> 10.1 dB, crest 10.7 -> 11.2 dB,
  -10.2 -> -10.5 LUFS. CPU as before: the default project has no MOD ENV, the stress case had it already.

## STYLE has no OFF (2026-11-06)

The product owner, testing: "when I have set the randomizer to a style and turn it to OFF again, it still stays in
that style"; and then: "if it is on OFF and still on GROOVE you should get a random style; now it is locked in the
style chosen before OFF". STYLE OFF rolled the lead alone (by INT) and left the band as the last style had it: its
beat, bass, chords, kit and sound. A part rolled alone (RNDMZR held and a white key) used that style too. So OFF
read as "locked in the style before".

K2 is now ANY or a style: turned all the way left it stops at ANY, which on MUSICAL and GROOVE rolls the band in a
new style each tap, never the one before. A part alone rolls in the chosen style; with ANY, in the style that plays.
ROLL on BASS with ANY rolls the line of the style last rolled, or the walking line when none has been. The lead
alone by INT is LOW, MED and HIGH, as before; MUSICAL and GROOVE now always roll in a style (the style picks which of
the two its lead uses). A stale OFF in the UI's state reads as ANY. Test: style_no_off (it fails on the code
before).

## BASS says what plays it (2026-11-06)

The product owner, testing: "it is a little hard and unclear to understand which mode the bass is in; when the bass
follows the chords it is very hard to understand what happens". Four things read wrong on the page:

- **The title** named the MODE and then BASS SEQ's length ("BASS  STEP  LEN 16"), a length that does nothing while
  SEQ is off. It now says what plays the bass: "SEQ 16" (BASS SEQ and its length); "5-SEQ" (it picks the notes over
  any MODE but DRONE); or the MODE, EUCLID with its pulses ("EUCLID 6"), DRONE with "5-SEQ" when that moves it.
- **Following the chords was not on the page.** CHORD's B1 BASS (SUB ROOT: the line moved by the chord's root, the
  nearest way) changes every bass note, and nothing on BASS showed it. BASS has it too now, as CHD on B3 (the same
  switch, lit when on), and with the chords on the title says the chord the bass stands on, live: "ON Fm7" (stopped,
  "ON CHORDS"). The title is 27 characters at most; when the long ones meet (DRONE 5-SEQ ON C#sus4) one space goes.
- **FOLLOW** on BASS SEQ (step at the lead's steps, not every pulse) read as following the chords. It is CLOCK now,
  OWN or LEAD; the drums' FOLLOW, the same thing, too. (CHORD's GRID and HARMONY FOLLOW are other things and stay.)
- **SEQ's steps** were drawn in grey while SEQ was off, as if they played. They are as dim as the hairline now: there
  to edit, and plainly not what sounds.

Tests: bass_title (the titles, CHD as CHORD's BASS, every combination inside the screen), control_context_contract
and control_authoritative_mapping (B3 CHD), rotary_mapping_parity (CLOCK).

## The newer flash chip (2026-11-06)

The product owner asked whether SkurkyMello is up to date, pointing at the Firmware Hub's rescue page: FM-1s sold
since autumn 2026 carry a UC25HQ80 flash (JEDEC 0xB36014) where the first had a Puya P25Q80 (0x856014), and a
firmware that knows only the Puya keeps its saves in RAM there ("SAVED (RAM)", gone at power-off) and often cannot
take an update. SkurkyMello, on Dinghy 0.3, knew only the Puya: the app (platform.c), the USB rescue (recovery.c)
and the update loader (loader.c) each compared the ID with 0x856014. Dinghy upstream accepted both on 2026-11-03
(f77bf03, in 0.4's fm1_flash_map.h): the same size and the same generic SPI NOR commands, which are the only ones
our driver sends (9F, 05/35, 06, 20, 02).

Now fm1_flash.h's fl_jedec_ok() takes both, and the three use it (a function, so the ID is read once). Dinghy's
own files, changed because the task needs it. Not tried on the newer chip: fm1-emu answers with the Puya's ID and
there is no FM-1 here; the emulator run shows the Puya path unchanged. The package carries 0xB36014 in the app and
in the loader (the hub reads each package for it).

## Before the first release (2026-11-07)

The product owner asked whether SkurkyMello is ready to publish. The Firmware Hub lists a firmware on six things
(open source, a GitHub release with the .fwsc, its own identity, the update loader, tested on a real FM-1, an
fmhub.json); the review of Dinghy 0.4 (docs/mello/DINGHY_0_4.md) named two risks on real units. What could be done
without an FM-1:

- **The identity is FM-1_987.** FM-1_970 lay in zp12's range on the hub (docs/mello/PRODUCT_IDENTITY.md).
- **The boot scan settles 100 us** (FM1_SETTLE_US, as Dinghy 0.4): at 10 us no key reads on an FM-1, so OCT- held at
  power-on, the USB rescue, may not have worked. Only the 50 ms check at power-on scans this way (recovery_key); the
  running scan does not. Not shown in fm1-emu, which reads keys at any settle time. Its smoke run's numbers moved
  (32.5% -> 34.1%, the last 2 s louder) only because the 50 ms check now ends up to 1.5 ms later (a frame is 1.5 ms
  long) and the scripted roll at 6.2 s lands elsewhere, picking another style: the same package built with 10 us
  gives f97's numbers exactly, and each gives its own every run.
- **-O2 stays, with a known risk.** Dinghy 0.4 keeps -Os: with -O2 (one unit, usb.c inside) the FM-1's USB-MIDI IN
  "babbled" on OberVave's device. Nobody has seen it on SkurkyMello (no FM-1 here; fm1-emu does not reproduce
  timing). Measured on fm1-emu (instructions, not cycles): -O2 39.1% playing, 80.5% in the worst case
  (MELLO_STRESS); -Os 43.5% and 87.6%, the app 87 KB smaller (321 KB against 408 KB). 87.6% leaves too little for
  the main loop to switch blind. So: USB-MIDI IN is an early item on the hardware checklist, and if it babbles there,
  `MELLO_CFLAGS=-Os ./build.sh --release X.Y` builds the -Os package to try (the flag after -O2 wins), and the
  device's CPU nn% (GLOBAL), which counts cycles, decides.
- **The hub's card**: fmhub.json in the root (what, author, kinds groove, image, colour #00DD88) and docs/card.png,
  the splash at rest without its version line, 240 x 240. The README says SkurkyMello does not read other
  firmwares' projects or samples, as the hub asks.

Not done, and needing a real FM-1: everything in docs/mello/HARDWARE_VALIDATION_CHECKLIST.md, which the hub asks for
too ("untested firmwares are not listed").

## Dinghy 0.5 (2026-11-08)

The product owner asked for Dinghy 0.5 ("Dinghy 0.5 må implementeres/oppgraderes"). Dinghy 0.5 is 0.4 plus the
UC25HQ80 flash chip, which SkurkyMello had since 0.5-f97, so the work was the rest of the 0.4 review's list
(docs/mello/DINGHY_0_4.md, its first section has the commits), not a merge: the SMK-37 port and Dinghy's blobs and
slots would sit on top of the Mello banks.

- **Byte-identical where it should be.** The flash map, the chip check as `FL_JEDEC_OK` and the syncs of `ota.c`,
  `bootguard.h`, `ldr_core.c` and `fm1_input.h` were each checked by building `--release 0.5-zz` before and after:
  the same package, byte for byte. The glow layer kept its behaviour under Dinghy's name (`fm1_led_key_glow`, in
  `platform.c`).
- **The chip id is read once.** `FL_JEDEC_OK(id)` names its argument twice; the three call sites read the chip into a
  variable first, where upstream calls `fl_jedec_ram()` inside the macro.
- **The update loader draws.** Dinghy 0.4's loader screen (from OberVave and Skiff): the name SKURKYMELLO in the app's
  green (#00DD88, RGB565 0x06F1, `SCREEN_NAME` / `SCREEN_COLOUR` in tools/build.py), UPDATE MODE while it waits,
  WRITING with 20 segments and the percent, UPDATE FAILED after a cut install, thefirmwarehub.com at the foot. The
  loader grows from 12.6 KB to 15.6 KB of its 80 KB RAM window; `ota.bin` from 8.5 KB to 11.3 KB (the staging area
  holds 20 KB). SkurkyMello's Big screen hooks in `lcd.c` are kept out of the loader by `LCD_MIRROR`, which only
  `mirror.c` defines. The app's screen code is unchanged (the same instructions in `lcd_fill` and `lcd_init`).
  `make test` draws the four screens on the host with the build's name and colour; fm1-emu cannot run the loader, so
  the hardware checklist has an item for it.
- **Unchanged decisions.** `-O2` stays (DECISIONS "Before the first release"). The USB buffers are aligned to 32 as
  upstream, which upstream says did not cure its babble. Not taken, each for its reason in DINGHY_0_4.md: the SMK-37,
  `store.h`, `FELUCCA_UAC 0`, `LCD_IDLE`, `CV_MAX`'s `#ifndef`, the toolchain-needing OTA and loader tests.

## MASK's BAND (2026-11-10)

The product owner, testing: a whole piece built around one theme; to change only the melody's pitches the mask was
set to PITCH alone, and a tap of RNDMZR still rolled another bass, style, chords and drums. "The mask must also be able
to leave a whole style alone." The mask is the lead's: its thirteen targets are what a roll of the lead touches, and a
tap with INT on MUSICAL or GROOVE rolled the band besides, ANY in a new style each time (since "STYLE has no OFF").

- **BAND**, on RANDOM > MASK the key after the targets (white key 14; a pill on the line under them): lit, a tap of
  RNDMZR rolls the band as before; dark, the lead alone, within the mask, in the style that plays (as RNDMZR held and
  key 1), and the bass, the drums, the chords, the kit, the sound, the effects and the style stay. On LOW, MED and HIGH
  a tap rolls the lead alone anyway. ROLLS (K3) still says which parts a roll of the band rolls.
- **Saved with the mask**, a pattern slot's own as the rest of it. Kept the other way round (MELLO_RAND_BAND_OFF, bit
  13: set is BAND off), so a project saved before reads BAND on and plays as it did, and a firmware before this one
  reads such a mask with BAND on (its sanitizing drops the bit). No format change.
- **NONE and ALL** (B0, B1 on RANDOM) set the thirteen targets and leave BAND as it is: NONE with BAND on is "keep my
  melody, roll the band", the other way round.
- **Locks, mended**: with every part but the lead locked (RNDMZR held, B1-B5) a tap rolled the lead in a new style and
  named it, the band still playing the old one, and set the new style's TRIM. Now that is a roll of the lead in the
  style that plays, as BAND off. Test: mask_band.

## UNLOCK (2026-11-10)

The product owner, after a drum take had locked the drums: the lock is fine, "but how do I unlock it again? It is not
intuitive; it must say so somewhere, and an unlock button or the like". A lock was shown only with RNDMZR held (LOCK
under the part) and undone only there, with B0-B5; a take's lock said TAKE LOCKED for a second and was then out of
sight.

- **B7 is UNLOCK while a part is locked**, a take's lock or one set with RNDMZR held and B0-B5. B7 is free on every
  page, so UNLOCK is in the same place on every page: in gold in the black keys' strip (as LOCK on RNDMZR's parts),
  its key lit. Where the strip is full it is UNL (RANDOM, BASS, CHORD, FX, DRUMS), and on DOT, fuller still, U (as
  MUT's M and PERF's P).
- **A tap unlocks every part**, and the readout says UNLOCKED and which (LEAD DRUMS; three or more, 3 PARTS). One part
  alone is still RNDMZR held and its key; RNDMZR held now says B0-B5: LOCK OR UNLOCK.
- With nothing locked B7 is free again: no label, no light, a tap does nothing. The locks are still not saved.
- Not here: in KEYS every key is the keyboard and the strip shows the keyboard, so UNLOCK is reached after EDIT. A
  take on HOME that REC started leaves KEYS at REC round to off (the same day: before, KEYS stayed on, and RNDMZR
  played a note and rolled nothing). Test: unlock_key, rec_off_keys; screens home-locked and rndmzr-held.

## A silent lead rolls notes (2026-11-10)

The product owner: "when I clear, everything goes quiet, and though the lead shows as on I no longer hear anything".
CLR makes every step a rest, and a roll changes only what RANDOM's mask lets it: with GATE masked away (PITCH alone,
say) the rests stayed rests through every roll after, the pitches rolled under them.

- **A lead with nothing to play gets its notes from the roll, whatever the mask**: when no step in the sequence's
  length plays (rests or skips), the roll changes GATE and SKIP on every step too, at every intensity and in every
  style. LOW, which nudges a few gates, rolls them as HIGH does, or a nudge of nothing would be nearly nothing.
- A lead that plays keeps the mask as before, and a mask of nothing still changes nothing (the lead stays silent). A
  locked lead is not rolled at all.
- Test: lead_from_silence.

## The second core (2026-11-10)

The product owner, 2026-11-10: now that the FM-1's second core can be used, can we let go where we throttled? The
plan (ROADMAP H) was agreed the same evening; this is its ground.

- **What is known.** The AC791N has two pi32v2 cores. Melodee found how to start the second; X0X has rendered its
  drums there since 1.0 and hardened the HAL; SLOOP 2.8.3 carries X0X's files and runs on FM-1s with them (all
  GPL-3.0-only). On some FM-1s core 1 reads RAM wrong now and then, more under load (bit 21, 0x00200000:
  fm1-x0x#10 and #21, measured by Jangada); with the boot loader's supplies and both cores running, some units read
  the flash and the SRAM wrong, and M-VAVE's own firmware raises VDC14 and SYSVDD as it starts. Core 1 must start at
  power-on: started later, from the main loop, it never reaches its entry.
- **The HAL (0.5-f107)** is X0X's as SLOOP has it: one job at a time, handed over through a mailbox with a check
  word on each; the waiting loop in RAM (.c1_text), so an idle core 1 never fetches from the flash, and a job only
  inside the audio interrupt, which waits for it (the flash is turned off only with interrupts off); core 1 held at
  boot, before a reboot and before an update; a fault on core 1 stops it alone.
- **CORE 2, OFF by default (0.5-f108).** (Called 2ND CORE in f108; 0.5-f109 named it CORE 2, which fits the
  footer.) The switch lives in the platform's settings sector (the 4 KiB one Dinghy's platform had and SkurkyMello
  did not use, with a magic of its own, SKM1, so another firmware's settings there read as none). OFF: the boot is as before. ON: at power-on, with the flash up and before the audio and the
  timers, the supplies go to M-VAVE's (VDC14 1.60 V, SYSVDD 1.38 V), core 1 starts, and a self-test job runs on it
  from the flash. No reply within 20 ms, a wrong answer, a job read wrong or one 8 ms late: one core, and after a
  wrong or late one until power-off. OFF until it has run on a real FM-1: none of it has (no FM-1 here).
  `MELLO_CFLAGS=-DMELLO_CPU1_DEFAULT=1` builds a package that is ON while the sector holds no settings.
- **fm1-emu 0.3.0**: ON, core 1 starts, the self-test comes back right (job 1 done, nothing refused) and core 1
  waits in its RAM loop; OFF, it is never released; with `--flaky-core1 0.01` core 1 reads the job word wrong while
  it waits (0x00200001) and counts it, so the first job would hold it. 0.3.0's hardware lock between the cores does
  nothing and its core 1 does not sleep; neither is used here. fm1-emu 0.4.0 (measured cycles with FM1_STRICT, core
  1's idle) is not downloaded.
- **GLOBAL > SYSTEM (0.5-f109)**, a fourth layer: K1 CORE 2 OFF/ON (saved at once, used at the next power-on,
  since core 1 can only start then), NOW what runs (1 CORE, 2 CORES, or why one when it was asked for: NO REPLY,
  GAVE UP), CPU the audio's load. The picture: the two cores as frames, counted as a player does (CORE 1 always
  lit, CORE 2, the chip's core 1, lit while it runs), and in gold ON or OFF AT NEXT POWER-ON while the switch
  differs from now. It is the FM-1's setting, in no project or slot. The
  host and the web player show one core, off. Test: system_layer.
- **The chords a chunk at a time (0.5-f110).** The render's per-sample loop no longer renders the chords:
  chord_block does up to 256 samples (a block on the FM-1) into a chunk of their own, ahead, counting each sample as
  it is done, and the render reads them at the chords' place (LEVEL, the duck, the mutes and the sends as before).
  What the chords needed from the rest a sample at a time the job does itself, on copies taken at the chunk's start:
  the queue's events at its own read positions with the render's own times (so a chord note lands on its sample),
  and the MOD lanes and EVOLVE's value for C.CUT. It writes only the chord state and the chunk. Whole renders hashed
  before and after, five scenes in blocks of 256, 100, 512 and 1000: the same to the sample. One core pays about
  1.5% for it (make bench), RAM 2.1 KB. Test: cpu1_split (a double of the second core: done at once, a thread, a
  slow thread, a lost job, refused; ThreadSanitizer calls the count's handoff a race, a volatile and a barrier as
  on the chip, not a C11 atomic).
- **On the second core (0.5-f111).** With CORE 2 ON and running, the chunk goes to core 1 at each block; core 0
  renders the rest and waits at a chord sample only while core 1 is behind. A job core 1 refuses, loses or brings
  back late is finished on core 0 from its last sample, and core 1 is given up (GAVE UP on SYSTEM). fm1-emu 0.3.0,
  the worst case (mello_engine_stress: POLY with chorus): the heaviest block 86.5% -> 79.8% of its 5.8 ms (5.0 ->
  4.6 ms), core 0's interrupt 63.1% -> 58.5% of the chip by instruction count; the default pattern 38.1% either
  way (its chords hardly sound). A check build (not kept) rendered each of core 1's 1009 chunks again on core 0
  from a snapshot: every sample and the chord state the same. The recordings of the two do drift apart after a
  while: the render's time is read from the clock at each interrupt, and when the interrupt takes less time the
  main loop's work, and with it the interrupt's start, lands elsewhere, so an event may fall a sample later; two
  packages that differ only in how they boot drift the same way. `MELLO_CFLAGS=-DMELLO_CPU1_RENDER=0` starts core
  1 as switched but keeps the chords on core 0, the A/B for such runs.
- **The drums with them (0.5-f112).** The job is the parts' now: parts_step does a sample of the chords and of the
  drums (their hits from its own read of the queue; their share of the routes, every 16 samples, from its own copy
  of the MOD lanes, EVOLVE's value and the LFO's control steps). Two things stay the render's: DUCK (a kick's hit
  sets it there, at its sample) and STUTTER's memory, which takes the music as it is at each sample. The job gives
  the drums' share of it with each sample; the render adds the music, writes it and counts it in heard_done; a
  STUTTER reading what this chunk wrote before its sample waits for the render to have written it (the render, at
  that sample, needs nothing more from the job). With one core the parts go a sample at a time where the render
  needs them, so the memory is always written. Nine scenes in blocks of 256, 100 and 1000 (now the drums routed
  from lanes, EVOLVE and the LFO; STUTTER pitched up, short loops, with DUCK, DRIVE and FOLD; GLITCH's kind changed
  every quarter second; the default project's drums): the same to the sample as before. cpu1_split runs them all on
  the double; its "done at once" core is gone, as STUTTER would wait for ever on a core that finishes before the
  render starts (the FM-1's hands the job over and returns). fm1-emu 0.3.0, the worst case: one core 87.7% (the job
  costs it 1.2 points), two cores 65.3% (3.8 ms of 5.8), core 0's interrupt 63.9% -> 49.2% of the chip; a check
  build's 1009 chunks the same, STUTTER's memory included. RAM 3 KB more (the drums' chunk): 6.9 KB free.
- **The reverb's network too (0.5-f113).** The product owner said yes to trying the reverb a block late; it did
  not need to be. The reverb already has a pre-delay line before its network: with PRE at least a chunk (5.8 ms;
  the default is 12), what the network reads was written a chunk or more before, so the reverb splits where that
  line is. reverb_in (the render's, always): the input filtered down, every other sample into the line. reverb_out
  (the parts' job's when split): the network, reading the line PRE behind at its own position, the filter back up,
  revTone and the DC blocker (reverb_return); the render adds it at WET. Split only when nothing in the job needs
  this chunk's input: WET up (the reverb runs every sample, whatever its tail), PRE at least a chunk, and no
  diffuser waiting to move at the tail's end; else the render does both halves in turn, as before. The same to the
  sample: nine scenes hashed on one core, and cpu1_split on the double (a mutation of the split's output fails 108
  of its runs: every way of two cores goes through it). fm1-emu 0.3.0: the worst case on two cores 53.7% of its 5.8
  ms (3.1 ms; 65.3% without the reverb, 88.2% on one core); the default pattern's interrupt 31.4% -> 23.6% of the
  chip. A/B there: two packages with CORE 2 ON and `-DMELLO_FIXED_CLOCK` (the render's time counted in samples, not
  read at each interrupt), one with `-DMELLO_CPU1_RENDER=0`: the default project's recordings the same to the byte
  over 7.6 s. The worst case's drift apart a little after PLAY with that clock too: on one core its interrupt takes
  88% of the chip, the main loop falls behind the transport's lookahead and an event comes late, by how much
  depending on the load (the same drift came before the reverb was split, with the chords and drums proved exact).
  RAM 2 KB more (the reverb's chunk): 93460 B, 4.8 KB free.
- **Still over the rule**, just: docs/RULES.md asks for under 2.9 ms in the worst case; the lead (unison, OSC 2,
  its modulation the render's) is what is left that is heavy.
- **CPU 2 (0.5-f114).** The second core's load, as the render's is measured: the job times itself on TIMER4 (the
  platform's micros, which both cores read) into parts_busy, and dinghy.c takes the worst block of each second,
  permille; GLOBAL > SYSTEM shows it on K4 as CPU 2 beside the render's CPU. fm1-emu 0.3.0: the worst case CPU 54%,
  CPU 2 52%, the two cores about as busy (what the second core is given more raises the worst case); the default
  project CPU 27%, CPU 2 14%. (CPU's clock was also read from the counted time with MELLO_FIXED_CLOCK: no more.)
- **Under the rule (0.5-f120).** The pi32v2 compiler makes a memset of a local a byte loop: the render zeroed the
  routes' 18 sums (72 bytes, 4 instructions a byte) at every sample the lanes or EVOLVE move, and found each
  route's destination with a divide (`% MELLO_DEST_COUNT`, a hardware divide on this chip). Now the sums are zeroed
  once a block and a sample clears only the four the routes write, their destinations found once a block (the
  routes only change between blocks); EVOLVE's share is a shift towards zero, as the divide by 32768 was. The same
  output to the bit (the routes moved every quarter second to every destination, six runs; cpu1_split's hash).
  fm1-emu 0.3.0, the worst case with CORE 2 ON: core 0's heaviest block 53.9% (f116) -> 48.2%, 2.80 ms of 5.8, so
  under docs/RULES.md's 2.9 by instruction count; CPU 2 52% -> 46% (its wait on the render is shorter).

## Oliverb (2026-11-11)

The product owner: can we take Oliverb (and the delay) from Mutable Instruments Clouds' Parasites, as Star Distroyer
does, as long as it is open source? Star Distroyer does not (its SPACE is its own: a delay into four Schroeder
allpasses and a four-line FDN); no FM-1 firmware found on GitHub does. Parasites' `clouds/dsp/fx/oliverb.h` and the
Clouds code under it are MIT (Copyright 2014 Emilie Gillet; Oliverb is Matthias Puech's), which a GPL-3.0-only
firmware may carry with its notice. Then: Oliverb is preferred if there is room for it, run on the second core, and
the reverb as it is (V3) when the FM-1 has one core (ROADMAP H6). Measured first: the second core's load (CPU 2,
0.5-f114) leaves room in a usual pattern (14%), little in the worst case (52%).

- **The port (0.5-f115)**, `firmware/src/mello_oliverb.h`, MIT as its source: Parasites' network step for step (the
  smear in AP1, four swung diffusers, the loop's two halves with their delays swung, the pitch-shifted feedback in a
  window of two grains, a one-pole low-pass and high-pass and SoftLimit in each half, nine random LFOs gliding on a
  raised cosine), in fixed point: no floating point in the firmware, and the host tests stay bit for bit the chip's.
  At the network's rate, 22.05 kHz, as V3's, so it can take V3's way in and out (the half-band filters, the
  pre-delay line, the split to the second core); every delay scaled from Parasites' 32 kHz to the same time (10329 of
  a 16384-sample ring, inside the reverb's 24576), its LFOs and the size's glide to the same rate. Every product
  rounds towards zero, so no error in the loop holds itself up (a floor held a DC and an 8 LSB tail for ever); the
  accumulator carries 8 bits under a sample, as Parasites' floats carry theirs (with Q0 sums the tail fell 9 dB short
  of the floating point's by -60 dB); SoftLimit from a 257-point table in the flash; the SIZE glide in Q24 (in Q16 it
  stopped short and every line was a fraction of a sample off); the divides only where a glide starts or every 16
  steps for the shimmer. Test: oliverb (against Parasites' network in floating point on the same memory and random
  numbers: -39, -35 and -29 dB sample by sample, the energy of each tenth of a second within 0.5, 0.05 and 0.7 dB;
  the tail gone with no DC; bounded at decay 1.3; the shimmer at +12 puts 47 dB more on the octave, +7 on the fifth;
  the same seed, the same samples). Not yet in the render.
- **On the second core (0.5-f116)**: at each chunk the render picks the reverb (reverb_choose). Oliverb while the
  second core takes the parts' jobs; V3 with one core, from the chunk after the second refuses a job or loses one,
  and with `mello_audio_set_oliverb(false)` (for FX > ROOM's choice to come). Both read the same pre-delay line and
  share the memory after it (Oliverb's ring at 2688 of 24576), so a change empties it: the tail goes, the input runs
  on (at power-on before the first sound; on a fault, once). The split is V3's (0.5-f113): the way in on core 0; the
  network, the filter up and the return in the parts' job, whenever the reverb runs (WET up, its tail, WASH: the
  render then feeds it the whole chunk). Oliverb's PRE is at least a chunk (128 network samples, 5.8 ms), so PRE
  under 6 ms is 5.8 with it. Its settings: SIZE as Parasites' (0.05 + 0.94 x SIZE); DECAY as V3's lines (the loop's
  gain a half for DECAY's RT60; a noise burst's T20 gives 2.36 s against V3's 2.54 at DECAY 6 s, 1.31 against 1.46
  at 2 s, 3.34 against 3.62 at 15 s); TONE after it, as V3's; the rest Parasites' at rest (diffusion 0.625, TEXTURE
  at noon, a small slow swing, no shimmer). The input is 6.1 dB under Parasites' 0.5, so the default project's
  reverb is as loud as V3's (the burst's energy 0.0 dB; -0.8 to +1.7 dB at four other settings). For the chip, the
  network has no divide but the shimmer's step: the pi32v2 toolchain divides even by a constant, and a 64-bit divide
  is a library call. So powers of two are shifts that round towards zero, as the divide did (bit for bit the same
  output), and the shimmer's step is 32-bit divides. Test cpu1_split, ten scenes: V3 on two cores is one core's in
  every way; Oliverb is the same on a thread and on a slow one; refused, it is one core's from the first sample;
  lost, a thread's until the lost job, then V3; with the job lost before WET goes up, the whole scene is one
  core's.
- **Its memory, 24 bits (0.5-f117)**: the product owner heard no 13 s decay. Part of it: a quiet tail died long
  before its time. Clouds' memory is 16-bit and each write cuts towards zero (up to a sample lost), so a send 42 dB
  down rang a third as long as a full one. Carrying the cut into the next write (error feedback) kept the time but
  left a noise of 4 to 8 samples while the network runs, as loud as V3's floor. Now each sample keeps the
  accumulator's 8 bits under it: 16 bits, then a byte, 31 KB of the reverb's 48 KB, in a ring 10336 long (a compare
  at each read). The tail rings as long at any level as the floating point's (test oliverb: 0, 18 and 36 dB down,
  within 3%; Clouds' memory is 9, 33 and 68% short), and ends in silence. The floating-point reference is on exact
  memory now. At the default project's settings Oliverb falls 60 dB in 2.57 s, V3 in 2.58 s, at the same level. The
  rest of the missing decay is DECAY itself: as Tone.Reverb's (the HTML's), its time to -60 dB is far shorter than its
  value (3.4 s at 13 s, 5.4 s at 60 s).
- **V3's lines too (0.5-f118)**: V3 had the opposite fault. Its loop rounded down (`>> 15` in the Thiran
  interpolators and the feedback, 16-bit lines), so a quiet tail went round on its rounding. The floor was about 6
  samples (-76 dBFS) at the default 2.5 s, and grows as the gain nears 1 (about 100 samples at a 30 s decay): a
  burst 18 dB down "fell" 60 dB in 80 s and nothing went silent. Now the eight lines carry 8 bits under each sample
  (a byte each after V3's layout, which fills only half the reverb's memory), the loop runs in those units, and its
  products, the input diffusers' too, round towards zero. Level and decay are as before (2.53 s against 2.58 at
  the default), a burst 18 dB down rings as long, and the tail ends in silence (test wp_e3_reverb_v3_smoke; the old
  V3 fails it). It costs V3 16% more time on the host (the products in 64 bits).
- **Its high-pass (0.5-f121)**: the loop's 10 Hz high-pass (in each half) rounded its step, so it stood still while
  what it took in was within 1.4 samples of it. With the pitch shifted down at every pass (the shimmer under unison,
  which nothing sets yet) the tail drifted down into it and left it standing off zero: a DC let into the loop for
  ever, 2 samples on the output long after the tail. Now it keeps what each step leaves under a unit, so it never
  stands still, and the tail ends in silence (test oliverb: -12 and -24, decay 0.95, nothing 13 s on; the rounded
  one held 2). Without the shimmer it changes little: Oliverb's decay times within 0.02 s (test reverb_decay: 13.03
  -> 13.02 s at 13 s, 30.98 -> 30.96 at 30), the float comparison and the levels as before.

## DECAY in seconds (2026-11-11)

The product owner, hearing the A/B takes: "jeg hører på ingen måte 13 sek decay". DECAY was Tone.Reverb's, as the
HTML has it: Tone's `decay` sets an exponential approach whose time constant is ln(decay + 1) / ln 200, so the time
to -60 dB is far shorter than the knob says (2.5 s at 6 s, 3.4 s at 13 s, 5.4 s at 60 s). Asked whether DECAY should be
the real time to -60 dB, for Oliverb and V3, for Oliverb only, or neither, the product owner chose both. So here the
C engine departs from the HTML on purpose (`make parity`'s reverb numbers no longer match it).

- **0.5-f119**: DECAY (0.4 to 60 s) is the time to -60 dB in both reverbs: reverb_feedback_q15 takes it as it is
  (Tone.Reverb's table is gone from the audio). Oliverb's loop loses about 0.06 dB a half besides its gain (its
  low-pass and Hermite reads), made up in its gain; its high-pass in the loop is 10 Hz (Parasites' 51 Hz cut the
  bass's tail short: 1 dB a half at 100 Hz), enough to keep DC out. A noise burst's energy decay (test
  reverb_decay): V3 60 dB in 0.43, 1.00, 2.48, 5.96, 12.88 and 29.60 s at DECAY 0.4, 1, 2.5, 6, 13 and 30 s;
  Oliverb 2.60, 5.99, 13.03 and 30.98 s from 2.5 s. Under 2.5 s Oliverb rings longer than DECAY: its loop's
  allpasses ring on their own (diffusion 0.625), 1.21 s at 1 s and 0.68 s at 0.4 s. That is Parasites' character, and
  the short end is where the room matters least.
- **Nothing that was saved sounds different**: the FX section is version 7. A project saved before carries
  Tone.Reverb's DECAY and loads as the time it gave (mello_reverb_decay_from_tone, the old table, rounded to DECAY's
  0.1 s steps: 6 s loads as 2.5 s). A new project's DECAY is 2.5 s (it was 6 s, which sounded 2.5). The styles' DECAYs
  are written as the times they gave (AMBIENT 9 s is 3.0 s, DRONE 12 s 3.3 s, DUB 4 s 2.1 s, TECHNO 2 s 1.4 s, ...), so
  a STYLE roll sounds as it did; turning DECAY up now goes where the knob says.

## Oliverb's knobs (2026-11-11)

ROADMAP H6, agreed with the product owner: Oliverb's own knobs (diffusion, swing, shimmer) on FX > REVERB. The C
engine's own: the HTML has no Oliverb.

- **0.5-f122: a third layer, OLIVERB**, after ROOM and RETURNS on SELECT (both ways round), its knobs as Parasites'
  Oliverb mode turns them. DIFFUSE 0..100% (Parasites' STEREO SPREAD): the allpasses' gain 0.3 .. 0.8. SWING
  0..100% (its REVERB): how far nine slow random LFOs swing the delays, up to 300 samples at Clouds' 32 kHz (207
  here). RATE 0..100% (its FEEDBACK): how fast, as RATE^6 (worked out without a divide: RATE^3 in Q30, squared).
  SHIMMER -24..+24 semitones, OFF at 0 (its PITCH): the loop's feedback through the pitch shifter, whole from a
  semitone as Parasites has it. A new project's knobs, and a project saved before them (the FX section's version
  8 adds them; before, they load as these), are Parasites' Init, which f115-f121 had as constants: DIFFUSE 65%
  (0.625), SWING 10% (30 samples at 32 kHz), RATE 50%, SHIMMER OFF; the same numbers to the bit (test
  oliverb_knobs). With one core the reverb is V3 and the knobs are kept for two: the layer says ONLY WITH 2 CORES.
  A STYLE roll leaves them; RNDMZR and the macros do not reach them.
- **What they do to DECAY** (a noise burst's time to -60 dB, as reverb_decay measures it, at 1, 2.5 and 8 s):
  the defaults 1.21, 2.60, 7.97 s. DIFFUSE 0: 1.07, 2.43, 7.79; 100%: 1.54, 2.88, 8.28 (the allpasses ring
  longer). SWING 0 or RATE 0: 1.28, 2.86, 8.74; SWING 100%: 1.18, 2.46, 7.89; SWING and RATE at 100%: 1.10, 2.07,
  4.34 (fast deep swings smear the loop's reads). The level within 0.9 dB of the defaults' at every one.
- **SHIMMER shortens the tail, as in Parasites**: the shifter reads its line within its window (88 .. 2350 samples
  with SIZE), a shorter loop than the delay's, its two grains' crossfade loses power, and each pass moves the tail
  up into the low-pass (or down into the high-pass). At a loop gain of 1 the shimmer's tail falls 10 to 20 dB each
  half second at -12, +7, +12 and +24 (without it, under 1 dB a second). So with SHIMMER on, the tail is about 1 to
  2.4 s whatever DECAY says: at DECAY 8 s, +1 2.43 s, +7 1.75, +12 1.64, +24 1.54, -12 2.18, -24 1.49; at 2.5 s,
  1.0 to 1.5. Parasites gives the shimmer more gain (its DENSITY up to 1.3, plus 0.15 at two octaves) and lets
  SoftLimit hold it. Made up here to keep DECAY's time (its gain x 1.5 to 1.7 for its own loop), the loop ran away
  into the limiter: at +1 from DECAY 5 s, at +24 from 5 or 10 s (the shifter loses little near unison). So it is left as Parasites' at our gains, which are
  always under 1: it cannot run away. Test oliverb_knobs: every knob up and SHIMMER +24 at the default DECAY, the
  twelfth second 60 dB or more under the first and nothing at full scale.
- **Kept as Parasites' (the product owner, 2026-11-11)**: asked, with the takes, whether SHIMMER should instead be
  mixed into the tail (the shifted feedback added at an amount, the tail keeping DECAY's time, one knob more) or
  stay as Parasites has it, the product owner chose to keep it and go on to H7.

## The looping delay (2026-11-11)

ROADMAP H7, the product owner (2026-11-11): Clouds' looping delay, "men modifisert så den kan times på samme måte som
den vi har i dag". So the delay stays as it is (DIV and TIME, FDBK, LO CUT, HI CUT, PING, PRE DIST: the HTML's), and
what makes Parasites' LOOPING DELAY mode what it is comes on top, each off on a new project and on every project saved
before (so nothing sounds different until it is turned): the time's glide, a diffuser and a pitch shifter on the
repeats, and FREEZE. The C engine's own: the HTML has none of it.

- **GLIDE (0.5-f123)**: Clouds' looper reaches a new time as a tape would, a one-pole glide (0.0005 a sample at 32
  kHz: 62 ms), so turning the time bends the echoes' pitch. Here GLIDE 0 is the delay as it was (the time ramps in 50
  ms, the HTML's rampTo); turned up it glides with a time constant of 30 ms x 100^GLIDE (Clouds' at about 16%, 3 s at
  the top). Its step keeps what it leaves under a unit, so even a 3 s glide arrives at the time to the sample (Q8,
  rounded, it stopped about 520 samples short); turned off mid-glide, the ramp takes the time from where it is. In silence
  (the render skips its samples) a new time is there at once, so a tempo or DIV changed while stopped does not glide
  at the next PLAY. Test delay_glide. With GLIDE 0 the output is the same to the bit (the worst case's hash).
- **DIFFUSE and PITCH (0.5-f124)**: Clouds' looping delay puts its diffuser and its pitch shifter on what it plays
  and feeds back, so each repeat is smeared, or shifted, further than the last (PITCH +12: the first echo an octave
  up, the second two). Here on the tap that feeds back (without PING the one heard; with PING the second, so the
  left's echoes after the first carry it too). DIFFUSE 0..100%: Clouds' left diffuser (four allpasses of 0.625, its
  126, 180, 269 and 444 samples at 32 kHz scaled to 44.1), mixed in by the amount; a click's echo at 100% is spread
  over 57 ms at the same energy, its peak 0.15. PITCH -24..+24 semitones, 0 off: Clouds' shifter, two grains over
  a 2048-sample line with a raised cosine between them, the window fixed at 45 ms (Clouds' follows its SIZE knob,
  which the delay does not have), whole from a semitone as in Clouds. Their memory (3456 words) is the end of the
  reverb's: V3 uses 18404 of its 24576, Oliverb 18192 at any PRE, so both end before it (the reverbs now stop at
  MELLO_AUDIO_DLYFX_AT, and a switch between them clears only their own). With a smaller reverb memory (some tests)
  there is none and the delay is as it was. Turned on, each starts from an empty line. In the loop each output is
  worked out whole and cut towards zero once: an allpass's y - g v with g v cut alone came out larger than the
  exact one, and with PITCH -12 and DIFFUSE a quiet repeat went round for ever (4 samples 39 s on). Test
  delay_loop_fx (FDBK 95%, every one up: bounded, nothing 39 s on). Off, the output is the same to the bit.
- **FREEZE (0.5-f125)**: Clouds' looping delay, frozen, stops recording and plays a loop of what it holds (REVERSE
  backwards), its length from SIZE or the tapped tempo. Here the loop is the delay's own time, its DIV: OFF, ON, REV.
  Frozen, the line is not written (what is sent is not heard in the delay, the feedback stops) and its last DIV,
  ending a crossfade's worth (256 samples, 5.8 ms) before the newest, plays round and round; each pass fades in over
  the last one running on past its end (Clouds' tail), the first over the tap. A pass takes the time anew, so a DIV
  or tempo turned while frozen sizes the next. ON and REV swap where the loop is. Its output goes through DIFFUSE,
  PITCH and HI CUT as the repeats do. Turned off, the tap fades back in over the loop and the writing goes on from
  where it stopped. It is a performance's state and is not saved. Test delay_freeze: the return repeats a pass
  apart to the sample (outside the crossfades), what is sent after is not in it, no step bigger than the sine's own
  in the loop or on the way out, REV plays a rising ramp falling, a time turned sizes the next pass, and never
  frozen the delay is the same to the sample.
- **FX > DELAY LOOP (0.5-f126)**: the DELAY page's third layer, after SEND and CONFIG on SELECT (both ways): GLIDE
  (OFF, or its time constant in ms), PITCH (OFF, or +-n ST, a semitone a detent), DIFFUSE (%), FREEZE (OFF, ON, REV,
  a step a detent). The REVERB layers are now 4 to 6 inside the FX page (ROOM, RETURNS, OLIVERB), the buttons and
  SELECT as before. The FX section's version 9 saves GLIDE, DIFFUSE and PITCH (5 bytes); one saved before loads them
  off. FREEZE is not saved: a project never loads frozen. A STYLE roll, RNDMZR and the macros leave them. The stress
  build (the worst case) turns GLIDE, DIFFUSE and PITCH on, so the load it measures includes them. Test
  delay_loop_ui. fm1-emu 0.3.0, the worst case with CORE 2 ON: core 0's heaviest block 54.7% (3.17 ms of 5.8)
  with them on, 48.2% (f120) without: over docs/RULES.md's 2.9 ms again, by the diffuser and the shifter on core 0
  (on the host they about double the delay's own time). A new project, with them off, is as before. Not yet
  settled: lighter arithmetic, or the delay's tap and its loop on the second core as the reverb's network went
  (f113).
- **The arithmetic in 32 bits, the same to the bit (0.5-f127)**: the FM-1's core takes a 64-bit product and its cut
  towards zero in about twice the instructions of a 32-bit one, and each of the diffuser's allpasses made two. Their
  0.625 is 5 / 8, so g y and y - g v (Q15, cut towards zero) are 5 y and 8 y - 5 v cut by 2^3, in 32 bits and the
  same to the bit (20 million random samples past full scale, on the host). The shifter's phase (ph x 2000 / 2^8 as
  ph x 125 / 2^4) and the raised cosine's step between two of its table's points (under 2^10 by a Q15 fraction; it is
  also Oliverb's, for its LFOs and the shimmer) likewise. Counted in the toolchain's code, the diffuser takes 121
  instructions a sample instead of 167, the shifter 157 instead of 167. The output is the same to the bit (every test
  as it was).
- **The shifter reads between two points (0.5-f128)**: Clouds' shifter reads its line with Hermite's four points,
  half the shifter's time on this core; here two, x0 (1 - t) + x1 t (the line is 16-bit, so in 32 bits, cut towards
  zero once and never past either point), and the grains' sum in 32 bits as well: 90 instructions a sample instead of
  157. What it changes, the shifter alone against Hermite on the host (any PITCH): 1 kHz the same within 0.02 dB (the
  difference 54 dB under it), 4 kHz 0.2 dB lower, 8 kHz 0.8, 12 kHz 1.4 (16 dB under); noise 0.9 dB lower. So a
  repeat that goes round the shifter loses a little more of its top each time (with FDBK high, ten repeats about 8 dB
  more at 8 kHz than with Hermite), much as HI CUT does. PITCH +12's octave a repeat (42.7 and 35.1 dB, as before)
  and the bounds hold (delay_loop_fx). fm1-emu 0.3.0, the worst case with CORE 2 ON, core 0's heaviest block a second
  in steady play: 54.5..55.1% at f126 (55.7% in PLAY's first second), 54.0..54.6% at f127, 52.7..53.3% now (53.8%):
  3.07 ms, still over docs/RULES.md's 2.9. Core 1's real work 45.7% (as before).
- **The delay into the reverb (0.5-f129)**: the product owner (2026-11-12), "passe på at delayen kan sendes til
  reverb også". The HTML has the two side by side (the distortion's output into each, both returns into the mix), and
  so had the C engine: the echoes never reached the room. FX > DELAY ROUTE, the DELAY page's fourth layer after LOOP
  (the product owner's choice of where, K2..K4 free), has REVERB 0..100%: the delay's return as it is heard (after
  its LEVEL; with PING each echo once, left or right) into the reverb with the parts' MIX sends, then the reverb's WET,
  ramped as the other gains. With PRE DIST the echoes were in the lead's signal and its send already; REVERB adds to
  that. 0 on a new project and on one saved before (the FX section's version 10 saves it, 2 bytes), so nothing sounds
  different until it is turned: the take's first 49 s are the same to the byte as at f128. The REVERB layers are now 5
  to 7 inside the FX page. The stress build turns it to 50%. Test delay_route.
- **The worst case, a CPU pass (0.5-f130 on)**: the product owner (2026-11-12), "lete etter CPU". A profile of
  core 0 in the stress build (fm1-emu's instruction trace of 538 samples, the -g build's source lines; tools in
  ~/fm1-emu-0.3.0/work/tools): about 2670 instructions a sample, of them the delay 540 (its two reads with LO CUT
  112, the looping delay's diffuser and shifter 212, the four HI CUT biquads with PING and the rest 215), the
  distortion 196, the end (PERFORM's checks, MASTER, the compressor, the limiter) 167, the lead's unison 152 and
  its oscillators 134, the chords' and samples' mix 153; the rest flat. f129's REVERB at 50% in the stress build
  costs 0.2%. Tried and dropped: the FX tone filters' biquad with its coefficients read from the table (they were
  copied into an array at each call): the compiler had inlined them without the copy already, and the build came out
  0.3% heavier. f130: the render looked at the event queue's four lanes every sample (42 instructions); now it keeps
  the earliest event's time and looks at that, as the parts' job does, and the lanes only when one is due (nothing is
  pushed while a block renders). The same to the bit (the take's 49 s, every test). Core 0's heaviest block in steady
  play 52.9..53.5% at f129, 52.3..52.7% now (53.6% in PLAY's first second): 3.05 ms.
- **The diffuser three allpasses (0.5-f131)**: the product owner, of the ways on (2026-11-12): "Lettere
  looping-delay". The diffuser loses Clouds' first allpass (126 samples at 32 kHz, 174 here). A click through the
  delay at DIFFUSE 100% (the host): 90% of its echo in 53.1 ms instead of 57.1, its peak 0.24 of the echo without
  instead of 0.15, 136 samples over -30 dB in its first 60 ms instead of 186. Two allpasses (each pair tried, and
  higher gains) gave 28..45 ms and 70 or so samples: too sparse, a flutter, so three. About 30 instructions a sample
  fewer on the FM-1's core: core 0's heaviest block 51.8..52.1% in steady play (53.2% in PLAY's first second).
- **GLIDE's step skipped once it is there (0.5-f132)**: with GLIDE on, the glide's 64-bit step ran every sample;
  once the time has reached its target the step moves nothing (its remainder is under a unit, so it stays), and now
  none is taken. The same to the bit. (Measured with f133.)
- **The delay's reads on the second core (0.5-f133)**: the whole tap on core 1 (tried before f127: the reads, LO
  CUT, DIFFUSE and PITCH, HI CUT, FREEZE) made core 1 the heavier, 57%. Now only the reads go with the parts' chunk:
  the left's tap and PING's right, each through its LO CUT, and with PING the left's HI CUT (all it goes through),
  about 170 instructions a sample. The render does the rest (the loop's DIFFUSE and PITCH on the tap that feeds back,
  the right's HI CUT, the write). As the reverb's split (f113), it goes when nothing in it needs this chunk: the time
  a chunk and 8 samples or more all through it (the ramp's or the glide's way; PING reads twice that), so what it
  reads the render wrote before the chunk began, however far ahead the job runs (HALF RATE: slots of two samples,
  still four slots clear); and nothing frozen (FREEZE's loop and its way out stay the render's). The job keeps its own
  copy of the time's ramp and the write point and moves them as the render moves its own; it owns LO CUT's states,
  the left's HI CUT and the glide for the chunk. The reads for a chunk (2 x 256 32-bit samples) lie in the reverb's
  memory before the looping delay's (MELLO_AUDIO_DLYCHUNK_AT, where the reverbs now stop: V3 and Oliverb end before
  it at any PRE). The same to the bit with one core or two (cpu1_split, an eleventh scene with the looping delay
  moving: GLIDE, the DIV every 0.4 s, PING, PITCH, DIFFUSE, FREEZE ON, REV and off; a read a sample out is caught).
  fm1-emu 0.3.0, the worst case with CORE 2 ON, with f132: core 0's heaviest block 49.3..50.0% in steady play (2.86 ..
  2.90 ms), 50.3% in PLAY's first second (2.92 ms); core 1's real work 49.5% (45.7% before). Both cores near half
  each, so that is about all a split gives.
- **The worst case, settled (2026-11-12)**: the product owner, of 2.86..2.90 ms in steady play and 2.92 ms in PLAY's
  first second with every one on (the stress build, fm1-emu): "Godt nok". docs/RULES.md's 2.9 ms holds while it
  plays; PLAY's first second stays 0.02 ms over, and is left so. (fm1-emu counts instructions; the FM-1's own CPU
  readout is the ground truth, not taken yet.)

## ROLL on B5 (2026-11-12)

The product owner: "Jeg skulle også ønske jeg kunne ha en roll på sort tangent for hoved-melodi også ett stted slik
som alt det andre, så jeg slipper maske utt alt for å bare endre melodi", and then "Jeg har også sett at roll ikke
alltid er på samme svarte tangent. Dette skulle være så globalt som mulig der den er tilstede". It was not: DOT's and
EVOLVE's RND on B1, BASS's ROLL on B2, DRUMS' on B3, none on HOME, the SEQ pages, CHORD or SOUND (the melody alone
only with RNDMZR held and white key 1).

- **B5 is ROLL (0.5-f136)** on every page with a part to roll, one place as MUT, UNDO and RNDMZR have theirs (R3 "One
  thread": B5 was free on every page): HOME and the SEQ pages roll the lead's melody alone, in the style that plays
  (as RNDMZR held and white key 1); BASS the bass line, DRUMS the beat (as their ROLL keys did); CHORD the chords
  (key 5's roll; they fit what the bass plays, so in some styles they come out as they were); SOUND the lead's sound;
  DOT the picked matrix, EVOLVE its figure (their RND). B1 on DOT and EVOLVE, B2 on BASS and B3 on DRUMS are free now.
  Where the strip is full, ROLL shortens to RL, then R, before UNLOCK does to UNL and U (HOME keeps UNLOCK whole while
  a part is locked: ROLL is RL there then); with it STEP, LOOP CYCLE, SLOT SEQ,
  EVOLVE and SOUND show the compact strip (M, P) as HOME and DRUMS did. Locks hold as with RNDMZR (a locked part is
  not rolled). Tests roll_key (each page's B5 rolls its part and nothing else; CHORD's is the chords' own roll to
  the byte; GLOBAL, FX and MIX: nothing), unlock_key (UNLOCK still whole on HOME), control_action_contract,
  control_context_contract,
  control_authoritative_mapping (125 active keys with the chords, 114 without); the README's and UI_MAP's strips are
  the renderer's.
- **No letters in HOME's bars (0.5-f137)**: the product owner (2026-11-12): "Vi fjerner bokstavene som er tonene
  inni søylene. Det står under rpå aktivt step". Each step's bar had its note's letter in it (or over it, when short),
  a dot beside a sharp, on a solid band at the top for it to sit on. Gone, and the band with it: the bar is its
  gradient all the way, the cap line on top as before. The picked step's note stays under the bars (S1 C4).

## A chord left hanging (2026-11-12)

The product owner: "chord blir hengende igjen. altså at en akkord henger når jeg trtykker randomize og forblir i
bakgruinn til jeg stopper og starter igjen Det skjer ofte."

- **HOLD's chord let go when the chords stop being HOLD (0.5-f135)**: HOLD (the pads) holds its chord until the next
  chord lets it go (chord_trigger sends the offs of the one before). A roll that turned the chords to STAB, an ARP,
  PATTERN or WALK (a style with stabs or an arpeggio after one with pads: RNDMZR, a STYLE roll, UNDO, a knob) or
  off left nothing to let it go: its notes sounded on under the new style until STOP sent everything off (the audio
  kills its chord voices when the chords go off, so it was the HOLD -> another mode case that was heard; in the take
  the first DEEP stabs stole the voices). Now, at each pulse, a HOLD chord still held when the chords are no
  longer HOLD, or off, is let go (chord_let_go: its offs at that pulse). Test chord_roll_release: the band rolls into
  a new style every bar, mid-bar as a hand would, eight seeds, 48 bars: before, a pulse after leaving HOLD four chord
  notes were never released; now none (352 rolls), and in HOLD never more than a chord's four. The take's first 49 s
  are the same up to its first roll (9.02 s), TRIPHOP's pad let go under DEEP's stabs (the difference -39 dB in that
  second, -75 after).

## SEED (2026-11-12)

The product owner: "Følger randmizer en seed? Det blir lik rekke med ttemaeer hver gang jeg booter". It did: dinghy.c
started the engine with one fixed seed (0x4D454C4C, "MELL"), and nothing moved it, so the same presses rolled the
same styles at every power-on; EVOLVE's mutations and the drums' chance and rolls the same (the lead's noise is an
LCG from a fixed start too, a texture, left so). Asked whether to use a true random source, and to keep a way to get
a set again, the product owner chose the chip's register and the first press's time, with "SEED under GLOBAL >
SYSTEM. autoo soom standard".

- **SEED (0.5-f134)**: GLOBAL > SYSTEM's K2, AUTO (a new FM-1's) or 1..999, a detent a step. AUTO: at power-on the
  engine's three streams (rng: RNDMZR, the rolls, the per-pulse chance; gen_rng: EVOLVE; drum_rng: the drums) are
  moved by the WL82's random number register (JL_RAND, R64L and R64H: the AC79 SDK's rand32(), which JieLi's firmware
  takes its Bluetooth keys from; hal/fm1_rand.h) and TIMER4's 24 MHz count, and again by the count at the first press
  or key, a person's time to the tick, so even a register that gave nothing (fm1-emu's may be 0; what it holds on an
  FM-1 is not proven here) leaves no two power-ons alike. A number: the three seeded from it, the same at every
  power-on. Turned, it is taken at once (the next roll is the new seed's) and saved in the platform's settings 2 s
  after the last detent (an erase a detent would be too many), with CORE 2 in the bytes that were spare: settings
  saved before load as AUTO. It is the FM-1's, not the project's: what a roll gave is in the project and comes back
  as saved whatever SEED says. The boot itself (the default project, a loaded one) is as before: the seed moves only
  after it. On a computer (the host build, the web player, the tests) none of it: the pictures and renders stay as
  they were. SYSTEM's NOW gave its knob to SEED; what runs is in the picture (CORE 2 lit while it runs, NO REPLY or
  GAVE UP in it when it failed). Tests seed (the same number the same rolls, another others, mixing 0 nothing) and
  system_layer.
- **In the web player too (0.5-f138)**: the product owner (2026-11-12): "Er denne også på page-spilleren nå? Jeg
  får fortsatt. den samme rekka med genererttte melodier over flere modes, både medium og grove ++". It was not: the
  player is the host build in WebAssembly (web/app), and SEED's AUTO was the FM-1's only, so the page rolled the same
  every time it opened. Now the page draws a random word (crypto.getRandomValues) and gives it to the player before it
  starts (web_seed, a new export; the worklet passes it); AUTO moves the three streams by it and the player's clock,
  and again by the first press's time, as the chip's register and TIMER4 do on the FM-1. A SEED number lasts as long
  as the page (nothing saves it there). The host build (screens, mirror, tests) stays as it was. The player's wasm in
  Node: the same word, the same rolls; another, others (two RNDMZR taps, the screen's hash).
- **The settings saved only when all is still (0.5-f139)**: on a real FM-1 at last (2026-11-19) the product owner
  heard glitches and crackle and passed on a checklist for the second core; one of its points held here. CORE 2
  saved the platform's settings the moment it was switched, SEED 2 s after its last detent, playing or not, and the
  sector's erase holds every interrupt off for ~50 ms: a hole in the sound. Both now wait until the sequencer stands
  and nothing sounds, as the project's autosave does. (The rest of that checklist was there already: the supplies
  raised to M-VAVE's before the second core starts, fm1_supplies_stock; the UC25HQ80 flash's JEDEC ID 0xB36014
  among the ones the driver takes, fm1_flash_map.h; CORE 2 ON/OFF; a late or wrong job leaves one core, not a fault;
  and the second core is never in the flash while core 0 writes it, its job ending inside the render.)

## On a real FM-1 (2026-11-19)

The product owner flashed the pushed build (f138) on an FM-1 at last: glitches when changing pages, the screen black
for some milliseconds, stutter, crackle, "generally very strange". fm1-emu had the default project at 41..43% of a
block on one core (CORE 2 is OFF on a new FM-1), 27..31% and 29% on two; it counts instructions and models neither
the flash's cache nor the clock, so the chip may well be heavier than it says. Then: "look at the latest versions of
SLOOP and the rest we build on, and optimise from the bottom first" (2026-11-23). Dinghy (ea1b6bf) and SLOOP
(bac9c05, 2.8.5) had nothing newer than what is here; Felucca's BSP (hugelton/felucca-bsp) had, and so had X0X:

- **The clock (0.5-f140)**: the FM-1's CPU runs at 360 MHz under M-VAVE's boot loader and at 320 MHz under
  m-bootloader, everything 11% slower and the LCD's SPI and the UARTs' clock (set for 60 MHz) at 53 MHz (felucca-bsp
  fm1_clock.h, measured on FM-1s with X0X's debug build). Taken whole (hal/fm1_clock.h, Charles Vestal, MPL-2.0):
  at power-on, after the rescue's check, from RAM with the interrupts off and before the LCD, the UARTs, the second
  core and the audio, PLL1 and the system clock are set to M-VAVE's own if they are not (fm1_clock_stock); nothing
  changes on an FM-1 already at 360. GLOBAL > SYSTEM shows the clock under CORE 1 (in gold when the start had to set
  it, "MHZ?" if it did not read back). fm1-emu boots and plays it as before (its clock is fixed).
- **The screen's setup (0.5-f141)**: before testing again, "check the latest updates and methods, implement them,
  then I test" (2026-12-06). Dinghy 0.6.1 (`db6625d`, 2026-11-26), as Felucca 1.8.4 and X0X: the newer FM-1s (the
  FM-1/M-VAVE logo under the screen) get M-VAVE's own ST7789V registers in M-VAVE's order after the reset (porch,
  gate, VCOM, the supplies, 60 Hz, both gammas, one data line, full brightness); with the panel's defaults they come
  out washed out, without reds or blank. The table taken as 0.6.1 has it (`lcd.c`, Dinghy's own file; the update
  loader's screen uses it too); the first FM-1s look as before. Dinghy 0.6's kit (clock sync, GLOBAL page, backup)
  is not taken: SkurkyMello has its own. felucca-bsp's USB fix for a SETUP right behind a STALL (#28) waits for
  Dinghy: it is in the loader too, and fm1-emu cannot run the loader.
- **No 64-bit multiply beside a load (0.5-f142)**: felucca-bsp's docs/CPU.md: on the FM-1 at 360 MHz (M-VAVE's
  clock, and since 0.5-f140 this firmware's on every FM-1) a 32 x 32 -> 64-bit multiply inlined among loads now and
  then leaves a register one bit off (bit 23): a loop index, `sp`, a sample; 16-bit loads beside it fail within a
  minute, 32-bit ones twice in 4 billion. Found in fm1-radio's AAC decoder (crashes every few minutes); with each
  multiply in a function of its own, loading nothing, it ran clean. The audio here had 482 such multiplies in 16
  functions, the render, the parts' job and the reverb among 16-bit lines and tables: a click, a wrong write, a crash.
  Now `mello_mul64.h` holds them all. A product whose factor is small enough is two 32-bit products, a's high part
  and its low bits times b, the first wrapping as the 64-bit low word does (Felucca's split for LOFI's tone filter,
  Felucca-Engines#4): the mix's gains, the reverbs' Q15 products and reads between samples, the filters' state
  variables, the kit's clip. One that needs 64 bits (the main filter's Q28 biquads, the Q24 envelopes, a phase
  increment by a ratio) is a function of its own that loads nothing (`mul64`, `mac64`, `mul64_shr`, ...), and so is a
  split's fallback when neither factor is small. The same bits: the host render of the whole firmware is byte for
  byte the same WAV, cpu1_split's eleven scenes the same hash (0f6c23f2); the host tests check every split product
  against the 64-bit one (MELLO_MUL_CHECK) and 20 million random and edge cases did too. The cost, in fm1-emu's
  instructions (it counts no cycles), playing: the default build's audio load from 413 to 514 permille (CORE 2 OFF),
  the stress build's from 497 to 589. A split is about ten instructions where the inlined product was one, a
  `mac64` three; a mix gain under 2 on a value under 2^18 is one 32-bit product (`mul_q12`), and the reverb's lines
  call the split with their 16-bit factor directly. Whether the FM-1 has the room is its CPU readout's to say.
  tools/build.py checks the firmware for good: a function with a 64-bit multiply has no loads.
- **CORE 2 ON, and M-VAVE's supplies at every start (0.5-f143)**: the product owner (2026-12-06): "Vi skal ha core 2
  på som standard. Se til star Distroyer og hva vi gjorde der." Star Distroyer, the product owner's other FM-1
  firmware: its second core read wrong and faulted on their FM-1 at the boot loader's supplies (VDC14 1.40 V,
  SYSVDD 1.26 V, 2026-11-17/18) and ran an hour clean at M-VAVE's own (1.60 / 1.38 V: 21 million jobs, no misread,
  no fault, 2026-11-19); two cores are its default since 2026-11-21. Here the supplies went up only with CORE 2 ON,
  after the LCD, and core 0 ran at 360 MHz (f140) on the boot loader's otherwise, a pair no stock FM-1 runs; now
  they go up at every start, before the clock, as M-VAVE's firmware has both from its start (and SLOOP 2.8.3 raises
  them at every start too). CORE 2 is ON on a new FM-1 and on one whose platform settings were saved before f143:
  their spare byte is now a revision, and 0 takes the new default once, the SEED kept (saved with the next change);
  OFF chosen from now on stays OFF. Its other lesson, a first core that waited for the second's whole job (9-19% of
  each interrupt there): here the render waits on the parts' job sample by sample and at the chunk's end, and in the
  default project the job is the lighter (fm1-emu: CPU 27%, CPU 2 14%, f114); the FM-1's CPU and CPU 2 will say.
- **Not taken yet, to measure first on the FM-1**: (1) The flash's code runs through an instruction cache of 32 KiB
  that both cores share; the render, the parts' job and the reverb are more than that. M-VAVE's firmware takes 7 of
  the 8 data cache ways as 28 KiB of RAM (felucca-bsp fm1_cache_ram.h), room for the hottest code. (2) fm1_perf.h's
  counters (cycles, and the cycles spent waiting for instruction fetches) would say whether the cache is it; since
  2026-11-21 they are known to need DBG_CON's bits 0-2 set behind the debug unlock, and whether that is safe while
  the app runs is not known.
- **The update loader at -Os (0.5-f144)**: the product owner, installing dev-142ceb8 from the page (2026-12-06):
  "FM-1 not found. Check the USB cable (a data cable, directly to the computer), close other apps that use MIDI, and
  press Install again. (MIDI: IAC Driver Bus 1, FM-1 Update)", "Jeg har aldri fåt dete med noen av de andre?", "Jeg
  gikk fra RoboSeq, i tilfelle de er akuell info." and "Det funker ikke fra .io. Fra tthefirmwarehub funker andre
  firmwares." The Mac's USB, watched through four tries: the firmware there (RoboSeq, then Star Distroyer) did step 1
  and started SkurkyMello's update loader ("Felucca Update", 1209:0002; macOS keeps an older name, "FM-1 Update", for
  that device), which answered no handshake, not even one sent from mido, and 20 to 40 s later the old firmware was
  back. Dinghy, Felucca and RoboSeq build at -Os, RoboSeq's build.py saying why: at -O2 (unity build, usb.c inside)
  the FM-1's USB-MIDI IN babbled (OberVave, 2026-10-13). SkurkyMello kept -O2 (DINGHY_0_4.md, note 2) and its loader
  came with it: 15,660 B, RoboSeq's 10,564 from the same sources but the screen's name. The loader is now built at
  -Os (10,636 B; tools/build.py, Dinghy's own file). Not tried on an FM-1 yet (the product owner put f143 on with
  m-flasher meanwhile).

- **-Os for the app too (0.5-f145)**: f143 on the product owner's FM-1 (put on with m-flasher, 2026-12-06): "firmware
  kjører nå, og jeg er redd jeg ødelegger fm-1 min. Det er bare ulyder.", "Altså, jeg ser altt, men det hakker og
  flimrer, og jeg hører noe som ligner på det som bør være dett jeg skal høre, men dett er bitcrushet eller lignende, og
  glitchett", "cpu 1 er konstant 104", "cpu 2 ca 91", and that with the start sequence alone: "den kjører nå kun init,
  alttså sar-sekvensen. kun melodi, ingen trommer eller annet." fm1-emu had about 34 % a core: it counts instructions.
  fm1-live's realistic mode (FM1_STRICT=1: each instruction's measured cycles, and the 32 KB flash cache that both cores
  share, ~300 cycles a miss), which matched Star Distroyer's FM-1 (2026-11-16), reads f143 at 159.8 % and 120.9 %:
  mello_audio_render, 27.8 KB of code at -O2 with everything inlined, took 69 % of core 1's time and 83 % of its cache
  misses; Oliverb (9.3 KB) and the parts (8.6 KB) missed on core 2. At -Os the image is 352 KB instead of 443, the
  render 23.5 KB, and the same reading is 89.6 % and 46.7 %: much better, still over Dinghy's rule (under 50 %). Next,
  as Star Distroyer did: the hot audio code from RAM. RAMTEXT has about 29 KB for it once it takes the debug area up to
  0x01C07F00 (as Star Distroyer's app.ld); RAM and the flash are over 4 MB apart, beyond a call's reach, so calls across
  go through a register (the linker says "relocation truncated to fit" otherwise).
- **RAM for the audio path (0.5-f146)**: the next step after "-Os for the app too". The audio path's 20 hottest
  functions (mello_audio_render, 23.5 KB with what it inlines, and the delay's and the voices' helpers: tools/build.py
  RAM_AUDIO, 26.6 KB) run from RAMTEXT, now 0x01C00000..0x01C07F00 (crt0's STATUS words stay above it). This compiler
  inlines only within one section (tried: a section attribute on the render left it 8.8 KB and 60-odd calls), so
  dinghy.c compiles as before and build.py renames those functions' sections in dinghy.o, .text.NAME to .ramt.NAME,
  before linking; platform.c copies them at start, and the guard's PC window takes them in. A direct call reaches ±4 MB,
  and RAM and the flash are 4 MB apart, so the 22 small functions both sides call (the 64-bit multiplies,
  main_biquad_step, tone_lp24, delay_read, ...) come first in the flash (app.ld), and the 11 calls into the cold rest
  (apply_pending, parts_step, reverb_out, ...) go through MELLO_FAR, a register. The linker refuses a call that does not
  reach ("relocation truncated to fit"), so none can slip through. fm1-live's realistic mode: 89.6 % and 46.7 % at f145,
  65.5 % and 45.4 % now; in a 2-second profile core 1's flash-cache misses fell from 342 106 to 13 948 and core 2's from
  154 088 to 8 622. What is left on core 1 is the arithmetic itself (the render 36 % of the core, main_biquad_step 8 %).
  Still over Dinghy's 50 %: the product owner's FM-1 says how far that is from f143's 104 %.

## Engineering process decisions

- GitHub repo state is the durable source of truth between chats.
- Read current branch HEAD and project docs before editing.
- Work in small verifiable packages.
- Do not claim completion without exact commit and CI evidence.
- Diagnostic probes may intentionally fail CI, but that state must be clearly documented and removed/disabled before declaring the real feature green.
- Perceptual audio acceptance needs listening criteria in addition to numerical DSP tests.
- Do not implement several approved future work packages at once merely because their product direction is now locked.
