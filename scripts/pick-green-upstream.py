#!/usr/bin/env python3
"""
Prints the newest upstream commit that is green, out of the commit ids on stdin (newest first).

Green: every workflow run its push started has finished, none of them failed or was cancelled, and the build
(ci.yaml) is one of those that passed. A commit whose runs haven't finished yet is not green.
Prints nothing when there is no such commit. What it saw goes to stderr.

  git rev-list <current>..upstream/main | scripts/pick-green-upstream.py hyprwm/Hyprland main
"""

import json
import os
import sys
import urllib.request

BUILD = ".github/workflows/ci.yaml"
GOOD  = {"success", "neutral", "skipped"}
PAGES = 5


def fetch_runs(repo: str, branch: str) -> list[dict]:
    runs = []
    for page in range(1, PAGES + 1):
        url     = f"https://api.github.com/repos/{repo}/actions/runs?branch={branch}&event=push&per_page=100&page={page}"
        headers = {"Accept": "application/vnd.github+json"}
        if token := os.environ.get("GH_TOKEN"):
            headers["Authorization"] = f"Bearer {token}"
        with urllib.request.urlopen(urllib.request.Request(url, headers=headers), timeout=60) as reply:
            batch = json.load(reply)["workflow_runs"]
        runs += batch
        if len(batch) < 100:
            break
    return runs


def verdict(runs: list[dict]) -> str:
    """"green", or the reason why not."""
    if not runs:
        return "no runs"
    waiting = sorted({run["name"] for run in runs if run["status"] != "completed"})
    if waiting:
        return "still running: " + ", ".join(waiting)
    bad = sorted({f"{run['name']} ({run['conclusion']})" for run in runs if run["conclusion"] not in GOOD})
    if bad:
        return "red: " + ", ".join(bad)
    if not any(run["path"].split("@")[0] == BUILD and run["conclusion"] == "success" for run in runs):
        return "never built"
    return "green"


def pick(commits: list[str], runs: list[dict]) -> str | None:
    by_commit = {}
    for run in runs:
        by_commit.setdefault(run["head_sha"], []).append(run)

    for commit in commits:
        result = verdict(by_commit.get(commit, []))
        # Commits pushed together only get runs on the last one, so most of the "no runs" ones say nothing.
        if result != "no runs":
            print(f"{commit[:12]} {result}", file=sys.stderr)
        if result == "green":
            return commit
    return None


if __name__ == "__main__":
    repo, branch = sys.argv[1:3]
    commits      = sys.stdin.read().split()
    if commits and (commit := pick(commits, fetch_runs(repo, branch))):
        print(commit)
