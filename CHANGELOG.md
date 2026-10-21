# Changelog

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
