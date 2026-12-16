# Binary files

Everything gets saved in `data/`. Zainab is doing the storage code (ZA-5), and Zoha does the part that loads areas and places.

## The header

Every `.bin` file starts with the same 16 bytes:

| Bytes | What |
|---|---|
| 0 to 3 | the letters `MHFL` |
| 4 to 7 | version number (1 for now) |
| 8 to 11 | how many records there are |
| 12 to 15 | how big one record is in bytes |

Since every record in a file is the same size, record n always starts at `16 + n * record size`. That's what lets us jump straight to a record, and it's why we don't need a separate index file (except for photos).

When a file is opened, the code checks the `MHFL`, the version and the record size. If someone changed a struct and the size doesn't match anymore, it should refuse to load instead of reading garbage. The fix is to delete the old files in `data/`.

Records are plain structs written straight to the file. Text goes in fixed-size `char` arrays instead of `std::string`, so every record is the same size.

## The files

| File | What's in a record |
|---|---|
| `users.bin` | id, username, salt, password hash, home area |
| `groups.bin` | id, name, invite code, number of members, member ids (up to 20). Changed in place when someone joins or leaves. |
| `areas.bin` | id, name, x and y position for the map, up to 8 neighbouring areas with travel minutes. Comes from `seed/`. |
| `places.bin` | id, name, area, vibe, category, price level, average cost, tags, rating total, number of ratings. Ratings are updated in place. |
| `hangouts.bin` | id, group, place, date, who came, whose treat it was, total spent |
| `expenses.bin` | id, group, hangout, who paid, amount, description, category, time, id of the previous version, version number, deleted flag, and each person's share. Nothing in this file gets overwritten. Editing adds a new record pointing back at the old one, and undo adds a version marked as deleted. |
| `payments.bin` | id, from, to, group (-1 if it's across groups), amount, time, confirmed. We added this one. |
| `chats.bin` | id, group, hangout, user, time, text. We added this one too. Old messages get moved to `archive.huf`. |
| `config.bin` | just one record with all the admin settings. Created with the defaults if it's missing. |

Two files are different:

`events.log` is a text file with one line per action, and lines only ever get added to the end. Each line looks like `time|TYPE|userId|groupId|details`. The types are EXPENSE_ADD, EXPENSE_EDIT, EXPENSE_UNDO, PAYMENT_ADD, PAYMENT_CONFIRM, CHECKIN, NUDGE, GROUP_JOIN, RATING and HANGOUT_ADD.

`archive.huf` is a series of blocks. Each block has a kind (chat or expense), a group id, a length, and the Huffman-compressed bytes. The compressed part starts with the frequency of each of the 256 byte values, so the tree can be rebuilt when reading it back (ZA-13).

If we get to the photo gallery, `photos.bin` holds the raw photo bytes one after another, and `photos.idx` holds a header plus one record per photo: photo id, hangout, user, where it starts, how big it is, and when it was added.

## Why we added payments.bin and chats.bin

The proposal has payment confirmations and chat as features but no file for either, so they'd be lost every time the server restarts. Both use the same format as the other files. Worth mentioning if it comes up in the viva.

## Not saved

Sessions, budgets, free times, polls, wishlist votes and nudge times only live in memory. They're short-term planning stuff, so losing them on a restart is fine for the demo. The nudge limit could be rebuilt from the NUDGE lines in `events.log` if we want it to survive a restart.
