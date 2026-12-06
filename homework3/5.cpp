// моделируем один принтер. дополнительный метод Rename меняет имя без
// освобождения ресурса. при исключении released выводится перед error, после
// чего через IsFree проверяем, что принтер свободен.
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

struct PrinterGuard {
 private:
  std::string name_;
  inline static int active = 0;

 public:
  explicit PrinterGuard(std::string name) : name_(name) {
    if (active != 0) {
      throw std::runtime_error("printer is busy");
    }
    ++active;
    std::cout << "acquired " << name_ << "\n";
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  ~PrinterGuard() {
    --active;
    std::cout << "released " << name_ << "\n";
  }

  void Use() const {
    if (active > 0) {
      std::cout << "using " << name_ << "\n";
    } else {
      throw std::runtime_error("printer is not acquired");
    }
  }
  static bool IsFree() { return active == 0; }

  void Rename(const std::string& new_name) { name_ = new_name; }
};

int main() {
  {
    PrinterGuard printer("lab-printer");
    printer.Use();
    if (PrinterGuard::IsFree()) {
      std::cout << "free\n";
    } else {
      std::cout << "not free\n";
    }
    printer.Rename("new-lab-printer");
    printer.Use();
  }

  if (PrinterGuard::IsFree()) {
    std::cout << "free\n";
  } else {
    std::cout << "not free\n";
  }

  try {
    PrinterGuard printer("simulated-printer");
    printer.Use();
    throw std::runtime_error("simulated failure");
  } catch (const std::runtime_error& e) {
    std::cout << "error: " << e.what() << "\n";
  }
  if (PrinterGuard::IsFree()) {
    std::cout << "free\n";
  } else {
    std::cout << "not free\n";
  }
}