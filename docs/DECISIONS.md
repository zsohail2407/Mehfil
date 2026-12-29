## Decisions

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

These are the things we've already agreed on, so we don't have to keep going back over them. We add to the list whenever we decide something new.

This document covers:

- the language and tools
- how the backend and frontend work
- the map and Google
- how we split the work
- what we haven't decided yet

### 1. Language and tools

**Website, not an app.** The backend is C++17 and the frontend is a website. The proposal was approved as a web platform, and a phone browser does the job. Zoha also knows Flutter, but she can make a much better looking site with HTML and CSS than an app.

**Our own data structures.** We write all 15 data structures ourselves. Other built-in C++ things (std::string, file streams, threads) are fine for the rest of the code. The proposal says every structure is written by us, so using something like std::stack for undo would cost us marks.

**cpp-httplib for the server.** It's one header file in third_party/, so nobody has to install anything and we can spend our time on the DSA parts. With OpenSSL linked in, it also makes the HTTPS calls to Google.

**OpenSSL for password hashing.** We're linking OpenSSL for the Google calls anyway, and it already has SHA-256. SHA-256 isn't one of the 15 checklist structures, so using the library costs no marks and saves writing about 120 lines of bit operations from the spec. src/utils/Sha256 just wraps the OpenSSL function so the rest of the code doesn't depend on OpenSSL directly.

**nlohmann/json for reading Google's replies.** It's one header file in third_party/, like httplib.h. Reading Google's JSON by hand in C++ would be the hardest part of the Google client, and JSON parsing isn't a checklist structure either. We still write our own JSON for our replies to the browser, since that part is simple.

**One file per structure or feature.** We kept the bigger layout even though there are a lot of files. It's easier to find things and explain them in the viva, and we're less likely to edit the same file at the same time.

### 2. How the backend and frontend talk

**Polling for live updates.** Every group has a version number that goes up whenever something changes, and each page checks it about every 1.5 seconds. WebSockets would feel more real-time, but they're a lot harder in C++, and polling looks live enough in a demo.

**Form fields in, JSON out.** The browser sends form fields and the server replies with JSON. The only JSON the C++ side has to read is what comes back from Google, and nlohmann/json does that.

**Money and time.** Money is stored in paisa as whole numbers and time as Unix seconds. With no decimals, balances always add up exactly.

**Plain HTML, CSS and JavaScript.** No framework. The site is responsive, so the same pages work on a phone and a laptop (media queries, flexbox, grid).

### 3. The map and Google

**Lahore.** Places and travel times come from Google, and we also keep our own graph of 30 to 40 Lahore areas in seed/ for when Google isn't available.

**Which Google APIs.** Places for restaurants and cafes, Routes for travel times, Geocoding for area coordinates and Maps JavaScript for showing the map.

**Only C++ calls Google.** Apart from drawing the map, the C++ server makes every Google call. All the logic stays in C++, which is what gets marked, and the server key stays hidden. This means both of us need OpenSSL installed.

**Places are saved, not searched live.** Places are fetched from Google once and saved in places.bin, and the admin can refresh them. Searches, the BST and the AVL tree work on the saved places. It's cheaper, faster, and still works without internet.

**Our own graph is the offline fallback.** Travel times come from Google when it works, and get saved so we don't pay twice. If there's no internet or the key fails, Dijkstra runs on our own graph instead. The demo can't break because of Wi-Fi, and the dynamic array, heap and BFS keep their main use. We can also show both side by side in the demo.

**A real map in our own style.** The map is a real Google map with our own colours (a Google Cloud map style), our own HTML/CSS markers and our own coloured routes. Google's logo has to stay on the map, those are their rules. When Google isn't available, we draw a simple SVG map of our areas instead.

**Keys.** The keys live in config/keys.txt, which is in .gitignore.

- Server key: restricted to Places, Geocoding and Routes
- Browser key: restricted to our site and Maps JavaScript
- Map ID: from the map style

See config/README.md.

**Home area only.** Users still only choose a home area, never their exact location, like the proposal says. Travel times are worked out from the centre of their area.

**Google settings in the admin panel.** Google on or off (to force offline mode), and a daily limit on Google calls so we can't run up a bill.

### 4. Splitting the work

**Git.** We each have our own branch, zoha and zainab, and merge into main through pull requests. See GIT_WORKFLOW.md.

**Zoha does the frontend.** Zoha does the whole frontend, and Zainab takes more of the backend (skip list and hangouts, category tree, the Google client) so the work stays even. With one person on web/, the look stays the same everywhere and we avoid merge conflicts there. See TASK_ORDER.md.

**Two extra files.** We added payments.bin and chats.bin, which weren't in the proposal. Without them, payments and chat would be gone after a restart. See FILE_FORMATS.md.

### 5. Not decided yet

- **Page layout:** separate pages, or one page that switches between views?
- **Colours and general look:** this also decides the Google map style
- **Prayer area and family section:** Google has "good for children", which we can use for family friendly, but nothing for prayer areas. Do we drop the prayer tag, or let people add it to a place themselves?
- **Google Cloud project:** who makes it and adds billing. We only need one and can share the keys.
- **Instructor:** still needs to OK using Google, since the proposal describes our own graph
- **Deadline:** TASK_ORDER.md still says Sunday 20 December
- **Google data to our fields:** Google gives a price level (1 to 4) but not a cost in rupees, and gives place types (cafe, bakery, fine dining and so on) instead of our vibes and categories. We need to agree on how those turn into our avgCost, vibe and category, otherwise the budget filter and spending per category won't work.
- **Admin key:** the admin routes ask for an adminKey, but we haven't said where it's kept. One option is an ADMIN_KEY line in config/keys.txt.
- **Routes on the map:** straight lines from each friend to the spot are free and easy. Real road routes need one extra Google call per friend (the travel time request doesn't return the route shape), so they cost more and add work to the map.
- **Storing Google data:** Google's terms limit how long we can keep some place details (place IDs can be kept). The admin refresh helps with this, but it's worth reading the terms before we submit.
