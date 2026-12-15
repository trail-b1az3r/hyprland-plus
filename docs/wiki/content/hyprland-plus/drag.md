---
weight: 30
title: Drag
---

## The grab point: `binds:drag_keep_grab_point`

Upstream centres a tiled or fullscreen window on the cursor when the drag makes it floating. The window jumps. This
happens with apps that draw their own top bar and ask Hyprland to move them, such as Firefox and Dolphin.

- **Type:** boolean. **Default:** `true` in hyprland-plus.
- **`false`:** upstream's behaviour. The window is centred on the cursor.
- **`true`:** the window keeps the exact pixel offset between the cursor and the window. If that offset is larger than
  the new, floating window, it is clamped to the window's edge.

```lua
hl.config({ binds = { drag_keep_grab_point = true } })
```

```
binds {
    drag_keep_grab_point = true
}
```

`drag_keep_grab_point` takes precedence over `drag_center_window`, which is upstream's centring option.

## The guide: `binds:drag_guide`

While a tiled window is dragged, the tile under the cursor is highlighted: filled with `plus:feedback:placement_color`
and outlined with it at full strength. That is the tile the dragged window swaps with when it is dropped. The
highlight is drawn above the windows, in the monitor's own coordinates (offset and scale), follows workspace
animations, and goes away as soon as the drag ends or the cursor leaves the tile.

- **Type:** boolean. **Default:** `true`.

Earlier versions never showed it: a tiled window becomes floating as soon as it is dragged, and the guide was skipped
for floating windows. It now checks whether the dragged window was tiled before the drag.

```lua
hl.config({ binds = { drag_guide = false } })   -- turn the tint off
```

Not done yet: a half-tile guide that splits the tile on drop. Dropping still swaps the two tiles.

## Dropping at the top: `binds:drag_fullscreen_edge`

Drop a window at the top edge of the screen and it becomes fullscreen, as in most desktops' window management.

- **Type:** integer, in pixels. **Default:** `0`, which is off.
- When a move drag (`bindm` with `movewindow`) ends with the cursor within this many pixels of the top of the monitor
  under it, the window is made fullscreen. A tiled window is tiled again first, so leaving fullscreen puts it back.
- The drag must have started below that strip and moved at least 8 pixels, so a click, or a window that already
  sits at the top of the screen, is not fullscreened by letting go of it.
- Resize drags are not affected.

```lua
hl.config({ binds = { drag_fullscreen_edge = 8 } })
```

## Source

- `binds:drag_keep_grab_point`, `binds:drag_guide` and `binds:drag_fullscreen_edge`: `src/config/values/ConfigValues.cpp`
- The drop: `droppedAtTopEdge` and `CDragStateController::dragEnd` in `src/layout/supplementary/DragController.cpp`
- The guide: `CPlusTiles::renderDragGuide` in `src/plus/PlusTiles.cpp`
- `floatingGrab`: `src/layout/supplementary/DragController.cpp`
- The guide: `renderDragGuide` in `src/render/Renderer.cpp`

## Window resistance: `plus:window_resistance`

A floating window being dragged stops when one of its edges meets the edge of the screen, or the edge of another
window on the same workspace (where they would start to overlap), and stays there until the cursor has pushed this
many pixels further; then it moves on freely. Going back, it stops again at the next edge it meets. It makes lining
windows up against each other and against the screen easy without a snapping grid. `0` (the default) turns it off;
Halcyon sets `24`. Edges that two monitors share are left to the monitor wall below.

```lua
hl.config({ plus = { window_resistance = 32 } })
```

Source: `src/plus/Resistance.cpp` (tested in `tests/plus/Resistance.cpp`), driven from `DragController.cpp`.

## The wall between monitors: `plus:monitor_wall`

Drag a window against an edge it shares with another monitor and it slows there, as if against something elastic: it
sinks into the wall by `plus:monitor_wall_give` percent of the push. Push on, and once the window would be this many
pixels past the edge, the wall gives and the window goes through.
Pull it back inside its monitor and the wall stands again. Edges with no monitor beyond them have no wall.

- **Type:** integer, in pixels. **Default:** `120`. `0` turns the wall off.
- Move drags only, tiled or floating. A tiled window floats while it is dragged, so one let go while it is held
  drops back onto its own monitor.
- `plus:monitor_wall_give`: integer, percent, default `25`. How far a held window sinks into the wall for each pixel
  it is pushed. `0` holds it flat against the edge.
- While a window is held, the `monitorwall` [event](../../ipc/) says where it would come in on the other monitor, so
  a shell can draw the wall bulging there: `MONITORNAME,EDGE,START,LENGTH,STRENGTH`. `EDGE` is that monitor's edge
  (`left`, `right`, `top`, `bottom`), `START` and `LENGTH` where along it the window's side is, in the monitor's own
  logical pixels, and `STRENGTH` how far into the wall it is, from `0` to `1`. `MONITORNAME,none,0,0,0` when the
  push ends, and `monitorwallbreak` (`MONITORNAME`) when the wall gives. Halcyon draws the bulge.

```lua
hl.config({ plus = { monitor_wall = 160 } })   -- a firmer wall
```

### Holding tiled windows too: `plus:hold_tiled`

- **Type:** boolean. **Default:** `false`.
- When enabled, `plus:window_resistance` stops a dragged tiled window at the screen's edges (not at other windows'
  edges: other tiles are everywhere a tile is dragged). The monitor wall holds tiled windows either way (since
  0.57.2.p6).

### A glide when it lets go: `plus:snap_glide`

- **Type:** integer, in milliseconds. **Default:** `0` (the window jumps).
- When the wall gives, or resistance lets a window go, the window glides to the cursor for this long with its
  `windowsMove` animation, instead of jumping the pixels it was held back. Halcyon sets `180`.

```lua
hl.config({ plus = { hold_tiled = true, snap_glide = 180 } })
```

### Resizing floating windows from their edges: `plus:resize_floating_edges`

- **Type:** boolean. **Default:** `false`.
- When enabled, a floating window can be resized by dragging its edges or corners, within `general:border_size` +
  `general:extend_border_grab_area` of them, and the cursor shows the resize arrow there (with
  `general:hover_icon_on_border`). Tiled windows are left alone, so the gaps between tiles still just focus.
  Upstream's `general:resize_on_border` does the same for every window, tiled ones too; with it on, this one changes
  nothing. Layers over a window (a shell's title bar) still take their own clicks. Halcyon turns it on.

```lua
hl.config({ plus = { resize_floating_edges = true }, general = { extend_border_grab_area = 12 } })
```
