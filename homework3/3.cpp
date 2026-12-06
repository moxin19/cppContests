// Копирующее присваивание реализовано через copy and swap: создаём временную
// копию и обмениваемся с ней полями. Перемещающее присваивание реализовано
// через move and swap: создаём временный объект перемещением и вызываем Swap().
// При copy a a и move a a содержимое черновика сохраняется.
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

class Draft {
 private:
  char* data_ = nullptr;
  size_t size_ = 0;
  size_t capacity_ = 0;

  void Reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
      return;
    }
    char* new_data = new char[new_capacity];
    for (size_t i = 0; i < size_; ++i) {
      new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

 public:
  Draft() = default;
  ~Draft() { delete[] data_; }
  Draft(const Draft& other) {
    Reserve(other.capacity_);
    for (size_t i = 0; i < other.size_; ++i) {
      data_[i] = other.data_[i];
    }
    size_ = other.size_;
  }
  Draft(Draft&& other) noexcept
      : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    Swap(temp);
    return *this;
  }
  Draft& operator=(Draft&& other) noexcept {
    Draft temp(std::move(other));
    Swap(temp);
    return *this;
  }

  void Append(const std::string& text) {
    size_t new_size = size_ + text.size();
    if (new_size > capacity_ && new_size <= capacity_ * 2) {
      Reserve(capacity_ * 2);
    } else if (new_size > capacity_ * 2) {
      Reserve(new_size);
    }
    for (size_t i = size_; i < new_size; ++i) {
      data_[i] = text[i - size_];
    }

    size_ = new_size;
  }

  void Swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void Clear() { size_ = 0; }
  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }
    for (size_t i = 0; i < draft.size_; ++i) {
      out << draft.data_[i];
    }
    return out;
  }
};

bool NoExtra(std::istringstream& stream) {
  std::string extra;
  return !(stream >> extra);
}

int main() {
  std::unordered_map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream line_stream(line);
    std::string cmd;
    if (!(line_stream >> cmd)) {
      continue;
    }
    if (cmd == "quit") {
      if (NoExtra(line_stream)) {
        break;
      }
      std::cout << "error\n";
      continue;
    }
    if (cmd == "new") {
      std::string name;
      if (!(line_stream >> name) || !NoExtra(line_stream)) {
        std::cout << "error\n";
        continue;
      }
      drafts[name].Clear();
    } else if (cmd == "append") {
      std::string name;
      std::string text;
      if (!(line_stream >> name >> text) || !NoExtra(line_stream) ||
          !drafts.contains(name)) {
        std::cout << "error\n";
        continue;
      }
      drafts[name].Append(text);
    } else if (cmd == "copy" || cmd == "move") {
      std::string dst;
      std::string src;
      if (!(line_stream >> dst >> src) || !NoExtra(line_stream) ||
          !drafts.contains(dst) || !drafts.contains(src)) {
        std::cout << "error\n";
        continue;
      }
      if (cmd == "copy") {
        drafts[dst] = drafts[src];
      } else if (cmd == "move") {
        drafts[dst] = std::move(drafts[src]);
      }
    } else if (cmd == "show") {
      std::string name;
      if (!(line_stream >> name) || !NoExtra(line_stream) ||
          !drafts.contains(name)) {
        std::cout << "error\n";
        continue;
      }
      std::cout << drafts[name] << "\n";
    } else {
      std::cout << "error\n";
    }
  }
}