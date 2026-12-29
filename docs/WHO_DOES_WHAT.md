## Who does what

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

This is the short version of TASK_ORDER.md, so we can quickly see what each of us is doing. The task IDs match TASK_ORDER.md, which has the full details, files and what each task needs first.

This document covers:

- what we do together
- Zoha's tasks
- Zainab's tasks
- what each of us is waiting on from the other

### 1. Together

- **P0-1:** download httplib.h and json.hpp (Zoha does it, both check it)
- **P0-2:** make sure the project builds on both laptops
- **P0-3:** go through API.md and FILE_FORMATS.md, then leave them alone
- **P0-6:** install OpenSSL, set up the Google Cloud project and keys
- **P0-7:** ask our instructor to OK using Google
- **P4-2:** all tests pass
- **P4-3:** practise the demo on a laptop and a phone, with Google on and off
- **P4-5:** photo gallery, only if everything else is done (Zainab backend, Zoha screen)
- **P4-6:** fill in the complexity of our own structures and revise them for the viva

### 2. Zoha

Zoha does the whole frontend, plus the planning, places and Google side of the backend.

**Setup**

- P0-4: our own Lahore area graph (areas and travel minutes)
- P0-5: colours, fonts, page layout and the Google map style
- P0-8: how Google's price levels and place types turn into our budget, vibe and category

**Data structures (7)**

- ZO-1: dynamic array
- ZO-2: heap
- ZO-3: merge sort
- ZO-4: graph with BFS and Dijkstra
- ZO-5: Bloom filter
- ZO-7: BST and AVL tree

**Backend**

- ZO-11: importing places from Google
- ZO-12: travel times from Google, with Dijkstra on our own graph as the fallback
- ZO-7: places (search, leaderboard, ratings, loading areas)
- ZO-8: the fair spot finder
- ZO-9: when is everyone free
- ZO-10: polls, wishlist and spin the wheel

**Frontend**

- FE-1: theme, responsive CSS, api.js and live.js
- FE-2: login, sign up and the dashboard
- FE-3: group page and the Plan tab
- FE-4: the styled Google map
- FE-5: rest of the Plan tab (polls, wishlist, spin, search, leaderboard)
- FE-6: Expenses tab
- FE-7: Settle tab
- FE-8: Chat tab
- FE-9: Memories tab and the Wrapped page
- FE-10: Admin page
- FE-11: offline SVG map
- P4-4: frontend cleanup (empty screens, errors, phone layout)

### 3. Zainab

Zainab does the main backend: storage, the server, accounts, money, chat, memories and the Google client.

**Setup**

- P0-9: where the admin key is kept

**Data structures (8)**

- ZA-1: hash table
- ZA-2: stack
- ZA-3: circular queue
- ZA-4: linked list and circular linked list
- ZA-11: DFS (for debt cycles)
- ZA-13: Huffman coding
- ZA-16: skip list
- ZA-17: category tree

**Backend**

- ZA-5: binary files, the event log and loading everything at start-up
- ZA-6: server core
- ZA-18: Google client (HTTPS calls, reading Google's replies, daily call limit)
- ZA-7: login and sessions
- ZA-8: groups and invite codes
- ZA-9: expenses (splitting, versions, undo, duplicate warning)
- ZA-10: live updates and the request queue
- ZA-11: settle-up, cross-group debts and payments
- ZA-12: nudge limit
- ZA-14: chat and the archive
- ZA-15: admin panel and Google settings
- ZA-16: hangouts, check-in, treat turn, timeline and Wrapped stats
- ZA-17: spending per category
- P4-1: restart check and demo users

### 4. What we're waiting on from each other

**Zainab needs from Zoha**

- Dynamic array (ZO-1): her storage code and most other things store lists in it
- Heap (ZO-2): for settle-up and building the Huffman tree
- Graph (ZO-4): her DFS goes in the same file, and cross-group debts use the BFS
- Bloom filter (ZO-5): for the duplicate expense warning

**Zoha needs from Zainab**

- Hash table (ZA-1): for place tags and the travel time cache
- Storage (ZA-5): the places import saves through it
- Server core (ZA-6): every route runs on it
- Google client (ZA-18): the places import and travel times call Google through it
- Her endpoints: the Expenses, Settle, Chat, Memories and Admin screens show her data. Zoha can build these with fake data first and connect them once Zainab's part is merged.

So on day one, Zoha starts with the dynamic array and heap, and Zainab starts with the hash table, storage, server core and Google client.
