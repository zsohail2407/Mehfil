# How Mehfil is put together

## The parts

From top to bottom:

1. `web/` is the frontend. Every request to the server goes through `js/api.js`, which sends the form fields and adds the login token as an `X-Session` header.
2. `src/server/` receives the request. A route reads the fields, checks that the user is logged in (and in the group, if it's a group route), calls a service, and sends back JSON.
3. `src/services/` is where the features live. Each service builds the data structures it needs when the server starts.
4. `src/algo/` and `src/ds/` are the algorithms and our 15 data structures.
5. `src/storage/` reads and writes the binary files in `data/`.

Each part only uses the parts below it. `src/ds/` doesn't depend on anything else in the project.

## When the server starts

1. Every `.bin` file in `data/` is opened and read into memory. If a file is missing, it's created empty.
2. If it's the first run and there's no data yet, the areas, places and demo users are loaded from `seed/`.
3. Each service builds its structures from that data: the hash tables, BST, AVL tree, city graph, skip lists, Bloom filters, treat rotations and so on. This covers the proposal's "rebuilt from these files at start-up".
4. Chat older than the archive limit is Huffman-compressed into `archive.huf`.
5. The server starts listening on localhost:8080.

## Example: adding an expense

1. The browser sends `POST /api/groups/3/expenses`.
2. The route checks the user is logged in and in group 3, and that the admin hasn't locked the app.
3. The work goes into the request queue (a circular queue), and one worker thread handles requests one at a time, in order.
4. The worker checks the Bloom filter for a possible duplicate, confirming with the hash table if needed. It splits the bill, saves the expense to `expenses.bin`, pushes it onto the user's undo stack, and writes a line to `events.log`.
5. Group 3's version number goes up by one.
6. The browser gets back `{"ok":true,"id":42}`. Everyone else in the group sees the new expense within about a second and a half.

## Live updates

The server keeps a version number for each group in a hash table, and bumps it whenever anything in the group changes. `web/js/live.js` asks `GET /api/groups/:id/updates?since=V` about every 1.5 seconds. If the number has changed, the page reloads whatever it's showing. Chat works a little differently: it asks only for messages after the last one it has.

## Threads

cpp-httplib handles each request on its own thread. To keep that safe, every change goes through the request queue, so only one thing writes at a time, and reads take a lock while they look at the data.

## Money, time and privacy

Money is stored in paisa (Rs 12.50 is 1250) and time in Unix seconds.

Users only give a home area, never their exact location. Budgets are private: the server uses them to filter places but never shows anyone else's. Passwords are stored as a SHA-256 hash of a random salt plus the password.
