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

unordered_map<char, int> encode{
    {'A', 13}, {'K', 12}, {'Q', 11}, {'J', 10}, {'T', 9}, {'9', 8}, {'8', 7},
    {'7', 6},  {'6', 5},  {'5', 4},  {'4', 3},  {'3', 2}, {'2', 1},
};

enum HandType {
  Five,
  Four,
  Full,
  Three,
  TwoPair,
  OnePair,
  High,
};

struct Hand {
  array<int, 5> cards{};
  int bid{};
  HandType type{};

  Hand(string const& line) {
    unordered_map<int, int> counts{};
    for (size_t i{}; i < 5; ++i) {
      cards[i] = encode[line[i]];
      counts[cards[i]]++;
    }

    bid = stoi(line.substr(6, line.size()));

    if (counts.size() == 1) {
      type = Five;
    } else if (counts.size() == 2) {
      if (any_of(counts.begin(), counts.end(),
                 [](auto pair) { return pair.second == 4; })) {
        type = Four;
      } else if (any_of(counts.begin(), counts.end(),
                        [](auto pair) { return pair.second == 3; })) {
        type = Full;
      } else {
        cout << *this << endl;
      }
    } else if (counts.size() == 3) {
      if (any_of(counts.begin(), counts.end(),
                 [](auto pair) { return pair.second == 3; })) {
        type = Three;
      } else if (any_of(counts.begin(), counts.end(),
                        [](auto pair) { return pair.second == 2; })) {
        type = TwoPair;
      } else {
        cout << *this << endl;
      }
    } else if (counts.size() == 4) {
      type = OnePair;
    } else {
      type = High;
    }
  }

  friend bool operator<(Hand const& lhs, Hand const& rhs) {
    if (lhs.type != rhs.type) {
      return lhs.type < rhs.type;
    }

    for (size_t i{}; i < 5; ++i) {
      if (lhs.cards[i] != rhs.cards[i]) {
        return lhs.cards[i] > rhs.cards[i];
      }
    }
    return true;
  }

  friend ostream& operator<<(ostream& os, Hand const& hand) {
    for (size_t i{}; i < 5; ++i) {
      os << hand.cards[i] << " ";
    }
    return os;
  }
};

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<Hand> hands{};
  string line;
  while (getline(ifs, line)) {
    hands.push_back(Hand{line});
  }
  sort(hands.begin(), hands.end());

  int sum{};
  for (size_t i{}; i < hands.size(); ++i) {
    sum += (hands.size() - i) * hands[i].bid;
  }
  cout << sum << endl;
}
