---
weight: 20
title: Changes from upstream
---

hyprland-plus is Hyprland 0.57.2 (upstream tag `v0.57.2`) with the changes below. Everything else is upstream.

## Behaviour that differs

| Area | Upstream 0.57.2 | hyprland-plus |
|---|---|---|
| Dragging a tiled window that floats | Centres it on the cursor (`binds:drag_center_window`, on) | Keeps the grab point: `binds:drag_keep_grab_point`, on, wins over `drag_center_window`. Set it to `false` to let `drag_center_window` decide. |
| Tile under the cursor during a drag | Nothing | Tinted, showing the swap target. Off with `binds:drag_guide = false`. |
| `SUPER + ALT + F` | Fullscreen | Still fullscreen. Fit to Neighbors is on `SUPER + CTRL + F` in the Halcyon dotfiles. |
| `hyprland --version` | `Hyprland 0.57.2` | `hyprland-plus 0.57.2.p8 (Hyprland 0.57.2)`, from the `PLUS_VERSION` file |

## New in hyprland-plus

- **Mini windows**: `hl.dsp.window.mini`, `binds:mini_width`, `binds:mini_height`, the `mini` socket event, and `"mini"` in
  `hyprctl clients -j`. See [Mini windows](../mini-windows/).
- **Superposition windows**: the `superposition` window rule, and the `superposition:*` options, among them
  `superposition:over_fullscreen` to keep the strip out of fullscreen windows. See
  [Superposition](../superposition/).
- **Plus Tiles**: the `plustile` and `plus_locked` window rules, `hl.dsp.plus.*` (Move Edge, Fit to Neighbors,
  reset, geometric focus, inspector), the `plus:*` options and `hyprctl plus`. See [Plus Tiles](../plustile/).
- **Drag options**: `binds:drag_keep_grab_point`, `binds:drag_guide` and `binds:drag_fullscreen_edge` (drop a dragged
  window at the top of the screen to fullscreen it, off by default). See [Drag](../drag/).
- **The wall between monitors** (0.56.2.p3): `plus:monitor_wall`, and the `monitorwall` and `monitorwallbreak`
  events; tiled windows show it too, without being held (0.57.2.p2), or held as well with `plus:hold_tiled`
  (0.57.2.p3). See [Drag](../drag/).
- **Window resistance** (0.57.0.p3): `plus:window_resistance`. See [Drag](../drag/).
- **A glide when the wall or resistance lets go** (0.57.2.p3): `plus:snap_glide`. See [Drag](../drag/).
- **Floating windows resize from their edges** (0.57.2.p8): `plus:resize_floating_edges`, without tiled windows
  doing so too. See [Drag](../drag/).
- **Liquid glass blur** (0.57.2.p4): `decoration:blur:variant = liquid`, after MyGlass. See
  [Variable types](../../configuring/core/config-options/#liquid).
- **Adaptive motion blur** (0.57.0.p3): `decoration:motion_blur:samples` is now the most a frame uses. A move
  smaller than 1.5 px skips the blur pass, and slower moves take fewer samples (one per 6 px of travel, from 2).
- **Frame cap** (0.57.0.p1): `plus:max_fps` draws each monitor at most that many times a second, for battery
  saving. See [Config options](../../configuring/core/config-options/).
- **hyprctl**: `dots`, `store` (or `save`) and `load`. See [hyprctl additions](../hyprctl/).
- **Desk** (0.56.2.p2): desktop peek (`hl.dsp.plus.peek`), locate pointer and shake to find
  (`hl.dsp.plus.locate_pointer`, `plus:shake_to_find`), and the `hold_focus` window rule with `plus:game_hold_focus`.
  See [Desk](../desk/).
- **Mini all** (0.56.2.p2): `hl.dsp.plus.mini_all` and `plus:mini_all_gap`. See [Mini windows](../mini-windows/).
- **kmscon** (0.57.2.p7): started from a kmscon console, Hyprland asks kmscon to give up the GPU first and hands it
  back when it exits or crashes. Outside kmscon nothing changes.
- **Packaging**: an AUR package in `packaging/aur/`, and the `hyprctl-lite` installer. See [Install](../install/).

## Version numbers

Two numbers are kept on purpose:

- `VERSION` is `0.56.2`. CMake's `project()` needs a numeric version, so it stays numeric.
- `PLUS_VERSION` is `0.56.2.p2`. It is the version hyprland-plus reports.

## Build changes

- glaze 7 or newer is accepted (nixpkgs ships 8, Arch 9). The build uses only `glz::read_json` and `glz::generic`.
- `libeis-1.0` is the `libei` package on Arch.
- `WINDOW_RULE_EFFECT_LAST_STATIC` is 62, because the superposition, plustile, plus_locked and hold_focus effects were added after
  `sync_fullscreen`.

## Config compatibility

Existing configs keep working. The new options have defaults, and the new window rules and dispatchers are additions.
A Lua config that uses them won't load on stock Hyprland. To keep one config for both, check for the dispatcher first:

```lua
if hl.dsp and hl.dsp.plus then
    hl.config({ superposition = { edge = 1, size = 0.12 } })
end
```

The binary, the config directory names and the IPC socket are unchanged.
