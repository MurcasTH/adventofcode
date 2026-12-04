#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int CountSquaresInMap(const std::vector<std::string> &trees_map,
                      char tree_symbol, int square_size) {
  int square_count = 0;

  for (int row_index = 0; row_index + square_size < trees_map.size();
       row_index++) {
    for (int col_index = 0;
         col_index + square_size < trees_map[row_index].size(); col_index++) {

      if (trees_map[row_index][col_index] != tree_symbol)
        continue;
      if (trees_map[row_index][col_index + square_size] != tree_symbol)
        continue;
      if (trees_map[row_index + square_size][col_index] != tree_symbol)
        continue;
      if (trees_map[row_index + square_size][col_index + square_size] !=
          tree_symbol)
        continue;

      square_count++;
    }
  }
  return square_count;
}

int main(int argc, char *argv[]) {

  // Read input file
  if (argc < 2) {
    std::cerr << "Program needs a file-path input" << std::endl;
    return 1;
  }
  std::string input_filepath = argv[1];
  std::fstream input_file;
  input_file.open(input_filepath, std::fstream::in);

  if (!input_file.is_open()) {
    std::cerr << "Could not open file: " << input_filepath << std::endl;
    return 1;
  }

  // Fill 2-dimentional array from input file
  std::string line;
  std::vector<std::string> trees_map;
  while (std::getline(input_file, line)) {
    trees_map.push_back(line);
  }

  int total_squares = 0;
  for (int square_size = 1;
       square_size < std::min(trees_map.size(), trees_map[0].length());
       square_size++) {
    total_squares += CountSquaresInMap(trees_map, '#', square_size);
  }

  std::cout << total_squares << std::endl;

  return 0;
}
