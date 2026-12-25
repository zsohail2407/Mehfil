## Demo plan

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

This document covers:

- how we set up before the demo
- what we show, step by step
- which data structure to mention at each step

We'll practise this before the demo (P4-3).

### 1. Setup

- **Windows:** two browser windows side by side, one normal and one incognito, logged in as different users, so people can watch things update in both at once
- **Data:** clear out data/ (keep the README) and start the server, so the seed data loads fresh and places get imported from Google
- **Address:** http://localhost:8080 in both windows
- **Google:** switched on at the start. We switch it off halfway through to show offline mode.

### 2. Planning

1. Sign up two users from different areas and log in. Accounts and sessions are in a hash table, and passwords are salted and hashed.
2. Create a group, copy the invite code and join from the other window.
3. Both users set a budget, pick a vibe and some tags, and hit suggest. The server gets real travel times from Google (cached in our hash table), picks the spot where the longest trip is shortest, and ranks the results with merge sort. The places themselves were imported from Google into places.bin.
4. Show the styled map: our colours, our markers for each friend and spot, and everyone's route to the chosen place.
5. On the admin page, switch Google off and search again. Now Dijkstra (with our heap) runs on our own Lahore graph, which is stored as an adjacency list in our dynamic array, and the map switches to our SVG version. Compare the times with Google's. Then switch to BFS and show the results can change again, since BFS counts stops while Dijkstra uses minutes.
6. Turn on "somewhere new". The Bloom filter skips places the group has already been to.
7. Both mark free times and show the overlap (merge sort, then merging intervals).
8. Create a poll and vote in one window. The other window updates within a second or two (request queue and polling).

### 3. Paying

9. Add an expense split by item with tax and tip, where someone left early.
10. Add the same expense again to get the duplicate warning (Bloom filter, then hash table).
11. Edit an expense and open its history (linked list, nothing overwritten), then undo the last expense (stack).
12. Settle up to show the fewest payments (heap). Then set up A owes B, B owes C, C owes A, and show it cancel out (DFS).
13. Show the dashboard combining debts across groups (BFS).
14. Record a payment and confirm it from the other window. It goes into the append-only event log.
15. Send six nudges. The sixth one gets refused, because the server enforces the limit.

### 4. Places and memories

16. Type part of a place name to show autocomplete (BST), open the leaderboard and rate a place (AVL tree).
17. Show spending per category (category tree, postorder).
18. Create a hangout, tap "reached home" and show whose treat it is next (circular linked list).
19. Show the memories timeline, balances on an earlier date and Wrapped (skip list).

### 5. Admin and storage

20. On the admin page, change nudges to 2, switch to read-only and try adding an expense to show it's blocked.
21. Show the chat archive and how much smaller the compressed version is (Huffman).
22. Restart the server and show everything is still there (binary files, loaded again at start-up).
