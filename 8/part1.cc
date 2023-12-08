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
  }

  size_t count{};
  size_t i{0};
  string cur{"AAA"};
  while (cur != "ZZZ") {
    char instruction{instructions[i]};
    if (instruction == 'L') {
      cur = map[cur].first;
    } else {
      cur = map[cur].second;
    }
    count++;
    if (++i >= instructions.size()) i = 0;
  }
  std::cout << count << endl;
}
