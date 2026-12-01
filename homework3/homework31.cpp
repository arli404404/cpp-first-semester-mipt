#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// command "avg" - returns the average score of all records;

class LabError : public std::exception {};

class ParseError : public LabError {
 public:
  const char* what() const noexcept override { return "unknown command"; }
};

class RangeError : public LabError {
 public:
  const char* what() const noexcept override { return "score out of range"; }
};

class StateError : public LabError {
 public:
  const char* what() const noexcept override { return "nothing to undo"; }
};

class EmptyError : public LabError {
 public:
  const char* what() const noexcept override { return "records are empty"; }
};

struct Rec {
  int id;
  int score;
};

double Average(const std::vector<Rec>& records) {
  int sum = 0;
  for (const auto& rec : records) {
    sum += rec.score;
  }
  if (records.empty()) {
    throw EmptyError();
  }
  return static_cast<double>(sum) / records.size();
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::vector<Rec> records;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;

      input >> command;
      if (command == "add") {
        int id;
        int score;
        if (!(input >> id >> score)) {
          throw ParseError();
        }
        if ((score > 10) || (score < 0)) {
          throw RangeError();
        }
        records.push_back({id, score});
      } else if (command == "undo") {
        if (records.empty()) {
          throw StateError();
        }
        records.pop_back();
      } else if (command == "list") {
        if (records.empty()) {
          std::cout << "empty";
        } else {
        for (const auto& rec : records) {
          std::cout << rec.id << ":" << rec.score << " ";
        }
      }
        std::cout << "\n";
      } else if (command == "avg") {
        std::cout << Average(records) << "\n";
      } else if (command == "stop") {
        break;
      } else {
        throw ParseError();
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << "\n";
    }
  }

  return 0;
}
