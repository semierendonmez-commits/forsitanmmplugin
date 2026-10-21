"""
Overlay'ler — elle port edilmis kaynak dosyalari.

Bazi moduller MetaModule'de calisamaz cunku ustkaynak kod platformun
saglamadigi bir seye dayanir (std::thread, ses is parcaciginda heap...).
Bunlarin bir kismi kucuk, mekanik degisikliklerle kurtarilabilir.

Bir overlay, ustkaynak .cpp'sinin `#ifdef METAMODULE` bloklariyla duzeltilmis
kopyasidir. mmport bir eklentiyi tanidiginda ilgili dosyayi ustkaynagin
yerine derler ve o modulu elenenler listesinden geri alir.

Dizin duzeni:

    overlays/<plugin-slug>/overlay.json
    overlays/<plugin-slug>/<dosya>.cpp

overlay.json:

    {
      "plugin": "forsitan",
      "files": {
        "sylla.cpp": {
          "enables": ["sylla"],
          "why": "std::thread -> MetaModule::AsyncThread"
        }
      }
    }

Overlay'ler ustkaynak agacina dokunmaz; derleme sirasinda port projesinin
src/ dizinine kopyalanirlar. Dogru cozum bu yamalarin ustkaynaga girmesidir;
o zaman overlay gereksiz kalir ve silinebilir.

Tam dosya kopyalari bayatlar: ustkaynak bir modulu duzeltince kopya eski
kodu derlemeye devam eder ve bunu kimse fark etmez (sylla'da oldu). Bu
yuzden tercih edilen bicim "patches": ustkaynak dosyasini yerinde, kucuk ve
dar bir regex ile degistirir. Desen eslesmezse port YUKSEK SESLE durur;
sessizce eski davranisa dusmez.

    "add":     {"src/imber/mm_worker.hh": "mm_worker.hh"}
                 -> sahnelenmis agaca yeni dosya koyar
    "patches": [{"file": "src/sylla.cpp", "find": "<regex>",
                 "replace": "<metin, \\g<0> eslesmeyi geri koyar>",
                 "count": 1, "why": "..."}]
    "rescue":  {"sylla": "neden artik calisiyor"}
                 -> analizin eledigi, ama yamalarla cozulen modulu geri alir.
                    Yalnizca elle incelenmis moduller icin.
"""

from __future__ import annotations

import json
import re
import shutil
from dataclasses import dataclass
from pathlib import Path

OVERLAY_DIR = Path(__file__).parent / "overlays"


@dataclass
class OverlayFile:
    path: Path            # overlay .cpp'nin diskteki yeri
    enables: list         # bu dosyanin kurtardigi modul slug'lari
    why: str


def load(slug: str) -> dict:
    """Bir eklenti slug'i icin overlay dosyalarini dondurur: {slug: OverlayFile}."""
    meta_path = OVERLAY_DIR / slug / "overlay.json"
    if not meta_path.exists():
        return {}, []
    try:
        meta = json.loads(meta_path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return {}, []

    out, shadows = {}, []
    for name, spec in (meta.get("files") or {}).items():
        src = OVERLAY_DIR / slug / name
        if not src.exists():
            continue
        of = OverlayFile(path=src,
                         enables=list(spec.get("enables") or []),
                         why=spec.get("why", ""))
        for module_slug in of.enables:
            out[module_slug] = of
        # "shadows": modul kurtarmaz, yalnizca ustkaynaktaki ayni adli dosyayi
        # golgeler. Basliklar icin: proje src/ include yolunda once geldigi
        # icin ustkaynak surumunun yerine bu derlenir.
        if spec.get("shadows"):
            shadows.append(of)
    return out, shadows


def _meta(plugin_slug: str) -> dict:
    meta_path = OVERLAY_DIR / plugin_slug / "overlay.json"
    if not plugin_slug or not meta_path.exists():
        return {}
    try:
        return json.loads(meta_path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        raise RuntimeError(f"overlay.json for {plugin_slug} is unreadable: {exc}")


def excluded(plugin_slug: str) -> dict:
    """overlay.json'daki "exclude" listesi: {slug: gerekce}.

    Statik analizin goremeyecegi sebeplerle port disi kalan moduller icin.
    Ornek: ustkaynak deposu bir kutuphaneyi vendor'lamamis, dolayisiyla
    modul derlenir ama linklenemez.
    """
    meta_path = OVERLAY_DIR / plugin_slug / "overlay.json"
    if not meta_path.exists():
        return {}
    try:
        return dict(json.loads(meta_path.read_text(encoding="utf-8")).get("exclude") or {})
    except (OSError, ValueError):
        return {}


def apply(plugin_slug: str, keep: list, drop: list, log=print) -> tuple[list, list]:
    """
    Elenen modullerden overlay'i olanlari geri alir.

    Dondurulen (keep, drop) listeleri guncellenmistir; kurtarilan modulun
    ModuleInfo.overlay alani overlay dosyasina isaret eder, boylece CMake
    ustkaynak .cpp yerine onu derler.
    """
    manual = excluded(plugin_slug)
    if manual:
        still = []
        for module in keep:
            reason = manual.get(module.slug)
            if reason:
                drop.append((module, [f"manual: {reason}"]))
                log(f"overlay: {module.slug} excluded — {reason}")
            else:
                still.append(module)
        keep = still

    rescues = dict(_meta(plugin_slug).get("rescue") or {})
    if rescues:
        still = []
        for module, reasons in drop:
            why = rescues.get(module.slug)
            if why:
                keep.append(module)
                log(f"overlay: {module.slug} rescued by patches ({why})")
            else:
                still.append((module, reasons))
        drop = still

    overlays, _shadows = load(plugin_slug)
    if not overlays:
        return keep, drop

    still_dropped, rescued = [], []
    for module, reasons in drop:
        of = overlays.get(module.slug)
        if of is None:
            still_dropped.append((module, reasons))
            continue
        module.overlay = of.path
        rescued.append((module, of))
        keep.append(module)

    for module, of in rescued:
        log(f"overlay: {module.slug} rescued by a hand-ported source"
            + (f" ({of.why})" if of.why else ""))

    return keep, still_dropped


def stage(out_dir: Path, keep: list, plugin_slug: str = "",
          upstream_root: Path | None = None, log=print) -> Path | None:
    """Kullanilan overlay dosyalarini port projesinin src/ dizinine kopyalar."""
    dest_dir = out_dir / "src"
    dest_dir.mkdir(parents=True, exist_ok=True)

    for module in keep:
        overlay = getattr(module, "overlay", None)
        if overlay:
            shutil.copy2(overlay, dest_dir / overlay.name)

    shadows = load(plugin_slug)[1] if plugin_slug else []

    # Baslik golgeleme -I sirasiyla yapilamaz: C++ `#include "x.hpp"` icin once
    # dahil eden dosyanin KENDI dizinine bakar, o da ustkaynak src/'dir. Bu
    # yuzden ustkaynak agacinin bir kopyasini projeye alip golge dosyalari
    # uzerine yaziyoruz ve derlemeyi o kopyaya yoneltiyoruz.
    # Ustkaynak agacina yine dokunulmuyor.
    staged = out_dir / "upstream-src"
    if staged.exists():
        shutil.rmtree(staged)
    staged.mkdir(parents=True)
    for item in upstream_root.iterdir():
        if item.name in (".git", "build", "dist"):
            continue
        (shutil.copytree if item.is_dir() else shutil.copy2)(item, staged / item.name)

    for of in shadows:
        shutil.copy2(of.path, staged / "src" / of.path.name)
        log(f"overlay: {of.path.name} shadows the upstream copy"
            + (f" ({of.why})" if of.why else ""))

    meta = _meta(plugin_slug)

    for rel, name in (meta.get("add") or {}).items():
        src = OVERLAY_DIR / plugin_slug / name
        if not src.exists():
            raise RuntimeError(f"overlay add: {src} does not exist")
        dest = staged / rel
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(src, dest)
        log(f"overlay: added {rel}")

    for patch in meta.get("patches") or []:
        target = staged / patch["file"]
        if not target.exists():
            raise RuntimeError(
                f"overlay patch: {patch['file']} is not in upstream any more.\n"
                f"  The patch was: {patch.get('why', '')}\n"
                f"  Upstream has changed; review the overlay before porting.")
        text = target.read_text(encoding="utf-8", errors="replace")
        new, n = re.subn(patch["find"], patch["replace"], text,
                         flags=re.MULTILINE)
        want = int(patch.get("count", 1))
        if n != want:
            raise RuntimeError(
                f"overlay patch on {patch['file']} matched {n} time(s), expected {want}.\n"
                f"  pattern: {patch['find']}\n"
                f"  why:     {patch.get('why', '')}\n"
                f"  Upstream has changed; review the overlay before porting.")
        target.write_text(new, encoding="utf-8")
        log(f"overlay: patched {patch['file']}"
            + (f" ({patch['why']})" if patch.get("why") else ""))

    return staged
