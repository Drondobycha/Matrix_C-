#include "./s21_matrix_oop.h"

#include <cmath>
#include <cstring>
#include <iostream>

S21Matrix::S21Matrix() : S21Matrix(3, 3) {}

S21Matrix::S21Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols) {
  if (rows_ == 0 || cols_ == 0) {
    throw std::invalid_argument(
        "Incorrect args: Matrix dimensions must be more the 0");
  }
  matrix_ = new double[rows_ * cols_]();
}

S21Matrix::S21Matrix(const S21Matrix& o)
    : rows_(o.rows_), cols_(o.cols_), matrix_(new double[rows_ * cols_]()) {
  std::memcpy(matrix_, o.matrix_, o.rows_ * o.cols_ * sizeof(*o.matrix_));
}

S21Matrix::S21Matrix(S21Matrix&& o)
    : rows_(o.rows_), cols_(o.cols_), matrix_(o.matrix_) {
  o.rows_ = o.cols_ = 0;
  o.matrix_ = nullptr;
}

S21Matrix::~S21Matrix() {
  if (matrix_) delete[] matrix_;
}

S21Matrix& S21Matrix::operator=(S21Matrix&& o) {
  if (this != &o) {
    delete[] matrix_;
    rows_ = o.rows_;
    cols_ = o.cols_;
    matrix_ = o.matrix_;
    o.matrix_ = nullptr;
    o.rows_ = 0;
    o.cols_ = 0;
  }
  return *this;
}

bool S21Matrix::operator==(const S21Matrix& o) const {
  return this->EqMatrix(o);
}

S21Matrix& S21Matrix::operator+=(const S21Matrix& o) {
  this->SumMatrix(o);
  return *this;
}

S21Matrix S21Matrix::operator+(const S21Matrix& o) const {
  S21Matrix result(*this);
  result += o;
  return result;
}

S21Matrix& S21Matrix::operator-=(const S21Matrix& o) {
  this->SubMatrix(o);
  return *this;
}

S21Matrix S21Matrix::operator-(const S21Matrix& o) const {
  S21Matrix result(*this);
  result -= o;
  return result;
}

S21Matrix& S21Matrix::operator*=(const double& num) {
  this->MulNumber(num);
  return *this;
}

S21Matrix S21Matrix::operator*(const double& num) const {
  S21Matrix result(*this);
  result *= num;
  return result;
}

S21Matrix& S21Matrix::operator*=(const S21Matrix& o) {
  this->MulMatrix(o);
  return *this;
}

S21Matrix S21Matrix::operator*(const S21Matrix& o) const {
  S21Matrix result(*this);
  result *= o;
  return result;
}

double& S21Matrix::operator()(std::size_t row, std::size_t col) {
  if (row >= rows_ || col >= cols_)
    throw std::invalid_argument("Incorrect args: Index is outside the matrix.");
  return matrix_[row * cols_ + col];
}

const double& S21Matrix::operator()(std::size_t row, std::size_t col) const {
  if (row >= rows_ || col >= cols_)
    throw std::invalid_argument("Incorrect args: Index is outside the matrix.");
  return matrix_[row * cols_ + col];
}



bool S21Matrix::EqMatrix(const S21Matrix& o) const {
  if (rows_ != o.rows_ || cols_ != o.cols_) return false;
  size_t size = rows_ * cols_;
  for (size_t i = 0; i < size; ++i)
    if (fabs(matrix_[i] - o.matrix_[i]) > EPS) return false;
  return true;
}

void S21Matrix::SumMatrix(const S21Matrix& o) {
  if (rows_ != o.rows_ || cols_ != o.cols_)
    throw std::invalid_argument("Incorrect args: Different matrix dimensions.");
  size_t size = rows_ * cols_;
  for (size_t i = 0; i < size; ++i) matrix_[i] += o.matrix_[i];
}

void S21Matrix::SubMatrix(const S21Matrix& o) {
  if (rows_ != o.rows_ || cols_ != o.cols_)
    throw std::invalid_argument("Incorrect args: Different matrix dimensions.");
  size_t size = rows_ * cols_;
  for (size_t i = 0; i < size; ++i) matrix_[i] -= o.matrix_[i];
}

void S21Matrix::MulNumber(const double num) {
  size_t size = rows_ * cols_;
  for (size_t i = 0; i < size; ++i) matrix_[i] *= num;
}

void S21Matrix::MulMatrix(const S21Matrix& o) {
  if (cols_ != o.rows_)
    throw std::invalid_argument(
        "Incorrect args: The number of columns of the first matrix is not "
        "equal to the number of rows of the second matrix.");
  S21Matrix result(rows_, o.cols_);
  for (size_t i = 0; i < rows_; ++i) {
    for (size_t j = 0; j < o.cols_; ++j) {
      result(i, j) = 0.0;
      for (size_t k = 0; k < cols_; ++k) {
        result(i, j) += (*this)(i, k) * o(k, j);
      }
    }
  }
  *this = std::move(result);
}

S21Matrix S21Matrix::Transpose() const {
  S21Matrix result(cols_, rows_);
  for (size_t i = 0; i < rows_; ++i) {
    for (size_t j = 0; j < cols_; ++j) {
      result(j, i) = (*this)(i, j);
    }
  }
  return result;
}

S21Matrix S21Matrix::CalcComplements() const {
  if (rows_ != cols_)
    throw std::invalid_argument("Incorrect args: The matrix is not square.");
  S21Matrix result(rows_, rows_);
  if (rows_ == 1) {
    result(0, 0) = 1.;
  } else {
    S21Matrix tmp(rows_ - 1, rows_ - 1);
    for (size_t i = 0; i < rows_; ++i)
      for (size_t j = 0; j < rows_; ++j)
        result(i, j) = pow(-1, i + j) * this->CalcMinor(i, j, tmp);
  }
  return result;
}

double S21Matrix::CalcMinor(std::size_t excl_row, std::size_t excl_col,
                            S21Matrix& tmp) const {
  if (rows_ <= 1) return 1;
  size_t m_size = rows_ - 1;
  const double* src = this->matrix_;
  double* dst = tmp.matrix_;
  for (size_t i = 0; i < m_size; ++i)
    for (size_t j = 0; j < m_size; ++j)
      *dst++ = src[(i + (i >= excl_row)) * cols_ + j + (j >= excl_col)];
  return tmp.Determinant();
}

double S21Matrix::Determinant() const {
  if (rows_ != cols_) {
    throw std::invalid_argument("Incorrect args: The matrix is not square.");
  }
  S21Matrix tmp(*this);
  return tmp.CalcDeterminant();
}

double S21Matrix::CalcDeterminant() {
  size_t sh = 0;
  double result = 0.;
  for (size_t i = 0; i < cols_; ++i) {
    double curr = fabs(matrix_[i * cols_]);
    if (curr > result) {
      sh = i;
      result = curr;
    }
  }
  result = 1.;
  if (fabs(matrix_[sh * cols_]) >= EPS) {
    result *= matrix_[sh * cols_];
    for (size_t i = sh + 1; i < cols_ + sh; ++i) {
      double k = matrix_[(i % cols_) * cols_] / matrix_[sh * cols_];
      for (size_t j = 1; j < cols_; ++j)
        matrix_[(i % cols_) * cols_ + j] -= matrix_[sh * cols_ + j] * k;
    }
    if (cols_ > 1) {
      S21Matrix sub_matrix(cols_ - 1, cols_ - 1);
      for (size_t i = 0; i < cols_ - 1; ++i)
        for (size_t j = 0; j < cols_ - 1; ++j)
          sub_matrix.matrix_[i * (cols_ - 1) + j] =
              matrix_[((i + sh + 1) % cols_) * cols_ + (j + 1)];
      result *= sub_matrix.CalcDeterminant();
    }
  } else
    result = 0.;
  return ((sh % 2) && !(cols_ % 2)) ? -result : result;
}

S21Matrix S21Matrix::InverseMatrix() const {
  if (rows_ != cols_) {
    throw std::invalid_argument("Incorrect args: The matrix is not square.");
  }
  double det = Determinant();
  if (fabs(det) < EPS) {
    throw std::logic_error(
        "Matrix cannot be inverted, Matrix determinant is 0.");
  }
  S21Matrix result = CalcComplements().Transpose();
  result.MulNumber(1.0 / det);
  return result;
}


size_t S21Matrix::GetRows() const { return rows_; }

size_t S21Matrix::GetCols() const { return cols_; }

void S21Matrix::SetRows(size_t new_rows) {
  if (new_rows == 0)
    throw std::invalid_argument("Incorrect args: Rows must be greater than 0");
  ResizeMatrix(new_rows, cols_);
}

void S21Matrix::SetCols(size_t new_cols) {
  if (new_cols == 0)
  throw std::invalid_argument("Incorrect args: Cols must be greater than 0");
  ResizeMatrix(rows_, new_cols);
}

void S21Matrix::ResizeMatrix(size_t new_rows, size_t new_cols) {
  double* new_data = new double[new_rows * new_cols]();  // init by 0
  size_t min_rows = rows_ < new_rows ? rows_ : new_rows;
  size_t min_cols = cols_ < new_cols ? cols_ : new_cols;
  for (size_t i = 0; i < min_rows; ++i) {
    for (size_t j = 0; j < min_cols; ++j) {
      new_data[i * new_cols + j] = matrix_[i * cols_ + j];
    }
  }
  delete[] matrix_;
  matrix_ = new_data;
  rows_ = new_rows;
  cols_ = new_cols;
}
