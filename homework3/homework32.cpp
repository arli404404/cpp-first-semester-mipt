#include <concepts>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
concept Printable = requires(std::ostream& out, const T& value) {
  { out << value } -> std::same_as<std::ostream&>;
};

template <typename T, typename U>
requires Printable<T> && Printable<U> &&
         std::equality_comparable<T> &&
         std::equality_comparable<U>
class Pair {
 public:
  T first;
  U second;

  Pair(const T& a, const U& b) : first(a), second(b) {}

  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  friend std::ostream& operator<<(std::ostream& out,
                                  const Pair& pair) {
    return out << '(' << pair.first << ", " << pair.second << ')';
  }

  Pair<U, T> Swapped() const {
    return Pair<U, T>(second, first);
  }
};

template <typename T>
void Print(const std::vector<T>& records) {
  for (std::size_t i = 0; i < records.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }
    std::cout << records[i];
  }
  std::cout << '\n';
}

template <typename T>
bool CoorectIndex(const std::vector<T>& records, int i) {
  return i >= 0 &&
         static_cast<std::size_t>(i) < records.size();
}

template <typename T>
void Compare(const std::vector<T>& records, int i, int j) {
  if (!CoorectIndex(records, i) || !CoorectIndex(records, j)) {
    std::cout << "error\n";
    return;
  }

  std::cout << (records[i] == records[j] ? "equal" : "not equal")
            << '\n';
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;

  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    std::string journal;

    input >> command;

    if (command == "quit") {
      break;
    }

    input >> journal;

    if (command == "put" && journal == "room") {
      std::string name;
      int aud;

      if (input >> name >> aud) {
        rooms.emplace_back(name, aud);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "put" && journal == "course") {
      int slot;
      std::string title;

      if (input >> slot >> title) {
        courses.emplace_back(slot, title);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "print" && journal == "room") {
      Print(rooms);
    } else if (command == "print" && journal == "course") {
      Print(courses);
    } else if (command == "find" && journal == "room") {
      std::string name;
      input >> name;

      bool found = false;

      for (const auto& pair : rooms) {
        if (pair.first == name) {
          std::cout << pair << '\n';
          found = true;
          break;
        }
      }

      if (!found) {
        std::cout << "error\n";
      }
    } else if (command == "eq") {
      int i;
      int j;

      if (!(input >> i >> j)) {
        std::cout << "error\n";
      } else if (journal == "room") {
        Compare(rooms, i, j);
      } else if (journal == "course") {
        Compare(courses, i, j);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "swap") {
      int i;

      if (!(input >> i)) {
        std::cout << "error\n";
      } else if (journal == "room" && CoorectIndex(rooms, i)) {
        std::cout << rooms[i].Swapped() << '\n';
      } else if (journal == "course" && CoorectIndex(courses, i)) {
        std::cout << courses[i].Swapped() << '\n';
      } else {
        std::cout << "error\n";
      }
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
