# data

The server saves its files here while it runs (users, groups, places, expenses, the event log, the archive and so on). They're in `.gitignore`, so each of us has our own local data and it doesn't end up on GitHub.

What's inside each file is explained in [docs/FILE_FORMATS.md](../docs/FILE_FORMATS.md).

To start fresh, stop the server and delete everything here except this README. Next time it starts, it loads the data from `seed/` again.
