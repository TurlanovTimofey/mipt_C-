#include <iostream>
#include <string>
#include <stdexcept>

/*
Моделирую лабораторный принтер
Своё расширение: метод Rename: переименовывает принтер, не нарушая логику RAII.
В аварийном сценарии "released lab-printer" происходит до "error: simulated
failure", а значит ресурс освободил именно деструктор.
*/

class LabLock {
  std::string name_;
  bool acquired_{false};
  static inline int active_locks = 0;

 public:
  explicit LabLock(std::string name) : name_(std::move(name)) {
    acquired_ = true;
    ++active_locks;
    std::cout << "acquired " << name_ << "\n";
  }

  ~LabLock() {
    if (acquired_) {
      --active_locks;
      std::cout << "released " << name_ << "\n";
    }
  }

  LabLock(const LabLock&) = delete;
  LabLock& operator=(const LabLock&) = delete;

  LabLock(LabLock&&) = delete;
  LabLock& operator=(LabLock&&) = delete;

  void Use() const {
    if (acquired_) {
      std::cout << "using " << name_ << "\n";
    }
  }

  void Rename(const std::string& new_name) {
    if (acquired_) {
      name_ = new_name;
      std::cout << "renamed to " << name_ << "\n";
    }
  }

  static bool IsFree() { return active_locks == 0; }
};

int main() {
  {
    LabLock guard("lab-printer");
    guard.Use();
    guard.Rename("main-printer");
  }
  std::cout << (LabLock::IsFree() ? "free" : "busy") << "\n";

  try {
    {
      LabLock guard("lab-printer");
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << "\n";
  }
  std::cout << (LabLock::IsFree() ? "free" : "busy") << "\n";
  return 0;
}