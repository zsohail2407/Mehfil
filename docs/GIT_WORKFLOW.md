# Git

We have three branches. `main` should always build, and only finished work gets merged into it. `zoha` and `zainab` are where each of us does our day-to-day work.

## First time (Zoha)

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

Skip the `git remote add` line if the remote is already set up. Then add Zainab as a collaborator on GitHub (Settings > Collaborators). If we don't want the code public, make the repo private.

## First time (Zainab)

```bash
git clone <repo-url>
cd Mehfil
git checkout zainab
```

## Every day

```bash
git checkout <your-branch>
git pull origin main
```

Pull from `main` first so you have whatever the other person has merged. Then do your work, and when you're done:

```bash
git add <files>
git commit -m "ZO-4: Dijkstra with heap"
git push
```

Starting the commit message with the task id makes it easy to match commits to TASK_ORDER.md.

When a task is working, open a pull request on GitHub from your branch into `main`. The other person has a quick look and merges it, and then we both pull `main` again.

## Not stepping on each other

Each file has one owner (see TASK_ORDER.md). Only edit your own files, and ask if you need something changed in the other person's.

Everything in `web/` is Zoha's. Zainab only touches it if Zoha asks.

A few files are shared: `src/models/`, `src/services/App.h`, `docs/API.md` and `TASK_ORDER.md`. Keep changes to those small, let the other person know, and merge them quickly.

Try to merge into `main` at least once a day. Friday night we definitely merge everything.

## Merge conflicts

If `git pull` says there's a conflict, open each file it lists. You'll see the two versions between `<<<<<<<`, `=======` and `>>>>>>>` markers. Keep the lines you want, delete the markers, and then run:

```bash
git add <the files you fixed>
git commit
```
