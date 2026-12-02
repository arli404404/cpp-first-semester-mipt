#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  explicit IsCourse(int course) : course_(course) {}

  bool operator()(const Request& request) const {
    return request.course == course_;
  }

 private:
  int course_;
};

void Filter(std::vector<Request>& requests,
            const std::function<bool(const Request&)>& predicate) {
  requests.erase(std::remove_if(requests.begin(), requests.end(),
                                [&predicate](const Request& request) {
                                  return !predicate(request);
                                }),
                 requests.end());
}

void Print(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }

    const auto& request = requests[i];

    std::cout << request.id << ':' << request.course << ':' << request.priority;
  }

  std::cout << '\n';
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::vector<Request> requests;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;

    input >> command;

    if (command == "quit") {
      break;
    } else if (command == "add") {
      Request req{};

      if (input >> req.id >> req.course >> req.priority) {
        requests.push_back(req);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "print") {
      Print(requests);
    } else if (command == "filter_course") {
      int course;

      if (input >> course) {
        Filter(requests, IsCourse(course));
      } else {
        std::cout << "error\n";
      }
    } else if (command == "sort_priority") {
      std::stable_sort(requests.begin(), requests.end(),
                       [](const Request& a, const Request& b) {
                         return a.priority > b.priority;
                       });
    } else if (command == "filter_priority") {
      int priority;

      if (input >> priority) {
        Filter(requests, [priority](const Request& request) {
          return request.priority >= priority;
        });
      } else {
        std::cout << "error\n";
      }
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
