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

// Not exactly sure why, but we actually have to offset by expand - 1 instead of
// expand :D
const long expand{1000000};

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<string> grid{};
  string row;
  while (getline(ifs, row)) {
    grid.push_back(row);
  }

  vector<size_t> row_off(grid.size());
  for (size_t i{}; i < grid.size() - 1; ++i) {
    row_off[i + 1] = row_off[i];
    if (find(grid[i].begin(), grid[i].end(), '#') == grid[i].end())
      row_off[i + 1] += expand - 1;
  }

  vector<size_t> col_off(grid[0].size());
  for (size_t j{}; j < grid[0].size() - 1; ++j) {
    col_off[j + 1] = col_off[j];

    bool empty{true};
    for (size_t i{}; i < grid.size(); ++i) {
      if (grid[i][j] == '#') {
        empty = false;
        break;
      }
    }

    if (empty) col_off[j + 1] += expand - 1;
  }

  vector<pair<long, long>> galaxies{};
  for (size_t i{}; i < grid.size(); ++i) {
    for (size_t j{}; j < grid[i].size(); ++j) {
      if (grid[i][j] == '#')
        galaxies.push_back({i + row_off[i], j + col_off[j]});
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
