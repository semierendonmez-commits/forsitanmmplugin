# forsitan modulare for the 4ms MetaModule

[forsitan modulare](https://github.com/gosub/forsitan-modulare) by Giampaolo
Guiducci, built as a MetaModule plugin. **34 of its 41 modules**, from upstream
**v2.17.0**, built against MetaModule SDK **2.4.0**.

## Install

**Needs MetaModule firmware 2.4.0 or later.** The plugin is built with SDK
2.4.0; update the firmware first if yours is older.

Copy [`forsitan-v2.17.0-fw-2.4.mmplugin`](forsitan-v2.17.0-fw-2.4.mmplugin) to
the `plugins/` folder on the MetaModule's SD card or USB drive, then load it
from the plugin menu. Keep the file name as it is: the firmware's plugin loader
reads the version from it.

If you had an earlier build of this plugin, replace it: this one has 16 more
modules and every update upstream made since 2.13.1.

## Modules

| Module | What it is | Status |
|---|---|---|
| [aether](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/aether.md) | A faulty transmission line: audio to a pulse train on one clock, back through a PLL on another. | **new** |
| [antrum](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/antrum.md) | Erbe-Verb style feedback delay network reverb: coffin to heavens, all of it modulatable. | updated |
| [artifex](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/artifex.md) | Nine stereo effects sharing one feedback loop, with a pattern generator wired into them. | **new** |
| [bulla](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/bulla.md) | Inspired by Hordijk's Blippoo Box: cross-modulating oscillators and runglers, pattern and chaos. | updated |
| [caligo](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/caligo.md) | Greyhole: a long modulated echo inside a nested allpass diffuser, with a patchable loop. | **new** |
| [cartilago](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/cartilago.md) | Gristleizer: LFO into a FET attenuator that never closes, or into a swept filter. | **new** |
| [cumuli](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/cumuli.md) | Accumulator with up and down gates and rates. | unchanged |
| [deinde](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/deinde.md) | Quad cascading addressable attack-hold envelope. | unchanged |
| [dræn](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/draen.md) | Drone synthesizer: two banks of 37 engines, each played from just a fundamental and a level. | updated |
| [gradus](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/gradus.md) | Eight rows of one knob and four moves: step the CV up or down, or jump to plus or minus it. | **new** |
| [guttur](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/guttur.md) | Chaotic resonator drone: a Duffing oscillator through 48 resonant filters (Gutter Synthesis port). | updated |
| [interea](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/interea.md) | Turns one V/oct input into a chord, with selectable quality, voicing and inversion. | unchanged |
| [lustro](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/lustro.md) | Scanned filter: scando's mass-spring string drives the band gains of a 16-band resonant filterbank. | updated |
| [materiae](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/materiae.md) | Percussion from two square waves and the relation between them: logic, feedback, a ringing body. | **new** |
| [MMCCCXCIX](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/mmcccxcix.md) | PT2399 delay chip emulation with feedback send/return loop. | updated |
| [nodi](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/nodi.md) | Continuous-time sequencer: thresholds on X pick one of eight stages. A Discrete Map clone. | **new** |
| [olim](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/olim.md) | Eight-head stereo delay over 150 s of memory, a Time Machine clone with its VCA expander built in. | **new** · worker patch |
| [pavo](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/pavo.md) | Spreads a polyphonic mono signal across the stereo field (Splay UGen). | unchanged |
| [quadrare](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/quadrare.md) | Patchable Walsh-Hadamard codec: sliders and jacks reach inside the transform domain. | updated |
| [radix](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/radix.md) | Chaotic 8-bit source on its own clock: 150 programs picked by three stepped knobs with CV. | **new** |
| [raucus](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/raucus.md) | Big Muff Pi fuzz: four transistor stages, feedback diode clipping, scooped tone stack. | **new** |
| [rete](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/rete.md) | Feedback integrator network: eight leaky nodes in a random mixing matrix, self-oscillating chaos. | updated |
| [rubigo](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/rubigo.md) | Digital percussion voice with a locking random sequencer. A Metal Fetishist clone. | **new** |
| [scando](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/scando.md) | Scanned-synthesis oscillator: a vibrating mass-spring string scanned into an evolving wavetable. | updated |
| [scrupea](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/scrupea.md) | Chaotic bank: 16 oscillators into tuned feedback combs, modulating each other. | **new** |
| [spira](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/spira.md) | Looper of grains: circles loop off the input and spiral in or out, turn by turn. | **new** · worker patch |
| [sylla](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/sylla.md) | Random sample generator and player: ever-new procedural samples from 27 selectable engines, nothing from disk. | updated · worker patch |
| [textor](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/textor.md) | One-knob loop weaver: two seconds of audio, rewoven at every turn (Fieldtone Weaver clone). | updated |
| [tundo](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/tundo.md) | Digital drum voice: six additive oscillators, morphing waves, prime spread, infinite folder. | **new** |
| [ululo](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/ululo.md) | Feedback guitar: six comb strings and a saturating amp in a howling loop. | updated |
| [vespae](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/vespae.md) | Wasp filter: the EDP Wasp / Doepfer A-124 CMOS state-variable filter, LP/BP/HP/notch at once. | updated |
| [vestigia](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/vestigia.md) | Stereo memory effect: a tape loop that recalls, degrades and eventually forgets. | updated |
| [viginti](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/viginti.md) | MS-20 lowpass (KORG35 Rev.2): the diodes clip inside the resonance loop. | **new** |
| [vorax](https://github.com/gosub/forsitan-modulare/blob/v2.17.0/doc/vorax.md) | Feedback drone synthesizer: a self-exciting Karplus-Strong string (Audrey II port). | updated |

**new**: added upstream since the previous port (2.13.1). **updated**: upstream
changed the module since then, and this build has those changes. **worker
patch**: see [Background work](#background-work) below.

The links go to upstream's manual for each module.

## Not included

Seven modules need things the MetaModule does not have, so they are left out
rather than shipped half-working.

| Module | Why |
|---|---|
| alea | Adds a random module to the patch while it runs. The MetaModule's patch engine has no way for a module to do that. |
| limen | A TCP server for controlling Rack from outside. There is no network stack. |
| pellicula | Loads drum kits from a folder you pick in a desktop file dialog. Needs a rewrite onto the SDK's own file browser. |
| vates | Uses the same desktop file dialog for the drum kits folder it shares with pellicula, and allocates inside the audio callback. |
| perge | Allocates memory on the audio thread every time it captures a slice. |
| tabes | Allocates several MB per channel on the audio thread when recording polyphonically. |
| imber | Generates a ~50 MB sample bank. The background-work patch below would run it, but the render is estimated to take tens of seconds on the MetaModule's Cortex-A7, freezing the interface while it runs (an estimate, not measured on hardware). |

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

sylla, olim and spira do heavy work off the audio thread: sylla renders a new
sample, olim and spira allocate their memory buffers (up to 150 s of stereo
audio for olim). Upstream starts that work through one function,
`imber_worker::startDetached`, which spawns a thread. The MetaModule has no
threads, only `AsyncThread`s that belong to a module and run behind the audio.

So [the patch](tools/mmport/overlays/forsitan/overlay.json) gives each of
those three modules a pump, and points its call to `startDetached` at that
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

olim keeps 150 s of stereo audio by default, about 58 MB. Plugins share
roughly 300 MB on the MetaModule, so if you run more than one olim, or olim
next to other memory-hungry modules, set its Memory to 20 s (about 8 MB) or
60 s in the module menu.

Background work runs to completion in one go. Audio keeps playing while it
runs, but the screen can stall until it finishes: when sylla renders a new
sample after GEN, and when olim or spira first set up or resize their memory.
How long that takes on the MetaModule's Cortex-A7 has not been measured yet.

## Status

Every module compiles and links against the SDK's API (`All symbols found`).
**None has yet been tested on hardware.** If something misbehaves on your
MetaModule, please open an issue with the module name and what you saw.

## Credits and licence

The modules are © Giampaolo Guiducci,
[forsitan modulare](https://github.com/gosub/forsitan-modulare), licensed
GPL-3.0-or-later. This port is distributed under the same licence; see
[LICENSE](LICENSE). The complete corresponding source is upstream at the commit
pinned in [`build.sh`](build.sh) plus everything in this repository.
