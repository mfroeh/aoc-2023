#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  ifs.ignore(numeric_limits<unsigned>::max(), ':');

  std::vector<int> times{};
  int num{};
  while (ifs >> num) {
    times.push_back(num);
  }
  ifs.clear();

  ifs.ignore(numeric_limits<unsigned>::max(), ':');

  std::vector<int> distances{};
  while (ifs >> num) {
    distances.push_back(num);
  }

  auto f = [](int x, int time) { return (time - x) * x; };

  int prod{1};
  for (size_t i{}; i < times.size(); ++i) {
    int time{times[i]};
    int distance{distances[i]};

    float max_wait{time / 2.f};
    int max_distance{f(max_wait, time)};
    if (max_distance <= distance) continue;

    bool is_odd{time % 2 == 1};
    // If odd, then optimal value is at .5
    int count{is_odd ? 2 : 1};
    float x{ceil(max_wait) + 1};
    while (f(x, time) > distance) {
      count += 2;  // symmetric function
      x++;
    }
    prod *= count;
  }
  cout << prod << endl;
}
