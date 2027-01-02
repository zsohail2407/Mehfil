## Decisions

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

These are the things we've already agreed on, so we don't have to keep going back over them. We add to the list whenever we decide something new.

This document covers:

- the language and tools
- how the backend and frontend work
- the map and Google
- how we split the work
- how the site looks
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

**Admin key.** The admin key is an ADMIN_KEY line in config/keys.txt, next to the Google keys. That file never goes on GitHub. If there is no ADMIN_KEY, nobody can use the admin routes.

### 4. Splitting the work

**Git.** We each have our own branch, zoha and zainab, and merge into main through pull requests. See GIT_WORKFLOW.md.

**Zoha does the frontend.** Zoha does the whole frontend, and Zainab takes more of the backend (skip list and hangouts, category tree, the Google client) so the work stays even. With one person on web/, the look stays the same everywhere and we avoid merge conflicts there. See TASK_ORDER.md.

**Two extra files.** We added payments.bin and chats.bin, which weren't in the proposal. Without them, payments and chat would be gone after a restart. See FILE_FORMATS.md.

### 5. How the site looks

**The designs.** The screen designs are in docs/design/figma and the images we use on the site are in web/assets (see web/assets/README.txt). Everything is built on top of these in HTML and CSS. The images have no text in them.

**The style.** A watercolour sky at the top, a torn paper edge, and a denim blue body underneath. Content sits on cream paper cards. Groups and memories are shown as polaroids with a bit of tape on top, slightly tilted. Lists use dashed lines between rows.

**Fonts.** All from Google Fonts.

- Abril Fatface: headings
- Figtree: everything else (body text, buttons, forms)
- MonteCarlo: small script lines like "one plan needs your vote tonight"
- Reenie Beanie: handwritten polaroid captions

**The logo.** "Mehfil" is made of cut-out paper letters, like a ransom note, built in CSS (no image). Each letter is its own piece with a different font, size, tilt and paper colour: espresso red, dahlia orange and peach, kraft paper, grid paper and navy, taken from the photos and stickers. Playfair Display, Special Elite and Archivo Black are only used for these letters.

**Colours.**

- Navy #112945: text, headings and main buttons
- Blue #245995: links, "You owe" amounts and the slider
- Grey blue #485B70: small text under items
- Line #8795A4: the dashed lines between rows
- Denim #376596: the page background under the images
- Sky #B7D1E8: the top of the page
- Cream #FAF8F3: cards and polaroids
- Light blue #CDE2F4: the selected item and highlights
- Map blue #DFEBF4: the map background, with white roads

**The map style.** The Google map style in Google Cloud uses the same colours: map blue land, white roads, no extra labels or icons. Friends are black dots with their name and travel time, the chosen spot is a bigger blue dot, and the routes are dashed blue lines.

**Classic view first.** The designs have two versions. The classic view has a menu at the top (Home, Chats, Plan, Hangout, Settle up, Memories, Places) and a dropdown to pick the group. The chat view has the group chats on the left, and each section opens as a popup over the chat. We build the classic view first and add the chat view at the end if there's time, since it reuses the same sections.

**Pages.**

- index.html: login and sign up
- dashboard.html: Home (balance across all groups, my groups, start a group, join with a code)
- group.html: Plan, Hangout, Settle up, Memories and Places. The top menu switches between them without loading a new page, and the dropdown picks the group.
- wrapped.html: Mehfil Wrapped as its own page with big cards. The Memories section only shows a small summary of it.
- admin.html: the admin panel, kept simple

**Phones.** On a phone the cards go in one column, and the top menu becomes a row you can scroll sideways.

### 6. Not decided yet

- **Chats page:** the classic menu has a Chats item. For now it can open the group's chat in the Hangout section, until we decide whether to build the chat view.
- **Prayer area and family section:** Google has "good for children", which we can use for family friendly, but nothing for prayer areas. Do we drop the prayer tag, or let people add it to a place themselves?
- **Google Cloud project:** who makes it and adds billing. We only need one and can share the keys.
- **Instructor:** still needs to OK using Google, since the proposal describes our own graph
- **Deadline:** TASK_ORDER.md still says Sunday 20 December
- **Google data to our fields:** Google gives a price level (1 to 4) but not a cost in rupees, and gives place types (cafe, bakery, fine dining and so on) instead of our vibes and categories. We need to agree on how those turn into our avgCost, vibe and category, otherwise the budget filter and spending per category won't work.
- **Routes on the map:** straight lines from each friend to the spot are free and easy. Real road routes need one extra Google call per friend (the travel time request doesn't return the route shape), so they cost more and add work to the map.
- **Storing Google data:** Google's terms limit how long we can keep some place details (place IDs can be kept). The admin refresh helps with this, but it's worth reading the terms before we submit.
