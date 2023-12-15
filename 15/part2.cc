#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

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

  // Hashmap
  array<list<pair<string, unsigned char>>, 256> boxes{};

  string step;
  while (getline(ifs, step, ',')) {
    auto op_it{find_if(step.begin(), step.end(),
                       [](char c) { return c == '=' || c == '-'; })};
    string label_str{step.begin(), op_it};
    unsigned char label{myhash(label_str)};

    // Collision list
    auto& list{boxes[label]};
    auto existing{find_if(list.begin(), list.end(), [&label_str](auto p) {
      return p.first == label_str;
    })};

    char op{*op_it};
    if (op == '-') {
      if (existing != list.end()) list.erase(existing);
    } else if (op == '=') {
      unsigned char digit = *(op_it + 1) - '0';
      if (existing == list.end()) {
        list.push_back({label_str, digit});
      } else {
        existing->second = digit;
      }
    }
  }

  long sum{};
  for (size_t i{}; i < boxes.size(); ++i) {
    size_t j{1};
    for (auto&& p : boxes[i]) {
      sum += (i + 1) * j * p.second;
      j++;
    }
  }
  cout << sum << endl;
}
