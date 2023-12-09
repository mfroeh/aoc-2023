#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

long predict_next(vector<long> const& vec) {
  if (all_of(vec.begin(), vec.end(), [](long n) { return n == 0; })) return 0;

  // Adjacent difference is as big as the container. It implicitly uses 0 for
  // index -1, so diffs[0] = vec[0].
  vector<long> diffs(vec.size());
  adjacent_difference(vec.begin(), vec.end(), diffs.begin());
  diffs.erase(diffs.begin());
  return vec[vec.size() - 1] + predict_next(diffs);
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  vector<vector<long>> series{};
  string line;
  while (getline(ifs, line)) {
    istringstream iss{line};

    vector<long> vec{};
    long num{};
    while (iss >> num) {
      vec.push_back(num);
    }
    series.push_back(vec);
  }

  vector<long> predictions(series.size());
  transform(series.begin(), series.end(), predictions.begin(),
            [](auto& s) { return predict_next(s); });

  long sum{accumulate(predictions.begin(), predictions.end(), 0)};
  cout << sum << endl;
}
