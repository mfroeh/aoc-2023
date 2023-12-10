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

enum TileType : char {
  Start = 'S',
  Vertical = '|',
  Horizontal = '-',
  NorthEast = 'L',
  NorthWest = 'J',
  SouthWest = '7',
  SouthEast = 'F',
  Ground = '.',
};

struct Tile {
  TileType type{};
  size_t i{}, j{};
};

bool list_contains(list<Tile> const& list, Tile const& next) {
  for (auto&& e : list) {
    if (e.i == next.i && e.j == next.j) return true;
  }
  return false;
}

bool can_connect(Tile const& prev, Tile const& next) {
  switch (prev.type) {
    case Vertical:
      if (next.i < prev.i)
        return next.type == Vertical || next.type == SouthWest ||
               next.type == SouthEast;
      else if (next.i > prev.i)
        return next.type == Vertical || next.type == NorthWest ||
               next.type == NorthEast;
      break;
    case Horizontal:
      if (next.j < prev.j)
        return next.type == Horizontal || next.type == NorthEast ||
               next.type == SouthEast;
      else if (next.j > prev.j)
        return next.type == Horizontal || next.type == NorthWest ||
               next.type == SouthWest;
      break;
    case NorthEast:
      if (next.i < prev.i)
        return next.type == Vertical || next.type == SouthWest ||
               next.type == SouthEast;
      else if (next.j > prev.j)
        return next.type == Horizontal || next.type == NorthWest ||
               next.type == SouthWest;
      break;
    case NorthWest:
      if (next.i < prev.i)
        return next.type == Vertical || next.type == SouthWest ||
               next.type == SouthEast;
      else if (next.j < prev.j)
        return next.type == Horizontal || next.type == NorthEast ||
               next.type == SouthEast;
      break;
    case SouthEast:
      if (next.i > prev.i)
        return next.type == Vertical || next.type == NorthWest ||
               next.type == NorthEast;
      else if (next.j > prev.j)
        return next.type == Horizontal || next.type == NorthWest ||
               next.type == SouthWest;
      break;
    case SouthWest:
      if (next.i > prev.i)
        return next.type == Vertical || next.type == NorthWest ||
               next.type == NorthEast;
      else if (next.j < prev.j)
        return next.type == Horizontal || next.type == NorthEast ||
               next.type == SouthEast;
      break;
    default:
      return false;
  }

  return false;
}

vector<Tile> get_adj(Tile const& t, vector<string> const& grid) {
  TileType up{t.i > 0 ? grid[t.i - 1][t.j] : '.'};
  TileType down{t.i < (grid.size() - 1) ? grid[t.i + 1][t.j] : '.'};
  TileType left{t.j > 0 ? grid[t.i][t.j - 1] : '.'};
  TileType right{t.j < (grid[t.i].size() - 1) ? grid[t.i][t.j + 1] : ':'};
  Tile upt{up, t.i - 1, t.j};
  Tile downt{down, t.i + 1, t.j};
  Tile leftt{left, t.i, t.j - 1};
  Tile rightt{right, t.i, t.j + 1};
  return {upt, downt, leftt, rightt};
}

optional<Tile> get_connecting(Tile const& prev, list<Tile> const& list,
                              vector<string> const& grid) {
  vector<Tile> adj{get_adj(prev, grid)};
  Tile up{adj[0]};
  Tile down{adj[1]};
  Tile left{adj[2]};
  Tile right{adj[3]};

  switch (prev.type) {
    case Vertical:
      if (can_connect(prev, up) && !list_contains(list, up))
        return up;
      else if (can_connect(prev, down) && !list_contains(list, down))
        return down;
      break;
    case Horizontal:
      if (can_connect(prev, left) && !list_contains(list, left))
        return left;
      else if (can_connect(prev, right) && !list_contains(list, right))
        return right;
      break;
    case NorthEast:
      if (can_connect(prev, up) && !list_contains(list, up))
        return up;
      else if (can_connect(prev, right) && !list_contains(list, right))
        return right;
      break;
    case NorthWest:
      if (can_connect(prev, up) && !list_contains(list, up))
        return up;
      else if (can_connect(prev, left) && !list_contains(list, left))
        return left;
      break;
    case SouthWest:
      if (can_connect(prev, down) && !list_contains(list, down))
        return down;
      else if (can_connect(prev, left) && !list_contains(list, left))
        return left;
      break;
    case SouthEast:
      if (can_connect(prev, down) && !list_contains(list, down))
        return down;
      else if (can_connect(prev, right) && !list_contains(list, right))
        return right;
      break;
    default:
      return nullopt;
  }
  return nullopt;
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<string> grid{};
  string row;
  while (getline(ifs, row)) {
    grid.push_back(row);
  }

  Tile start{};
  for (size_t i{}; i < grid.size(); ++i) {
    auto startIt{find(grid[i].begin(), grid[i].end(), 'S')};
    if (startIt != grid[i].end()) {
      start = Tile{Start, i, static_cast<size_t>(startIt - grid[i].begin())};
      break;
    }
  }

  // Figure out tile type of start
  vector<TileType> types{Vertical,  Horizontal, NorthEast,
                         NorthWest, SouthWest,  SouthEast};
  vector<Tile> adj{get_adj(start, grid)};
  for (auto&& t : types) {
    start.type = t;
    auto count{count_if(adj.begin(), adj.end(), [&start](Tile const& tile) {
      return can_connect(start, tile);
    })};
    if (count == 2) break;
  }

  // Replace the 'S' by the new token
  grid[start.i][start.j] = start.type;

  optional<Tile> cur{start};
  list<Tile> loop{};
  do {
    cur = get_connecting(cur.value(), loop, grid);
    if (cur.has_value()) loop.push_back(cur.value());
  } while (cur.has_value());
  cout << ceil(loop.size() / 2.f) << endl;
}
