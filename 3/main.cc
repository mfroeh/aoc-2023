#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct number {
  int num{};
  int begin{}, end{};
};

struct symbol {
  int c{};
  int pos{};
  int adj{};
  int ratio{1};
};

bool has_adjacent_symbol(size_t row, number const& num,
                         vector<vector<symbol>>& symbols) {
  bool has_adjacent{false};
  // Check if symbol above
  if (row > 0) {
    for (auto&& sym : symbols[row - 1]) {
      if (sym.pos >= (num.begin - 1) && sym.pos <= num.end) {
        sym.adj++;
        sym.ratio *= num.num;
        has_adjacent = true;
      }
    }
  }

  // Check if symbol on line
  for (auto&& sym : symbols[row]) {
    if (sym.pos == num.begin - 1 || sym.pos == num.end) {
      sym.adj++;
      sym.ratio *= num.num;
      has_adjacent = true;
    }
  }

  // Check if symbol below
  if (row + 1 < symbols.size()) {
    for (auto&& sym : symbols[row + 1]) {
      if (sym.pos >= (num.begin - 1) && sym.pos <= num.end) {
        sym.adj++;
        sym.ratio *= num.num;
        has_adjacent = true;
      }
    }
  }

  return has_adjacent;
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<vector<number>> numbers{};
  vector<vector<symbol>> symbols{};

  string line;
  while (getline(ifs, line)) {
    vector<number> nums{};
    vector<symbol> syms{};

    istringstream iss{line};
    while (!iss.eof()) {
      int begin{static_cast<int>(iss.tellg())};
      int c{iss.peek()};
      if (isdigit(c)) {
        int num{};
        iss >> num;
        int end{static_cast<int>(iss.tellg())};
        if (end == -1) end = line.size();
        nums.push_back({num, begin, end});
      } else {
        if (c != '.' && c != EOF) {
          syms.push_back({iss.peek(), begin});
        }
        char c{};
        iss >> c;
      }
    }
    numbers.push_back(nums);
    symbols.push_back(syms);
  }

  int sum{};
  for (size_t i{}; i < numbers.size(); ++i) {
    for (auto&& num : numbers[i]) {
      if (has_adjacent_symbol(i, num, symbols)) {
        sum += num.num;
      }
    }
  }

  int gearsum{};
  for (auto&& row : symbols) {
    for (auto&& sym : row) {
      if (sym.c == '*' && sym.adj == 2) {
        gearsum += sym.ratio;
      }
    }
  }
  cout << sum << endl;
  cout << gearsum << endl;
}
