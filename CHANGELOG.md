# Changelog

## 2.17.0 — 2026-10-21 (second build)

### Fixed
- Background jobs (sylla, olim, spira) could leak or be freed twice: the
  toolchain's `shared_ptr` reference counts are not atomic, and the worker
  dropped its reference while the audio thread dropped its own. Jobs are now
  destroyed by the module that started them, on its audio thread.
- `plugin-mm.json` named upstream's author as the port's maintainer, which
  would send problems with this build to him. It now names this port's
  maintainer; upstream is credited in the description.
- The plugin file is now named `forsitan-v2.17.0-fw-2.4.mmplugin`, as the
  MetaModule's plugin loader expects, and states the firmware it needs.

## 2.17.0 — 2026-10-21

Rebuilt from upstream forsitan modulare v2.17.0 against MetaModule SDK 2.4.0.

### Added
- 15 modules new upstream since the previous port: aether, artifex, caligo,
  cartilago, gradus, materiae, nodi, olim, radix, raucus, rubigo, scrupea,
  spira, tundo, viginti.

### Changed
- Every module carries upstream's changes since 2.13.1. Fifteen of the
  previously ported modules changed upstream: antrum, bulla, dræn, guttur,
  lustro, MMCCCXCIX, quadrare, rete, scando, sylla, textor, ululo, vespae,
  vestigia, vorax.
- sylla's background renderer is now a patch on upstream's shared worker
  instead of a hand-maintained copy of sylla.cpp. The copy had fallen six
  upstream fixes behind; the patch keeps them all.
- Panel PNGs no longer have a half-transparent column at the right edge.

### Not included
- vates is new upstream but not ported: it needs a desktop file dialog.
- alea, imber, limen, pellicula, perge and tabes remain out, for the reasons
  in the README.

## 2.13.1

First port: 18 modules from upstream v2.13.1 (sylla added later as a
hand-ported copy).
