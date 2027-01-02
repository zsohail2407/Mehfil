# seed

This is the starting data. The first time the server runs (when `data/` is empty), it reads these files and saves them into the binary files.

A CSV is just a spreadsheet saved as text: each line is a row, commas separate the columns, and the first line has the column names. It's easiest to edit them in Excel or Google Sheets and then save as CSV.

Places don't come from here anymore. They're imported from Google into `places.bin` (see `src/google/PlacesImporter`). What's left here is our own Lahore graph, which we use when Google isn't available, plus the demo accounts.

## areas.csv

The areas of Lahore we use (30 to 40 of them). These are the points of our own graph, and each user picks one as their home area.

- `id`: starts at 0, no gaps. The other files refer to areas by this number.
- `name`: the area's name
- `lat`, `lng`: the centre of the area. You can look these up on Google Maps (right-click a spot and the coordinates show up), or let Google Geocoding fill them in. Travel times to places are worked out from this point, and the offline map uses it to draw the area.

## area_edges.csv

The roads between neighbouring areas, only used in offline mode.

- `from`, `to`: two area ids that are next to each other. Each pair only needs to be listed once.
- `minutes`: driving time between them, checked on Google Maps

Every area has to be reachable, and no area can have more than 8 neighbours.

## demo_users.csv

Accounts for the demo (P4-1), so we don't have to sign everyone up by hand.

- `username`, `password`: the password is plain text here, and it gets hashed when it's loaded
- `homeArea`: area id
- `groupName`: users with the same group name end up in the same group

A user can be on more than one line, once for each group they are in.

## demo_chats.txt

Old messages for the first group, one per line like `date|username|message`, oldest first. Anything older than 30 days gets archived when the server starts, which is how we show Huffman in the demo.

The demo bills, hangouts and payments are in `src/storage/DemoData.h`.
