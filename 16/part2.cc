#include <algorithm>
#include <cassert>
#include <compare>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

enum Direction {
  FromTop,
  FromBottom,
  FromLeft,
  FromRight,
};

Direction get_dir(int xvel, int yvel) {
  if (xvel == -1) {
    return FromRight;
  } else if (xvel == 1) {
    return FromLeft;
  } else if (yvel == -1) {
    return FromBottom;
  } else if (yvel == 1) {
    return FromTop;
  }
  throw runtime_error("Wrong velocity");
}

struct Pos {
  int x{}, y{};
  auto operator<=>(Pos const& rhs) const = default;
};

// Make Pos hashable
// https://en.cppreference.com/w/cpp/utility/hash
template <>
struct std::hash<Pos> {
  size_t operator()(Pos const& p) const {
    return hash<int>()(p.x) ^ (hash<int>()(p.y) << 1);
  }
};

struct Beam {
  int x, y;
  int dx, dy;
  Beam(int x, int y, int dx, int dy) : x{x}, y{y}, dx{dx}, dy{dy} {}

  optional<vector<Beam>> step(
      vector<string> const& tiles,
      unordered_map<Pos, unordered_set<Direction>>& visited) {
    // Make next beam
    Beam next{x + dx, y + dy, dx, dy};

    if (next.x < 0 || next.y < 0) return nullopt;
    if (next.x >= tiles[0].size() || next.y >= tiles.size()) return nullopt;

    Pos p{next.x, next.y};
    Direction dir{get_dir(dx, dy)};
    if (visited.contains(p) && visited[p].contains(dir)) return nullopt;
    visited[p].insert(dir);

    vector<Beam> res{};
    char c{tiles[next.y][next.x]};
    switch (c) {
      case '/':
        res.push_back({next.x, next.y, -next.dy, -next.dx});
        break;
      case '\\':
        res.push_back({next.x, next.y, next.dy, next.dx});
        break;
      case '|':
        if (dx != 0) {
          res.push_back({next.x, next.y, 0, -1});
          res.push_back({next.x, next.y, 0, 1});
        } else {
          res.push_back(next);
        }
        break;
      case '-':
        if (dy != 0) {
          res.push_back({next.x, next.y, -1, 0});
          res.push_back({next.x, next.y, 1, 0});
        } else {
          res.push_back(next);
        }
        break;
      default:
        res.push_back(next);
        break;
    }

    return res;
  }
};

size_t bfs(Beam const& start, vector<string> const& matrix) {
  vector<Beam> beams{start};
  unordered_map<Pos, unordered_set<Direction>> visited;
  while (!beams.empty()) {
    vector<Beam> new_beams{};
    for (auto&& b : beams) {
      auto res{b.step(matrix, visited)};
      if (res.has_value()) {
        move(res.value().begin(), res.value().end(), back_inserter(new_beams));
      }
    }
    beams = new_beams;
  }
  return visited.size();
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<string> matrix{};
  string row;
  while (getline(ifs, row)) {
    matrix.push_back(row);
  }

  vector<Beam> starts{};
  // Top and bottom
  for (int x{}; x < matrix[0].size(); ++x) {
    starts.push_back(Beam(x, -1, 0, 1));
    starts.push_back(Beam(x, matrix.size(), 0, -1));
  }

  // Left and right
  for (int y{}; y < matrix.size(); ++y) {
    starts.push_back(Beam(-1, y, 1, 0));
    starts.push_back(Beam(matrix[0].size(), y, -1, 0));
  }

  size_t maximum{};
  for (auto&& s : starts) {
    maximum = max(maximum, bfs(s, matrix));
  }
  cout << maximum << endl;
}
