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

enum Direction {
  North = 0,
  West = 1,
  South = 2,
  East = 3,
};

size_t i_max{}, j_max{};

struct Rock {
  size_t i{}, j{};
  bool immoveable{false};

  bool operator==(Rock const& other) { return other.i == i && other.j == j; }

  void move(vector<shared_ptr<Rock>>& moveable,
            vector<shared_ptr<Rock>> const& inplace, Direction dir) {
    if (immoveable) return;
    if (i == 0 && dir == North) return;
    if (i == i_max && dir == South) return;
    if (j == 0 && dir == West) return;
    if (j == j_max && dir == East) return;

    auto has_colliding = [this, dir](auto const& other) {
      if (dir == North) return (other->i == i - 1 && other->j == j);
      if (dir == South) return (other->i == i + 1 && other->j == j);
      if (dir == West) return (other->i == i && other->j == j - 1);
      if (dir == East) return (other->i == i && other->j == j + 1);
      return false;
    };

    // There is a '#' rock on the upper row in our col
    auto f{find_if(inplace.begin(), inplace.end(), has_colliding)};
    if (f != inplace.end()) {
      immoveable = true;
      return;
    }

    f = find_if(moveable.begin(), moveable.end(), has_colliding);
    if (f != moveable.end()) {
      Rock before{**f};
      (*f)->move(moveable, inplace, dir);
      // If we couldn't move the other
      if (**f == before) {
        immoveable = true;
        return;
      }
    }

    if (dir == North) {
      i--;
    } else if (dir == South) {
      i++;
    } else if (dir == West) {
      j--;
    } else if (dir == East) {
      j++;
    }
    move(moveable, inplace, dir);
  }
};

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<shared_ptr<Rock>> rocks{};
  vector<shared_ptr<Rock>> inplace{};

  size_t row{};
  string line;
  while (getline(ifs, line)) {
    for (size_t j{}; j < line.size(); ++j) {
      if (line[j] == 'O')
        rocks.push_back(make_shared<Rock>(row, j));
      else if (line[j] == '#')
        inplace.push_back(make_shared<Rock>(row, j));
    }
    row++;
    j_max = line.size() - 1;
  }
  i_max = row - 1;

  int j{};
  do {
    for (int dir{North}; dir <= East; ++dir) {
      for (auto&& r : rocks) {
        r->immoveable = false;
      }

      for (auto it{rocks.rbegin()}; it != rocks.rend(); ++it) {
        (*it)->move(rocks, inplace, static_cast<Direction>(dir));
      }
    }
    cout << j << endl;
  } while (j++ < 1000000000);

  long sum{};
  for (auto&& r : rocks) {
    sum += row - r->i;
  }
  cout << sum << endl;
}
