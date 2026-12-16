# seed

This is the starting data. The first time the server runs (when `data/` is empty), it reads these files and saves them into the binary files.

A CSV is just a spreadsheet saved as text: each line is a row, commas separate the columns, and the first line has the column names. It's easiest to edit them in Excel or Google Sheets and then save as CSV.

## areas.csv

The areas of Lahore we use (30 to 40 of them). These are the points on our map.

- `id`: starts at 0, no gaps. The other files refer to areas by this number.
- `name`: the area's name
- `x`, `y`: roughly where it is, on a 0 to 100 grid (x goes west to east, y goes north to south). Only used for drawing the map. Distances come from `area_edges.csv`.

## area_edges.csv

The roads between neighbouring areas.

- `from`, `to`: two area ids that are next to each other. Each pair only needs to be listed once.
- `minutes`: driving time between them, checked on Google Maps

Every area has to be reachable, and no area can have more than 8 neighbours.

## places.csv

Restaurants and cafes (P0-4). About 60 would be good, spread across lots of areas.

- `id`: starts at 0
- `name`
- `areaId`: which area it's in
- `vibe`: 0 for cafe, 1 for fine dining, 2 for casual
- `category`: one of the bottom-level categories, like Coffee, Tea, Fine dining, Casual, Fast food, Ice cream, Bakery
- `priceLevel`: 1 (cheap) to 4 (expensive)
- `avgCost`: about how much one person spends, in rupees. Compared against people's budgets.
- `tags`: any of veg, family, prayer, parking, outdoor, separated by `;`

For example: `0,Some Cafe,18,0,Coffee,2,1200,veg;outdoor`

## demo_users.csv

Accounts for the demo (P4-1), so we don't have to sign everyone up by hand.

- `username`, `password`: the password is plain text here, and it gets hashed when it's loaded
- `homeArea`: area id
- `groupName`: users with the same group name end up in the same group
