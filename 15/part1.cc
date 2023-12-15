#include <fstream>
#include <iostream>
#include <string>

using namespace std;

unsigned char myhash(string const& str) {
  long h{};
  for (auto&& c : str) {
    h += c;
    h *= 17;
    h %= 256;
  }
  return h;
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  unsigned long sum{};
  string step;
  while (getline(ifs, step, ',')) {
    if (step[step.size() - 1] == '\n') step = step.substr(0, step.size() - 1);
    sum += myhash(step);
  }
  cout << sum << endl;
}
