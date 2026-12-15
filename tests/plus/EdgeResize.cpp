#include <plus/EdgeResize.hpp>

#include <gtest/gtest.h>

using namespace Plus;

TEST(PlusEdgeResize, floatingEdgesResizeOnlyFloatingWindows) {
    // plus:resize_floating_edges alone: floating windows yes, tiled ones no.
    EXPECT_TRUE(resizesFromEdges(false, true, true));
    EXPECT_FALSE(resizesFromEdges(false, true, false));
    // Off (the default): neither, as upstream.
    EXPECT_FALSE(resizesFromEdges(false, false, true));
    EXPECT_FALSE(resizesFromEdges(false, false, false));
    // general:resize_on_border keeps doing it for every window.
    EXPECT_TRUE(resizesFromEdges(true, false, false));
    EXPECT_TRUE(resizesFromEdges(true, true, false));
}

TEST(PlusEdgeResize, grabAreaIsBorderPlusExtension) {
    EXPECT_EQ(edgeGrabArea(false, true, true, 1, 15), 16);
    EXPECT_EQ(edgeGrabArea(false, true, false, 1, 15), 0);
    EXPECT_EQ(edgeGrabArea(true, false, false, 2, 10), 12);
    EXPECT_EQ(edgeGrabArea(false, false, true, 2, 10), 0);
}
