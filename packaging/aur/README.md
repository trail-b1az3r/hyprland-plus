# AUR package: hyprland-plus

This directory is the source of truth for the AUR package `hyprland-plus`.
The AUR itself is a separate Git repository; this GitHub repository stores the
maintained `PKGBUILD` and the release workflow.

## Initial package setup (one time)

1. Create an account at https://aur.archlinux.org/ if you do not already have one.
2. Add an SSH public key under **My Account → SSH Public Keys**.
3. The package is created by the first successful push to its empty AUR Git
   repository. The first push must be made manually; subsequent releases are automated.
4. On an Arch Linux machine with `base-devel` and `git` installed:

   ```sh
   git clone https://github.com/trail-b1az3r/hyprland-plus.git ~/src/hyprland-plus
   cd ~/src/hyprland-plus/packaging/aur
   makepkg --printsrcinfo > .SRCINFO
   namcap PKGBUILD
   makepkg -s
   ```

5. Clone the newly registered AUR Git repository, copy in the two package files,
   then make the initial AUR commit and push:

   ```sh
   git clone ssh://aur@aur.archlinux.org/hyprland-plus.git ~/src/hyprland-plus-aur
   cp PKGBUILD .SRCINFO ~/src/hyprland-plus-aur/
   cd ~/src/hyprland-plus-aur
   git config user.name "Your AUR username"
   git config user.email "your verified email"
   git add PKGBUILD .SRCINFO
   git commit -m "Initial import: hyprland-plus"
   git push origin master
   ```



## Automatic release publishing

The workflow `.github/workflows/publish-aur.yml` runs when a GitHub Release is
published. The release tag (with an optional leading `v`) must match
`PLUS_VERSION`. It pins the PKGBUILD source to the exact release commit, updates
`pkgver`, regenerates `.SRCINFO` using Arch's `makepkg`, and pushes the two files
to the existing AUR Git repository.

Add these **repository Actions secrets** under GitHub → Settings → Secrets and
variables → Actions:

- `AUR_SSH_PRIVATE_KEY`: the private key whose public half is registered in your AUR account.
- `AUR_COMMIT_EMAIL`: the email address to use for AUR commits.

Never commit the private key. The first AUR registration and initial commit are
manual; subsequent published releases are automatic.

## Local validation

On Arch Linux:

```sh
namcap PKGBUILD
makepkg --printsrcinfo > .SRCINFO
makepkg -s
```

The package provides and conflicts with `hyprland`, so installing it replaces
the stock compositor package. Review dependency names against the current Arch
repositories before submitting changes.

# AUR package: hyprland-plus-git

`hyprland-plus-git/PKGBUILD` is the template of the package built from the `dev` branch, which is hyprland-plus on top
of [Hyprland's development branch](https://github.com/hyprwm/Hyprland/commits/main). `main` stays on the released
Hyprland.

`.github/workflows/update-dev.yml` runs every Monday and Thursday, and by hand:

1. It merges `main`, and the newest upstream commit whose CI is green, into `dev` (`scripts/update-dev.sh`).
2. It builds the package in an Arch container, installs it and runs the unit tests.
3. It pushes `dev`, and publishes the package with the same two secrets as above. The first run creates the package.

The version is `<Hyprland version>.p<plus version>-<build>`, for example `0.57.2.p8-3`. The build number starts again
at 1 when either version changes.

When a merge conflicts, or the build or a test fails, nothing is pushed and the run fails. To resolve a conflict by
hand, with upstream's repository as the remote `upstream`:

```sh
git switch dev
base="$(cat UPSTREAM_COMMIT)"; new=<the upstream commit from the run's summary>
git merge-recursive "$base" -- HEAD "$new"
git restore --source=HEAD --staged --worktree .github/workflows README.md VERSION
# fix the conflicts, build and test, then:
git rev-parse "$new" > UPSTREAM_COMMIT
git add -A && git commit
```

For a conflict with `main`, it is an ordinary `git merge main`. The next run picks up from what is pushed to `dev`.
