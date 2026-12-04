#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Point {
  int row;
  int column;
};

bool IsInsideMap(const std::vector<std::string> &trees_map,
                 const Point &point) {
  return point.row >= 0 && point.row < trees_map.size() && point.column >= 0 &&
         point.column < trees_map[point.row].size();
}

int CountSquaresInMap(const std::vector<std::string> &trees_map,
                      char tree_symbol) {

  // Save position of trees

  std::vector<Point> trees_positions;

  for (int row_index = 0; row_index < trees_map.size(); row_index++) {
    for (int col_index = 0; col_index < trees_map[row_index].length();
         col_index++) {
      if (trees_map[row_index][col_index] == tree_symbol) {
        trees_positions.push_back({row_index, col_index});
      }
    }
  }

  // Check corners
  int squares_count = 0;

  for (const Point &point_A : trees_positions) {
    for (const Point &point_B : trees_positions) {
      if (point_B.row < point_A.row || point_B.column >= point_A.column)
        continue;

      Point edge_vector = {point_B.row - point_A.row,
                           point_B.column - point_A.column};

      Point point_C = {point_B.row - edge_vector.column,
                       point_B.column + edge_vector.row};
      Point point_D = {point_A.row - edge_vector.column,
                       point_A.column + edge_vector.row};

      if (!IsInsideMap(trees_map, point_C) || !IsInsideMap(trees_map, point_D))
        continue;

      if (trees_map[point_C.row][point_C.column] != tree_symbol)
        continue;
      if (trees_map[point_D.row][point_D.column] != tree_symbol)
        continue;

      squares_count++;
    }
  }
  return squares_count;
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
  total_squares += CountSquaresInMap(trees_map, '#');

  std::cout << total_squares << std::endl;

  return 0;
}
