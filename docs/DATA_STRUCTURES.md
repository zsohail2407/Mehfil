## Where each data structure is used

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

This document covers:

- the 15 data structures from the checklist
- what each one does in Mehfil
- who is writing it
- the other things in the checklist that get marked

We'll add the time complexity of each structure as we go (P4-6). It'll help for the viva.

### 1. The 15 data structures

**1. Dynamic array (Zoha)**

- File: src/ds/DynamicArray.h
- Used for: storing our offline city graph as an adjacency list, the places imported from Google, and the items on a bill. We use it pretty much everywhere we need a list.
- Complexity:

**2. Stack (Zainab)**

- File: src/ds/Stack.h
- Used for: undoing your last expense within 5 minutes
- Complexity:

**3. Circular queue (Zainab)**

- File: src/ds/CircularQueue.h
- Used for: the request queue, so votes, expenses and chat get handled one at a time, in order
- Complexity:

**4. Merge sort (Zoha)**

- File: src/ds/MergeSort.h
- Used for: ranking suggested spots by fairness, and sorting free times before merging them
- Complexity:

**5. Heap (Zoha)**

- File: src/ds/Heap.h
- Used for: settle-up (biggest debtor paired with biggest creditor), Dijkstra on our own graph when Google isn't available, the wishlist, and building the Huffman tree
- Complexity:

**6. Linked list (Zainab)**

- Files: src/ds/LinkedList.h and src/ds/CircularLinkedList.h
- Used for: the version history of each expense, and whose turn it is to treat (the circular one)
- Complexity:

**7. Tree traversal (Zainab)**

- File: src/ds/CategoryTree.h and .cpp
- Used for: spending per category (Food, Cafe, Dessert and so on), added up with postorder
- Complexity:

**8. BST (Zoha)**

- File: src/ds/BST.h and .cpp
- Used for: searching places by name, with autocomplete
- Complexity:

**9. AVL tree (Zoha)**

- File: src/ds/AVLTree.h and .cpp
- Used for: the top-rated places leaderboard
- Complexity:

**10. Hash table (Zainab)**

- File: src/ds/HashTable.h
- Used for: accounts, sessions, which groups a user is in, place tags, checking duplicate expenses, group version numbers, and caching Google travel times
- Complexity:

**11. BFS (Zoha)**

- File: src/ds/Graph.h and .cpp
- Used for: the number of hops to each spot in offline mode, and combining debts across groups
- Complexity:

**12. DFS (Zainab)**

- File: src/ds/Graph.h and .cpp
- Used for: finding debt cycles (A owes B, B owes C, C owes A) and cancelling them
- Complexity:

**13. Huffman coding (Zainab)**

- File: src/ds/Huffman.h and .cpp
- Used for: compressing old chats and expense history into the archive
- Complexity:

**14. Bloom filter (Zoha)**

- File: src/ds/BloomFilter.h and .cpp
- Used for: "somewhere new" (skipping places the group has been to), and the duplicate expense warning
- Complexity:

**15. Skip list (Zainab)**

- File: src/ds/SkipList.h
- Used for: the memories timeline, and looking up balances on a past date
- Complexity:

### 2. Other things that get marked

- **Binary files with a header and fixed-size records:** src/storage/, explained in FILE_FORMATS.md
- **Append-only log:** src/storage/EventLog, written to data/events.log
- **Index file (bonus):** src/storage/PhotoStore, written to photos.idx
- **5 nudges per 24 hours, checked on the server:** src/services/SettlementService
- **Admin panel with config.bin, /admin/config and lock mode:** src/services/AdminService, src/server/routes/AdminRoutes.cpp and web/admin.html
- **Lots of users seeing the same data live:** src/services/UpdateTracker and web/js/live.js
