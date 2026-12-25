# Mehfil

Mehfil is our DSA final project. It's a web app for friend groups that suggests a hangout spot that's fair for everyone's location, splits the bill with as few payments as possible, and keeps track of the group's hangouts.

Made by Zainab Tariq (BSCS25086) and Zoha Sohail (BSCS25020).

The original proposal is in [docs/Mehfil_DSA_Final_Project_Proposal.pdf](docs/Mehfil_DSA_Final_Project_Proposal.pdf).

## How it fits together

The backend is a C++17 program. It runs a small web server, keeps everything in memory using data structures we wrote ourselves, and saves data to binary files in `data/`. The frontend is plain HTML, CSS and JavaScript, and the same C++ program serves it. Pages check the server every second or so for changes, which is how updates show up for everyone in a group.

Places and travel times come from the Google APIs, which only the C++ server calls. The map is a real Google map styled to match Mehfil. If Google isn't available, Mehfil switches to our own Lahore graph and runs Dijkstra on it, so it still works offline.

The only code we didn't write is `third_party/httplib.h`, which handles HTTP, and OpenSSL, which it uses for the HTTPS calls to Google.

There's more detail in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Folders

- `src/ds/` our 15 data structures
- `src/algo/` algorithms built on top of them (fair spot, free time, settle-up, debt cycles, bill split)
- `src/models/` the structs we save to the binary files
- `src/google/` talking to Google (places import, travel times with the offline fallback)
- `src/storage/` reading and writing the binary files, the event log and the archive
- `src/services/` the actual features (login, groups, expenses, etc.)
- `src/server/` the web server and routes
- `src/utils/` small helpers (hashing, JSON, dates)
- `web/` the frontend
- `tests/` tests for the data structures
- `seed/` our own Lahore area graph and the demo users, loaded on the first run
- `config/` where the Google keys go (the keys file itself isn't in git)
- `data/` where the server saves its files (not in git)
- `docs/` everything else we wrote down

## Building

First download `httplib.h` and install OpenSSL (see [third_party/README.md](third_party/README.md)), and put the Google keys in `config/keys.txt` (see [config/README.md](config/README.md)). Without the keys it still runs, just in offline mode.

In Visual Studio 2022, go to File > Open > Folder and pick this folder. It picks up `CMakeLists.txt` on its own, and then you can run `mehfil.exe`.

From the command line with CMake:

```bash
cmake -S . -B build
cmake --build build
```

With g++ (MinGW), you can skip CMake and just run `build.bat`, or `build.bat test` to run the tests.

Run the program from the project folder, since it looks for `web/`, `data/` and `seed/` there. Then open http://localhost:8080.

## Other docs

- [TASK_ORDER.md](TASK_ORDER.md) who's doing what and when
- [docs/GIT_WORKFLOW.md](docs/GIT_WORKFLOW.md) branches and merging
- [docs/DATA_STRUCTURES.md](docs/DATA_STRUCTURES.md) where each structure is used
- [docs/DECISIONS.md](docs/DECISIONS.md) things we've agreed on
- [docs/DEMO_SCRIPT.md](docs/DEMO_SCRIPT.md) what to show in the demo
