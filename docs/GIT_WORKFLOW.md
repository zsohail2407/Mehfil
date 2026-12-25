## Git

Zoha Sohail (BSCS25020) and Zainab Tariq (BSCS25086)

This document covers:

- our branches
- setting up the repo for the first time
- what we do every day
- how we avoid stepping on each other
- fixing merge conflicts

### 1. Branches

- **main:** should always build. Only finished work gets merged into it.
- **zoha:** Zoha's day-to-day work
- **zainab:** Zainab's day-to-day work

Nobody works directly on main.

### 2. First time

Zoha already made the first commit and pushed main, zoha and zainab to GitHub. These were the commands, in case we ever need them again:

```bash
git add .
git commit -m "Initial project structure"
git branch zoha
git branch zainab
git remote add origin <repo-url>
git push -u origin main
git push -u origin zoha
git push -u origin zainab
git checkout zoha
```

After that, Zoha adds Zainab as a collaborator on GitHub (Settings > Collaborators). If we don't want the code public, we make the repo private.

For Zainab, the first time is just:

```bash
git clone https://github.com/zsohail2407/Mehfil.git
cd Mehfil
git checkout zainab
```

### 3. Every day

First we go to our own branch and pull from main, so we have whatever the other person has merged:

```bash
git checkout <your-branch>
git pull origin main
```

Then we do our work, and when we're done:

```bash
git add <files>
git commit -m "ZO-4: Dijkstra with heap"
git push
```

Every commit message starts with the task ID from TASK_ORDER.md, so it's easy to match commits to tasks.

When a task is working, we open a pull request on GitHub from our branch into main. The other person has a quick look and merges it, and then we both pull main again.

### 4. Not stepping on each other

Each file has one owner (see TASK_ORDER.md). We only edit our own files, and ask if we need something changed in the other person's.

Everything in web/ is Zoha's. Zainab only touches it if Zoha asks.

A few files are shared: src/models/, src/services/App.h, docs/API.md and TASK_ORDER.md. We keep changes to those small, tell the other person, and merge them quickly.

We never commit config/keys.txt. It's in .gitignore, but if it ever shows up in git status, stop and check. Once a key is pushed to GitHub, it has to be deleted in Google Cloud and replaced.

We try to merge into main at least once a day, and at the end of each phase we definitely merge everything.

### 5. Merge conflicts

If git pull says there's a conflict, open each file it lists. You'll see the two versions between <<<<<<<, ======= and >>>>>>> markers. Keep the lines you want, delete the markers, and then run:

```bash
git add <the files you fixed>
git commit
```
