#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "Matrix.hpp"
#include "Image.hpp"
#include "processing.hpp"

using namespace std;


int main(int argCount, char* argv[]) {
  if (argCount != 4 && argCount != 5) {
    cout << "Usage: resize.exe IN_FILENAME OUT_FILENAME WIDTH [HEIGHT]"
     << endl
     << "WIDTH and HEIGHT must be less than or equal to original"
     << endl;
    return 1;
  }

  string inFile = argv[1];
  string outFile = argv[2];

  int newWidth;
  int newHeight;

  stringstream widthStream(argv[3]);
  widthStream >> newWidth;

  ifstream in(inFile);
  if (!in.is_open()) {
    cout << "Error opening file: " << inFile << endl;
    return 1;
  }

  Image img;
  Image_init(&img, in);
  in.close();

  if (argCount == 5) {
    stringstream heightStream(argv[4]);
    heightStream >> newHeight;
  } else {
    newHeight = Image_height(&img);
  }

  bool width1 = (newWidth <= 0) || (newWidth > Image_width(&img));
  bool width2 = (newHeight <= 0) || (newHeight > Image_height(&img));

  if (width1 || width2) {
    cout << "Usage: resize.exe IN_FILENAME OUT_FILENAME WIDTH [HEIGHT]"
     << endl
     << "WIDTH and HEIGHT must be less than or equal to original"
     << endl;
    return 1;
  }

  seam_carve(&img, newWidth, newHeight);

  ofstream out(outFile);
  if (!out.is_open()) {
    cout << "Error opening file: " << outFile << endl;
    return 1;
  }

  Image_print(&img, out);
  out.close();

  return 0;
}