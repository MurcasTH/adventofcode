#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

void make_distance_map(std::unordered_map<std::string, int> &distance_map,
                       std::string travel_order) {
  const int size = travel_order.size();

  for (int i = 0; i < travel_order.size(); i++) {
    for (int j = 0; j < travel_order.size(); j++) {
      std::string travel_path{travel_order[i], travel_order[j]};

      int distance = (j - i + size) % size;
      if (distance == 0)
        distance = size;

      distance_map[travel_path] = distance;
    }
  }
}

void MoveFirstToLast(std::string &string) {
  if (string.empty()) {
    return;
  }
  char temp_char = string[0];
  for (int i = 1; i < string.length(); i++) {
    string[i - 1] = string[i];
  }
  string[string.length() - 1] = temp_char;
}

std::string SortBasedOnOrder(std::string string_to_sort,
                             std::string sort_order) {
  MoveFirstToLast(sort_order);
  std::reverse(sort_order.begin(), sort_order.end());
  std::string sorted_string;

  for (char target : sort_order) {
    for (char character : string_to_sort) {
      if (character == target) {
        sorted_string += character;
      }
    }
  }
  return sorted_string;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Input needs to include a path to a file" << std::endl;
    std::cout << argc << std::endl;
    return 1;
  }

  std::string input_file_path = argv[1];
  std::fstream input_file;

  input_file.open(input_file_path, std::fstream::in);
  if (!input_file.is_open()) {
    std::cerr << "File could not open" << std::endl;
    return 1;
  }

  std::string travel_order = "roygbv";
  std::unordered_map<std::string, int> distance_map;

  make_distance_map(distance_map, travel_order);

  std::string line;
  std::getline(input_file, line);

  std::string travel_trip = SortBasedOnOrder(line, travel_order);
  std::cout << travel_trip << std::endl;

  int total_distance = 0;
  char current_point = 'r';
  for (char next_point : travel_trip) {
    std::string travel_path{current_point, next_point};
    total_distance += distance_map[travel_path];
    current_point = next_point;
  }

  std::cout << total_distance << std::endl;
  return 0;
}
