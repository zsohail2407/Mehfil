# Where each data structure is used

These are the 15 structures from the checklist, what each one does in Mehfil, and who's writing it. We'll fill in the complexity column as we go (P4-6). It'll help for the viva.

| # | Structure | File | Who | What it's for in Mehfil | Complexity |
|---|---|---|---|---|---|
| 1 | Dynamic array | `src/ds/DynamicArray.h` | Zoha | Storing the city map as an adjacency list, and the items on a bill. Used pretty much everywhere we need a list. | |
| 2 | Stack | `src/ds/Stack.h` | Zainab | Undoing your last expense within 5 minutes | |
| 3 | Circular queue | `src/ds/CircularQueue.h` | Zainab | Request queue, so votes, expenses and chat get handled one at a time, in order | |
| 4 | Merge sort | `src/ds/MergeSort.h` | Zoha | Ranking suggested spots by fairness, and sorting free times before merging them | |
| 5 | Heap | `src/ds/Heap.h` | Zoha | Settle-up (biggest debtor paired with biggest creditor), Dijkstra, the wishlist, and building the Huffman tree | |
| 6 | Linked list | `src/ds/LinkedList.h`, `CircularLinkedList.h` | Zainab | Version history of each expense, and whose turn it is to treat (circular) | |
| 7 | Tree traversal | `src/ds/CategoryTree.*` | Zainab | Spending per category (Food, Cafe, Dessert...), added up with postorder | |
| 8 | BST | `src/ds/BST.*` | Zoha | Searching places by name, with autocomplete | |
| 9 | AVL tree | `src/ds/AVLTree.*` | Zoha | Top-rated places leaderboard | |
| 10 | Hash table | `src/ds/HashTable.h` | Zainab | Accounts, sessions, which groups a user is in, place tags, checking duplicate expenses, group version numbers | |
| 11 | BFS | `src/ds/Graph.*` | Zoha | Number of hops to each spot, and combining debts across groups | |
| 12 | DFS | `src/ds/Graph.*` | Zainab | Finding debt cycles (A owes B, B owes C, C owes A) and cancelling them | |
| 13 | Huffman coding | `src/ds/Huffman.*` | Zainab | Compressing old chats and expense history into the archive | |
| 14 | Bloom filter | `src/ds/BloomFilter.*` | Zoha | "Somewhere new" (skipping places the group has been to), and the duplicate expense warning | |
| 15 | Skip list | `src/ds/SkipList.h` | Zainab | Memories timeline, and looking up balances on a past date | |

## Other things that get marked

- Binary files with a header and fixed-size records: `src/storage/`, explained in [FILE_FORMATS.md](FILE_FORMATS.md)
- Append-only log: `src/storage/EventLog.*`, written to `data/events.log`
- Index file (bonus): `src/storage/PhotoStore.*`, written to `photos.idx`
- 5 nudges per 24 hours, checked on the server: `src/services/SettlementService.*`
- Admin panel with `config.bin`, `/admin/config` and lock mode: `src/services/AdminService.*`, `src/server/routes/AdminRoutes.cpp`, `web/admin.html`
- Lots of users seeing the same data live: `src/services/UpdateTracker.*` and `web/js/live.js`
