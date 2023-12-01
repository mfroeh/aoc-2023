#include <algorithm>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

using namespace std;

inline constexpr auto hash_djb2a(std::string_view const sv) {
  unsigned long hash{5381};
  for (unsigned char c : sv) {
    hash = ((hash << 5) + hash) ^ c;
  }
  return hash;
}

// Operator that applies string hash to given string literal
constexpr inline auto operator""_sh(char const* str, size_t len) {
  return hash_djb2a(string_view{str, len});
}

constexpr char parse_digit(char const* str) {
  switch (hash_djb2a(str)) {
    case "zero"_sh:
      return '0';
    case "one"_sh:
      return '1';
    case "two"_sh:
      return '2';
    case "three"_sh:
      return '3';
    case "four"_sh:
      return '4';
    case "five"_sh:
      return '5';
    case "six"_sh:
      return '6';
    case "seven"_sh:
      return '7';
    case "eight"_sh:
      return '8';
    case "nine"_sh:
      return '9';
  }
  return 0;
}

int main(int argc, char* argv[]) {
  ifstream ifs{"in.txt"};

  regex regex{R"((?=(\d|one|two|three|four|five|six|seven|eight|nine)))"};

  unsigned sum{};
  string line;
  while (getline(ifs, line)) {
    vector<string> digits{};
    auto iter(sregex_iterator{line.begin(), line.end(), regex});
    transform(iter, sregex_iterator{}, back_inserter(digits),
              [](smatch match) { return match[1].str(); });

    string first{*digits.begin()};
    string last{*(digits.end() - 1)};
    char first_digit{first.size() == 1 ? first[0] : parse_digit(first.c_str())};
    char last_digit{last.size() == 1 ? last[0] : parse_digit(last.c_str())};

    sum += (first_digit - '0') * 10 + (last_digit - '0');
  }
  cout << sum << endl;
}
