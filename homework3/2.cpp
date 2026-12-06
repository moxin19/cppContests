// ComparableCanOut требует сравнимости через == и что можно выводить в ostream.
//  Pair<std::vector<int>, int> не удовлетворяет концепту:
// std::vector<int> нельзя вывести через operator<<.
// Частичная специализация Pair<T, T> добавляет метод Swap(),
// который меняет first и second местами.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
concept ComparableCanOut = requires(const T& a, const T& b, std::ostream& out) {
  a == b;
  out << a << b;
};

template <ComparableCanOut T, ComparableCanOut U>
struct Pair {
  T first;
  U second;
  Pair(T first, U second) : first(first), second(second) {}
  bool operator==(const Pair& other) const {
    return (other.first == first && other.second == second);
  }
  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << "(" << pair.first << ", " << pair.second << ")";
  }
};

template <ComparableCanOut T>
struct Pair<T, T> {
  T first;
  T second;
  Pair(T first, T second) : first(first), second(second) {}
  bool operator==(const Pair& other) const {
    return (other.first == first && other.second == second);
  }
  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << "(" << pair.first << ", " << pair.second << ")";
  }
  void Swap() { std::swap(first, second); }
};
template <ComparableCanOut T, ComparableCanOut U>
struct Journal {
  std::vector<Pair<T, U>> data;
  void Put(T first, U second) { data.emplace_back(first, second); }
  void Print() const {
    for (size_t i = 0; i < data.size(); ++i) {
      if (i != 0) {
        std::cout << " ";
      }
      std::cout << data[i];
    }
    std::cout << "\n";
  }
  void Find(const T& first) const {
    for (const auto& pair : data) {
      if (pair.first == first) {
        std::cout << pair << "\n";
        return;
      }
    }
    std::cout << "error\n";
  }
  void IsEqual(int i, int j) const {
    if (i < 0 || j < 0 || i >= static_cast<int>(data.size()) ||
        j >= static_cast<int>(data.size())) {
      std::cout << "error\n";
      return;
    }
    if (data[i] == data[j]) {
      std::cout << "equal\n";
    } else {
      std::cout << "not equal\n";
    }
  }
};

bool NoExtra(std::istringstream& stream) {
  std::string extra;
  return !(stream >> extra);
}

int main() {
  Journal<std::string, int> room;
  Journal<int, std::string> course;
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
    std::string type;
    if (!(line_stream >> type) || (type != "room" && type != "course")) {
      std::cout << "error\n";
      continue;
    }
    if (cmd == "put") {
      if (type == "room") {
        std::string name;
        int aud = 0;
        if ((line_stream >> name >> aud) && NoExtra(line_stream)) {
          room.Put(name, aud);
        } else {
          std::cout << "error\n";
        }
      } else if (type == "course") {
        int slot = 0;
        std::string title;
        if ((line_stream >> slot >> title) && NoExtra(line_stream)) {
          course.Put(slot, title);
        } else {
          std::cout << "error\n";
        }
      }
    } else if (cmd == "print") {
      if (!NoExtra(line_stream)) {
        std::cout << "error\n";
        continue;
      }
      if (type == "room") {
        room.Print();
      } else if (type == "course") {
        course.Print();
      }
    } else if (cmd == "find") {
      std::string name;
      if (type == "room" && (line_stream >> name) && NoExtra(line_stream)) {
        room.Find(name);
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "eq") {
      int i = 0;
      int j = 0;
      if (!(line_stream >> i >> j) || !NoExtra(line_stream)) {
        std::cout << "error\n";
      } else if (type == "room") {
        room.IsEqual(i, j);
      } else {
        course.IsEqual(i, j);
      }
    } else {
      std::cout << "error\n";
    }
  }
}
