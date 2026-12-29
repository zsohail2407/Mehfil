# Task order

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086). Due Sunday 20 December 2026.

We each work on our own branch (`zoha` and `zainab`) and merge into `main`. See [docs/GIT_WORKFLOW.md](docs/GIT_WORKFLOW.md).

All the code files are empty to start with. The tables below say which files go with which task, so it's clear whose file is whose. It helps to put `// OWNER: name  TASK: id` at the top of a file when you start it.

Task ids: ZO = Zoha's backend, FE = frontend (also Zoha), ZA = Zainab, P = both of us. Tick a box once that task is merged into `main`.

## Who does what

Zoha is doing the whole frontend, plus the planning, places and Google side of the backend. Since the frontend is a lot of work by itself (around 8 screens, the styled Google map, and connecting everything to the server), Zainab takes more of the backend.

Zoha's data structures (7): dynamic array, merge sort, heap, BST, AVL tree, BFS and Dijkstra, Bloom filter.

Zainab's data structures (8): stack, circular queue, linked lists, category tree traversal, hash table, DFS, Huffman coding, skip list.

Zoha's backend: importing places from Google, travel times (Google with our own graph as the offline fallback), places (search, leaderboard, ratings), the fair spot finder with its filters, "somewhere new", free time, polls, wishlist, spin the wheel.

Zainab's backend: binary files and the event log, the server core, the HTTPS client for Google, login, groups, live updates and the request queue, expenses (splitting, undo, history, duplicates), settle-up (cycles, cross-group), nudges, chat and the Huffman archive, the admin panel and lock mode, hangouts (check-in, treat turn, timeline, past balances, Wrapped), and category totals.

A few things we agreed on:

- Once we've gone through [docs/API.md](docs/API.md) together (P0-3), we don't change it without telling each other. It's how the frontend and backend talk.
- Zoha doesn't have to wait for an endpoint to be finished. She can build a screen with fake data shaped like the API.md response and swap in the real call later.
- If one of us is stuck waiting on the other, we agree on the function names first and code against those.
- Every data structure gets a small test in `tests/` before someone builds a feature on it.
- All logic stays in C++. JavaScript only shows things and sends clicks to the server. Google is only ever called from the C++ server (except for drawing the map itself).

## What has to come first

A lot of things depend on a few early tasks, so these go first:

- Zoha: ZO-1 (dynamic array) and ZO-2 (heap). Zainab needs the heap for settle-up and Huffman, and Dijkstra needs it too.
- Zainab: ZA-1 (hash table), ZA-5 (storage), ZA-6 (server core) and ZA-18 (Google client). Every endpoint needs the first three, and the places import and travel times need the Google client.
- Both: P0-6 (OpenSSL and Google keys) and P0-7 (instructor's OK). Nothing that talks to Google works without the keys, and there's no point building it if the instructor says no.

## Phase 0: setup (together)

| | Task | Who | Needs | Files |
|---|---|---|---|---|
| [ ] P0-1 | Download `httplib.h` and `json.hpp` into `third_party/` and commit them (see `third_party/README.md`) | Zoha | | `third_party/` |
| [ ] P0-2 | Make sure the empty project builds for both of us | Both | P0-1, P0-6 | `CMakeLists.txt`, `build.bat` |
| [ ] P0-3 | Go through API.md and the fields in FILE_FORMATS.md together, change what we want, then leave them alone | Both | | `docs/API.md`, `src/models/` |
| [ ] P0-4 | Make our Lahore area graph for offline mode (30 to 40 areas, travel minutes between neighbouring areas). The area coordinates can come from Google Geocoding. See `seed/README.md`. | Zoha | | `seed/areas.csv`, `seed/area_edges.csv` |
| [ ] P0-5 | Pick the colours, fonts and page layout, and make the map style in Google Cloud to match. Write it in DECISIONS.md. | Zoha | P0-6 | `docs/DECISIONS.md` |
| [ ] P0-6 | Install OpenSSL on both laptops. Set up a Google Cloud project with billing, turn on Places, Geocoding, Routes and Maps JavaScript, make the server key, browser key and map ID, and put them in `config/keys.txt`. See `config/README.md`. | Both (one Google project, shared keys) | | `config/` |
| [ ] P0-7 | Ask our instructor to OK using Google, since the proposal describes our own graph. Do this before building anything Google-related. | Both | | |
| [ ] P0-8 | Agree how Google's data turns into ours: price level (1 to 4) into a rupee avgCost for budgets, Google place types into our vibe and category, and what we do about the prayer tag. Write it in DECISIONS.md. | Zoha (Zainab gives input) | | `docs/DECISIONS.md` |
| [ ] P0-9 | Decide where the admin key is kept (for example an `ADMIN_KEY` line in `config/keys.txt`) and write it in DECISIONS.md and `config/README.md` | Zainab | | `docs/DECISIONS.md`, `config/README.md` |

## Phase 1: data structures and basics

Zoha

| | Task | Needs | Files | Test |
|---|---|---|---|---|
| [ ] ZO-1 | Dynamic array: grows by doubling, copying works, index checks | | `src/ds/DynamicArray.h` | `tests/test_linear.cpp` |
| [ ] ZO-2 | Heap: array-based, works as min or max | ZO-1 | `src/ds/Heap.h` | `tests/test_sort_heap.cpp` |
| [ ] ZO-3 | Merge sort | ZO-1 | `src/ds/MergeSort.h` | `tests/test_sort_heap.cpp` |
| [ ] ZO-4 | Graph: adjacency list, BFS, Dijkstra using our heap (used in offline mode) | ZO-1, ZO-2 | `src/ds/Graph.h`, `Graph.cpp` | `tests/test_graph.cpp` |
| [ ] ZO-5 | Bloom filter | | `src/ds/BloomFilter.*` | `tests/test_hashing.cpp` |
| [ ] FE-1 | Base of the frontend: theme, responsive CSS for phone and laptop, `api.js` for talking to the server, `live.js` for checking for updates, small popup messages | P0-5 | `web/css/style.css`, `web/js/api.js`, `web/js/live.js` | try on phone and laptop |

Zainab

| | Task | Needs | Files | Test |
|---|---|---|---|---|
| [ ] ZA-1 | Hash table with chaining, grows when it gets full | | `src/ds/HashTable.h` | `tests/test_hashing.cpp` |
| [ ] ZA-2 | Stack | | `src/ds/Stack.h` | `tests/test_linear.cpp` |
| [ ] ZA-3 | Circular queue | | `src/ds/CircularQueue.h` | `tests/test_linear.cpp` |
| [ ] ZA-4 | Linked list and circular linked list | | `src/ds/LinkedList.h`, `CircularLinkedList.h` | `tests/test_linear.cpp` |
| [ ] ZA-5 | Storage: binary files with the MHFL header, the event log, loading everything at start-up, `main.cpp` | ZO-1, P0-3 | `src/storage/*`, `src/main.cpp` | save, restart, check it's still there |
| [ ] ZA-6 | Server core: start the server, serve `web/`, write JSON, login check helpers, string and time helpers, lock mode check, `App.h` | P0-2 | `src/server/Server.*`, `src/server/routes/RouteHelpers.*`, `src/utils/*`, `src/services/App.h`, `Result.h` | open localhost:8080 |
| [ ] ZA-18 | Google client: read `config/keys.txt`, make HTTPS calls to Google, read the JSON that comes back with nlohmann/json, count calls per day for the admin limit, and report "offline" if there's no internet or no key | ZA-6, P0-6 | `src/google/GoogleClient.*` | `tests/test_google.cpp` (one real call, one with no key) |

## Phase 2: first features

Zoha

| | Task | Needs | Files |
|---|---|---|---|
| [ ] ZO-11 | Places import: pull Lahore cafes and restaurants from the Places API (searching around each area's centre, since one search only returns about 20 places, and skipping repeats), keep name, location, Google rating, price level and tags (veg, outdoor, parking, good for kids), turn price level and place type into avgCost, vibe and category as agreed in P0-8, match each place to its nearest area, save to `places.bin`. Run on first start and from the admin page. | ZA-5, ZA-18, P0-8 | `src/google/PlacesImporter.*` |
| [ ] ZO-12 | Travel times: ask the Routes API for each friend's travel time to each candidate place, keep answers in a hash table and `travel_cache.bin` so we don't pay twice. If Google isn't available, use Dijkstra on our own graph instead. | ZO-4, ZA-1, ZA-18 | `src/google/TravelTimes.*`, `src/models/TravelCacheEntry.h` |
| [ ] ZO-7 | Places: BST search with autocomplete, AVL leaderboard, ratings, tags, building the offline city graph, loading areas from `seed/`, place routes | ZO-1, ZO-4, ZA-1, ZA-5, ZO-11 | `src/ds/BST.*`, `src/ds/AVLTree.*`, `src/services/PlaceService.*`, `src/storage/Seeder.*`, `src/server/routes/PlaceRoutes.cpp` |
| [ ] ZO-8 | Fair spot finder: shortest longest-trip using the travel times from ZO-12, vibe, budget and tag filters, "somewhere new" with the Bloom filter, ranking with merge sort, private budgets, plan routes. Tells the frontend whether the times came from Google or from our graph. | ZO-3, ZO-5, ZO-7, ZO-12 | `src/algo/FairSpotFinder.*`, `src/services/PlanningService.*`, `src/server/routes/PlanRoutes.cpp` |
| [ ] ZO-9 | When is everyone free: sort, merge intervals, find the overlap | ZO-3 | `src/algo/FreeTimeFinder.*` |
| [ ] FE-2 | Login, sign up, and the dashboard (my groups, create a group, join with a code) | FE-1 | `web/index.html`, `web/dashboard.html`, `web/js/auth.js`, `web/js/dashboard.js` |
| [ ] FE-3 | Group page (header, invite code, tabs, live refresh) and the Plan tab (budget, filters, suggestions, free time) | FE-1, ZO-8 | `web/group.html`, `web/js/group.js`, `web/js/plan.js` |
| [ ] FE-4 | Styled Google map: our map style, our own HTML/CSS markers for friends and spots, coloured routes from each friend to the chosen spot (straight lines, unless we decide to pay for real road routes, see DECISIONS.md). Gets the browser key and map ID from `/api/maps/config`. | FE-3, ZO-8, P0-5 | `web/js/map.js`, `src/server/routes/MapRoutes.cpp` |

Zainab

| | Task | Needs | Files |
|---|---|---|---|
| [ ] ZA-7 | Login: SHA-256 with salt (OpenSSL's SHA-256, wrapped in `src/utils/Sha256`), sign up, log in, log out, sessions in a hash table, list of areas | ZA-1, ZA-5, ZA-6 | `src/utils/Sha256.*`, `src/services/AuthService.*`, `src/server/routes/AuthRoutes.cpp` |
| [ ] ZA-8 | Groups: create, invite codes, join, leave, limits from the config | ZA-7 | `src/services/GroupService.*`, `src/server/routes/GroupRoutes.cpp` |
| [ ] ZA-9 | Expenses: splitting by item (with tax and tip) or equally among whoever was there, editing as a new version (linked list), undo within the time limit (stack), duplicate warning (Bloom filter then hash table) | ZA-2, ZA-4, ZO-5, ZA-8 | `src/algo/BillSplitter.*`, `src/services/ExpenseService.*`, `src/server/routes/ExpenseRoutes.cpp` |
| [ ] ZA-10 | Live updates: a version number per group and the `/updates` route, plus the request queue worker (circular queue) | ZA-3, ZA-6 | `src/services/UpdateTracker.*`, `src/services/RequestQueue.*` |

At the end of phase 2 we merge both branches into `main` and check that two browsers can sign up, join the same group, get suggestions on the map, and see each other's expenses show up.

## Phase 3: everything else

Zoha

| | Task | Needs | Files |
|---|---|---|---|
| [ ] ZO-10 | Polls for place and time, the wishlist (heap), spin the wheel | ZO-2, ZO-8, ZA-10 | `src/services/PlanningService.*`, `src/server/routes/PlanRoutes.cpp` |
| [ ] FE-5 | Rest of the Plan tab: polls, wishlist, spin the wheel, place search, leaderboard, rating | FE-3, ZO-7, ZO-10 | `web/js/plan.js` |
| [ ] FE-6 | Expenses tab: equal or item split, who was there, tax and tip, duplicate warning, edit and history, undo, spending per category | FE-3, ZA-9, ZA-17 | `web/js/expenses.js` |
| [ ] FE-7 | Settle tab: balances, fewest payments, marking paid and confirming, nudges. Also the cross-group summary on the dashboard | FE-3, ZA-11, ZA-12 | `web/js/settle.js`, `web/js/dashboard.js` |
| [ ] FE-8 | Chat tab: messages, sending, viewing the archive | FE-3, ZA-14 | `web/js/chat.js` |
| [ ] FE-9 | Memories tab and the Wrapped page: new hangout, reached home, treat turn, timeline, balances on a date, yearly stats | FE-3, ZA-16 | `web/js/memories.js`, `web/wrapped.html`, `web/js/wrapped.js` |
| [ ] FE-10 | Admin page: settings, lock mode, archive button, "refresh places from Google" button, Google on/off switch, how many Google calls were made today | FE-1, ZA-15 | `web/admin.html`, `web/js/admin.js` |

Zainab

| | Task | Needs | Files |
|---|---|---|---|
| [ ] ZA-11 | Settle-up: balances, fewest payments with the heap, cancelling debt cycles with DFS, combining debts across groups with BFS, recording and confirming payments | ZO-2, ZO-4, ZA-9 | `src/algo/SettleUp.*`, `src/algo/DebtGraph.*`, `src/ds/Graph.cpp` (DFS part), `src/services/SettlementService.*`, `src/server/routes/SettleRoutes.cpp` |
| [ ] ZA-12 | Nudges, limited to X per Y hours on the server | ZA-11, ZA-15 | `src/services/SettlementService.*` |
| [ ] ZA-13 | Huffman coding and `archive.huf` | ZO-2 | `src/ds/Huffman.*`, `src/storage/Archive.*` |
| [ ] ZA-14 | Chat: sending, receiving, archiving old messages | ZA-10, ZA-13 | `src/services/ChatService.*`, `src/server/routes/ChatRoutes.cpp` |
| [ ] ZA-15 | Admin: `config.bin`, GET and PUT `/admin/config`, lock modes, the Google settings (on/off, daily call limit), the refresh-places route, checking the admin key | ZA-5, ZA-6, ZO-11, P0-9 | `src/services/AdminService.*`, `src/server/routes/AdminRoutes.cpp` |
| [ ] ZA-16 | Skip list, and hangouts: creating them, reached home, treat turn (circular linked list), timeline, balances on a past date, Wrapped stats | ZA-4, ZA-11 | `src/ds/SkipList.h`, `src/services/HangoutService.*`, `src/server/routes/HangoutRoutes.cpp` |
| [ ] ZA-17 | Category tree (Food, Cafe, Dessert and so on) and spending per category with postorder | ZO-1, ZA-9 | `src/ds/CategoryTree.*`, `src/server/routes/ExpenseRoutes.cpp` |

## Phase 4: putting it together

| | Task | Who |
|---|---|---|
| [ ] P4-1 | Restart the server and check everything comes back. Add the demo users (in `src/storage/Seeder`, after Zoha's area-loading part from ZO-7 is merged, since it's the same file). | Zainab |
| [ ] P4-2 | All tests pass | Both |
| [ ] P4-3 | Go through [docs/DEMO_SCRIPT.md](docs/DEMO_SCRIPT.md) twice, on a laptop and on a phone, once with Google on and once with it switched off | Both |
| [ ] P4-4 | Frontend cleanup: empty screens, loading, error messages, phone layout | Zoha |
| [ ] FE-11 | Offline map: when Google isn't available, draw a simple SVG map of our areas from their coordinates, in our own style | Zoha |
| [ ] P4-5 | Only if everything else is done: the photo gallery | Zainab (backend), Zoha (screen) |
| [ ] P4-6 | Fill in the complexity column in DATA_STRUCTURES.md and revise our own structures for the viva | Each of us |

## If we're running out of time

We drop things in this order: the photo gallery, then spin the wheel and the wishlist, then the offline SVG map (offline mode still works, just without a map), then making Wrapped look nice, then map animations, then the past-balances screen (the skip list and its route stay).

The 15 data structures, the binary files, the nudge limit and the admin panel are all marked, so none of those get dropped. The offline fallback in ZO-12 stays too, so the demo can't fail because of the internet.
