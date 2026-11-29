## Version now follows upstream

MEGAsyncX is now numbered after the upstream MEGAsync release it has been checked against: 6.7.1. The app now reports 6.7.1 (version code 60701).

New since v6.6.2-19, from upstream 6.7.x:
- Fixed a crash when quitting with transfers running.
- Fixed a crash when opening Transfer Manager from the tray.
- Fixed an out-of-memory crash in the stalled issues list.
- Sync folders on network shares (`\\server\share`) are no longer rejected as not writable.
- Replaced files no longer each get their own date folder in the Rubbish Bin.
- Cancelled folder transfers are no longer reported as failed.

Screenshot sharing, the new change-password flow and the other 6.7.x changes were left out on purpose. The README's Upstream base section lists them.
