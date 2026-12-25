/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#include <gtest/gtest.h>
#include <yoga/Yoga.h>
#include <array>

TEST(YogaTest, computed_layout_margin) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetWidth(root, 100);
  YGNodeStyleSetHeight(root, 100);
  YGNodeStyleSetMarginPercent(root, YGEdgeStart, 10);

  YGNodeCalculateLayout(root, 100, 100, YGDirectionLTR);

  ASSERT_FLOAT_EQ(10, YGNodeLayoutGetMargin(root, YGEdgeLeft));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(root, YGEdgeRight));

  YGNodeCalculateLayout(root, 100, 100, YGDirectionRTL);

  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(root, YGEdgeLeft));
  ASSERT_FLOAT_EQ(10, YGNodeLayoutGetMargin(root, YGEdgeRight));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, margin_side_overrides_horizontal_and_vertical) {
  const std::array<YGEdge, 6> edges = {
      {YGEdgeTop,
       YGEdgeBottom,
       YGEdgeStart,
       YGEdgeEnd,
       YGEdgeLeft,
       YGEdgeRight}};

  for (float edgeValue = 0; edgeValue < 2; ++edgeValue) {
    for (const auto& edge : edges) {
      YGEdge horizontalOrVertical = edge == YGEdgeTop || edge == YGEdgeBottom
          ? YGEdgeVertical
          : YGEdgeHorizontal;

      YGNodeRef root = YGNodeNew();
      YGNodeStyleSetWidth(root, 100);
      YGNodeStyleSetHeight(root, 100);
      YGNodeStyleSetMargin(root, horizontalOrVertical, 10);
      YGNodeStyleSetMargin(root, edge, edgeValue);

      YGNodeCalculateLayout(root, 100, 100, YGDirectionLTR);

      ASSERT_FLOAT_EQ(edgeValue, YGNodeLayoutGetMargin(root, edge));

      YGNodeFreeRecursive(root);
    }
  }
}

TEST(YogaTest, margin_side_overrides_all) {
  const std::array<YGEdge, 6> edges = {
      {YGEdgeTop,
       YGEdgeBottom,
       YGEdgeStart,
       YGEdgeEnd,
       YGEdgeLeft,
       YGEdgeRight}};

  for (float edgeValue = 0; edgeValue < 2; ++edgeValue) {
    for (const auto& edge : edges) {
      YGNodeRef root = YGNodeNew();
      YGNodeStyleSetWidth(root, 100);
      YGNodeStyleSetHeight(root, 100);
      YGNodeStyleSetMargin(root, YGEdgeAll, 10);
      YGNodeStyleSetMargin(root, edge, edgeValue);

      YGNodeCalculateLayout(root, 100, 100, YGDirectionLTR);

      ASSERT_FLOAT_EQ(edgeValue, YGNodeLayoutGetMargin(root, edge));

      YGNodeFreeRecursive(root);
    }
  }
}

TEST(YogaTest, margin_horizontal_and_vertical_overrides_all) {
  const std::array<YGEdge, 2> directions = {{YGEdgeHorizontal, YGEdgeVertical}};

  for (float directionValue = 0; directionValue < 2; ++directionValue) {
    for (const auto& direction : directions) {
      YGNodeRef root = YGNodeNew();
      YGNodeStyleSetWidth(root, 100);
      YGNodeStyleSetHeight(root, 100);
      YGNodeStyleSetMargin(root, YGEdgeAll, 10);
      YGNodeStyleSetMargin(root, direction, directionValue);

      YGNodeCalculateLayout(root, 100, 100, YGDirectionLTR);

      if (direction == YGEdgeVertical) {
        ASSERT_FLOAT_EQ(directionValue, YGNodeLayoutGetMargin(root, YGEdgeTop));
        ASSERT_FLOAT_EQ(
            directionValue, YGNodeLayoutGetMargin(root, YGEdgeBottom));
      } else {
        ASSERT_FLOAT_EQ(
            directionValue, YGNodeLayoutGetMargin(root, YGEdgeStart));
        ASSERT_FLOAT_EQ(directionValue, YGNodeLayoutGetMargin(root, YGEdgeEnd));
        ASSERT_FLOAT_EQ(
            directionValue, YGNodeLayoutGetMargin(root, YGEdgeLeft));
        ASSERT_FLOAT_EQ(
            directionValue, YGNodeLayoutGetMargin(root, YGEdgeRight));
      }

      YGNodeFreeRecursive(root);
    }
  }
}

TEST(YogaTest, computed_auto_margin_reports_resolved_space) {
  auto makeRow = [](bool startAuto, bool endAuto, bool topAuto) {
    YGNodeRef root = YGNodeNew();
    YGNodeStyleSetWidth(root, 300);
    YGNodeStyleSetHeight(root, 100);
    YGNodeStyleSetFlexDirection(root, YGFlexDirectionRow);

    YGNodeRef item = YGNodeNew();
    YGNodeStyleSetWidth(item, 50);
    YGNodeStyleSetHeight(item, 20);
    if (startAuto) {
      YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
    }
    if (endAuto) {
      YGNodeStyleSetMarginAuto(item, YGEdgeRight);
    }
    if (topAuto) {
      YGNodeStyleSetMarginAuto(item, YGEdgeTop);
    }
    YGNodeInsertChild(root, item, 0);

    YGNodeRef sibling = YGNodeNew();
    YGNodeStyleSetWidth(sibling, 50);
    YGNodeStyleSetHeight(sibling, 20);
    YGNodeInsertChild(root, sibling, 1);

    return root;
  };

  {
    YGNodeRef root = makeRow(true, false, false);
    YGNodeRef item = YGNodeGetChild(root, 0);
    YGNodeCalculateLayout(root, 300, 100, YGDirectionLTR);
    EXPECT_FLOAT_EQ(200, YGNodeLayoutGetLeft(item));
    EXPECT_FLOAT_EQ(200, YGNodeLayoutGetMargin(item, YGEdgeLeft));
    EXPECT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeRight));
    YGNodeFreeRecursive(root);
  }

  {
    YGNodeRef root = makeRow(true, true, false);
    YGNodeRef item = YGNodeGetChild(root, 0);
    YGNodeCalculateLayout(root, 300, 100, YGDirectionLTR);
    EXPECT_FLOAT_EQ(100, YGNodeLayoutGetLeft(item));
    EXPECT_FLOAT_EQ(100, YGNodeLayoutGetMargin(item, YGEdgeLeft));
    EXPECT_FLOAT_EQ(100, YGNodeLayoutGetMargin(item, YGEdgeRight));
    YGNodeFreeRecursive(root);
  }

  {
    YGNodeRef root = makeRow(false, false, true);
    YGNodeRef item = YGNodeGetChild(root, 0);
    YGNodeCalculateLayout(root, 300, 100, YGDirectionLTR);
    EXPECT_FLOAT_EQ(80, YGNodeLayoutGetTop(item));
    EXPECT_FLOAT_EQ(80, YGNodeLayoutGetMargin(item, YGEdgeTop));
    EXPECT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeBottom));
    YGNodeFreeRecursive(root);
  }

  {
    YGNodeRef root = makeRow(true, false, false);
    YGNodeRef item = YGNodeGetChild(root, 0);
    YGNodeCalculateLayout(root, 300, 100, YGDirectionRTL);
    EXPECT_FLOAT_EQ(200, YGNodeLayoutGetMargin(item, YGEdgeLeft));
    EXPECT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeRight));
    YGNodeFreeRecursive(root);
  }
}
