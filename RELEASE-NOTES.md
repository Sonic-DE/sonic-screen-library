# Sonic Screen Library Release Notes

The building block SonicDE uses to detect your monitors and manage their resolution, layout and scaling.

## Unreleased

- The monitor service no longer crashes when the display server stops, for example when you log out while monitors are changing.
- Monitors can be scaled below 100%: the desktop is drawn larger and shrunk to fit each monitor, which Display settings uses for global scales under 100%.
- Displays that don't report a refresh rate, such as some virtual ones, no longer show it as "nan".
- Programs now learn when your screens are switched off and on, so the mobile shell's rotate button stops using the motion sensor while the screen is off, and `kscreen-doctor --dpms show` prints the screen state instead of waiting forever.
- The monitor service and `kscreen-doctor` now keep their messages in SonicDE's usual log files; `kscreen-doctor` still shows its warnings in the terminal. The separate monitor setup log and its `KSCREEN_LOGGING` switch are gone, and `kscreen-doctor --log` writes its comment to the usual log.

## 6.8.2 (2026-11-10)

- Behind the scenes: the monitor setup log is now kept to at most 2 MiB.

## 6.8.0 (2026-10-20)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.5 (2026-09-12)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.4 (2026-08-03)

- Behind the scenes: shared code formatting settings.

## 6.7.3 (2026-07-14)

- Behind the scenes: improved code formatting and developer tooling.

## 6.7.2 (2026-06-23)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.1 (2026-06-23)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.0 (2026-06-11)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.6.5 (2026-05-12)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.6.4 (2026-04-07)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.6.3 (2026-03-17)

- Behind the scenes: community links in the project description and a developer tooling build fix.

## 6.6.2 (2026-03-14)

- Streamlined for SonicDE's X11 desktop: the Wayland dependency has been removed.
- Behind the scenes: documentation update.
