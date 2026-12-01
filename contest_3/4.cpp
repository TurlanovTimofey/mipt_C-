
#include <algorithm>
#include <functional>
#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include <utility>

// Своя фильтрация filter_priority - оставляет только те заявки, у которых
// prinority >= paramert

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
  int target_course_;

 public:
  explicit IsCourse(int course) : target_course_(course) {}
  bool operator()(const Request& request) const {
    return request.course == target_course_;
  }
};

void Filter(std::vector<Request>& list,
            std::function<bool(const Request&)> predicate) {
  std::vector<Request> filtered;
  for (const auto& request : list) {
    if (predicate(request)) {
      filtered.push_back(request);
    }
  }
  list = std::move(filtered);
}

int main() {
  std::vector<Request> list;
  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    std::istringstream input(line);
    std::string operation;
    input >> operation;
    if (operation == "add") {
      int id{};
      int course{};
      int priority{};
      if (!(input >> id >> course >> priority)) {
        std::cout << "error\n";
        continue;
      }
      list.emplace_back(id, course, priority);
    } else if (operation == "print") {
      if (list.empty()) {
        std::cout << "(empty)\n";
      } else {
        for (const auto& request : list) {
          std::cout << request.id << ":" << request.course << ":"
                    << request.priority << " ";
        }
        std::cout << "\n";
      }
    } else if (operation == "filter_course") {
      int course{};
      input >> course;
      Filter(list, IsCourse{course});
    } else if (operation == "filter_priority") {
      int parametr{};
      input >> parametr;
      Filter(list, [parametr](const Request& request) {
        return request.priority >= parametr;
      });
    } else if (operation == "sort_priority") {
      std::sort(list.begin(), list.end(),
                [](const Request& req_a, const Request& req_b) {
                  return req_a.priority > req_b.priority;
                });
    } else if (operation == "quit") {
      return 0;
    } else {
      std::cout << "error\n";
    }
  }
}