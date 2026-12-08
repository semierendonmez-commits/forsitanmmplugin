# forsitan modulare for the 4ms MetaModule

[forsitan modulare](https://github.com/gosub/forsitan-modulare) by Giampaolo
Guiducci, built as a MetaModule plugin. **39 of its 41 modules**, from upstream
**v2.17.4**, built against MetaModule SDK **2.4.0**.

## Install

**Needs MetaModule firmware 2.4.0 or later.** The plugin is built with SDK
2.4.0; update the firmware first if yours is older.

Copy [`forsitan-v2.17.4-fw-2.4.mmplugin`](forsitan-v2.17.4-fw-2.4.mmplugin) to
the `plugins/` folder on the MetaModule's SD card or USB drive, then load it
from the plugin menu. Keep the file name as it is: the firmware's plugin loader
reads the version from it.

If you had an earlier build of this plugin, replace it: this one adds five
modules (the drum samplers pellicula and vates, and imber, perge and tabes) and
every update upstream made since 2.17.0.

## Modules

| Module | What it is | Status |
|---|---|---|
| [aether](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/aether.md) | A faulty transmission line: audio to a pulse train on one clock, back through a PLL on another. | unchanged |
| [antrum](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/antrum.md) | Erbe-Verb style feedback delay network reverb: coffin to heavens, all of it modulatable. | unchanged |
| [artifex](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/artifex.md) | Nine stereo effects sharing one feedback loop, with a pattern generator wired into them. | unchanged |
| [bulla](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/bulla.md) | Inspired by Hordijk's Blippoo Box: cross-modulating oscillators and runglers, pattern and chaos. | unchanged |
| [caligo](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/caligo.md) | Greyhole: a long modulated echo inside a nested allpass diffuser, with a patchable loop. | unchanged |
| [cartilago](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/cartilago.md) | Gristleizer: LFO into a FET attenuator that never closes, or into a swept filter. | unchanged |
| [cumuli](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/cumuli.md) | Accumulator with up and down gates and rates. | unchanged |
| [deinde](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/deinde.md) | Quad cascading addressable attack-hold envelope. | unchanged |
| [dræn](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/draen.md) | Drone synthesizer: two banks of 37 engines, each played from just a fundamental and a level. | unchanged |
| [gradus](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/gradus.md) | Eight rows of one knob and four moves: step the CV up or down, or jump to plus or minus it. | unchanged |
| [guttur](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/guttur.md) | Chaotic resonator drone: a Duffing oscillator through 48 resonant filters (Gutter Synthesis port). | unchanged |
| [imber](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/imber.md) | Generative rain: eight players on a 2D field where position is routing, over a self-generated bank. | **new** · worker patch |
| [interea](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/interea.md) | Turns one V/oct input into a chord, with selectable quality, voicing and inversion. | unchanged |
| [lustro](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/lustro.md) | Scanned filter: scando's mass-spring string drives the band gains of a 16-band resonant filterbank. | updated |
| [materiae](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/materiae.md) | Percussion from two square waves and the relation between them: logic, feedback, a ringing body. | unchanged |
| [MMCCCXCIX](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/mmcccxcix.md) | PT2399 delay chip emulation with feedback send/return loop. | updated |
| [nodi](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/nodi.md) | Continuous-time sequencer: thresholds on X pick one of eight stages. A Discrete Map clone. | unchanged |
| [olim](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/olim.md) | Eight-head stereo delay over 150 s of memory, a Time Machine clone with its VCA expander built in. | unchanged · worker patch |
| [pavo](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/pavo.md) | Spreads a polyphonic mono signal across the stereo field (Splay UGen). | updated |
| [pellicula](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/pellicula.md) | Exploded 8-voice drum sampler: every voice's sample, pitch, decay and level on its own knob and CV. | **new** · worker patch |
| [perge](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/perge.md) | Stereo dynamic sampler and multi-effect: gated repeats, freeze, glitch (AC noises CONTINUA homage). | **new** · memory patch |
| [quadrare](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/quadrare.md) | Patchable Walsh-Hadamard codec: sliders and jacks reach inside the transform domain. | unchanged |
| [radix](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/radix.md) | Chaotic 8-bit source on its own clock: 150 programs picked by three stepped knobs with CV. | unchanged |
| [raucus](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/raucus.md) | Big Muff Pi fuzz: four transistor stages, feedback diode clipping, scooped tone stack. | unchanged |
| [rete](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/rete.md) | Feedback integrator network: eight leaky nodes in a random mixing matrix, self-oscillating chaos. | unchanged |
| [rubigo](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/rubigo.md) | Digital percussion voice with a locking random sequencer. A Metal Fetishist clone. | unchanged |
| [scando](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/scando.md) | Scanned-synthesis oscillator: a vibrating mass-spring string scanned into an evolving wavetable. | unchanged |
| [scrupea](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/scrupea.md) | Chaotic bank: 16 oscillators into tuned feedback combs, modulating each other. | unchanged |
| [spira](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/spira.md) | Looper of grains: circles loop off the input and spiral in or out, turn by turn. | unchanged · worker patch |
| [sylla](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/sylla.md) | Random sample generator and player: ever-new procedural samples from 27 selectable engines, nothing from disk. | unchanged · worker patch |
| [tabes](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/tabes.md) | Disintegration looper: a tape loop that degrades a little more on every pass, with overdub. | **new** · memory patch |
| [textor](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/textor.md) | One-knob loop weaver: two seconds of audio, rewoven at every turn (Fieldtone Weaver clone). | unchanged |
| [tundo](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/tundo.md) | Digital drum voice: six additive oscillators, morphing waves, prime spread, infinite folder. | unchanged |
| [ululo](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/ululo.md) | Feedback guitar: six comb strings and a saturating amp in a howling loop. | updated |
| [vates](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/vates.md) | Stereo sample player with generated banks: modulate the sample choice and the rhythm falls out. | **new** · worker patch |
| [vespae](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/vespae.md) | Wasp filter: the EDP Wasp / Doepfer A-124 CMOS state-variable filter, LP/BP/HP/notch at once. | unchanged |
| [vestigia](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/vestigia.md) | Stereo memory effect: a tape loop that recalls, degrades and eventually forgets. | unchanged |
| [viginti](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/viginti.md) | MS-20 lowpass (KORG35 Rev.2): the diodes clip inside the resonance loop. | unchanged |
| [vorax](https://github.com/gosub/forsitan-modulare/blob/v2.17.4/doc/vorax.md) | Feedback drone synthesizer: a self-exciting Karplus-Strong string (Audrey II port). | unchanged |

**new**: ported for the first time in this build. **updated**: upstream changed
the module since the previous port (2.17.0), and this build has those changes.
**worker patch** and **memory patch**: see [Background work](#background-work)
and [Memory and waiting](#memory-and-waiting) below.

The links go to upstream's manual for each module.

## Not included

Two modules need things the MetaModule does not have, so they are left out
rather than shipped half-working.

| Module | Why |
|---|---|
| alea | Adds a random module to the patch while it runs. The MetaModule's patch engine has no way for a module to do that. |
| limen | A TCP server for controlling Rack from outside. There is no network stack. |

## Drum kits for pellicula and vates

pellicula and vates play kits from a **kits folder** on the SD card or USB
drive: a folder whose subfolders are the kits, each holding up to 64 `.wav`
files, played in filename order. vates also has its six generated banks and
needs no files at all.

1. Copy your kits to the card, e.g. `kits/808/`, `kits/breaks/`.
2. In either module's menu, choose **Set kits folder…** and pick `kits` in the
   MetaModule's file browser.
3. pellicula: choose the kit under **Kit**. vates: the kits follow its
   generated banks; turn BANK to reach them (**Rescan kits** after adding
   files).

The folder is shared by every pellicula and vates in the patch, as upstream
does, and it is also saved in the patch, so a patch finds its kits again after
a restart even if the settings file cannot be written.

## How the port works

Everything here is produced from the unmodified upstream source by
[`tools/mmport`](tools/mmport), a porting tool that scans a VCV Rack plugin,
leaves out modules that cannot run on the MetaModule, converts the SVG panels
to the 240 px PNGs the hardware uses, applies a small set of patches, and
builds. Nothing is edited by hand.

To rebuild the plugin yourself:

```bash
./build.sh
```

It fetches upstream and the SDK at the exact commits this build used. Every
file inside the result is byte-identical to the plugin checked in here; only
the archive's timestamps differ. It needs `git`, `python3`, `cmake`,
`ninja` and an SVG rasterizer (`brew install librsvg`). The ARM toolchain
(`arm-none-eabi-gcc` 12.3) is downloaded on first run if it is not on `PATH`.

### Background work

sylla, olim, spira, imber, vates and pellicula do heavy work off the audio
thread: sylla renders a new sample, imber its whole ~53 MB sample bank, vates
its six generated banks, olim and spira allocate their memory buffers (up to
150 s of stereo audio for olim), and vates and pellicula read drum kits from
the card. Upstream starts that work through one function,
`imber_worker::startDetached`, which spawns a thread. The MetaModule has no
threads, only `AsyncThread`s that belong to a module and run behind the audio.

So [the patch](tools/mmport/overlays/forsitan/overlay.json) gives each of
those modules a pump, and points its call to `startDetached` at that
pump. The pump queues the job in a small fixed table without touching the heap
and runs it on the module's own `AsyncThread`
([`mm_worker.hh`](tools/mmport/overlays/forsitan/mm_worker.hh)). The rest of
each module is upstream's code as it stands, including the fixes upstream has
made to sylla since 2.13.1.

One detail matters more than it looks. This toolchain's C++ library is
single-threaded, so `std::shared_ptr` reference counts are not atomic, and
every upstream job holds a `shared_ptr` to its state. The worker therefore only
runs a job; the module that started it destroys it, on its own audio thread, at
the start of its next `process()`. A module deleted mid-job leaves the job to
the worker, which is then the only thread holding it. Under ThreadSanitizer,
a host stress test with three modules on three threads, starting jobs and being
deleted while jobs are queued and running, found no data race and destroyed
every job exactly once. That test checks the queue's bookkeeping; the
reference-count rule itself rests on the design above, since the host's own
`shared_ptr` is atomic and cannot show the problem.

pellicula loaded its kits on its own `std::thread`; on the MetaModule a kit
load is a pump job too. The menu or the patch only posts the kit's name
([`mm_kits.hh`](tools/mmport/overlays/forsitan/mm_kits.hh)); `process()`
starts the job and takes the finished kit, so every reference count of a load
is touched on the audio thread alone, and a job holds no pointer to its module.
vates wrapped each finished bank or kit in a new object on the audio thread;
the job now does that itself, so `process()` only swaps a pointer. Both pick
the kits folder in the SDK's file browser instead of a desktop dialog, and the
plugin-wide kits-folder setting gets a real lock: `std::mutex` does not exist
on this toolchain.

The patches are small regex edits applied to upstream at build time, not
copies of upstream files. If upstream changes the code they apply to, the
build stops and says which patch no longer fits, instead of quietly compiling
old code.

### SDK gaps worked around

- `rack::event::*` is declared at global scope in the SDK rather than inside
  `namespace rack`, which breaks the three-position switch several new modules
  use. A namespace alias puts it back.
- `dsp::MinBlepGenerator<16, 16, float>` has no specialisation in the SDK;
  dræn's band-limited oscillators need it. It is supplied from the SDK's own
  table.
- Panels are rarely a whole number of pixels wide at 240 px tall, which leaves
  a half-transparent column at the edge. That column is filled in so no faint
  line shows down the side of a panel.

### Memory and waiting

Two modules allocated memory on the audio thread while playing; their memory
is now reserved once, when the module starts (in the same one-time setup
upstream already uses for its main buffers):

- **perge** made a new buffer for every captured slice. It now keeps a pool of
  ten 2 s stereo buffers (about 7.7 MB at 48 kHz), enough for its three slots
  and seven dropped slices still sounding. If all ten are still sounding, a new
  capture is skipped rather than allocated.
- **tabes** grew a 30 s tape and a pristine copy per channel whenever a
  polyphonic recording arrived, up to 16 channels (~180 MB). On the MetaModule
  it is **stereo**: both channels are reserved up front, about 23 MB at 48 kHz.
  A polyphonic input with more channels records its first two.

The big ones: olim keeps 150 s of stereo audio by default, about 58 MB, and
imber's sample bank is about 53 MB. Plugins share
roughly 300 MB on the MetaModule, so if you run more than one olim, or olim
next to other memory-hungry modules, set its Memory to 20 s (about 8 MB) or
60 s in the module menu.

Background work runs to completion in one go. Audio keeps playing while it
runs, but the screen can stall until it finishes: when sylla renders a new
sample after GEN, when olim or spira first set up or resize their memory, when
vates generates its banks or loads a kit, when pellicula loads a kit, and
above all when imber renders its bank (when it starts and on each new bank).
imber's render takes 0.5 s on a desktop CPU, so expect roughly 8 to 12 s on
the MetaModule's Cortex-A7; that is an estimate, not a measurement.

## Status

Every module compiles and links against the SDK's API (`All symbols found`).
The MetaModule code paths of the five newly ported modules were also run on a
desktop, built with `METAMODULE` defined against a stand-in for the SDK's
`AsyncThread`, under AddressSanitizer and UBSan: upstream's own smoke tests for
tabes (49 checks), perge (11), vates (132 + 15 invariants) and imber, and a new
test for pellicula's kit loading (a kit requested while audio runs, a switch
mid-load, 40 modules deleted mid-load, the folder restored from a patch). All
pass with no sanitizer report; see [`tools/hosttest`](tools/hosttest).
**None has yet been tested on hardware.** If something misbehaves on your
MetaModule, please open an issue with the module name and what you saw.

## Credits and licence

The modules are © Giampaolo Guiducci,
[forsitan modulare](https://github.com/gosub/forsitan-modulare), licensed
GPL-3.0-or-later. This port is distributed under the same licence; see
[LICENSE](LICENSE). The complete corresponding source is upstream at the commit
pinned in [`build.sh`](build.sh) plus everything in this repository.
