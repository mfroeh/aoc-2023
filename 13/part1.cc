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
bool is_reflection_v(vector<string> const& m, long start) {
  long i{start - 1};
  long j{start};

  while (i >= 0 && j < m[0].size()) {
    string istr{}, jstr{};
    for (auto&& r : m) {
      istr.push_back(r[i]);
      jstr.push_back(r[j]);
    }
    if (istr != jstr) return false;
    i--;
    j++;
  }
  return true;
}

bool is_reflection_h(vector<string> const& m, long start) {
  long i{start - 1};
  long j{start};

  while (i >= 0 && j < m.size()) {
    if (m[i--] != m[j++]) return false;
  }
  return true;
}

long vertical_reflection(vector<string> const& m) {
  size_t i{}, j{1};
  while (j < m[0].size()) {
    string istr{}, jstr{};
    for (auto&& r : m) {
      istr.push_back(r[i]);
      jstr.push_back(r[j]);
    }
    if (istr == jstr && is_reflection_v(m, j)) {
      return j;
    }
    i++;
    j++;
  }
  return 0;
}

long horizontal_reflection(vector<string> const& m) {
  size_t i{}, j{1};
  while (j < m.size()) {
    if (m[i] == m[j] && is_reflection_h(m, j)) {
      return j * 100;
    }
    i++;
    j++;
  }
  return 0;
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  long sum{};

  vector<string> lines{};
  string line;
  while (getline(ifs, line)) {
    if (line.empty()) {
      long val{vertical_reflection(lines)};
      if (val == 0) val = horizontal_reflection(lines);
      sum += val;

      lines.clear();
    } else {
      lines.push_back(line);
    }
  }

  // The last one doesn't have an empty line
  long val{vertical_reflection(lines)};
  if (val == 0) val = horizontal_reflection(lines);
  sum += val;

  cout << sum << endl;
}
