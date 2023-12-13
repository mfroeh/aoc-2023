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

struct Row {
  string str{};
  vector<int> nums{};

  Row(string const& str, vector<int> const& nums) : str{str}, nums{nums} {}
  Row(string const& str) : str{str} {
    int count{};
    for (auto const& c : str) {
      if (c == '#') {
        count++;
      } else if (count > 0) {
        nums.push_back(count);
        count = 0;
      }
    }
    if (count > 0) nums.push_back(count);
  }
};

bool accept(Row const& permut, Row const& row) {
  if (row.nums.size() != permut.nums.size()) return false;

  for (size_t i{}; i < permut.str.size(); ++i) {
    if (row.str[i] == '#' || row.str[i] == '.') {
      if (permut.str[i] != row.str[i]) return false;
    }
  }

  for (size_t i{}; i < permut.nums.size(); ++i) {
    if (row.nums[i] != permut.nums[i]) return false;
  }

  return true;
}

void permute(string& str, size_t l, size_t r, int& accepted, Row const& row) {
  if (l == r) {
    if (accept(Row{str}, row)) accepted++;
  } else {
    for (size_t i{l}; i <= r; ++i) {
      swap(str[l], str[i]);
      permute(str, l + 1, r, accepted, row);
      swap(str[l], str[i]);
    }
  }
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<Row> rows{};
  string line;
  while (getline(ifs, line)) {
    istringstream iss{line};
    getline(iss, line, ' ');

    vector<int> nums{};
    int num{};
    while (iss >> num) {
      iss.ignore(1, ',');
      nums.push_back(num);
    }

    rows.push_back({line, nums});
  }

  int sum{};
  for (auto&& r : rows) {
    string str{};
    int damaged{accumulate(r.nums.begin(), r.nums.end(), 0)};
    // Create str in lexiographical order, otherwise next_permutation won't work
    str.insert(0, r.str.size() - damaged, '.');
    str.insert(0, damaged, '#');

    int accepted{};
    do {
      if (accept(Row{str}, r)) accepted++;
    } while (next_permutation(str.begin(), str.end()));
    cout << accepted << endl;
    sum += accepted;
  }
  cout << sum << endl;
}
