#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

class Draft {
 public:
  Draft() = default;

  ~Draft() {
    delete[] data_;
  }

  Draft(const Draft& other) {
    if (other.size_ != 0) {
      data_ = new char[other.size_];
      std::copy_n(other.data_, other.size_, data_);
      size_ = other.size_;
      capacity_ = other.size_;
    }
  }

  Draft(Draft&& other) noexcept {
    Swap(other);
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    Swap(temp);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temp(std::move(other));
      Swap(temp);
    }

    return *this;
  }

  void Swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }

    const auto max_size = std::numeric_limits<std::size_t>::max();

    if (text.size() > max_size - size_) {
      throw std::length_error("draft is too large");
    }

    const std::size_t req = size_ + text.size();

    if (req > capacity_) {
      std::size_t new_capacity = req;

      if (capacity_ <= max_size / 2) {
        new_capacity = std::max(req, capacity_ * 2);
      }

      char* new_data = new char[new_capacity];

      if (size_ != 0) {
        std::copy_n(data_, size_, new_data);
      }

      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }

    std::copy(text.begin(), text.end(), data_ + size_);
    size_ = req;
  }

  void clear() noexcept {
    size_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& out,
                                  const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }

    return out.write(
        draft.data_,
        static_cast<std::streamsize>(draft.size_));
  }

 private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::unordered_map<std::string, Draft> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    std::string name;

    input >> command;

    if (command == "quit") {
      break;
    }

    if (!(input >> name)) {
      std::cout << "error\n";
      continue;
    }

    if (command == "new") {
      drafts[name].clear();
      continue;
    }

    auto it = drafts.find(name);

    if (it == drafts.end()) {
      std::cout << "error\n";
      continue;
    }

    if (command == "append") {
      std::string text;

      if (input >> text) {
        it->second.append(text);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "show") {
      std::cout << it->second << '\n';
    } else if (command == "copy" || command == "move") {
      std::string s;
      input >> s;

      auto src = drafts.find(s);

      if (src == drafts.end()) {
        std::cout << "error\n";
        continue;
      }

      if (command == "copy") {
        it->second = src->second;
      } else {
        it->second = std::move(src->second);
      }
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
