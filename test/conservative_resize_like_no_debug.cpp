// SPDX-FileCopyrightText: The Eigen Authors
// SPDX-License-Identifier: MPL-2.0

#include "main.h"

#ifndef EIGEN_NO_DEBUG
#error This test requires EIGEN_NO_DEBUG.
#endif

EIGEN_DECLARE_TEST(conservative_resize_like_no_debug) {
  using MatrixType = Matrix<double, 4, Dynamic, ColMajor>;
  MatrixType m = MatrixType::Ones(4, 1);
  const Index cols = NumTraits<Index>::highest() / 2 + 3;
  // The unchecked product wraps to eight coefficients. Reject it before resizing or reading the expression.
  const auto source = MatrixType::NullaryExpr(4, cols, []() {
    VERIFY(false && "overflowing source was evaluated");
    return 0.0;
  });
  bool threw = false;
  try {
    m.conservativeResizeLike(source);
  } catch (const std::bad_alloc&) {
    threw = true;
  }
  VERIFY(threw);
  VERIFY_IS_EQUAL(m, MatrixType::Ones(4, 1));
}
