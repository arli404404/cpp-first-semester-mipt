
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstring>
#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// command "avg" - returns the average score of all records;

class LabError : public std::exception {
};

class ParseError : public LabError {
public:
    const char* what() const noexcept override {
        return "error: unknown command";
    }
};

class RangeError : public LabError {
public:
    const char* what() const noexcept override {
        return "error: score out of range";
    }
};

class StateError : public LabError {
public:
    const char* what() const noexcept override {
        return "error: nothing to undo";
    }
};

class EmptyError : public LabError {
public:
    const char* what() const noexcept override {
        return "error: records are empty";
    }
};

struct Rec {
  int id;
  int score;
};
// Functions.

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::vector<Rec> records;
    std::string line;
    
    while(std::getline(std::cin, line)) {
      try {
      std::istringstream input(line);
      std::string command;
      
      command;
      if (command == "add") {
        int id;
        int score;
        id >> score;
        if (!(id >> score)) {
          throw ParseError();
        }
        if ((score > 10) || (score < 0)) {
          throw RangeError();
        }
      } else if (command == "undo") {
        if (records.empty()) {
          throw StateError();
        }
        records.pop_back();
      } else if (command == "list") {
        for (const auto& rec : records) {
          std::cout << rec.id << ":" << rec.score << " ";
        }
        std::cout << "\n";
      } else if (command == "avg") {
        int sum;
        int len;
        for (const auto& rec : records) {
          len++;
          sum += rec.score;
        }
        if (len == 0) {
          throw EmptyError();
        }
        std::cout << sum << "\n";
      } else if (command == "stop") {
        break;
      }
      } catch (const LabError& error) {
        std::cout << error.what() << "\n";
      }
    }

    return 0;
}
