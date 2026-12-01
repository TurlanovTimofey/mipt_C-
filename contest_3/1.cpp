#include <stdexcept>
#include <string>
#include <iostream>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <sstream>

// своя команда avg: если журнал пуст, то ловим ошибку StateError, иначе выводим
// среднее всех оценок с округлениемдо 3 знаков после запятой.
// пример:
// add 1 8
// add 2 9
// avg
// вывод: 8.500
class LabError : public std::runtime_error {
 public:
  explicit LabError(const std::string& what) : std::runtime_error(what) {}
};

class ParseError : public LabError {
 public:
  explicit ParseError(const std::string& what) : LabError(what) {}
};

class RangeError : public LabError {
 public:
  explicit RangeError(const std::string& what) : LabError(what) {}
};

class StateError : public LabError {
 public:
  explicit StateError(const std::string& what) : LabError(what) {}
};

class Journal {
  std::vector<std::pair<int, int>> journal_;

 public:
  int Size() const { return static_cast<int>(journal_.size()); }
  void Add(int id, int score) { journal_.emplace_back(id, score); }
  void Undo() { journal_.pop_back(); }
  std::vector<std::pair<int, int>> List() const { return journal_; }
  double Average() const {
    int count = static_cast<int>(journal_.size());
    int64_t sum = 0;
    for (int i = 0; i < count; ++i) {
      sum += journal_[i].second;
    }
    return static_cast<double>(sum) / count;
  }
};

int main() {
  Journal journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    std::istringstream input(line);
    std::string operation;
    input >> operation;
    try {
      if (operation == "add") {
        int id{};
        int score{};
        if (!(input >> id >> score)) {
          throw ParseError("not enough arguments for add");
        }
        if (score < 0 || score > 10) {
          throw RangeError("Score must be from 0 to 10, but we have: " +
                           std::to_string(score));
        }
        journal.Add(id, score);
      } else if (operation == "undo") {
        if (journal.Size() == 0) {
          throw StateError("The journal is clean");
        }
        journal.Undo();
      } else if (operation == "list") {
        int size = journal.Size();
        if (size == 0) {
          std::cout << "(empty)\n";
        } else {
          std::vector<std::pair<int, int>> list = journal.List();
          for (int i = 0; i < size; ++i) {
            std::cout << list[i].first << ":" << list[i].second << " ";
          }
          std::cout << "\n";
        }
      } else if (operation == "avg") {
        if (journal.Size() == 0) {
          throw StateError("The journal is clean");
        }
        std::cout << std::fixed << std::setprecision(3) << journal.Average()
                  << '\n';
      } else if (operation == "stop") {
        return 0;
      } else {
        throw ParseError("Unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}