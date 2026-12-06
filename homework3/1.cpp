// добавил avg - вычисляет среднее score для всех элементов журнала и выводит
// его с точностью до десятых, при пустом списке кидает StateError("list
// empty"). пример работы: add 1 7 add 2 8 avg stop вывод: 7.5
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct LabError : std::runtime_error {
  explicit LabError(const std::string& msg) : std::runtime_error(msg) {}
};
struct ParseError : LabError {
  explicit ParseError(const std::string& msg) : LabError(msg) {}
};
struct RangeError : LabError {
  explicit RangeError(const std::string& msg) : LabError(msg) {}
};
struct StateError : LabError {
  explicit StateError(const std::string& msg) : LabError(msg) {}
};

struct Record {
  int id;
  int score;
};

struct Journal {
 private:
  std::vector<Record> records_;

 public:
  void Add(int id, int score) {
    if (score >= 0 && score <= 10) {
      records_.emplace_back(id, score);
    } else {
      throw RangeError("score out of range");
    }
  }

  void Undo() {
    if (!records_.empty()) {
      records_.pop_back();
    } else {
      throw StateError("nothing to undo");
    }
  }

  void List() const {
    if (records_.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (int i = 0; i < static_cast<int>(records_.size()); ++i) {
      if (i != 0) {
        std::cout << " ";
      }
      std::cout << records_[i].id << ":" << records_[i].score;
    }
    std::cout << "\n";
  }

  double Avg() const {
    if (records_.empty()) {
      throw StateError("list empty");
    }
    int sum = 0;
    int size = static_cast<int>(records_.size());
    for (int i = 0; i < size; ++i) {
      sum += records_[i].score;
    }
    return static_cast<double>(sum) / size;
  }
};

void CheckNoExtra(std::istringstream& stream) {
  std::string extra;
  if (stream >> extra) {
    throw ParseError("too many arguments");
  }
}

int main() {
  std::string line;
  Journal journal;
  while (std::getline(std::cin, line)) {
    std::istringstream line_stream(line);
    std::string cmd;
    if (!(line_stream >> cmd)) {
      continue;
    }
    try {
      if (cmd == "add") {
        int id = 0;
        int score = 0;
        if (!(line_stream >> id >> score)) {
          throw ParseError("invalid arguments");
        }
        CheckNoExtra(line_stream);
        journal.Add(id, score);
      } else if (cmd == "undo") {
        CheckNoExtra(line_stream);
        journal.Undo();
      } else if (cmd == "list") {
        CheckNoExtra(line_stream);
        journal.List();
      } else if (cmd == "avg") {
        CheckNoExtra(line_stream);
        std::cout << std::fixed << std::setprecision(1) << journal.Avg()
                  << "\n";
      } else if (cmd == "stop") {
        CheckNoExtra(line_stream);
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
}