
#include <algorithm>
#include <string>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <utility>

/*
copy-and-swap - перегрузка operator=(const Draft&)
move-and-swap - перегрузка operator=(const Draft&&)
move a a - вызывается move-and-swap, проврка (this != &other) не проходит, и a остаётся таким же.
*/

class Draft {
  char* data_ = nullptr;
  size_t size_{};
  size_t capacity_{};

 public:
  Draft() = default;

  ~Draft() { delete[] data_; }

  void Clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  void Append(const char* str) { Append(std::string(str)); }

  void Append(const std::string& str) {
    size_t new_size = size_ + str.size();
    if (new_size > capacity_) {
      size_t new_capacity{};
      if (capacity_ == 0) {
        new_capacity = 16;
      } else {
        new_capacity = std::max(new_size, capacity_ * 2);
      }
      char* new_data = new char[new_capacity];
      if (data_) {
        std::copy(data_, data_ + size_, new_data);
        delete[] data_;
      }
      data_ = new_data;
      capacity_ = new_capacity;
    }
    std::copy(str.begin(), str.end(), data_ + size_);
    size_ = new_size;
  }

  Draft(const Draft& other) : size_(other.size_), capacity_(other.size_) {
    if (other.size_ > 0) {
      data_ = new char[capacity_];
      std::copy(other.data_, other.data_ + size_, data_);
    }
  }

  void Swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  Draft& operator=(const Draft& other) {
    if (this != &other) {
      Draft copy(other);
      Swap(copy);
    }
    return *this;
  }

  Draft(Draft&& other) noexcept
      : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft copy(std::move(other));
      Swap(copy);
    }
    return *this;
  }
  friend std::ostream& operator<<(std::ostream& os, const Draft& data) {
    if (data.size_ == 0) {
      return os << "(empty)";
    }
    for (size_t i = 0; i < data.size_; ++i) {
      os << data.data_[i];
    }
    return os;
  }
};

int main() {
  std::unordered_map<std::string, Draft> list;
  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    std::istringstream input(line);
    std::string operation;
    input >> operation;
    if (operation == "new") {
      std::string name;
      input >> name;
      list[name] = Draft();
    } else if (operation == "append") {
      std::string name;
      std::string text;
      input >> name >> text;
      list[name].Append(text);
    } else if (operation == "copy") {
      std::string dst;
      std::string scr;
      input >> dst >> scr;
      list[dst] = list[scr];
    } else if (operation == "move") {
      std::string dst;
      std::string scr;
      input >> dst >> scr;
      list[dst] = std::move(list[scr]);
    } else if (operation == "show") {
      std::string name;
      input >> name;
      std::cout << list[name] << "\n";
    } else if (operation == "quit") {
      return 0;
    } else {
      std::cout << "error\n";
    }
  }
}