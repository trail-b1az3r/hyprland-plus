#include "EdgeResize.hpp"

bool Plus::resizesFromEdges(bool resizeOnBorder, bool floatingEdges, bool floating) {
    return resizeOnBorder || (floatingEdges && floating);
}

int Plus::edgeGrabArea(bool resizeOnBorder, bool floatingEdges, bool floating, int borderSize, int extendGrab) {
    return resizesFromEdges(resizeOnBorder, floatingEdges, floating) ? borderSize + extendGrab : 0;
}
