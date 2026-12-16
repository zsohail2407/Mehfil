# API

This is the list of everything the frontend can ask the server for. Zainab builds most of these and Zoha builds the screens that use them, so if either of us wants to change something here, we tell the other person first.

How requests work:

- POST and PUT send form fields. GET sends them in the URL. On the C++ side they're read with `req.get_param_value("name")`.
- Responses are JSON, either `{"ok":true, ...}` or `{"ok":false,"error":"..."}`.
- If you're logged in, the request carries an `X-Session` header with your token. `api.js` adds it.
- Money is always in paisa.
- Status codes: 400 bad input, 401 not logged in, 403 not allowed, 423 read-only mode, 429 hit a limit (nudges or photos), 503 paused.

The name in brackets is who does the backend for that section.

## Login (Zainab, ZA-7)

| | Path | Send | Get back |
|---|---|---|---|
| POST | `/api/auth/signup` | username, password, homeArea | ok, id |
| POST | `/api/auth/login` | username, password | ok, token, user (id, username, homeArea) |
| POST | `/api/auth/logout` | | ok |
| GET | `/api/me` | | ok, user, groups (id, name) |
| GET | `/api/areas` | | ok, areas (id, name, neighbours with minutes) |

## Groups and updates (Zainab, ZA-8 and ZA-10)

| | Path | Send | Get back |
|---|---|---|---|
| GET | `/api/groups` | | ok, groups (id, name, memberCount) |
| POST | `/api/groups` | name | ok, id, inviteCode |
| POST | `/api/groups/join` | code | ok, id |
| POST | `/api/groups/:id/leave` | | ok |
| GET | `/api/groups/:id` | | ok, id, name, inviteCode, members (id, username, homeArea) |
| GET | `/api/groups/:id/updates` | since | ok, version |

## Places (Zoha, ZO-7)

| | Path | Send | Get back |
|---|---|---|---|
| GET | `/api/places/search` | q, limit | ok, places (id, name, areaId), from the BST |
| GET | `/api/places/top` | n | ok, places (id, name, rating, ratingCount), from the AVL tree |
| GET | `/api/places/:id` | | ok, place with all its fields and tags |
| POST | `/api/places/:id/rate` | stars (1 to 5) | ok |
| GET | `/api/groups/:id/categories` | | ok, tree (id, name, depth, total). Backend for this one is Zainab, ZA-17 |

## Planning (Zoha, ZO-8 and ZO-10)

| | Path | Send | Get back |
|---|---|---|---|
| POST | `/api/groups/:id/budget` | budget | ok |
| GET | `/api/groups/:id/suggest` | vibe (cafe, fine, casual or any), tags (like "veg,parking"), onlyNew (0 or 1), algo (dijkstra or bfs), attendees (optional) | ok, spots (placeId, name, areaId, worstTrip, totalTrip, rating) |
| POST | `/api/groups/:id/free` | start, end | ok |
| GET | `/api/groups/:id/free` | minMinutes | ok, slots (start, end) |
| POST | `/api/groups/:id/polls` | question, options (comma separated) | ok, id |
| GET | `/api/groups/:id/polls` | | ok, polls (id, question, options with votes, myVote) |
| POST | `/api/polls/:id/vote` | option | ok |
| GET | `/api/groups/:id/wishlist` | n | ok, items (placeId, name, upvotes) |
| POST | `/api/groups/:id/wishlist` | placeId | ok |
| GET | `/api/groups/:id/spin` | same filters as suggest | ok, placeId, name |

## Expenses (Zainab, ZA-9)

| | Path | Send | Get back |
|---|---|---|---|
| GET | `/api/groups/:id/expenses` | | ok, expenses (id, payerId, amount, description, time, version, shares) |
| POST | `/api/groups/:id/expenses` | description, categoryId, hangoutId, force (0 or 1), then either mode=equal with total and present ("1,2,5"), or mode=items with items (`name:price:user1;user2\|name:price:user3`) and taxAndTip | ok, id. If it looks like a duplicate, you get error "DUPLICATE" |
| PUT | `/api/expenses/:id` | same as above | ok, id of the new version |
| GET | `/api/expenses/:id/history` | | ok, versions (newest first) |
| POST | `/api/expenses/undo` | | ok, or an error if there's nothing to undo or the time is up |

## Settling up (Zainab, ZA-11 and ZA-12)

| | Path | Send | Get back |
|---|---|---|---|
| GET | `/api/groups/:id/balances` | date (optional, YYYY-MM-DD, for past balances) | ok, balances (userId, amount) |
| GET | `/api/groups/:id/settle` | | ok, transfers (from, to, amount) |
| GET | `/api/me/settle` | | ok, debts across all my groups combined |
| POST | `/api/payments` | toUser, groupId (-1 for cross-group), amount | ok, id |
| POST | `/api/payments/:id/confirm` | | ok (only the person receiving can confirm) |
| GET | `/api/me/payments` | | ok, payments waiting for me to confirm |
| POST | `/api/nudge` | toUser | ok, remaining. Over the limit gives a 429 with a "try again in N hours" message |

## Hangouts and memories (Zainab, ZA-16)

| | Path | Send | Get back |
|---|---|---|---|
| POST | `/api/groups/:id/hangouts` | placeId, date, attendees ("1,2,3"), isTreat | ok, id |
| GET | `/api/groups/:id/timeline` | from, to (optional) | ok, hangouts (id, placeName, date, attendees, totalSpent, treatHolder) |
| POST | `/api/hangouts/:id/checkin` | | ok |
| GET | `/api/hangouts/:id/checkins` | | ok, home, notYet |
| GET | `/api/groups/:id/treat` | | ok, userId, username |
| GET | `/api/groups/:id/wrapped` | year | ok, totalSpent, hangoutCount, favouritePlace, mostFrequentFriend, biggestSpender |

## Chat (Zainab, ZA-14)

| | Path | Send | Get back |
|---|---|---|---|
| GET | `/api/groups/:id/chat` | after (last message id) | ok, messages (id, userId, username, time, text) |
| POST | `/api/groups/:id/chat` | text, hangoutId | ok, id |
| GET | `/api/groups/:id/chat/archive` | | ok, text, compressedBytes, originalBytes |

## Admin (Zainab, ZA-15)

| | Path | Send | Get back |
|---|---|---|---|
| GET | `/admin/config` | adminKey | ok and every setting |
| PUT | `/admin/config` | adminKey, field, value | ok |
| POST | `/admin/archive` | adminKey | ok, archived |

## Photos, only if we have time (P4-5)

| | Path | Send | Get back |
|---|---|---|---|
| POST | `/api/hangouts/:id/photos` | the file | ok, id, or 429 / 400 if it's over the limit or too big |
| GET | `/api/hangouts/:id/photos` | | ok, photo ids |
| GET | `/api/photos/:id` | | the image |
