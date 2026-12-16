# Demo plan

We'll practise this on Sunday (P4-3). Open two browser windows side by side, one normal and one incognito, logged in as different users, so people can watch things update in both at once.

Before starting, clear out `data/` (keep the README) and start the server, so the seed data loads fresh. Then open http://localhost:8080 in both windows.

1. Sign up two users from different areas and log in. Accounts and sessions are in a hash table, and passwords are salted and hashed.
2. Create a group, copy the invite code, and join from the other window.
3. Both users set a budget, pick a vibe and some tags, and hit suggest. This runs Dijkstra (with our heap) on our Lahore graph, picks the spot where the longest trip is shortest, and ranks results with merge sort.
4. Switch to BFS and show the results can change, since BFS counts stops while Dijkstra uses actual minutes.
5. Show the city map with everyone's routes. The graph is stored as an adjacency list in our dynamic array.
6. Turn on "somewhere new". The Bloom filter skips places the group has already been.
7. Both mark free times and show the overlap (merge sort, then merging intervals).
8. Create a poll and vote in one window. The other window updates within a second or two (request queue plus polling).
9. Add an expense split by item with tax and tip, where someone left early.
10. Add the same expense again to get the duplicate warning (Bloom filter, then hash table).
11. Edit an expense and open its history (linked list, nothing overwritten), then undo the last expense (stack).
12. Settle up to show the fewest payments (heap). Then set up A owes B, B owes C, C owes A, and show it cancel out (DFS).
13. Show the dashboard combining debts across groups (BFS).
14. Record a payment and confirm it from the other window. It goes into the append-only event log.
15. Send six nudges. The sixth gets refused, because the server enforces the limit.
16. Type part of a place name to show autocomplete (BST), open the leaderboard, and rate a place (AVL tree).
17. Show spending per category (category tree, postorder).
18. Create a hangout, tap "reached home", and show whose treat it is next (circular linked list).
19. Show the memories timeline, balances on an earlier date, and Wrapped (skip list).
20. On the admin page, change nudges to 2, switch to read-only, and try adding an expense to show it's blocked.
21. Show the chat archive and how much smaller the compressed version is (Huffman).
22. Restart the server and show everything is still there (binary files, loaded again at start-up).
