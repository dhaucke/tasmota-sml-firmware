![Tasmota SML Firmware](https://raw.githubusercontent.com/dhaucke/tasmota-sml-firmware/main/assets/tasmota-sml-firmware-banner.png)

# Tasmota SML Firmware

**Stock Tasmota, rebuilt fresh from upstream every week, with exactly one thing enabled: the Script feature needed to read a German smart meter (SML/D0) via an IR reading head like Hichi.**

[![Build](https://img.shields.io/github/actions/workflow/status/dhaucke/tasmota-sml-firmware/build.yml?style=flat-square)](https://github.com/dhaucke/tasmota-sml-firmware/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/dhaucke/tasmota-sml-firmware?style=flat-square)](https://github.com/dhaucke/tasmota-sml-firmware/releases/latest)
[![License](https://img.shields.io/github/license/dhaucke/tasmota-sml-firmware?style=flat-square)](https://github.com/dhaucke/tasmota-sml-firmware/blob/main/LICENSE)

**Language:** [Deutsch](#warum-dieses-projekt-existiert) · [English](#why-this-project-exists)

## Warum dieses Projekt existiert

IR-Leseköpfe für Smart Meter (z.B. Hichi) brauchen Tasmotas **Script**-Feature (`USE_SCRIPT`), um das SML/D0-Telegramm des Zählers zu dekodieren — siehe [ha-tasmota-sml](https://github.com/dhaucke/ha-tasmota-sml) für die Home-Assistant-Integration, die die Daten dann liest. Das Problem: `USE_SCRIPT` ist in **keinem** offiziellen, vorgebauten Tasmota-Release aktiviert (bestätigt im Quellcode: Standard ist aus, keine der Firmware-Varianten schaltet es an). In der Praxis kursieren deshalb einzelne, meist irgendwo im Forum verlinkte, oft seit Jahren nicht aktualisierte Firmware-Images — kein Fork, aber auch kein Update-Pfad, und niemand weiß genau, welcher Tasmota-Stand da eigentlich drinsteckt.

Dieses Repo macht daraus ein reproduzierbares Rezept statt eines Blobs:

- **Kein Tasmota-Fork.** Der einzige eigene Inhalt ist [`tasmota/user_config_override.h`](tasmota/user_config_override.h) — eine einzelne Config-Datei, die Tasmotas offiziell unterstützten Override-Mechanismus nutzt und nur `USE_SCRIPT` anschaltet. Kein Byte Tasmota-Quellcode wird verändert.
- **Wöchentlicher Rebuild gegen aktuelles Tasmota.** Eine GitHub Action holt sich bei jedem Lauf den neuesten offiziellen Tasmota-Release, legt die Override-Datei obendrauf und baut neu. Sicherheits-Patches und Bugfixes von Tasmota kommen automatisch mit.
- **1MB-Flash-Ziel.** Gebaut für die `tasmota`-Env (1MB Flash) — bestätigt passend zu Hichi v1 Hardware (`FlashSize:1024` laut `Status 4`).

**Wichtige Einschränkung:** Tasmota erlaubt `USE_RULES` und `USE_SCRIPT` nicht gleichzeitig (`#error "Select either USE_RULES or USE_SCRIPT. They can't both be used at the same time"` — per Compile-Fehler bestätigt, keine reine Platzfrage). Diese Firmware hat deshalb `Rules` deaktiviert; [ha-tasmota-sml](https://github.com/dhaucke/ha-tasmota-sml)s Push-Modus kann darauf also nie greifen und fällt korrekt auf Polling zurück.

### Flashen

1. Aktuelle `.bin` von den [Releases](https://github.com/dhaucke/tasmota-sml-firmware/releases/latest) laden.
2. Erstflash: über den [Tasmota Web Installer](https://tasmota.github.io/install/) oder `esptool` wie bei jedem anderen Tasmota-Gerät.
3. Update eines bereits laufenden Tasmota-Geräts: `OtaUrl` auf die Release-Asset-URL setzen, dann `Upgrade 1`.
4. Danach das SML-Script einrichten — entweder manuell (siehe [ha-tasmota-sml README](https://github.com/dhaucke/ha-tasmota-sml#voraussetzung)) oder automatisch über die Setup-Option "Frisches Hichi-Gerät" in der Home-Assistant-Integration.

**Wichtig:** WLAN-Zugangsdaten sind absichtlich nicht in der Firmware enthalten — die Config-Datei ändert nur Compile-Flags, keine Settings. Bestehende Tasmota-Einstellungen (WLAN, Gerätename, ...) bleiben bei einem OTA-Update erhalten.

**Bekanntes Risiko:** ein Gerät, das noch auf `http://ota.tasmota.com/...` als `OtaUrl` zeigt, verliert bei einem normalen "Firmware-Upgrade"-Klick in der Tasmota-Oberfläche stillschweigend das Script-Feature (weil der offizielle Server ja kein `USE_SCRIPT` hat). `OtaUrl` auf dieses Repo umstellen, um das zu vermeiden.

### Geplant

Ein `update`-Entity in [ha-tasmota-sml](https://github.com/dhaucke/ha-tasmota-sml), das neue Releases hier erkennt, in Home Assistant ganz normal als "Update verfügbar" anzeigt und nach Bestätigung `OtaUrl` + `Upgrade 1` auslöst — ohne manuellen Schritt.

## Why this project exists

IR reading heads for smart meters (e.g. Hichi) need Tasmota's **Script** feature (`USE_SCRIPT`) to decode the meter's SML/D0 telegram — see [ha-tasmota-sml](https://github.com/dhaucke/ha-tasmota-sml) for the Home Assistant integration that reads the resulting data. The problem: `USE_SCRIPT` is off in **every** official, prebuilt Tasmota release (confirmed in source: off by default, no shipped variant turns it on). In practice this means one-off firmware images passed around forum threads — not a fork, but no update path either, and no one's quite sure which Tasmota version is actually inside.

This repo turns that into a reproducible recipe instead of a blob:

- **No Tasmota fork.** The only content of our own is [`tasmota/user_config_override.h`](tasmota/user_config_override.h) — a single config file using Tasmota's officially supported override mechanism, turning on only `USE_SCRIPT`. Not a byte of Tasmota source is touched.
- **Weekly rebuild against current Tasmota.** A GitHub Action pulls the latest official Tasmota release on every run, layers the override file on top, and rebuilds. Tasmota's own security patches and bugfixes come along automatically.
- **1MB flash target.** Built for the `tasmota` env (1MB flash) — confirmed to match Hichi v1 hardware (`FlashSize:1024` via `Status 4`).

**Important limitation:** Tasmota doesn't allow `USE_RULES` and `USE_SCRIPT` at the same time (`#error "Select either USE_RULES or USE_SCRIPT. They can't both be used at the same time"` — confirmed via an actual compile failure, not just a space tradeoff). This firmware has `Rules` disabled as a result; [ha-tasmota-sml](https://github.com/dhaucke/ha-tasmota-sml)'s push mode can therefore never work on it and correctly falls back to polling.

### Flashing

1. Grab the current `.bin` from [Releases](https://github.com/dhaucke/tasmota-sml-firmware/releases/latest).
2. Initial flash: via the [Tasmota Web Installer](https://tasmota.github.io/install/) or `esptool`, same as any Tasmota device.
3. Updating an already-running Tasmota device: set `OtaUrl` to the release asset URL, then run `Upgrade 1`.
4. Afterwards, set up the SML script — either manually (see the [ha-tasmota-sml README](https://github.com/dhaucke/ha-tasmota-sml#requirement)) or automatically via the "Fresh Hichi device" setup option in the Home Assistant integration.

**Important:** Wi-Fi credentials are deliberately not baked into the firmware — the config file only changes compile flags, no settings. Existing Tasmota settings (Wi-Fi, device name, ...) survive an OTA update.

**Known risk:** a device still pointing `OtaUrl` at `http://ota.tasmota.com/...` will silently lose the Script feature on a normal "Firmware Upgrade" click in the Tasmota UI (since the official server has no `USE_SCRIPT` build). Point `OtaUrl` at this repo instead to avoid that.

### Planned

An `update` entity in [ha-tasmota-sml](https://github.com/dhaucke/ha-tasmota-sml) that detects new releases here, shows up in Home Assistant as a normal "Update available", and triggers `OtaUrl` + `Upgrade 1` on confirmation — no manual step needed.
