#pragma once

// Resizing windows by their edges (plus:resize_floating_edges). Upstream's general:resize_on_border turns every
// window's edges into resize handles, tiled ones too, where the gaps between tiles then resize instead of focusing.
// plus:resize_floating_edges does it for floating windows only: drag a floating window's edge or corner (within
// general:border_size + general:extend_border_grab_area of it) to resize it. Kept free of compositor types so it can be
// tested on its own; ViewHitTester and InputManager ask it.

namespace Plus {

    // Whether this window takes a resize from its edges: every window with general:resize_on_border, a floating one
    // with plus:resize_floating_edges too.
    bool resizesFromEdges(bool resizeOnBorder, bool floatingEdges, bool floating);

    // How far outside the window a press still grabs its edge: border size plus the extra grab area, or nothing.
    int edgeGrabArea(bool resizeOnBorder, bool floatingEdges, bool floating, int borderSize, int extendGrab);
}
