## Version now follows upstream

MEGAsyncX is now numbered after the upstream MEGAsync release it has been checked against: 6.7.1. The app now reports 6.7.1 (version code 60701).

## New since v6.6.2-19, from upstream 6.7.x

- Fixed a crash when quitting with transfers running.
- Fixed a crash when opening Transfer Manager from the tray.
- Fixed an out-of-memory crash in the stalled issues list.
- Fixed a crash when a dialog fails to load.
- Completed the `.megaignore` hardening: every path that writes an ignore rule now refuses control characters, and a refused rule stops the edit instead of half-applying it.
- Fixed stalled sync issues that came back after being resolved.
- Sync folders on network shares (`\\server\share`) are no longer rejected as not writable.
- Replaced files no longer each get their own date folder in the Rubbish Bin.
- Cancelled folder transfers are no longer reported as failed.
- Fixed the alerts list mixing up or leaking its cached rows.
- Text in file dialog message boxes is readable in dark mode.
- Fixed a locale issue, plus small layout fixes in the backup table, link colours and the onboarding summary.
