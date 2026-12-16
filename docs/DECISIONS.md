# Decisions

Things we've already agreed on, so we don't have to keep going back over them. Add to the list whenever we decide something new.

1. The backend is C++17 and the frontend is a website, not a mobile app. The proposal was approved as a web platform, and a phone browser does the job. Learning app development as well wasn't realistic before Sunday.

2. We write all 15 data structures ourselves. Other built-in C++ stuff (`std::string`, file streams, threads) is fine for the rest of the code. The proposal says every structure is written by us, so using something like `std::stack` for undo would cost us marks.

3. We're using cpp-httplib for the web server. It's a single header file in `third_party/`, so nobody has to install anything, and we can put our time into the actual DSA parts.

4. Updates show up by polling. Every group has a version number that goes up whenever something changes, and each page checks it about every 1.5 seconds. WebSockets would feel more real-time, but they're a lot harder in C++, and polling looks live enough in a demo.

5. The browser sends form fields and the server replies with JSON. That way the C++ side only ever writes JSON and never has to parse it.

6. Money is stored in paisa as whole numbers, and time as Unix seconds. With no decimals, balances always add up exactly.

7. We're keeping the layout with one file per structure or feature, even though there are a lot of files. It's easier to find things and explain them in the viva, and we're less likely to edit the same file at the same time.

8. The city is Lahore: 30 to 40 areas in our own graph in `seed/`, which we'll put together later. We'll look up travel times on Google Maps by hand instead of calling the Maps API. The API needs billing, is a pain to call from C++, needs the internet during the demo, and would basically do the shortest-path work for us, when that's the part we're meant to write.

9. The frontend is plain HTML, CSS and JavaScript with no framework. It's responsive, so the same pages work on a phone and a laptop (media queries, flexbox, grid).

10. We want a city map in the frontend. Details later, but roughly: areas as dots at the `x, y` positions from `areas.csv`, roads as lines, and the chosen spot and each friend's route highlighted. It looks good and makes Dijkstra easy to show in the demo.

11. Git: we each have our own branch, `zoha` and `zainab`, and merge into `main` through pull requests. See [GIT_WORKFLOW.md](GIT_WORKFLOW.md).

12. We added `payments.bin` and `chats.bin`, which weren't in the proposal. Without them, payments and chat would be gone after a restart. See [FILE_FORMATS.md](FILE_FORMATS.md).

13. Zoha does the whole frontend, and Zainab takes more of the backend (skip list and hangouts, category tree) so the work stays even. With one person on `web/`, the look stays consistent and we avoid merge conflicts there. See [TASK_ORDER.md](../TASK_ORDER.md).

## Not decided yet

- Page layout: separate pages, or one page that switches between views?
- How the map looks (SVG or canvas, colours, whether routes animate)
- Colours and general look
