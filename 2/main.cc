#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>

using namespace std;

int const RED{12};
int const GREEN{13};
int const BLUE{14};

void parse_one(string const& set, unordered_map<char, int>& drawn) {
  istringstream setss{set};
  string color{};
  int count{};
  while (setss >> count >> color) {
    drawn[color[0]] = max(drawn[color[0]], count);
  }
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};
  unordered_map<char, int> drawn{};

  int lastgameid{};
  int impossible{};
  int setsum{};

  string line;
  while (getline(ifs, line)) {
    istringstream liness{line};
    liness.ignore(4, ' ');
    liness >> lastgameid;
    liness.ignore(999, ':');

    drawn['r'] = 0;
    drawn['g'] = 0;
    drawn['b'] = 0;

    // Parse all the sets in the line
    string set;
    while (getline(liness, set, ';')) parse_one(set, drawn);

    setsum += drawn['r'] * drawn['g'] * drawn['b'];

    if (drawn['r'] > RED || drawn['g'] > GREEN || drawn['b'] > BLUE) {
      impossible += lastgameid;
    }
  }

  int maxpossible{((lastgameid * (lastgameid + 1)) / 2)};
  cout << maxpossible - impossible << endl;
  cout << setsum << endl;
}
