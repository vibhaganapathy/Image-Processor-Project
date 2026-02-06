#include "Matrix.hpp"
#include "Matrix_test_helpers.hpp"
#include "unit_test_framework.hpp"
#include <sstream>

using namespace std;

// Here's a free test for you! Model yours after this one.
// Test functions have no interface and thus no RMEs, but
// add a comment like the one here to say what it is testing.
// -----
// Fills a 3x5 Matrix with a value and checks
// that Matrix_at returns that value for each element.
TEST(test_fill_basic) {
  Matrix mat;
  const int width = 3;
  const int height = 5;
  const int value = 42;
  Matrix_init(&mat, 3, 5);
  Matrix_fill(&mat, value);

  for(int r = 0; r < height; ++r){
    for(int c = 0; c < width; ++c){
      ASSERT_EQUAL(*Matrix_at(&mat, r, c), value);
    }
  }
}

// ADD YOUR TESTS HERE
// You are encouraged to use any functions from Matrix_test_helpers.hpp as needed.

TEST(test_init_basic) {
  Matrix mat;

  const int width = 3;
  const int height = 5;
  Matrix_init(&mat, width, height);

  ASSERT_EQUAL(Matrix_width(&mat), width);
  ASSERT_EQUAL(Matrix_height(&mat), height);

  for (int r = 0; r < height; ++r) {
    for (int c = 0; c < width; ++c) {
      ASSERT_EQUAL(*Matrix_at(&mat, r, c), 0);
    }
  }
}


TEST(test_at_basic) {
  Matrix mat;
  Matrix_init(&mat, 4, 3);

  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 4; ++c) {
      *Matrix_at(&mat, r, c) = 10*r + c;
    }
  }

  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 4; ++c) {
      ASSERT_EQUAL(*Matrix_at(&mat, r, c), 10*r + c);
    }
  }
}

TEST(test_at_const_basic) {
  Matrix mat;
  Matrix_init(&mat, 2, 2);

  *Matrix_at(&mat, 0, 0) = 1;
  *Matrix_at(&mat, 0, 1) = 2;
  *Matrix_at(&mat, 1, 0) = 3;
  *Matrix_at(&mat, 1, 1) = 4;

  const Matrix *cmat = &mat;
  ASSERT_EQUAL(*Matrix_at(cmat, 0, 0), 1);
  ASSERT_EQUAL(*Matrix_at(cmat, 1, 1), 4);
}


TEST(test_print_basic) {
  Matrix mat;
  Matrix_init(&mat, 2, 2);

  *Matrix_at(&mat, 0, 0) = 1;
  *Matrix_at(&mat, 0, 1) = 2;
  *Matrix_at(&mat, 1, 0) = 3;
  *Matrix_at(&mat, 1, 1) = 4;

  ostringstream oss;
  oss << "2 2\n"
           << "1 2 \n"
           << "3 4 \n";

  ostringstream actual;
  Matrix_print(&mat, actual);

  ASSERT_EQUAL(oss.str(), actual.str());
}

TEST(test_fill_border_basic) {
  Matrix mat;
  Matrix_init(&mat, 4, 3);

  Matrix_fill(&mat, 5);
  Matrix_fill_border(&mat, 9);

  for (int c = 0; c < 4; ++c) {
    ASSERT_EQUAL(*Matrix_at(&mat, 0, c), 9);
    ASSERT_EQUAL(*Matrix_at(&mat, 2, c), 9);
  }
  for (int r = 0; r < 3; ++r) {
    ASSERT_EQUAL(*Matrix_at(&mat, r, 0), 9);
    ASSERT_EQUAL(*Matrix_at(&mat, r, 3), 9);
  }

  ASSERT_EQUAL(*Matrix_at(&mat, 1, 1), 5);
  ASSERT_EQUAL(*Matrix_at(&mat, 1, 2), 5);

  Matrix row;
  Matrix_init(&row, 5, 1);

  Matrix_fill(&row, 7);
  Matrix_fill_border(&row, 3);

  for (int c = 0; c < 5; ++c) {
    ASSERT_EQUAL(*Matrix_at(&row, 0, c), 3);
  }

  Matrix col;
  Matrix_init(&col, 1, 5);

  Matrix_fill(&col, 7);
  Matrix_fill_border(&col, 3);

  for (int r = 0; r < 5; ++r) {
    ASSERT_EQUAL(*Matrix_at(&col, r, 0), 3);
  }
}


TEST(test_max_basic) {
  Matrix mat;
  Matrix_init(&mat, 3, 1);

  *Matrix_at(&mat, 0, 0) = -5;
  *Matrix_at(&mat, 0, 1) = 7;
  *Matrix_at(&mat, 0, 2) = 3;

  ASSERT_EQUAL(Matrix_max(&mat), 7);

  Matrix mat2;
  Matrix_init(&mat2, 3, 1);

  *Matrix_at(&mat2, 0, 0) = -10;
  *Matrix_at(&mat2, 0, 1) = -2;
  *Matrix_at(&mat2, 0, 2) = -8;

  ASSERT_EQUAL(Matrix_max(&mat2), -2);
}

TEST(test_column_of_min_basic) {
  Matrix mat;
  Matrix_init(&mat, 5, 1);

  *Matrix_at(&mat, 0, 0) = 5;
  *Matrix_at(&mat, 0, 1) = 2;
  *Matrix_at(&mat, 0, 2) = 9;
  *Matrix_at(&mat, 0, 3) = 2;  
  *Matrix_at(&mat, 0, 4) = 7;

  ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 0, 0, 5), 1);

  Matrix mat2;
  Matrix_init(&mat2, 6, 1);
  for (int c = 0; c < 6; ++c) {
    *Matrix_at(&mat2, 0, c) = 6 - c;
  }

  ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat2, 0, 1, 5), 4);
  ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat2, 0, 2, 4), 3);
}



TEST(test_min_value_basic) {
  Matrix mat;
  Matrix_init(&mat, 5, 1);

  *Matrix_at(&mat, 0, 0) = 9;
  *Matrix_at(&mat, 0, 1) = 4;
  *Matrix_at(&mat, 0, 2) = 1;
  *Matrix_at(&mat, 0, 3) = 6;
  *Matrix_at(&mat, 0, 4) = 3;

  ASSERT_EQUAL(Matrix_min_value_in_row(&mat, 0, 0, 5), 1);

  Matrix mat2;
  Matrix_init(&mat2, 5, 1);

  *Matrix_at(&mat2, 0, 0) = 9;
  *Matrix_at(&mat2, 0, 1) = 1;
  *Matrix_at(&mat2, 0, 2) = 7;
  *Matrix_at(&mat2, 0, 3) = 2;
  *Matrix_at(&mat2, 0, 4) = 8;

  ASSERT_EQUAL(Matrix_min_value_in_row(&mat2, 0, 2, 5), 2);
}


TEST(test_copy_basic) {
  Matrix mat;
  Matrix_init(&mat, 2, 2);
  Matrix_fill(&mat, 5);

  Matrix copy = mat;
  *Matrix_at(&copy, 0, 0) = 99;

  ASSERT_EQUAL(*Matrix_at(&mat, 0, 0), 5);
  ASSERT_EQUAL(*Matrix_at(&copy, 0, 0), 99);
}



TEST_MAIN() // Do NOT put a semicolon here
