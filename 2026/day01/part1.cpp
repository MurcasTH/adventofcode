#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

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

  std::unordered_map<std::string, int> ID_counts;
  std::string line;

  while (std::getline(input_file, line)) {
    ID_counts[line]++;
  }

  using Entry = std::pair<std::string, int>;
  std::vector<Entry> entries(ID_counts.begin(), ID_counts.end());

  const int count = std::min<std::size_t>(3, entries.size());

  std::partial_sort(
      entries.begin(), entries.begin() + count, entries.end(),
      [](const Entry &a, const Entry &b) { return a.second > b.second; });

  int result = 1;

  for (int i = 0; i < count; i++) {
    result *= std::stoi(entries[i].first);
  }

  std::cout << result << std::endl;
  return 0;
}
