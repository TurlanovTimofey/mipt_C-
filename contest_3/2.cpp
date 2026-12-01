#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <concepts>

/*Написал концепты:
1) Canprint - проверка, что у данного типа определён оператор "<<";
2) CanCompare - проверка, что у данного типа определён оператор сравнения через
"==".
Код нее скомпилируется для структуры, у кторой нет операторов << и ==, например
если попытаемся создать Pair<BestFootballPlayer, int>, где:
struct BestFootballPlayer{
  int CristianoRonaldo{};
};
В качестве дополнения - специализация для типа пары <std::string, std::string>:
другой вывод.
*/
template <typename T>
concept CanPrint = requires(std::ostream& os, T value) {
  { os << value } -> std::same_as<std::ostream&>;
};

template <typename T>
concept CanCompare = requires(T first, T second) {
  { first == second } -> std::convertible_to<bool>;
};

template <CanPrint T1, CanPrint T2>
  requires CanCompare<T1> && CanCompare<T2>
class Pair {
 public:
  T1 first;
  T2 second;
  Pair(const T1& first, const T2& second) : first(first), second(second) {}
  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }
  friend std::ostream& operator<<(std::ostream& os, const Pair& pair) {
    return os << "(" << pair.first << ", " << pair.second << ")";
  }
};

template <>
class Pair<std::string, std::string> {
 public:
  std::string first;
  std::string second;
  Pair(const std::string& first, const std::string& second)
      : first(first), second(second) {}
  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }
  friend std::ostream& operator<<(std::ostream& os, const Pair& pair) {
    return os << "{" << pair.first << " - " << pair.second << "}";
  }
};

int main() {
  std::vector<Pair<std::string, int>> list_room;
  std::vector<Pair<int, std::string>> list_course;
  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    std::istringstream input(line);
    std::string operation;
    input >> operation;
    try {
      if (operation == "put") {
        std::string type;
        input >> type;
        if (type == "room") {
          std::string name;
          int audience{};
          if (!(input >> name >> audience)) {
            throw std::runtime_error("not enough arguments for put");
          }
          list_room.emplace_back(name, audience);
        } else if (type == "course") {
          int count{};
          std::string subject;
          if (!(input >> count >> subject)) {
            throw std::runtime_error("not enough arguments for put");
          }
          list_course.emplace_back(count, subject);
        } else {
          throw std::runtime_error("this journal does not exist");
        }
      } else if (operation == "print") {
        std::string type;
        input >> type;
        if (type == "room") {
          for (const auto& pair : list_room) {
            std::cout << pair << " ";
          }
          std::cout << "\n";
        } else if (type == "course") {
          for (const auto& pair : list_course) {
            std::cout << pair << " ";
          }
          std::cout << "\n";
        } else {
          throw std::runtime_error("this journal does not exist");
        }
      } else if (operation == "find") {
        std::string type;
        std::string name;
        if (!(input >> type >> name)) {
          throw std::runtime_error("not enough arguments for find");
        }
        if (type == "room") {
          bool found = false;
          for (const auto& pair : list_room) {
            if (pair.first == name) {
              std::cout << pair << "\n";
              found = true;
              break;
            }
          }
          if (!found) {
            throw std::runtime_error("error");
          }
        } else {
          throw std::runtime_error("find only for room");
        }
      } else if (operation == "eq") {
        std::string type;
        input >> type;
        if (type == "room") {
          int i{};
          int j{};
          if (!(input >> i >> j)) {
            throw std::runtime_error("not enough arguments for eq");
          }
          if (i < 0 || j < 0 || (i >= static_cast<int>(list_room.size())) ||
              (j >= static_cast<int>(list_room.size()))) {
            throw std::runtime_error("bad index");
          }
          if (list_room[i] == list_room[j]) {
            std::cout << "equal\n";
          } else {
            std::cout << "not equal\n";
          }
        } else if (type == "course") {
          int i{};
          int j{};
          if (!(input >> i >> j)) {
            throw std::runtime_error("not enough arguments for eq");
          }
          if (i < 0 || j < 0 || (i >= static_cast<int>(list_course.size())) ||
              (j >= static_cast<int>(list_course.size()))) {
            throw std::runtime_error("bad index");
          }
          if (list_course[i] == list_course[j]) {
            std::cout << "equal\n";
          } else {
            std::cout << "not equal\n";
          }
        } else {
          throw std::runtime_error("this journal does not exist");
        }
      } else if (operation == "quit") {
        return 0;
      } else {
        throw std::runtime_error("unknown command");
      }
    } catch (const std::exception& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
}