## API

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

This is the list of everything the frontend can ask the server for. Zainab builds most of these and Zoha builds the screens that use them, so if either of us wants to change something here, we tell the other person first.

This document covers:

- how requests and responses work
- login, groups and live updates
- the map
- places and planning
- expenses and settling up
- hangouts and memories
- chat
- admin
- photos (only if we have time)

The name next to each section is who does the backend for it.

### 1. How requests work

- **Sending:** POST and PUT send form fields, GET sends them in the URL. On the C++ side they're read with req.get_param_value("name").
- **Replies:** always JSON, either {"ok":true, ...} or {"ok":false,"error":"..."}
- **Login:** if you're logged in, every request carries an X-Session header with your token. api.js adds it.
- **Money:** always in paisa
- **Google:** never called from the browser through these routes. The server calls Google and sends back the results. The browser only uses Google to draw the map.

Status codes we use:

- 400: bad input
- 401: not logged in
- 403: not allowed
- 423: read-only mode
- 429: hit a limit (nudges or photos)
- 503: paused

### 2. Login (Zainab, ZA-7)

**POST /api/auth/signup**

- Send: username, password, homeArea
- Get back: ok, id

**POST /api/auth/login**

- Send: username, password
- Get back: ok, token, user (id, username, homeArea)

**POST /api/auth/logout**

- Get back: ok

**GET /api/me**

- Get back: ok, user, groups (id, name)

**GET /api/areas**

- Get back: ok, areas (id, name, lat, lng, neighbours with minutes)

### 3. Groups and live updates (Zainab, ZA-8 and ZA-10)

**GET /api/groups**

- Get back: ok, groups (id, name, memberCount)

**POST /api/groups**

- Send: name
- Get back: ok, id, inviteCode

**POST /api/groups/join**

- Send: code
- Get back: ok, id

**POST /api/groups/:id/leave**

- Get back: ok

**GET /api/groups/:id**

- Get back: ok, id, name, inviteCode, members (id, username, homeArea)

**GET /api/groups/:id/updates**

- Send: since
- Get back: ok, version

### 4. Map (Zoha, FE-4)

**GET /api/maps/config**

- Get back: ok, browserKey, mapId, googleOn
- If Google is off or there's no key, googleOn is false and the frontend draws the offline map.

### 5. Places (Zoha, ZO-7)

**GET /api/places/search**

- Send: q, limit
- Get back: ok, places (id, name, areaId, lat, lng), from the BST

**GET /api/places/top**

- Send: n
- Get back: ok, places (id, name, rating, ratingCount, googleRating), from the AVL tree

**GET /api/places/:id**

- Get back: ok, the place with all its fields and tags

**POST /api/places/:id/rate**

- Send: stars (1 to 5)
- Get back: ok

**GET /api/groups/:id/categories** (backend for this one is Zainab, ZA-17)

- Get back: ok, tree (id, name, depth, total)

### 6. Planning (Zoha, ZO-8 and ZO-10)

**POST /api/groups/:id/budget**

- Send: budget
- Get back: ok

**GET /api/groups/:id/suggest**

- Send: vibe (cafe, fine, casual or any), tags (like "veg,parking"), onlyNew (0 or 1), source (auto, google or offline), algo (dijkstra or bfs, only used offline), attendees (optional)
- Get back: ok, source (google or offline), spots (placeId, name, lat, lng, worstTrip, totalTrip, rating, and trips with one entry per friend: userId and minutes)

**POST /api/groups/:id/free**

- Send: start, end
- Get back: ok

**GET /api/groups/:id/free**

- Send: minMinutes
- Get back: ok, slots (start, end)

**POST /api/groups/:id/polls**

- Send: question, options (comma separated)
- Get back: ok, id

**GET /api/groups/:id/polls**

- Get back: ok, polls (id, question, options with votes, myVote)

**POST /api/polls/:id/vote**

- Send: option
- Get back: ok

**GET /api/groups/:id/wishlist**

- Send: n
- Get back: ok, items (placeId, name, upvotes)

**POST /api/groups/:id/wishlist**

- Send: placeId
- Get back: ok

**GET /api/groups/:id/spin**

- Send: the same filters as suggest
- Get back: ok, placeId, name

### 7. Expenses (Zainab, ZA-9)

**GET /api/groups/:id/expenses**

- Get back: ok, expenses (id, payerId, amount, description, time, version, shares)

**POST /api/groups/:id/expenses**

- Send: description, categoryId, hangoutId, force (0 or 1), and then one of these:
  - mode=equal with total and present (like "1,2,5")
  - mode=items with items (like name:price:user1;user2|name:price:user3) and taxAndTip
- Get back: ok, id. If it looks like a duplicate, you get the error "DUPLICATE" instead, and can send it again with force=1.

**PUT /api/expenses/:id**

- Send: the same as above
- Get back: ok, the id of the new version

**GET /api/expenses/:id/history**

- Get back: ok, versions (newest first)

**POST /api/expenses/undo**

- Get back: ok, or an error if there's nothing to undo or the time is up

### 8. Settling up (Zainab, ZA-11 and ZA-12)

**GET /api/groups/:id/balances**

- Send: date (optional, YYYY-MM-DD, for past balances)
- Get back: ok, balances (userId, amount)

**GET /api/groups/:id/settle**

- Get back: ok, transfers (from, to, amount)

**GET /api/me/settle**

- Get back: ok, debts across all my groups combined

**POST /api/payments**

- Send: toUser, groupId (-1 for cross-group), amount
- Get back: ok, id

**POST /api/payments/:id/confirm**

- Get back: ok. Only the person receiving the money can confirm.

**GET /api/me/payments**

- Get back: ok, payments waiting for me to confirm

**POST /api/nudge**

- Send: toUser
- Get back: ok, remaining. Over the limit gives a 429 with a "try again in N hours" message.

### 9. Hangouts and memories (Zainab, ZA-16)

**POST /api/groups/:id/hangouts**

- Send: placeId, date, attendees (like "1,2,3"), isTreat
- Get back: ok, id

**GET /api/groups/:id/timeline**

- Send: from, to (optional)
- Get back: ok, hangouts (id, placeName, date, attendees, totalSpent, treatHolder)

**POST /api/hangouts/:id/checkin**

- Get back: ok

**GET /api/hangouts/:id/checkins**

- Get back: ok, home, notYet

**GET /api/groups/:id/treat**

- Get back: ok, userId, username

**GET /api/groups/:id/wrapped**

- Send: year
- Get back: ok, totalSpent, hangoutCount, favouritePlace, mostFrequentFriend, biggestSpender

### 10. Chat (Zainab, ZA-14)

**GET /api/groups/:id/chat**

- Send: after (the last message id)
- Get back: ok, messages (id, userId, username, time, text)

**POST /api/groups/:id/chat**

- Send: text, hangoutId
- Get back: ok, id

**GET /api/groups/:id/chat/archive**

- Get back: ok, text, compressedBytes, originalBytes

### 11. Admin (Zainab, ZA-15)

**GET /admin/config**

- Send: adminKey
- Get back: ok and every setting

**PUT /admin/config**

- Send: adminKey, field, value
- Get back: ok

**POST /admin/archive**

- Send: adminKey
- Get back: ok, archived

**POST /admin/places/refresh**

- Send: adminKey
- Get back: ok, imported (how many places were pulled from Google)

**GET /admin/google**

- Send: adminKey
- Get back: ok, googleOn, callsToday, dailyLimit, keysLoaded

### 12. Photos, only if we have time (P4-5)

**POST /api/hangouts/:id/photos**

- Send: the file
- Get back: ok, id. Gives a 429 if you're over the daily limit, or a 400 if the photo is too big.

**GET /api/hangouts/:id/photos**

- Get back: ok, photo ids

**GET /api/photos/:id**

- Get back: the image
