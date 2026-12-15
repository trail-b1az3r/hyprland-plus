# Changelog

What each hyprland-plus release adds on top of upstream Hyprland. The full list of differences is on
[Changes from upstream](docs/wiki/content/hyprland-plus/changes.md).

## New in 0.57.2.p8

- **Floating windows resize from their edges.** `plus:resize_floating_edges` (off by default): drag a floating
  window's edge or corner to resize it, with the resize arrow showing there, while tiled windows are left alone.
  Upstream's `general:resize_on_border` turned every window's edges into handles, so the gaps between tiles resized
  instead of focusing, which is why Halcyon kept it off and floating windows could only be resized with Super and
  the right button. The grab reaches `general:border_size` + `general:extend_border_grab_area` past the edge, and a
  layer over the window (a shell's title bar) still takes its own clicks.

## New in 0.57.2.p7

- **Starts from kmscon.** kmscon keeps the GPU open while its console is shown, so Hyprland started from a kmscon
  prompt could not take the GPU and crashed with `CBackend::create() failed!`. Hyprland now asks kmscon to give the
  GPU up first (the same escape sequence `kmscon-launch-gui` sends) and hands it back when it exits or crashes, so the
  console comes back. kmscon marks its shells with `TERM_SESSION_TYPE=kms`; outside kmscon nothing changes. If kmscon
  takes its seat through libseat it can't hand the GPU over, and the log says so.
- **The changelog moved** from the README to this file.

## New in 0.57.2.p6

- **The monitor wall holds tiled windows, and gives a little.** Dragging a tiled window onto another monitor showed
  the bulge but never held the window back, unless `plus:hold_tiled` was on. The wall now holds every move drag, tiled
  or floating. It is also elastic: with `plus:monitor_wall_give` (percent, default `25`) the window sinks into the wall
  by that share of the push, so it slows at the edge before it goes through. `0` is the old flat wall.
- **Narrow windows no longer slip through.** A window narrower than twice `plus:monitor_wall` went through once its
  middle crossed the edge, without the wall giving. A held window now stays on its monitor until the wall gives.
- **The AUR recipe builds current source.** `packaging/aur/PKGBUILD` pinned commit `ce68b4b` (0.57.0.p2 source,
  built for aquamarine 0.15 and `libaquamarine.so.14`). It now pins this release's source, built for aquamarine 0.16.

## New in 0.57.2.p5

- **Runs on systems still on libjxl 0.12.** Arch moved to libjxl 0.13 on 2026-11-17, and every hyprgraphics since
  links it, so a hyprland-plus built today needs libjxl 0.13 (through `libhyprgraphics.so.7`) and does not start on
  a system that has not updated since. Each release now has a second precompiled package, built from Arch as it was
  on 2026-11-16 (libjxl 0.12, hyprgraphics 0.6), and `hyprland-plus-bin` installs the one that matches your libjxl.
  The source package (`hyprland-plus`) builds against whatever you have, so it already worked with either.
- **Releases from a tag.** Pushing `v<PLUS_VERSION>` makes the GitHub release, attaches the source archive and both
  precompiled packages, and then updates `hyprland-plus` and `hyprland-plus-bin` on the AUR. The nightly
  (`hyprland-plus-git`) and the scheduled stable release build from `main` again.

## New in 0.57.2.p4

- **Liquid glass.** A new blur variant, `decoration:blur:variant = liquid`, after
  [MyGlass](https://github.com/Sidharth7082/myglass) (BSD-3-Clause): a thick glass slab over the blur. Its rim bends
  the backdrop inward with coloured fringes, its middle swells a little, bright backdrops are dimmed so text on the
  glass stays readable, and light catches the rim and the top edge. It is MyGlass's look as part of the renderer, not
  a plugin: it works on windows and layers alike (bars, docks, menus), follows their rounding, takes its blur from
  `decoration:blur`, and has no plugin to rebuild on every Hyprland update. Tuned with `decoration:blur:liquid:*`.
  Other blur variants are unchanged.

## New in 0.57.2.p3

- **Tiled windows held at the wall too.** With `plus:hold_tiled`, the wall between monitors holds a dragged tiled
  window as it holds a floating one, and `plus:window_resistance` stops it at the screen's edges (not at other tiles,
  which are everywhere a tile is dragged). Let go while held and it drops back onto its own monitor. Off by default.
- **A glide instead of a jump.** `plus:snap_glide` (milliseconds): when the wall gives or resistance lets go, the
  window glides to the cursor with its move animation instead of jumping the pixels it was held back. `0` (the
  default) keeps the jump.

## New in 0.57.2.p2

- **The wall between monitors for tiled windows too.** Dragging a tiled window onto another monitor now makes that
  monitor's edge bulge as the window goes over, and snap when it is far enough over (`monitorwall` and
  `monitorwallbreak` events). A tiled window is not held at the wall: it still goes where the cursor drops it.

## New in 0.57.2.p1

- **Based on Hyprland 0.57.2**, upstream's point release, with every hyprland-plus addition carried over: Hyprland no
  longer asks rtkit for realtime scheduling (so it no longer needs sdbus-c++), `start-hyprland` reports a session that
  ended on a signal, fixes for unpinning a window onto a special workspace, apps that ask for fullscreen through the
  layout, floating dialogs keeping their place relative to their parent, scrolling-layout column widths after
  fullscreen, damage artifacts between two overlapping floating windows, layers under fullscreen windows, remapped
  modifiers in keybinds, expired windows held by Lua and subsurface teardown.

## New in 0.57.1.p1

- **Based on Hyprland 0.57.1**, upstream's point release, with every hyprland-plus addition carried over: chord
  keybinds that consume their keys correctly and no longer shadow mouse inputs, `max_bpc` set from a monitor's
  configured bit depth, a session lock that survives an output being removed, dmabuf format feedback that follows
  config changes (`quirks:skip_non_kms_dmabuf_formats` is now off by default upstream), fullscreen kept when a client
  asks to maximize, small surfaces drawn at their logical size, group bar boxes rounded to match damage, a fix for
  `r` workspace parsing, custom accel profiles accepted by the Lua validator, and wider limits for tablet values.
- **Adaptive motion blur** (from 0.57.0.p3's branch): moves under 1.5 px skip the blur pass and slow moves take fewer
  samples; `decoration:motion_blur:samples` is the most a frame uses.
- **touchD**: `calibrate --apply` reads the snippet current iptsd versions write; the DKMS module is never built for a
  kernel with its own IPTS driver (linux-surface), so it can no longer shadow it; the profile no longer turns every
  finger off when a palm is seen; `touchdctl model`; status and doctor say whose driver is loaded and warn about
  Secure Boot.

## New in 0.57.0.p3

- **Window resistance**: `plus:window_resistance` makes a dragged floating window stop at the screen's edges and at
  other windows' edges, until pushed that many pixels past them. Off by default; Halcyon sets 24. See
  [Drag](docs/wiki/content/hyprland-plus/drag.md).
- **touchD**: `touchdctl` subcommands work again (they all printed the usage), `profile` detects the Surface model,
  `doctor` checks the whole touch and pen stack, and `calibrate --apply` writes the calibration for you (on NixOS,
  `services.touchD.calibration`).

## New in 0.57.0.p2

- **touchD Surface input integration**: the new `touchD/` directory packages the upstream Intel Precise Touch
  kernel module for DKMS, a Surface Pro 5 IPTSD profile, calibration/status controls and pen-button guidance.
  It uses the linux-surface driver and IPTSD rather than a parallel input stack.
- **App-scoped pen pressure dynamics**: `input:tablettool:pressure_curve` accepts `linear`, `soft`, `firm` or
  `precision`; `pressure_speed` and `pressure_tilt` tune speed- and angle-based modulation from 0 (off) to 1.
  Non-linear curves and dynamics are applied only when the pen is over Krita, GIMP, Inkscape, MyPaint or Blender;
  other applications receive the original pressure and tilt values. All three controls default to neutral.
- **Touch processing**: the Surface Pro 5 profile adjusts IPTSD contact size, aspect and position stability bounds,
  palm classification and the DFT button magnitude threshold. Run `sudo touchdctl calibrate` to tune it to the
  actual digitizer and fingers.
- **Handwriting overlay launch**: `touchdctl handwriting` launches an installed `handwrite-input` or `katip-ink`
  Wayland recognizer. Recognition remains outside the compositor's input and rendering loops.

See [touchD](touchD/README.md) for kernel prerequisites, setup and limits. IPTS DKMS requires the relevant kernel
patches; on a kernel with IPTS built in, the DKMS module is unnecessary.

## New in 0.57.0.p1

- **Based on Hyprland 0.57.0.** Every hyprland-plus addition carried over. Upstream 0.57 now keeps the grab point
  itself when `binds:drag_center_window` is off; `binds:drag_keep_grab_point` (on) still wins, so a drag behaves as it
  did.
- **Frame cap**: `plus:max_fps` draws each monitor at most that many times a second (0, the default, is no limit).
  Frames asked for sooner wait for their turn and then show everything that changed. Halcyon's super battery saver
  sets 12.
- **Renderer features from upstream 0.57.0**: motion blur (`decoration:motion_blur`), proportional blur
  (`decoration:blur:proportional`), selectable blur variants (`decoration:blur:variant`), wobble deformation
  (`decoration:wobble`) and glow (`decoration:glow`) are present in this fork. Halcyon enables them only when the
  running build reports support, and Super Saver disables the animated effects.

## New in 0.56.2.p2

- **Hold focus, for games**: the `hold_focus` window rule, or `plus:game_hold_focus` for every window whose content type
  is `game`. The window keeps the keyboard when the pointer leaves it, so a game doesn't pause when the pointer goes to
  a second screen. A click still moves focus.
- **Desktop peek**: `hl.dsp.plus.peek()` fades the windows on the focused monitor and lets the pointer through to the
  wallpaper and its widgets. Run it again to bring them back.
- **Locate pointer**: `hl.dsp.plus.locate_pointer()` draws a ring that closes in on the pointer. With
  `plus:shake_to_find`, shaking the mouse does it.
- **Mini all**: `hl.dsp.plus.mini_all()` makes every window on the workspace a mini window, in a row along the bottom
  of the screen, and brings them all back the next time.
- **Fixes**: a mini window that is tiled stops being mini, so bringing it back no longer moves it off its tile.
  `hyprctl store` (now also `hyprctl save`) saves the files behind linked config folders instead of the links, and
  includes Halcyon's state and the shell's settings. Before, a save could be about 10 KB.

See [Desk](docs/wiki/content/hyprland-plus/desk.md) and [Mini windows](docs/wiki/content/hyprland-plus/mini-windows.md).
