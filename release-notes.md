## New since v6.7.1-22

Fixes from a code audit of what this fork adds: switching accounts, signing in, and import and export.

**Sessions and switching**
- If MEGA ended your session and you signed in again, the next start of the app came up signed out and nothing synced. It now starts signed in.
- After MEGA ends a session, the sign-in window has the email address filled in, as the README always said.
- While the app closed for a switch, the old account could still write storage figures or sync settings into the account you were switching to.
- Signing in by hand after an automatic sign-in had failed with an error did nothing. It now works, also with two-factor authentication.

**Import and export**
- Passwords with characters outside the Windows code page, such as Cyrillic letters or emoji, were exported as `?`. Exported files are now UTF-8. **If you have such passwords, export again: an older export file may hold wrong ones.**
- UTF-8 files without a byte order mark, the Notepad default, are now read correctly. Files exported by older builds can still be imported.
- Export reports an error when the file could not be written completely.
- Export looks up each password once instead of scanning the whole settings file twice per account.

**Account list**
- **Next account with free space** skips accounts that have no saved session or password instead of stopping at them.
- Signing in to a new account while 500 are saved no longer drops the first one from the list.
- `Alice@example.com` and `alice@example.com` are treated as one account for the stored session and password too.
- Changing the password of an imported account inside the app updates the stored password.
