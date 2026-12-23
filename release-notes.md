## New since v6.7.1-21

The fixes from upstream MEGAsync 7.0.1 that work without its move to Qt 6. The version stays 6.7.1 until that move is made here too.

**MEGA SDK 10.23.0 (was 10.21.1)**
- Uploads that are retried or resumed no longer risk ending up with a wrong integrity code, which made the file fail to download later.
- A synced file is no longer moved to the local debris folder when replacing it on the server fails.
- Faster recovery after the network drops.
- Video details are read in a separate process, so a damaged file cannot crash the app.
- Updated curl, FFmpeg, MediaInfo and image libraries, and several crash fixes.

**Fixes**
- Crashes and loading glitches in the cloud file picker, Transfer Manager and the sync issues list.
- A freeze when cancelling a backup while its size is being calculated. The size is also recalculated when you change the folder.
- Sync folders without a `.megaignore` file are no longer treated as invalid, and a new one starts from the default rules.
- Clearing the cache no longer follows links to folders outside it.
- Long texts in some languages are no longer cut off in the quota warning and the settings error page.

**New**
- The download picker shows the Date added and Last modified columns.
