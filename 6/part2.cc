#include <algorithm>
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

  string time_str;
  getline(ifs, time_str);
  time_str.erase(remove_if(time_str.begin(), time_str.end(),
                           [](char c) { return isspace(c); }),
                 time_str.end());

  ifs.ignore(numeric_limits<unsigned>::max(), ':');
  string distance_str;
  getline(ifs, distance_str);
  distance_str.erase(remove_if(distance_str.begin(), distance_str.end(),
                               [](char c) { return isspace(c); }),
                     distance_str.end());
  cout << time_str << endl;
  cout << distance_str << endl;

  long time{stol(time_str)};
  long distance{stol(distance_str)};

  auto f = [](long x, long time) { return (time - x) * x; };

  // time / 2 is maximum of (time-wait)*wait
  float max_wait{time / 2.f};

  // If we rewrite (time-x)*time = distance
  // time*x-x^2 = distance
  // time*x-x^2 - distance = 0
  // -x^2 + time*x - distance = 0
  // Quadratic formula (only for the positive case)
  // ax^2+bx+c=0
  auto quad = [](long a, long b, long c) {
    return (-b + sqrt(pow(b, 2) - 4 * a * c)) / (2 * a);
  };

  double intersection{ceil(quad(-1, time, -distance))};
  if (f(intersection, time) == distance)
    intersection++;  // We have to be above distance!
  long count{static_cast<long>(floor(max_wait - intersection) * 2)};
  // If the time isn't odd, we are counting the maximum twice
  if (time % 2 == 0) count--;
  cout << count << endl;
}
