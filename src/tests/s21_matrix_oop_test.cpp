#include "../s21_matrix_oop.h"

#include <gtest/gtest.h>

TEST(MatrixTest, CreateInvalidSize) {
  EXPECT_THROW(S21Matrix m(0, 5), std::invalid_argument);
  EXPECT_THROW(S21Matrix m(5, 0), std::invalid_argument);
  EXPECT_THROW(S21Matrix m(0, 0), std::invalid_argument);
}

TEST(MatrixConstructorTest, CreateEmptyMatrix) {
  ASSERT_THROW(S21Matrix(0, 0), std::invalid_argument);
}

TEST(MatrixTest, CreateValidSize) {
  EXPECT_NO_THROW(S21Matrix m(1, 1));
  EXPECT_NO_THROW(S21Matrix m(123, 121));
  EXPECT_NO_THROW(S21Matrix m(7, 1));
  S21Matrix m(3, 3);
  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_EQ(m.GetCols(), 3);
}

TEST(MatrixDefaultConstructorTest, ValidCreation) {
  S21Matrix m;
  // check size
  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_EQ(m.GetCols(), 3);
  // check init by 0
  for (size_t i = 0; i < 3; ++i) {
    for (size_t j = 0; j < 3; ++j) {
      EXPECT_DOUBLE_EQ(m(i, j), 0.0);
    }
  }
}

TEST(MatrixDestructorTest, MemoryManagement) {
  {
    S21Matrix m(100, 100);
    // fill by some value
    for (size_t i = 0; i < 100; ++i) {
      for (size_t j = 0; j < 100; ++j) {
        m(i, j) = i * 100.0 + j;
      }
    }
  }
  // check leaks by valgrind
  SUCCEED();
}

TEST(MatrixCopyConstructorTest, ValidCopy) {
  S21Matrix original(2, 2);
  original(0, 0) = 1.0;
  original(0, 1) = 2.0;
  original(1, 0) = 3.0;
  original(1, 1) = 4.0;
  S21Matrix copy(original);
  // check size
  EXPECT_EQ(copy.GetRows(), 2);
  EXPECT_EQ(copy.GetCols(), 2);
  // check content
  EXPECT_DOUBLE_EQ(copy(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(copy(0, 1), 2.0);
  EXPECT_DOUBLE_EQ(copy(1, 0), 3.0);
  EXPECT_DOUBLE_EQ(copy(1, 1), 4.0);
  // change original
  original(0, 0) = 5.0;
  // check the copy didn't change
  EXPECT_DOUBLE_EQ(copy(0, 0), 1.0);
}

TEST(MatrixTest, EqMatrixBasic) {
  S21Matrix a(2, 2);
  S21Matrix b(2, 2);
  a(0, 0) = 1.5;
  a(0, 1) = 2.5;
  a(1, 0) = 3.5;
  a(1, 1) = 4.5;
  b(0, 0) = 1.5;
  b(0, 1) = 2.5;
  b(1, 0) = 3.5;
  b(1, 1) = 4.5;
  EXPECT_TRUE(a.EqMatrix(b));
}

TEST(MatrixOperatorTest, EqOperatorValid) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  m1(0, 0) = 3;
  m2(0, 0) = 3.;
  EXPECT_TRUE(m1 == m2);
}

TEST(MatrixTest, EqMatrixDifferentValues) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  m1(0, 0) = 3;
  m1(0, 1) = 3;
  m1(1, 0) = 3;
  m1(1, 1) = 3.000001;
  m2(0, 0) = 3;
  m2(0, 1) = 3;
  m2(1, 0) = 3;
  m2(1, 1) = 3.;
  EXPECT_FALSE(m1 == m2);
}

TEST(MatrixTest, EqMatrixNearEqual) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  m1(0, 0) = 3;
  m1(0, 1) = 3;
  m1(1, 0) = 3;
  m1(1, 1) = 3.00000001;
  m2(0, 0) = 3.;
  m2(0, 1) = 3.0000001;
  m2(1, 0) = 3.;
  m2(1, 1) = 3.;
  EXPECT_TRUE(m1.EqMatrix(m2));
}

TEST(MatrixTest, EqMatrixPrecision) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  m1(0, 0) = 0;
  m1(0, 1) = 3.001;
  m1(1, 0) = 2. / 3;
  m1(1, 1) = 777.0000001;
  m2(0, 0) = 0.;
  m2(0, 1) = 3.001;
  m2(1, 0) = 2. / 3;
  m2(1, 1) = 777;
  EXPECT_TRUE(m1 == m2);
}

TEST(MatrixTest, EqMatrixLargeEqual) {
  S21Matrix m1(7, 12);
  S21Matrix m2(7, 12);
  for (int i = 0; i < 7; i++) {
    for (int j = 0; j < 12; j++) {
      double val = 0.5 * (i + j);
      m1(i, j) = val;
      m2(i, j) = val;
    }
  }
  EXPECT_TRUE(m1.EqMatrix(m2));
}

TEST(MatrixTest, EqMatrixLargeDifferent) {
  S21Matrix m1(77, 31);
  S21Matrix m2(77, 31);
  for (int i = 0; i < 77; i++) {
    for (int j = 0; j < 31; j++) {
      m1(i, j) = 0.5 * (i + j);
      m2(i, j) = 1.5 * (i + j);
    }
  }
  EXPECT_FALSE(m1 == m2);
}

TEST(MatrixTest, EqMatrixDifferentDimensions) {
  S21Matrix m1(77, 33);
  S21Matrix m2(77, 31);
  for (int i = 0; i < 77; i++) {
    for (int j = 0; j < 33; j++) m1(i, j) = 0.5 * (i + j);
    for (int j = 0; j < 31; j++) m2(i, j) = 0.5 * (i + j);
  }
  EXPECT_FALSE(m1.EqMatrix(m2));
}

TEST(MatrixTest, EqMatrixNullComparison) {
  S21Matrix m1(1, 1);
  m1(0, 0) = 3;
  // cmp with uninitialized matrix
  S21Matrix m2;
  EXPECT_FALSE(m1 == m2);
  // cmp with def matrix
  EXPECT_FALSE(m1.EqMatrix(S21Matrix()));
}

TEST(MatrixTest, EqMatrixAdvanced) {
  S21Matrix a(2, 2);
  S21Matrix b(2, 2);
  a(0, 0) = 1.0;
  a(0, 1) = 2.0;
  a(1, 0) = 3.0;
  a(1, 1) = 4.0;
  b(0, 0) = 1.0;
  b(0, 1) = 2.0;
  b(1, 0) = 3.0;
  b(1, 1) = 4.0000001;
  EXPECT_FALSE(a.EqMatrix(b));
}

TEST(MatrixTest, SumMatrixValid) {
  S21Matrix a(1, 1);
  S21Matrix b(1, 1);
  a(0, 0) = 77.7;
  b(0, 0) = 538.3;
  a.SumMatrix(b);
  EXPECT_DOUBLE_EQ(a(0, 0), 616.0);
}

TEST(MatrixTest, SumMatrixInvalid) {
  S21Matrix a(2, 3);
  S21Matrix b(3, 2);
  EXPECT_THROW(a.SumMatrix(b), std::invalid_argument);
}

TEST(MatrixSumTest, SumValid1x1) {
  S21Matrix m1(1, 1);
  S21Matrix m2(1, 1);
  S21Matrix expected(1, 1);
  m1(0, 0) = 77.7;
  m2(0, 0) = 538.3;
  expected(0, 0) = 616.0;
  m1.SumMatrix(m2);
  EXPECT_TRUE(m1 == expected);
}

TEST(MatrixSumTest, SumValid77x13) {
  size_t rows = 77;
  size_t cols = 13;
  S21Matrix m1(rows, cols);
  S21Matrix m2(rows, cols);
  S21Matrix expected(rows, cols);
  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j) {
      m1(i, j) = 1.5 * i;
      m2(i, j) = 0.5 + j;
      expected(i, j) = 1.5 * i + 0.5 + j;
    }
  }
  m1.SumMatrix(m2);
  EXPECT_TRUE(m1 == expected);
}

TEST(MatrixSumTest, SumInvalidDimensions) {
  S21Matrix m1(7, 13);
  S21Matrix m2(77, 13);
  EXPECT_THROW(m1.SumMatrix(m2), std::invalid_argument);
}

TEST(MatrixSumTest, SumWithInvalidMatrix) {
  EXPECT_THROW(
      {
        S21Matrix m1(77, 13);
        S21Matrix m2(77, 0);  // wrong size
        m1.SumMatrix(m2);
      },
      std::invalid_argument);
}

TEST(MatrixOperatorTest, PlusAssignmentValid) {
  S21Matrix m1(1, 1);
  S21Matrix m2(1, 1);
  S21Matrix expected(1, 1);
  m1(0, 0) = 10.5;
  m2(0, 0) = 20.5;
  expected(0, 0) = 31.0;
  m1 += m2;
  EXPECT_TRUE(m1 == expected);
}

TEST(MatrixOperatorTest, PlusOperatorValid) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  S21Matrix expected(2, 2);
  m1(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m1(1, 0) = 3.0;
  m1(1, 1) = 4.0;
  m2(0, 0) = 0.5;
  m2(0, 1) = 1.5;
  m2(1, 0) = 2.5;
  m2(1, 1) = 3.5;
  expected(0, 0) = 1.5;
  expected(0, 1) = 3.5;
  expected(1, 0) = 5.5;
  expected(1, 1) = 7.5;
  S21Matrix result = m1 + m2;
  EXPECT_TRUE(result == expected);
}

TEST(MatrixOperatorTest, PlusOperatorInvalid) {
  S21Matrix m1(3, 3);
  S21Matrix m2(2, 2);
  EXPECT_THROW({ S21Matrix result = m1 + m2; }, std::invalid_argument);
}

TEST(MatrixOperatorTest, PlusAssignmentInvalid) {
  S21Matrix m1(4, 4);
  S21Matrix m2(4, 5);
  EXPECT_THROW(m1 += m2, std::invalid_argument);
}

TEST(MatrixTest, SubMatrixValid1x1) {
  S21Matrix m1(1, 1);
  S21Matrix m2(1, 1);
  S21Matrix expected(1, 1);
  m1(0, 0) = 77.7;
  m2(0, 0) = 538.3;
  expected(0, 0) = -460.6;
  m1.SubMatrix(m2);
  EXPECT_TRUE(m1 == expected);
}

TEST(MatrixTest, SubMatrixValid77x13) {
  size_t rows = 77;
  size_t cols = 13;
  S21Matrix m1(rows, cols);
  S21Matrix m2(rows, cols);
  S21Matrix expected(rows, cols);
  // fill matrices
  for (size_t i = 0; i < rows; i++) {
    for (size_t j = 0; j < cols; j++) {
      m1(i, j) = 1.5 * i;
      m2(i, j) = 0.5 + j;
      expected(i, j) = 1.5 * i - (0.5 + j);
    }
  }
  m1.SubMatrix(m2);
  EXPECT_TRUE(m1 == expected);
}

TEST(MatrixTest, SubMatrixInvalidDimensions) {
  S21Matrix m1(7, 13);
  S21Matrix m2(77, 13);
  // fill matrices
  for (size_t i = 0; i < 7; i++) {
    for (size_t j = 0; j < 13; j++) {
      m1(i, j) = 1.5 * i;
    }
  }
  for (size_t i = 0; i < 77; i++) {
    for (size_t j = 0; j < 13; j++) {
      m2(i, j) = 0.5 + j;
    }
  }
  EXPECT_THROW(m1.SubMatrix(m2), std::invalid_argument);
}

TEST(MatrixTest, OperatorMinusEqualValid) {
  S21Matrix m1(1, 1);
  S21Matrix m2(1, 1);
  S21Matrix expected(1, 1);
  m1(0, 0) = 10.5;
  m2(0, 0) = 3.2;
  expected(0, 0) = 7.3;
  m1 -= m2;
  EXPECT_TRUE(m1 == expected);
}

TEST(MatrixTest, OperatorMinusValid) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  S21Matrix expected(2, 2);
  m1(0, 0) = 5.0;
  m1(0, 1) = 6.0;
  m1(1, 0) = 7.0;
  m1(1, 1) = 8.0;
  m2(0, 0) = 1.0;
  m2(0, 1) = 2.0;
  m2(1, 0) = 3.0;
  m2(1, 1) = 4.0;
  expected(0, 0) = 4.0;
  expected(0, 1) = 4.0;
  expected(1, 0) = 4.0;
  expected(1, 1) = 4.0;
  S21Matrix result = m1 - m2;
  EXPECT_TRUE(result == expected);
}

TEST(MatrixTest, OperatorMinusInvalidDimensions) {
  S21Matrix m1(3, 3);
  S21Matrix m2(2, 2);
  EXPECT_THROW({ S21Matrix result = m1 - m2; }, std::invalid_argument);
}

TEST(MulNumberTest, SingleElement) {
  S21Matrix m(1, 1);
  m(0, 0) = 77.7;
  double num = 538.3;
  double expected_value = 41825.91;
  m.MulNumber(num);
  EXPECT_NEAR(m(0, 0), expected_value, EPS);
}

TEST(MulNumberTest, LargeMatrix) {
  size_t rows = 77;
  size_t cols = 13;
  S21Matrix m(rows, cols);
  S21Matrix expected(rows, cols);
  double num = 7.77;
  // fill matrix and true_result
  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j) {
      double value = 1.5 * i;
      m(i, j) = value;
      expected(i, j) = value * num;
    }
  }
  m.MulNumber(num);
  EXPECT_TRUE(m == expected);
}

TEST(MulNumberTest, InvalidMatrixCreation) {
  EXPECT_THROW(S21Matrix m(0, 13), std::invalid_argument);
}

TEST(MulNumberOperatorTest, OperatorMulAssign) {
  S21Matrix m(2, 2);
  m(0, 0) = 1.0;
  m(0, 1) = 2.0;
  m(1, 0) = 3.0;
  m(1, 1) = 4.0;
  double num = 2.0;
  m *= num;
  EXPECT_DOUBLE_EQ(m(0, 0), 2.0);
  EXPECT_DOUBLE_EQ(m(0, 1), 4.0);
  EXPECT_DOUBLE_EQ(m(1, 0), 6.0);
  EXPECT_DOUBLE_EQ(m(1, 1), 8.0);
}

TEST(MulNumberOperatorTest, OperatorMul) {
  S21Matrix m(2, 2);
  m(0, 0) = 1.0;
  m(0, 1) = 2.0;
  m(1, 0) = 3.0;
  m(1, 1) = 4.0;
  S21Matrix original = m;
  double num = 3.0;
  S21Matrix result = m * num;
  EXPECT_DOUBLE_EQ(result(0, 0), 3.0);
  EXPECT_DOUBLE_EQ(result(0, 1), 6.0);
  EXPECT_DOUBLE_EQ(result(1, 0), 9.0);
  EXPECT_DOUBLE_EQ(result(1, 1), 12.0);
  EXPECT_TRUE(m == original);
}

TEST(MatrixTest, OperatorMinusEqualInvalidDimensions) {
  S21Matrix m1(4, 4);
  S21Matrix m2(3, 3);
  EXPECT_THROW(m1 -= m2, std::invalid_argument);
}

TEST(MatrixMulTest, ValidMultiplication) {
  S21Matrix matrix1(3, 2);
  S21Matrix matrix2(2, 3);
  matrix1(0, 0) = 6.0;
  matrix1(0, 1) = 5.0;
  matrix1(1, 0) = 4.0;
  matrix1(1, 1) = 3.0;
  matrix1(2, 0) = 2.0;
  matrix1(2, 1) = 1.0;
  matrix2(0, 0) = 1.0;
  matrix2(0, 1) = 2.0;
  matrix2(0, 2) = 3.0;
  matrix2(1, 0) = 4.0;
  matrix2(1, 1) = 5.0;
  matrix2(1, 2) = 6.0;
  S21Matrix expected(3, 3);
  expected(0, 0) = 26.0;
  expected(0, 1) = 37.0;
  expected(0, 2) = 48.0;
  expected(1, 0) = 16.0;
  expected(1, 1) = 23.0;
  expected(1, 2) = 30.0;
  expected(2, 0) = 6.0;
  expected(2, 1) = 9.0;
  expected(2, 2) = 12.0;
  // MulMatrix
  S21Matrix result1 = matrix1;
  result1.MulMatrix(matrix2);
  EXPECT_TRUE(result1 == expected);
  // *=
  S21Matrix result2 = matrix1;
  result2 *= matrix2;
  EXPECT_TRUE(result2 == expected);
  // *
  S21Matrix result3 = matrix1 * matrix2;
  EXPECT_TRUE(result3 == expected);
}

TEST(MatrixMulTest, IncompatibleSizes) {
  S21Matrix matrix1(2, 3);
  S21Matrix matrix2(2, 2);
  matrix1(0, 0) = 1.1;
  matrix1(0, 1) = 2.2;
  matrix1(0, 2) = -2.0;
  matrix1(1, 0) = 3.3;
  matrix1(1, 1) = 4.4;
  matrix1(1, 2) = 2.0;
  matrix2(0, 0) = 0.0;
  matrix2(0, 1) = 2.2;
  matrix2(1, 0) = 8.3;
  matrix2(1, 1) = -32.2;
  // MulMatrix
  S21Matrix result1 = matrix1;
  EXPECT_THROW(result1.MulMatrix(matrix2), std::invalid_argument);
  // *=
  S21Matrix result2 = matrix1;
  EXPECT_THROW(result2 *= matrix2, std::invalid_argument);
  // *
  EXPECT_THROW(matrix1 * matrix2, std::invalid_argument);
}

TEST(MatrixMulTest, CommutativeProperty) {
  S21Matrix A(2, 2);
  S21Matrix B(2, 2);
  A(0, 0) = 1;
  A(0, 1) = 2;
  A(1, 0) = 3;
  A(1, 1) = 4;
  B(0, 0) = 5;
  B(0, 1) = 6;
  B(1, 0) = 7;
  B(1, 1) = 8;
  S21Matrix AB = A * B;
  S21Matrix BA = B * A;
  EXPECT_FALSE(AB == BA);
}

TEST(MatrixMulTest, IdentityMatrix) {
  S21Matrix A(3, 3);
  S21Matrix I(3, 3);
  A(0, 0) = 2.5;
  A(0, 1) = -1.8;
  A(0, 2) = 3.0;
  A(1, 0) = 0.4;
  A(1, 1) = 5.2;
  A(1, 2) = -7.1;
  A(2, 0) = 8.0;
  A(2, 1) = -3.5;
  A(2, 2) = 1.2;
  for (size_t i = 0; i < 3; ++i) I(i, i) = 1.0;
  S21Matrix result = A * I;
  EXPECT_TRUE(result == A);
}

TEST(MatrixMulTest, AssociativeProperty) {
  S21Matrix A(2, 3);
  S21Matrix B(3, 2);
  S21Matrix C(2, 2);
  A(0, 0) = 1.0;
  A(0, 1) = 2.0;
  A(0, 2) = 3.0;
  A(1, 0) = 4.0;
  A(1, 1) = 5.0;
  A(1, 2) = 6.0;
  B(0, 0) = 0.5;
  B(0, 1) = -1.0;
  B(1, 0) = 1.5;
  B(1, 1) = 2.0;
  B(2, 0) = -2.0;
  B(2, 1) = 3.0;
  C(0, 0) = 2.0;
  C(0, 1) = -3.0;
  C(1, 0) = 1.0;
  C(1, 1) = 4.0;
  // (A * B) * C
  S21Matrix AB = A * B;
  S21Matrix left = AB * C;
  // A * (B * C)
  S21Matrix BC = B * C;
  S21Matrix right = A * BC;
  EXPECT_TRUE(left == right);
  S21Matrix expected(2, 2);
  expected(0, 0) = 7.0;
  expected(0, 1) = 55.5;
  expected(1, 0) = 19.0;
  expected(1, 1) = 103.5;
  EXPECT_TRUE(left == expected);
}

TEST(MatrixMulTest, NullArgument) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 0.0;
  matrix1(0, 1) = 2.2;
  matrix1(1, 0) = 8.3;
  matrix1(1, 1) = -32.2;
  // MulMatrix
  S21Matrix result1 = matrix1;
  EXPECT_THROW(result1.MulMatrix(S21Matrix()), std::invalid_argument);
  // *=
  S21Matrix result2 = matrix1;
  EXPECT_THROW(result2 *= S21Matrix(), std::invalid_argument);
  // *
  EXPECT_THROW(matrix1 * S21Matrix(), std::invalid_argument);
}

TEST(MatrixTransposeTest, Transpose3x2Matrix) {
  S21Matrix matrix(3, 2);
  matrix(0, 0) = 1.1;
  matrix(0, 1) = 4.4;
  matrix(1, 0) = 2.2;
  matrix(1, 1) = 5.5;
  matrix(2, 0) = 3.3;
  matrix(2, 1) = 6.6;
  S21Matrix true_result(2, 3);
  true_result(0, 0) = 1.1;
  true_result(0, 1) = 2.2;
  true_result(0, 2) = 3.3;
  true_result(1, 0) = 4.4;
  true_result(1, 1) = 5.5;
  true_result(1, 2) = 6.6;
  S21Matrix result = matrix.Transpose();
  ASSERT_TRUE(result == true_result);
}

TEST(MatrixTransposeTest, Transpose2x3Matrix) {
  S21Matrix matrix(2, 3);
  matrix(0, 0) = 1.1;
  matrix(0, 1) = 2.2;
  matrix(0, 2) = 3.3;
  matrix(1, 0) = 4.4;
  matrix(1, 1) = 5.5;
  matrix(1, 2) = 6.6;
  S21Matrix true_result(3, 2);
  true_result(0, 0) = 1.1;
  true_result(0, 1) = 4.4;
  true_result(1, 0) = 2.2;
  true_result(1, 1) = 5.5;
  true_result(2, 0) = 3.3;
  true_result(2, 1) = 6.6;
  S21Matrix result = matrix.Transpose();
  ASSERT_TRUE(result == true_result);
}

TEST(MatrixTransposeTest, TransposeAfterMove) {
  S21Matrix matrix(2, 2);
  matrix(0, 0) = 1.0;
  matrix(0, 1) = 2.0;
  matrix(1, 0) = 3.0;
  matrix(1, 1) = 4.0;
  S21Matrix moved(std::move(matrix));
  S21Matrix result = moved.Transpose();
  S21Matrix expected(2, 2);
  expected(0, 0) = 1.0;
  expected(0, 1) = 3.0;
  expected(1, 0) = 2.0;
  expected(1, 1) = 4.0;
  ASSERT_TRUE(result == expected);
}

TEST(MatrixTransposeTest, Transpose1x1Matrix) {
  S21Matrix matrix(1, 1);
  matrix(0, 0) = 5.5;
  S21Matrix result = matrix.Transpose();
  ASSERT_TRUE(result == matrix);
}

TEST(MatrixTransposeTest, OriginalUnchanged) {
  S21Matrix original(2, 2);
  original(0, 0) = 1.0;
  original(0, 1) = 2.0;
  original(1, 0) = 3.0;
  original(1, 1) = 4.0;
  S21Matrix copy = original;
  original.Transpose();
  ASSERT_TRUE(original == copy);
}

TEST(MatrixCalcComplementsTest, Valid3x3) {
  S21Matrix matrix(3, 3);
  S21Matrix true_result(3, 3);
  matrix(0, 0) = -1.1;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(1, 0) = 4.0;
  matrix(1, 1) = -7.7;
  matrix(1, 2) = 9.0;
  matrix(2, 0) = 87.0;
  matrix(2, 1) = 65.0;
  matrix(2, 2) = -43.43;
  true_result(0, 0) = -250.589;
  true_result(0, 1) = 956.72;
  true_result(0, 2) = 929.9;
  true_result(1, 0) = 281.86;
  true_result(1, 1) = -213.227;
  true_result(1, 2) = 245.5;
  true_result(2, 0) = 41.1;
  true_result(2, 1) = 21.9;
  true_result(2, 2) = 0.47;
  S21Matrix result = matrix.CalcComplements();
  // cmp with EPS 1e-3 check round error
  for (size_t i = 0; i < 3; ++i) {
    for (size_t j = 0; j < 3; ++j) {
      EXPECT_NEAR(result(i, j), true_result(i, j), 1e-3);
    }
  }
}

TEST(MatrixCalcComplementsTest, NonSquareMatrix) {
  S21Matrix matrix(2, 3);
  EXPECT_THROW(matrix.CalcComplements(), std::invalid_argument);
}

TEST(MatrixCalcComplementsTest, Matrix1x1) {
  S21Matrix matrix(1, 1);
  matrix(0, 0) = 1.1;
  S21Matrix result = matrix.CalcComplements();
  EXPECT_EQ(result(0, 0), 1.0);
}

TEST(MatrixCalcComplementsTest, InvalidSize) {
  EXPECT_THROW(S21Matrix matrix(0, 5), std::invalid_argument);
}

TEST(MatrixCalcComplementsTest, Valid2x2) {
  S21Matrix matrix(2, 2);
  S21Matrix true_result(2, 2);
  matrix(0, 0) = 1;
  matrix(0, 1) = 2;
  matrix(1, 0) = 3;
  matrix(1, 1) = 4;
  true_result(0, 0) = 4;
  true_result(0, 1) = -3;
  true_result(1, 0) = -2;
  true_result(1, 1) = 1;
  S21Matrix result = matrix.CalcComplements();
  EXPECT_EQ(result(0, 0), true_result(0, 0));
  EXPECT_EQ(result(0, 1), true_result(0, 1));
  EXPECT_EQ(result(1, 0), true_result(1, 0));
  EXPECT_EQ(result(1, 1), true_result(1, 1));
}

TEST(MatrixDeterminantTest, Basic2x2) {
  S21Matrix matrix(2, 2);
  matrix(0, 0) = 1.0;
  matrix(0, 1) = 2.0;
  matrix(1, 0) = 3.0;
  matrix(1, 1) = 4.0;
  EXPECT_NEAR(matrix.Determinant(), -2.0, EPS);
}

TEST(MatrixDeterminantTest, ZeroDeterminant4x4) {
  S21Matrix matrix(4, 4);
  matrix(0, 0) = 1.0;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 2.0;
  matrix(0, 3) = 1.0;
  matrix(1, 0) = 5.0;
  matrix(1, 1) = 4.0;
  matrix(1, 2) = 4.0;
  matrix(1, 3) = 5.0;
  matrix(2, 0) = 7.0;
  matrix(2, 1) = 8.0;
  matrix(2, 2) = 8.0;
  matrix(2, 3) = 7.0;
  matrix(3, 0) = 111.0;
  matrix(3, 1) = 222.0;
  matrix(3, 2) = 333.0;
  matrix(3, 3) = 444.0;
  EXPECT_NEAR(matrix.Determinant(), 0.0, EPS);
}

TEST(MatrixDeterminantTest, SingleElement) {
  S21Matrix matrix(1, 1);
  matrix(0, 0) = -1.6784684687;
  EXPECT_NEAR(matrix.Determinant(), -1.6784684687, EPS);
}

TEST(MatrixDeterminantTest, NonSquareMatrix) {
  S21Matrix matrix(1, 3);
  EXPECT_THROW(matrix.Determinant(), std::invalid_argument);
}

TEST(MatrixDeterminantTest, Complex4x4) {
  S21Matrix matrix(4, 4);
  matrix(0, 0) = 0.0;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(0, 3) = 4.0;
  matrix(1, 0) = 0.0;
  matrix(1, 1) = 7.0;
  matrix(1, 2) = 7.0;
  matrix(1, 3) = 7.0;
  matrix(2, 0) = 1.0;
  matrix(2, 1) = 8.0;
  matrix(2, 2) = 88.0;
  matrix(2, 3) = 8.0;
  matrix(3, 0) = 3.0;
  matrix(3, 1) = 3.0;
  matrix(3, 2) = 3.0;
  matrix(3, 3) = 3.0;
  EXPECT_NEAR(matrix.Determinant(), -3360.0, EPS);
}

TEST(MatrixDeterminantTest, Large5x5) {
  S21Matrix matrix(5, 5);
  matrix(0, 0) = 0.0;
  matrix(0, 1) = 1.0;
  matrix(0, 2) = 2.0;
  matrix(0, 3) = 3.0;
  matrix(0, 4) = 4.0;
  matrix(1, 0) = 0.0;
  matrix(1, 1) = 4.0;
  matrix(1, 2) = 3.0;
  matrix(1, 3) = 2.0;
  matrix(1, 4) = 1.0;
  matrix(2, 0) = 7.0;
  matrix(2, 1) = 7.0;
  matrix(2, 2) = 7.0;
  matrix(2, 3) = 77.0;
  matrix(2, 4) = 7.0;
  matrix(3, 0) = 9.0;
  matrix(3, 1) = 7.0;
  matrix(3, 2) = 5.0;
  matrix(3, 3) = 15.0;
  matrix(3, 4) = 1.0;
  matrix(4, 0) = 1.0;
  matrix(4, 1) = 6.0;
  matrix(4, 2) = 4.0;
  matrix(4, 3) = 4.0;
  matrix(4, 4) = 4.0;
  EXPECT_NEAR(matrix.Determinant(), 10920.0, EPS);
}

TEST(MatrixDeterminantTest, Special3x3_Case1) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = 0.0;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(1, 0) = 0.0;
  matrix(1, 1) = 7.0;
  matrix(1, 2) = 7.0;
  matrix(2, 0) = 1.0;
  matrix(2, 1) = 8.0;
  matrix(2, 2) = 88.0;
  EXPECT_NEAR(matrix.Determinant(), -7.0, EPS);
}

TEST(MatrixDeterminantTest, Special3x3_Case2) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = 0.0;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(1, 0) = 1.0;
  matrix(1, 1) = 8.0;
  matrix(1, 2) = 88.0;
  matrix(2, 0) = 0.0;
  matrix(2, 1) = 7.0;
  matrix(2, 2) = 7.0;
  EXPECT_NEAR(matrix.Determinant(), 7.0, EPS);
}

TEST(MatrixDeterminantTest, NegativeValue) {
  S21Matrix matrix(1, 1);
  matrix(0, 0) = -5.77;
  EXPECT_NEAR(matrix.Determinant(), -5.77, EPS);
}

TEST(MatrixDeterminantTest, ZeroColumn) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = 0.0;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(1, 0) = 0.0;
  matrix(1, 1) = 8.0;
  matrix(1, 2) = 88.0;
  matrix(2, 0) = 0.0;
  matrix(2, 1) = 7.0;
  matrix(2, 2) = 7.0;
  EXPECT_NEAR(matrix.Determinant(), 0.0, EPS);
}

TEST(MatrixDeterminantTest, LinearDependence) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = 1.0;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(1, 0) = 33.0;
  matrix(1, 1) = 66.0;
  matrix(1, 2) = 99.0;
  matrix(2, 0) = -5.0;
  matrix(2, 1) = -10.0;
  matrix(2, 2) = -15.0;
  EXPECT_NEAR(matrix.Determinant(), 0.0, EPS);
}

TEST(MatrixDeterminantTest, Permutation2x2) {
  S21Matrix matrix(2, 2);
  matrix(0, 0) = 0.0;
  matrix(0, 1) = 1.0;
  matrix(1, 0) = 1.0;
  matrix(1, 1) = 0.0;
  EXPECT_NEAR(matrix.Determinant(), -1.0, EPS);
}

TEST(MatrixDeterminantTest, Specific3x3) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = 2.0;
  matrix(0, 1) = 5.0;
  matrix(0, 2) = 7.0;
  matrix(1, 0) = 6.0;
  matrix(1, 1) = 3.0;
  matrix(1, 2) = 4.0;
  matrix(2, 0) = 5.0;
  matrix(2, 1) = -2.0;
  matrix(2, 2) = -3.0;
  EXPECT_NEAR(matrix.Determinant(), -1.0, EPS);
}

TEST(MatrixDeterminantTest, DeterminantBasic) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  EXPECT_NEAR(m.Determinant(), -2.0, EPS);
}

TEST(InverseMatrixTest, InverseMatrixValid) {
  S21Matrix m(3, 3);
  m(0, 0) = 2;
  m(0, 1) = 5;
  m(0, 2) = 7;
  m(1, 0) = 6;
  m(1, 1) = 3;
  m(1, 2) = 4;
  m(2, 0) = 5;
  m(2, 1) = -2;
  m(2, 2) = -3;
  S21Matrix inv = m.InverseMatrix();
  // m * inv = 1 0 0
  //           0 1 0
  //           0 0 1
  S21Matrix identity = m * inv;
  for (size_t i = 0; i < 3; ++i) {
    for (size_t j = 0; j < 3; ++j) {
      if (i == j) {
        EXPECT_NEAR(identity(i, j), 1.0, EPS);
      } else {
        EXPECT_NEAR(identity(i, j), 0.0, EPS);
      }
    }
  }
}

TEST(InverseMatrixTest, Valid3x1) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = 1.0;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(1, 0) = 4.0;
  matrix(1, 1) = 7.0;
  matrix(1, 2) = 9.0;
  matrix(2, 0) = 87.0;
  matrix(2, 1) = 65.0;
  matrix(2, 2) = 43.0;
  S21Matrix true_result(3, 3);
  true_result(0, 0) = 284.0 / 109.0;
  true_result(0, 1) = -1.0;
  true_result(0, 2) = 3.0 / 109.0;
  true_result(1, 0) = -611.0 / 109.0;
  true_result(1, 1) = 2.0;
  true_result(1, 2) = -3.0 / 109.0;
  true_result(2, 0) = 349.0 / 109.0;
  true_result(2, 1) = -1.0;
  true_result(2, 2) = 1.0 / 109.0;
  S21Matrix result = matrix.InverseMatrix();
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      EXPECT_NEAR(result(i, j), true_result(i, j), EPS);
    }
  }
}

TEST(InverseMatrixTest, Valid3x2) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = -1.1;
  matrix(0, 1) = 2.0;
  matrix(0, 2) = 3.0;
  matrix(1, 0) = 4.0;
  matrix(1, 1) = -7.7;
  matrix(1, 2) = 9.0;
  matrix(2, 0) = 87.0;
  matrix(2, 1) = 65.0;
  matrix(2, 2) = -43.43;
  S21Matrix true_result(3, 3);
  true_result(0, 0) = -2505890.0 / 49787879.0;
  true_result(0, 1) = 2818600.0 / 49787879.0;
  true_result(0, 2) = 411000.0 / 49787879.0;
  true_result(1, 0) = 9567200.0 / 49787879.0;
  true_result(1, 1) = -2132270.0 / 49787879.0;
  true_result(1, 2) = 219000.0 / 49787879.0;
  true_result(2, 0) = 9299000.0 / 49787879.0;
  true_result(2, 1) = 2455000.0 / 49787879.0;
  true_result(2, 2) = 4700.0 / 49787879.0;
  S21Matrix result = matrix.InverseMatrix();
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      EXPECT_NEAR(result(i, j), true_result(i, j), EPS);
    }
  }
}

TEST(InverseMatrixTest, NonSquareMatrix) {
  S21Matrix matrix(1, 2);
  matrix(0, 0) = -1.1;
  matrix(0, 1) = 4.0;
  EXPECT_THROW(matrix.InverseMatrix(), std::invalid_argument);
}

TEST(InverseMatrixTest, Matrix1x1) {
  S21Matrix matrix(1, 1);
  matrix(0, 0) = -1.1;
  S21Matrix result = matrix.InverseMatrix();
  EXPECT_NEAR(result(0, 0), 1.0 / -1.1, EPS);
}

TEST(InverseMatrixTest, SingularMatrix) {
  S21Matrix matrix(2, 2);
  matrix(0, 0) = 1.1;
  matrix(0, 1) = 2.0;
  matrix(1, 0) = 2.2;
  matrix(1, 1) = 4.0;
  EXPECT_THROW(matrix.InverseMatrix(), std::logic_error);
}

TEST(GetRowsTest, ReturnsInitialRows) {
  S21Matrix m(3, 5);
  EXPECT_EQ(m.GetRows(), 3);
}

TEST(GetRowsTest, ReturnsRowsAfterSetRows) {
  S21Matrix m(4, 4);
  m.SetRows(7);
  EXPECT_EQ(m.GetRows(), 7);
}

TEST(GetRowsTest, ReturnsOneForOneByOneMatrix) {
  S21Matrix m(1, 1);
  EXPECT_EQ(m.GetRows(), 1);
}

TEST(GetColsTest, ReturnsInitialCols) {
  S21Matrix m(3, 5);
  EXPECT_EQ(m.GetCols(), 5);
}

TEST(GetColsTest, ReturnsColsAfterSetCols) {
  S21Matrix m(4, 4);
  m.SetCols(8);
  EXPECT_EQ(m.GetCols(), 8);
}

TEST(GetColsTest, ReturnsOneForOneByOneMatrix) {
  S21Matrix m(1, 1);
  EXPECT_EQ(m.GetCols(), 1);
}

TEST(SetRowsTest, IncreasesRowsAndPreservesData) {
  S21Matrix m(2, 2);
  m(0, 0) = 1.0;
  m(0, 1) = 2.0;
  m(1, 0) = 3.0;
  m(1, 1) = 4.0;
  m.SetRows(3);
  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_DOUBLE_EQ(m(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(m(1, 1), 4.0);
  EXPECT_DOUBLE_EQ(m(2, 0), 0.0);  // new elements init by 0
}

TEST(SetRowsTest, DecreasesRowsAndTruncatesData) {
  S21Matrix m(3, 2);
  m(0, 0) = 1.0;
  m(0, 1) = 2.0;
  m(1, 0) = 3.0;
  m(1, 1) = 4.0;
  m(2, 0) = 5.0;
  m(2, 1) = 6.0;
  m.SetRows(2);
  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_DOUBLE_EQ(m(1, 1), 4.0);
}

TEST(SetRowsTest, ThrowsOnZeroRows) {
  S21Matrix m(3, 3);
  EXPECT_THROW(m.SetRows(0), std::invalid_argument);
}

TEST(SetColsTest, IncreasesColsAndPreservesData) {
  S21Matrix m(2, 2);
  m(0, 0) = 1.0;
  m(0, 1) = 2.0;
  m(1, 0) = 3.0;
  m(1, 1) = 4.0;
  m.SetCols(3);
  EXPECT_EQ(m.GetCols(), 3);
  EXPECT_DOUBLE_EQ(m(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(m(1, 1), 4.0);
  EXPECT_DOUBLE_EQ(m(0, 2), 0.0);  // new elements init by 0
}

TEST(SetColsTest, DecreasesColsAndTruncatesData) {
  S21Matrix m(2, 3);
  m(0, 0) = 1.0;
  m(0, 1) = 2.0;
  m(0, 2) = 3.0;
  m(1, 0) = 4.0;
  m(1, 1) = 5.0;
  m(1, 2) = 6.0;
  m.SetCols(2);
  EXPECT_EQ(m.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m(1, 1), 5.0);
}

TEST(SetColsTest, ThrowsOnZeroCols) {
  S21Matrix m(3, 3);
  EXPECT_THROW(m.SetCols(0), std::invalid_argument);
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
