#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <sstream>
#include <unordered_map>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
  unordered_map<int, int> counts{};

  ifstream ifs{"in.txt"};

  int cardid{1};
  string line;
  while (getline(ifs, line)) {
    istringstream iss{line};
    iss.ignore(999, ':');

    // Winning
    string nums;
    getline(iss, nums, '|');
    set<int> winning{};
    istringstream winningss{nums};
    int num{};
    while (winningss >> num) {
      winning.insert(num);
    }

    // Ours
    getline(iss, nums);
    set<int> ours{};
    istringstream ourss{nums};
    while (ourss >> num) {
      ours.insert(num);
    }

    // This is obviously more expensive than it needs to be, just wanted to give
    // set_intersection a try
    vector<int> intersection{};
    set_intersection(winning.begin(), winning.end(), ours.begin(), ours.end(),
                     back_inserter(intersection));

    counts[cardid]++;
    for (size_t i{1}; i <= intersection.size(); ++i) {
      // We win one copy, for each of our own cards (including our copies)
      counts[cardid + i] += counts[cardid];
    }
    cardid++;
  }

  int sum{};
  for (auto&& pair : counts) {
    sum += pair.second;
  }
  cout << sum << endl;
}
