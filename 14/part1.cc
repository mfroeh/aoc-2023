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
#include <memory>
#include <numeric>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace std;

struct Rock {
  size_t i{}, j{};

  void move(vector<shared_ptr<Rock>>& moveable,
            vector<shared_ptr<Rock>> const& inplace) {
    // At top
    if (i == 0) return;

    // There is a '#' rock on the upper row in our col
    auto f{find_if(inplace.begin(), inplace.end(), [this](auto const& other) {
      return (other->i == i - 1) && (other->j == j);
    })};
    if (f != inplace.end()) return;

    f = find_if(moveable.begin(), moveable.end(), [this](auto const& other) {
      return (other->i == i - 1) && (other->j == j);
    });

    if (f != moveable.end()) {
      (*f)->move(moveable, inplace);
      // If we couldn't move the other
      if ((*f)->i == i - 1) return;
    }

    i--;
    move(moveable, inplace);
  }
};

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<shared_ptr<Rock>> rocks{};
  vector<shared_ptr<Rock>> inplace{};

  size_t i{};
  string line;
  while (getline(ifs, line)) {
    for (size_t j{}; j < line.size(); ++j) {
      if (line[j] == 'O')
        rocks.push_back(make_shared<Rock>(i, j));
      else if (line[j] == '#')
        inplace.push_back(make_shared<Rock>(i, j));
    }
    i++;
  }

  for (auto it{rocks.rbegin()}; it != rocks.rend(); ++it) {
    (*it)->move(rocks, inplace);
  }

  long sum{};
  for (auto&& r : rocks) {
    sum += i - r->i;
  }
  cout << sum << endl;
}
