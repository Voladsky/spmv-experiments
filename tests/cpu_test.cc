#include <gtest/gtest.h>
#include "containers.h"

// Matrix:
// [ 1  0  3 ]
// [ 0  5  0 ]
// [ 7  0  9 ]

// Vector: [2, 4, 6]
// Expected result: [20, 20, 68]

TEST(SpMVTest, BasicMultiplication) {
    SparseMatrix A(3, 3);
    A.add({0, 0, 1.0});
    A.add({0, 2, 3.0});
    A.add({1, 1, 5.0});
    A.add({2, 0, 7.0});
    A.add({2, 2, 9.0});

    DenseVector x = { 2.0, 4.0, 6.0 };
    DenseVector y = A * x;
    DenseVector expected = { 20.0, 20.0, 68.0 };

    for (int i = 0; i < y.size(); ++i) {
        EXPECT_DOUBLE_EQ(y[i], expected[i]);
    }
}
