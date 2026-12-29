## How Mehfil is put together

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

This document covers:

- the parts of the project and how they connect
- how we use Google
- what happens when the server starts
- an example of one request, start to finish
- how live updates work
- threads
- money, time and privacy

### 1. The parts

From top to bottom:

- **web/** is the frontend. Every request to the server goes through js/api.js, which sends the form fields and adds the login token as an X-Session header.
- **src/server/** receives the request. A route reads the fields, checks the user is logged in (and in the group, if it's a group route), calls a service and sends back JSON.
- **src/services/** is where the features live. Each service builds the data structures it needs when the server starts.
- **src/algo/ and src/ds/** are the algorithms and our 15 data structures.
- **src/google/** talks to Google: importing places, and getting travel times with our own graph as the fallback.
- **src/storage/** reads and writes the binary files in data/.

Each part only uses the parts below it. src/ds/ doesn't depend on anything else in the project.

### 2. Google

Only the C++ server talks to Google, through src/google/GoogleClient. It reads the keys from config/keys.txt, makes the HTTPS call (cpp-httplib with OpenSSL), reads Google's reply with nlohmann/json and counts the calls, so the admin's daily limit works.

**PlacesImporter** pulls Lahore cafes and restaurants from the Places API once and saves them in places.bin. One Google search only returns about 20 places, so it searches around the centre of each of our areas and skips places it has already seen. Each place gets matched to its nearest area. It runs on the first start and when the admin presses refresh. After that, search, the BST and the AVL tree all work on the saved places.

**TravelTimes** gives the travel time from each friend's area to each place. It first checks its hash table and travel_cache.bin. If the answer isn't there, it asks the Routes API and saves the result. If Google is switched off, there's no key, the daily limit is reached or there's no internet, it runs Dijkstra on our own Lahore graph instead.

**The fair spot finder** doesn't care where the times came from. It still does the minimax and the merge sort itself. The response says source: google or source: offline, so the frontend can show which one it used.

The browser only uses Google to draw the map. It gets the browser key and map ID from GET /api/maps/config, loads the Maps JavaScript API and draws our own markers and routes on top of the styled map. If that fails, map-offline.js draws an SVG map of our areas from their coordinates.

### 3. When the server starts

1. Every .bin file in data/ is opened and read into memory. If a file is missing, it's created empty.
2. If it's the first run and there's no data yet, the areas and demo users are loaded from seed/, and places are imported from Google (if the keys work).
3. Each service builds its structures from that data: the hash tables, BST, AVL tree, city graph, skip lists, Bloom filters, treat rotations and so on. This is what the proposal means by "rebuilt from these files at start-up".
4. Chat older than the archive limit is Huffman-compressed into archive.huf.
5. The server starts listening on localhost:8080.

### 4. Example: adding an expense

1. The browser sends POST /api/groups/3/expenses.
2. The route checks the user is logged in and in group 3, and that the admin hasn't locked the app.
3. The work goes into the request queue (a circular queue), and one worker thread handles requests one at a time, in order.
4. The worker checks the Bloom filter for a possible duplicate and confirms with the hash table if needed. Then it splits the bill, saves the expense to expenses.bin, pushes it onto the user's undo stack and writes a line to events.log.
5. Group 3's version number goes up by one.
6. The browser gets back {"ok":true,"id":42}. Everyone else in the group sees the new expense within about a second and a half.

### 5. Live updates

The server keeps a version number for each group in a hash table, and bumps it whenever anything in the group changes. web/js/live.js asks GET /api/groups/:id/updates?since=V about every 1.5 seconds. If the number has changed, the page reloads whatever it's showing. Chat works a little differently, it only asks for messages after the last one it has.

### 6. Threads

cpp-httplib handles each request on its own thread. To keep that safe, every change goes through the request queue, so only one thing writes at a time, and reads take a lock while they look at the data.

### 7. Money, time and privacy

- **Money:** stored in paisa, so Rs 12.50 is 1250
- **Time:** stored in Unix seconds
- **Location:** users only give a home area, never their exact location. Travel times are worked out from the centre of the area.
- **Budgets:** private. The server uses them to filter places but never shows anyone else's.
- **Passwords:** stored as a SHA-256 hash of a random salt plus the password (OpenSSL's SHA-256)
- **Google keys:** the server key never leaves the server, and the browser key is restricted to our site in Google Cloud
