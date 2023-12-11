#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <numeric>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<string> grid{};
  string row;
  while (getline(ifs, row)) {
    grid.push_back(row);
    if (find(row.begin(), row.end(), '#') == row.end()) grid.push_back(row);
  }

  vector<pair<long, long>> galaxies{};
  for (size_t j{}; j < grid[0].size(); ++j) {
    bool empty{true};
    for (size_t i{}; i < grid.size(); ++i) {
      if (grid[i][j] == '#') {
        empty = false;
        galaxies.push_back({i, j});
      }
    }

    if (empty) {
      for (auto&& row : grid) {
        row.insert(j + 1, 1, '.');
      }
      j++;
    }
  }

  long sum{};
  for (size_t i{}; i < galaxies.size() - 1; ++i) {
    for (size_t j{i + 1}; j < galaxies.size(); ++j) {
      sum += abs(galaxies[i].first - galaxies[j].first) +
             abs(galaxies[i].second - galaxies[j].second);
    }
  }
  cout << sum << endl;
}
