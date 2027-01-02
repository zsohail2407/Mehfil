## Binary files

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

This document covers:

- the header every binary file starts with
- what's inside each file
- why we added two files that weren't in the proposal
- what we don't save

Everything gets saved in data/. Zainab is doing the storage code (ZA-5), and Zoha does the part that loads areas and imports places.

### 1. The header

Every .bin file starts with the same 16 bytes:

- **Bytes 0 to 3:** the letters MHFL
- **Bytes 4 to 7:** the version number (1 for now)
- **Bytes 8 to 11:** how many records there are
- **Bytes 12 to 15:** how big one record is, in bytes

Since every record in a file is the same size, record n always starts at 16 + n * record size. That's what lets us jump straight to a record, and it's why we don't need a separate index file (except for photos).

When a file is opened, the code checks the MHFL, the version and the record size. If someone changed a struct and the size doesn't match anymore, it should refuse to load instead of reading garbage. The fix is to delete the old files in data/.

Records are plain structs written straight to the file. Text goes in fixed-size char arrays instead of std::string, so every record is the same size.

### 2. The files

**users.bin**

- One record: id, username, salt, password hash, home area

**groups.bin**

- One record: id, name, invite code, number of members, member ids (up to 20)
- Changed in place when someone joins or leaves

**areas.bin**

- One record: id, name, latitude and longitude of the area's centre, up to 8 neighbouring areas with travel minutes
- Comes from seed/
- Used for the offline graph, the offline map, and as the starting point for each friend's Google travel times

**places.bin**

- One record: id, Google place id, name, latitude, longitude, nearest area, vibe, category, price level, average cost, tags, Google rating, our rating total, number of our ratings
- Filled by the Google import. Our ratings are updated in place.

**travel_cache.bin**

- One record: from area, place id, minutes, when we asked Google
- Saves Google's travel times so we don't pay for the same question twice. Old entries get asked again.

**hangouts.bin**

- One record: id, group, place, date, who came, whose treat it was, total spent

**expenses.bin**

- One record: id, group, hangout, who paid, amount, description, category, time, id of the previous version, version number, deleted flag, and each person's share
- Nothing in this file gets overwritten. Editing adds a new record pointing back at the old one, and undo adds a version marked as deleted.

**payments.bin** (we added this one)

- One record: id, from, to, group (-1 if it's across groups), amount, time, confirmed

**chats.bin** (we added this one too)

- One record: id, group, hangout, user, time, text
- Old messages get moved to archive.huf

**config.bin**

- Just one record with all the admin settings, including Google on or off, the daily Google call limit and how many days travel times stay cached
- Created with the defaults if it's missing
- The Google keys are not in here. They're in config/keys.txt, which isn't in git.

Two files work differently:

**events.log** is a text file with one line per action, and lines only ever get added to the end. Each line looks like time|TYPE|userId|groupId|details. The types are EXPENSE_ADD, EXPENSE_EDIT, EXPENSE_UNDO, PAYMENT_ADD, PAYMENT_CONFIRM, CHECKIN, NUDGE, GROUP_JOIN, RATING, HANGOUT_ADD, ARCHIVE and CONFIG_CHANGE.

**archive.huf** is a series of blocks. Each block has a kind (chat or expense), a group id, a length and the Huffman-compressed bytes. The compressed part starts with how often each of the 256 byte values appears, so the tree can be rebuilt when we read it back (ZA-13).

If we get to the photo gallery, **photos.bin** holds the raw photo bytes one after another, and **photos.idx** holds a header plus one record per photo: photo id, hangout, user, where it starts, how big it is, and when it was added.

### 3. Why we added payments.bin and chats.bin

The proposal has payment confirmations and chat as features, but no file for either, so they'd be lost every time the server restarts. Both use the same format as the other files. Worth mentioning if it comes up in the viva.

### 4. What we don't save

Sessions, budgets, free times, polls, wishlist votes and nudge times only live in memory. They're short-term planning things, so losing them on a restart is fine for the demo. The nudge limit could be rebuilt from the NUDGE lines in events.log if we want it to survive a restart.
