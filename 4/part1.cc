#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <sstream>
#include <unordered_set>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
  int sum{};

  ifstream ifs{"in.txt"};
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
    int count{static_cast<int>(intersection.size())};
    sum += pow(2, count - 1);
  }
  cout << sum << endl;
}
