#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  string instructions;
  getline(ifs, instructions);
  ifs.ignore(numeric_limits<streamsize>::max(), '\n');

  unordered_map<string, pair<string, string>> map{};
  vector<string> starts{};

  string line;
  while (getline(ifs, line)) {
    istringstream iss{line};

    string from;
    getline(iss, from, ' ');
    iss.ignore(numeric_limits<streamsize>::max(), '(');

    string l, r;
    getline(iss, l, ',');
    iss.ignore(numeric_limits<streamsize>::max(), ' ');
    getline(iss, r, ')');

    map.insert({from, {l, r}});
    if (from[2] == 'A') starts.push_back(from);
  }

  vector<size_t> counts(starts.size());
#pragma omp parallel for schedule(dynamic) shared(instructions, map, counts)
  for (size_t i = 0; i < starts.size(); ++i) {
    size_t count{};
    size_t j{0};
    string cur{starts[i]};
    while (cur[2] != 'Z') {
      char instruction{instructions[j]};
      if (instruction == 'L') {
        cur = map[cur].first;
      } else {
        cur = map[cur].second;
      }
      count++;
      if (++j >= instructions.size()) j = 0;
    }
    counts[i] = count;
  }

  // Compute least common multiple of the starts cycle lengths
  // This only works, because the next instruction after reaching an end node
  // (e.g. 11Z) will always lead back to the cycle start (e.g. 11A)
  size_t max{*max_element(counts.begin(), counts.end())};
  size_t multiple{max};
  auto has_no_factor = [&multiple](size_t c) { return multiple % c != 0; };
  while (any_of(counts.begin(), counts.end(), has_no_factor)) {
    multiple += max;
  }

  cout << multiple << endl;
}
