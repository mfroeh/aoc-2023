#include <cassert>
#include <fstream>
#include <ios>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Inclusive interval
struct Interval {
  unsigned start{}, end{};
  bool contains(unsigned value) { return value >= start && value <= end; }
};

struct Mapping {
  Interval source{};
  unsigned dest_start{};
  unsigned operator()(unsigned value) {
    assert(source.contains(value));
    return dest_start + (value - source.start);
  }
};

vector<Mapping> make_map(ifstream& ifs) {
  ifs.ignore(numeric_limits<streamsize>::max(), '\n');

  vector<Mapping> mappings{};
  string line;
  while (getline(ifs, line) && !line.empty()) {
    istringstream ss{line};
    unsigned dest_start, source_start, len;
    cout << line << endl;
    assert(ss >> dest_start >> source_start >> len);
    Interval source{source_start, source_start + len - 1};
    mappings.push_back({source, dest_start});
  }

  // One final mapping that can map all
  Interval interval{numeric_limits<unsigned>::min(),
                    numeric_limits<unsigned>::max()};
  mappings.push_back({interval, numeric_limits<unsigned>::min()});
  return mappings;
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  // parse seeds
  string line;
  getline(ifs, line);
  vector<unsigned> seeds{};
  istringstream iss{line};
  iss.ignore(numeric_limits<streamsize>::max(), ':');
  unsigned num{};
  while (iss >> num) {
    seeds.push_back(num);
  }
  ifs.ignore(numeric_limits<streamsize>::max(), '\n');

  vector<vector<Mapping>> maps{};
  for (size_t i{}; i < 7; ++i) {
    maps.push_back(make_map(ifs));
  }

  // O(|seeds|) * O(7) * O(|map|) = O(|seeds|) * O(|map|) = O(N^2)
  unsigned location_min{std::numeric_limits<unsigned>::max()};
  for (auto&& s : seeds) {
    unsigned value{s};
    for (auto&& map : maps) {
      for (auto&& mapping : map) {
        if (mapping.source.contains(value)) {
          value = mapping(value);
          break;
        }
      }
    }
    unsigned location{value};
    location_min = min(location, location_min);
  }
  cout << location_min << endl;
}
