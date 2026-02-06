#include "Matrix.hpp"
#include "Image.hpp"
#include "Image_test_helpers.hpp"
#include "unit_test_framework.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <cassert>

using namespace std;

// Here's a free test for you! Model yours after this one.
// Test functions have no interface and thus no RMEs, but
// add a comment like the one here to say what it is testing.
// -----
// Sets various pixels in a 2x2 Image and checks
// that Image_print produces the correct output.
TEST(test_print_basic) {
  Image img;
  const Pixel red = {255, 0, 0};
  const Pixel green = {0, 255, 0};
  const Pixel blue = {0, 0, 255};
  const Pixel white = {255, 255, 255};

  Image_init(&img, 2, 2);
  Image_set_pixel(&img, 0, 0, red);
  Image_set_pixel(&img, 0, 1, green);
  Image_set_pixel(&img, 1, 0, blue);
  Image_set_pixel(&img, 1, 1, white);

  // Capture our output
  ostringstream s;
  Image_print(&img, s);

  // Correct output
  ostringstream correct;
  correct << "P3\n2 2\n255\n";
  correct << "255 0 0 0 255 0 \n";
  correct << "0 0 255 255 255 255 \n";
  ASSERT_EQUAL(s.str(), correct.str());
}

// IMPLEMENT YOUR TEST FUNCTIONS HERE
// You are encouraged to use any functions from Image_test_helpers.hpp as needed.


TEST(test_init_basic) {
  Image img;

  const int width = 3;
  const int height = 2;
  Image_init(&img, width, height);

  ASSERT_EQUAL(Image_width(&img), width);
  ASSERT_EQUAL(Image_height(&img), height);

  Pixel black = {0, 0, 0};
  for (int r = 0; r < height; ++r) {
    for (int c = 0; c < width; ++c) {
      ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, r, c), black));
    }
  }
}

TEST(test_set_pixel_basic) {
  Image img;

  const int width = 4;
  const int height = 3;
  Image_init(&img, width, height);

  Pixel p = {10, 20, 30};
  Image_set_pixel(&img, 1, 2, p);

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 1, 2), p));

  Pixel black = {0, 0, 0};
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), black));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 3), black));

  Image_init(&img, 3, 3);

  Pixel a = {1, 2, 3};
  Pixel b = {4, 5, 6};
  Pixel c = {7, 8, 9};
  Pixel d = {10, 11, 12};

  Image_set_pixel(&img, 0, 0, a);
  Image_set_pixel(&img, 0, 2, b);
  Image_set_pixel(&img, 2, 0, c);
  Image_set_pixel(&img, 2, 2, d);

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), a));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 2), b));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 0), c));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 2), d));
}


TEST(test_fill_basic) {
  Image img;

  const int width = 3;
  const int height = 5;
  Image_init(&img, width, height);

  Pixel color = {42, 7, 200};
  Image_fill(&img, color);

  for (int r = 0; r < height; ++r) {
    for (int c = 0; c < width; ++c) {
      ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, r, c), color));
    }
  }

  Image_init(&img, 4, 4);

  Pixel base = {9, 9, 9};
  Pixel special = {1, 200, 3};

  Image_fill(&img, base);
  Image_set_pixel(&img, 2, 1, special);

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 1), special));

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 0), base));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 2), base));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 1, 1), base));
}


TEST(test_init_stream_basic) {
  Image img;

  string ppm =
    "P3   \n"
    "2\t2\n"
    "255\n"
    "1 2 3   4 5 6\n"
    "7 8 9\n"
    "10 11 12   \n";

  istringstream iss(ppm);
  Image_init(&img, iss);

  ASSERT_EQUAL(Image_width(&img), 2);
  ASSERT_EQUAL(Image_height(&img), 2);

  Pixel p1 = {1, 2, 3};
  Pixel p2 = {4, 5, 6};
  Pixel p3 = {7, 8, 9};
  Pixel p4 = {10, 11, 12};

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), p1));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 1), p2));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 1, 0), p3));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 1, 1), p4));
}


TEST(test_set_pixel) {
  Image img;
  Image_init(&img, 2, 1);

  Pixel a = {255, 0, 0};
  Pixel b = {0, 255, 0};

  Image_set_pixel(&img, 0, 0, a);
  Image_set_pixel(&img, 0, 1, b);

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), a));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 1), b));
}



TEST_MAIN() // Do NOT put a semicolon here
