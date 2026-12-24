# MEGAsyncX

![MEGAsyncX](MEGAsyncX-windows-x64.png)

MEGAsyncX is a personal, non-commercial fork of the MEGA Desktop Application for **Windows x64**.
It keeps the sync engine untouched and changes what the app does around it:

- up to 500 MEGA accounts, one signed in at a time, switched from the tray in one click
- last known storage next to every account, for example `(15.5 GB/20 GB)`
- jump to the next account with free space, or sort the list by free space
- the Files window opens after a switch, with no sync setup dialog in the way
- import and export accounts from a text file
- remove many accounts at once
- one set of app settings for every account: speed limits, proxy, notifications, launch at login
- no upgrade nagging or ads
- no telemetry
- no auto-updater
- no Explorer integration

Details for each are below.

It installs alongside official MEGAsync rather than replacing it. The binary is `MEGAsyncX.exe`, the
settings live in `%LOCALAPPDATA%\Mega Limited\MEGAsyncX`, and the shell pipe is renamed, so neither
app can read or clobber the other's configuration.

The version number follows the upstream MEGAsync release this fork has been checked against,
currently **6.7.1**. See [Upstream base](#upstream-base) for what that includes and what was left
out on purpose.

The upstream MEGA Limited Code Licence still applies. See [LICENCE.md](LICENCE.md), and
[CREDITS.md](CREDITS.md) for third-party libraries.

## What this fork adds

**Multiple accounts, one live session.** Save up to 500 MEGA accounts and switch between them from
the tray menu or Settings → Account. Only one account is ever logged in at a time: switching stores
the current session, pauses its syncs, and restarts the app against the target account. Running two
simultaneous sessions would put the account at risk under MEGA's terms, so the fork does not do it.

Switching happens straight away. Settings → Account has **Ask before switching accounts** if you
want a confirmation before every switch and before adding an account. The switcher refuses
duplicate emails and shows the state in the tray tooltip:

```
MEGAsyncX 6.7.1
you@example.com (3/500)
Up to date
```

The third line is the sync state, not an update check. The tray submenu shows up to ten accounts
from the saved list, with the active account in the middle of that slice. A side that runs out of
accounts gives the spare slots to the other side. **All accounts…** opens the full list. The
active account is ticked and bold. The menu rebuilds as soon as you add, import, or remove accounts,
and it follows the **Most free space first** order when that is on. Double-clicking the tray icon
opens the **Files** window.
Settings → Account has a filter box for finding one email among many.

**Add account** restarts the app signed out, on the sign-in window. **Back to previous account**
there returns you to the account you came from, and **Saved accounts** opens the full list. The tray
menu offers the same while you are signed out.

Each account shows its last known storage use, for example `alice@example.com (15.5 GB/20 GB)`.
The value is whatever the account last reported while it was active, so you can see at a glance
which accounts still have room. Once a value is an hour old it also says how old, for example
`(15.5 GB/20 GB, 3 d ago)`. An account that has never been active shows `(? GB)`.

**Next account with free space** in the tray submenu switches to the next account in the list, in
the order you see it, whose last snapshot has at least 1 GB free, wrapping round at the end. It
skips accounts that cannot be opened because they have no saved session or password. **Copy active
email** puts the active address on the clipboard.

After a switch, the app opens the **Files** window once the account has loaded, so you can start
uploading and see the space left. Turn this off with **Open Files after switching accounts** in
Settings → Account. Accounts reached through the switcher also skip the sync and backup setup
dialog. You can still set up syncs from Settings. If the login fails or you cancel it, neither
happens on the next manual login.

**Settings → Account.** The heading shows how many accounts are saved, for example
`Accounts: 42 of 500`. **Most free space first** sorts the list by the last known free space, with
`(? GB)` accounts at the end, here and in the tray. The list opens scrolled to the active account.
Double-click an account to switch to it, or right-click for **Switch**, **Copy email**,
**Copy password**, and **Remove**. **Copy password** works for imported accounts only, since no
password is stored for the others, and the copy is kept out of the Windows clipboard history.
**Switch** is only available with exactly one inactive account selected. The list refreshes by
itself when accounts are added, imported, or removed from the tray. If you sign in to a new account
while the list is full, nothing is pushed out: the new account is listed only while it is active,
until you remove another one.

**Settings shared by all accounts.** Launch at login, upload and download speed limits, proxy,
notifications, language, and theme have one value for every account, so a new account starts with
the settings you already use. The first start of a build with this feature takes the values from the
account that is active then. Syncs, backups, and default folders stay per account.

**Removing accounts.** In Settings → Account, Ctrl+click or Shift+click selects several accounts
for **Remove**, or press Delete. **Remove all except active** clears the rest of the list. Both ask
once before deleting the stored sessions and passwords. The active account is never removed this
way.

**Import and export.** Settings → Account has **Import from File** and **Export**, and the tray
submenu has **Import from file** next to **Add account…**. The file format is one account per line:

```
alice@example.com:password1
bob@example.com:password2
```

Blank lines and lines starting with `#` are ignored. The password is everything after the first
colon, so colons inside passwords are safe. Spaces at the end of a line are dropped. Files are
written as UTF-8, and files in the older Windows encoding can still be imported. Importing does not
log in to anything: it records the credentials and adds the emails to your list. The first time you switch to an imported account, the
app restarts and signs in with the stored password. Re-importing an email that is already in the
list just updates its password. Import reports how many entries it added, updated, and skipped, and
tells you if the 500 limit stopped it.

Export writes the same format for every account that has a stored password, after a confirmation
dialog. Accounts you added by logging in normally have a session but no stored password, so they
are skipped and the count is reported. Changing the password of an imported account inside the app
updates the stored one too.

> **The import and export files are plain text and are not encrypted.** Anyone who reads an
> exported file gets full access to every account in it. Passwords you import are stored in the
> app's settings under Windows DPAPI, which protects them against other Windows users but not
> against anything running as you. Delete exported files when you are done with them.

**Forget all.** Settings → Account has a **Forget all** button that deletes every stored session
and every stored password except the active account's, behind a confirmation dialog. The emails
stay in the list and ask for a password on the next switch. Nothing is deleted unless you press it.

**Recovering from a dead session.** When MEGA invalidates a session from another device, the app
keeps the email in your list, drops only that one session, and returns you to the login screen with
the address already filled in.

## What this fork removes

**Upgrade nagging.** All of it, at every surface:

- the "You're running out of storage space" panel with Dismiss and Buy more space
- the "Storage almost full" banner in Transfer Manager
- the "Your MEGA account is nearly full" banner in Settings
- the "Your account is almost full — Get Pro" desktop notification
- the upsell plan dialog and the discount campaign state machine
- the timed "Sync your data" notifications for accounts without a sync

The genuinely informational full-storage states are kept, because "uploads are disabled" is a fact
you need rather than an advert.

**Telemetry.** Crash reports are never uploaded and the statistics event handler is a no-op.
Breakpad is disabled in the CI build.

**The auto-updater.** Automatic updates default to off, the update task is inert, and the updater
tool is excluded from the build. Nothing contacts MEGA's update server, so the app never replaces
itself behind your back. Updating means building a new binary yourself.

**Explorer integration.** The context menu extension and the sync overlay icons are forced off and
excluded from the build, so no shell extension DLL is ever loaded into Explorer.

**HTTP server and Stream from MEGA.** The embedded HTTP server and the streaming entry points are
stubbed out.

## Upstream base

MEGAsyncX is based on upstream MEGAsync **6.7.1** (`v6.7.1.0_Win`), which Git records as merged.
Every commit up to **7.0.1** (`v7.0.1.0_Win`) has been checked too, and the fixes that work on Qt 5
are in. 7.0.1 itself is not merged, because it moves the whole app to Qt 6, so the version stays
6.7.1.

Taken from 7.0.1:

- the MEGA SDK 10.23.0, with its fixes for retried and resumed uploads getting a wrong integrity
  code, synced files moved to the local debris when a replacement fails, and slow recovery after a
  network drop, plus updated curl, FFmpeg, MediaInfo and image libraries
- fixes for crashes and races in the cloud file picker, Transfer Manager and the sync issues list
- a fix for the freeze when cancelling a backup while its size is calculated
- sync folders without a `.megaignore` are no longer treated as invalid
- clearing the cache and the folder case check no longer follow links to other folders
- the Date added and Last modified columns in the download picker

Taken from 6.7.x:

- the SDK fixes for crashes in large downloads, synced files disappearing, renames failing with a
  sharing violation, and WebSocket uploads
- fixes for crashes on exit, on quitting with transfers running, when opening Transfer Manager from
  the tray, and from running out of memory in the stalled issues list
- a fix for how fast login saves the session
- sync folders on network shares (`\\server\share`) are no longer rejected as not writable
- replaced files no longer each get their own date folder in the Rubbish Bin
- cancelled folder transfers are no longer reported as failed
- the full `.megaignore` hardening: every path that writes an ignore rule refuses control
  characters, so a shared file or folder name cannot add rules to your sync's ignore list, and a
  refused rule stops the edit instead of half-applying it
- a fix for stalled sync issues that came back after being resolved
- a crash guard for dialogs that fail to load
- a fix for the alerts list mixing up or leaking its cached rows
- readable text in file dialog message boxes in dark mode
- proper escaping of remote file names, a locale fix, and small layout fixes in the backup table,
  link colours and the onboarding summary

<!-- release-notes: left-out start -->
Left out on purpose:

- screenshot capture and sharing: it watches your screenshot folder and uploads from it
- the new change-password flow
- login analytics events (telemetry)
- notification countdown and upsell fixes, for promotions this fork removes
- the shell-extension pipe and upload changes, since Explorer integration is off
- the folder permission fix and launch-at-login changes, which only affect Linux or macOS
- Linux and macOS packaging and platform fixes
- the move to Qt 6 in 7.0.0, with the scaling, tray menu and dialog fixes that depend on it
- the 7.0.x installer, updater and installation folder permission changes, since this fork is a zip
- the 7.0.x hover and quota banner changes in Transfer Manager and the status window
<!-- release-notes: left-out end -->

## Reported version

The app writes a version into its User-Agent. A `reported-version.txt` ships in the repo root and
is copied next to `MEGAsyncX.exe` on every build, so a downloaded build already has it. Edit that
file and restart. A copy in the data directory is used only when the exe folder has no file.

```
6.7.1
```

That makes the app report `6.7.1` and version code `60701`. See
[reported-version.txt](reported-version.txt). This is cosmetic. It changes the string the app
sends, nothing about how it syncs.

## Building

Windows x64 only, with Qt 5.15.2 MSVC 2019 64-bit, MSVC v143, and vcpkg. Full local instructions
from the upstream Windows notes are still in [README.win.md](README.win.md).

There is also a GitHub Actions workflow at `.github/workflows/windows.yml` that produces an
unsigned `MEGAsyncX-windows-x64` artifact. Before the main build it compiles and runs the account
list unit tests in [tests/AccountListLogic](tests/AccountListLogic), which need only Qt. The first run takes around two and a half hours because
vcpkg builds every dependency from source; later runs reuse the cache.

Because the binary is unsigned, SmartScreen will warn on first launch.


---------------------------------------------------------------------------------


# MEGA Desktop Application (Original)

Easy automated syncing and backup between your computers and your MEGA cloud drive.
This repository contains all the development history of the official MEGA Desktop Application.

MEGA Desktop is an installable application that synchronises folders between your computer and
your MEGA Cloud Drive. All files and subfolders will be replicated in both directions.
Changes that you make on your device will also be made on the MEGA Cloud Drive. Similarly,
changes made in your MEGA Cloud Drive (such as renaming, moving and deleting) will also be
made to the synced folders on your device.

[https://mega.io/syncing](https://mega.io/syncing)

# Supported Platforms

The minimum version of Windows required at the moment is Windows 10.
The minimum version of Windows Server required at the moment is Windows Server 2019.
The minimum version of macOS required at the moment is macOS Catalina 10.15. 

We officially support a handful of Linux flavors based on Debian and RedHat, such as:

- Debian
- Ubuntu
- Mint
- Fedora
- CentOS

