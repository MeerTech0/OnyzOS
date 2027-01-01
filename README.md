<div align="center">

<img src="branding/logo/onyz-os-icon.svg" width="140" alt="Onyz OS logo" />

# Onyz OS

**A fast, beautiful Linux desktop for your PC — built on Debian, powered by KDE.**

[![Latest release](https://img.shields.io/github/v/release/MeerTech0/Onyz-OS?label=release)](https://github.com/MeerTech0/Onyz-OS/releases/latest)
[![License](https://img.shields.io/badge/license-GPL--3.0-green.svg)](LICENSE)
[![Downloads](https://img.shields.io/github/downloads/MeerTech0/Onyz-OS/total?label=downloads)](https://github.com/MeerTech0/Onyz-OS/releases)

</div>

Onyz OS is a complete desktop operating system you can run live from a USB
stick or install to your PC. It boots fast, stays light, and comes with a full
suite of apps — no account, no telemetry, no ads.

## Download

Grab the latest ISO from [Releases](https://github.com/MeerTech0/Onyz-OS/releases/latest)
(`onyz-1.0.0-amd64.iso`), write it to a USB stick with
[Rufus](https://rufus.ie) or [Ventoy](https://www.ventoy.net), and boot from it.
Secure Boot is supported through Debian's signed shim.

Verify your download:

```bash
sha256sum -c onyz-1.0.0-amd64.iso.sha256
```

## What's inside

- **KDE Plasma desktop**, tuned for speed and calm — a dock, a living top
  panel, glass effects and themes you can make your own.
- **Full app suite** — Files, Mail, Messages, Music, Videos, Office, PDF
  reader, Games, Notes, Backup, Pictures and more, all installed and ready.
- **Live + installable** — try everything from USB, then install to disk with
  the graphical installer. Your data stays yours.
- **Light on memory** — with Memory Saver on, an idle desktop sips around
  15 MB of private RAM (see `docs/memory.md`).
- **Private by design** — no telemetry, no ads, no accounts. Updates come
  through your package sources when the Onyz repository goes live.
- **Built on Debian trixie** with signed Secure Boot and hybrid BIOS/UEFI boot.

## Build it yourself

The ISO is built with Docker — you need Docker and about 30 GB of free disk:

```bash
./build-iso.sh            # full build -> out/onyz-<version>-amd64.iso
ONYZ_ALL=1 ./build-iso.sh # same, explicit
```

To reuse the published patched-Debian rebuilds instead of compiling them
(fast), set `ONYZ_REBUILDS_FROM=https://deb.wildos.io` — that's the cache
upstream Wild OS publishes; GitHub Actions uses it too
(`.github/workflows/build-iso.yml`).

## Credits and license

Onyz OS is based on [Wild OS](https://github.com/wildorigins/wildos) by
wildorigins, rebranded and rebuilt by **MeerTech0 (Onyz Studio)**. Wild OS is
free software under the **GPL-3.0** license — see [LICENSE](LICENSE) and
[branding/CREDITS.md](branding/CREDITS.md) for upstream credits. This release
is distributed under the same GPL-3.0 terms.

Debian, KDE, LibreOffice and all other upstream projects belong to their
respective owners and are used under their licenses.

## Issues

Found a bug or have an idea?
[Open an issue](https://github.com/MeerTech0/Onyz-OS/issues/new/choose).
