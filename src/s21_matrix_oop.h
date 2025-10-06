#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H
#include <cstddef>
#define EPS 1e-7

class S21Matrix {
    private:
  // attributes
  std::size_t rows_, cols_;
  double* matrix_;
  double CalcMinor(std::size_t row, std::size_t col, S21Matrix& minor) const;
  double CalcDeterminant();
  void ResizeMatrix(std::size_t new_rows, std::size_t new_cols);

 public:
  // 5 constructors
  S21Matrix();  // default constructor
  S21Matrix(std::size_t rows,
            std::size_t cols);    // parameterized constructor
  S21Matrix(const S21Matrix& o);  // copy constructor
  S21Matrix(S21Matrix&& o);       // move constructor
  ~S21Matrix();                   // destructor

  // public methods
  bool EqMatrix(const S21Matrix& o) const;
  void SumMatrix(const S21Matrix& o);
  void SubMatrix(const S21Matrix& o);
  void MulNumber(const double num);
  void MulMatrix(const S21Matrix& o);
  S21Matrix Transpose() const;
  S21Matrix CalcComplements() const;
  double Determinant() const;
  S21Matrix InverseMatrix() const;
  // accessor and mutator
  std::size_t GetRows() const;
  std::size_t GetCols() const;
  void SetRows(std::size_t new_rows);
  void SetCols(std::size_t new_cols);
  // operators overloads
  double& operator()(std::size_t row, std::size_t col);
  const double& operator()(std::size_t row, std::size_t col) const;
  bool operator==(const S21Matrix& o) const;
  S21Matrix& operator=(S21Matrix&& o);
  S21Matrix& operator+=(const S21Matrix& o);
  S21Matrix operator+(const S21Matrix& o) const;
  S21Matrix& operator-=(const S21Matrix& o);
  S21Matrix operator-(const S21Matrix& o) const;
  S21Matrix& operator*=(const double& num);
  S21Matrix operator*(const double& num) const;
  S21Matrix& operator*=(const S21Matrix& o);
  S21Matrix operator*(const S21Matrix& o) const;
};

#endif 