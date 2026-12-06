// добавил filter_priority k оставляет заявки с приоритетом не меньше k через
// лямбду с захватом k
#include <algorithm>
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

struct IsCourse {
  int course;
  explicit IsCourse(int course) : course(course) {}
  bool operator()(const Request& req) const { return req.course == course; }
};

struct RequestList {
  std::vector<Request> list;
  void Add(int id, int course, int priority) {
    list.emplace_back(id, course, priority);
  }
  void Print() const {
    if (list.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (size_t i = 0; i < list.size(); ++i) {
      if (i != 0) {
        std::cout << " ";
      }
      std::cout << list[i].id << ":" << list[i].course << ":"
                << list[i].priority;
    }
    std::cout << "\n";
  }

  void Filter(const std::function<bool(const Request&)>& predicate) {
    std::vector<Request> temp;
    for (size_t i = 0; i < list.size(); ++i) {
      if (predicate(list[i])) {
        temp.push_back(list[i]);
      }
    }
    std::swap(temp, list);
  }

  void SortPriority() {
    std::sort(list.begin(), list.end(),
              [](const Request& req1, const Request& req2) {
                return req1.priority > req2.priority;
              });
  }
  void FilterPriority(int k) {
    Filter([k](const Request& req) { return req.priority >= k; });
  }
};

bool NoExtra(std::istringstream& stream) {
  std::string extra;
  return !(stream >> extra);
}

int main() {
  std::string line;
  RequestList requests;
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
    if (cmd == "add") {
      int id = 0;
      int course = 0;
      int priority = 0;
      if (!(line_stream >> id >> course >> priority) || !NoExtra(line_stream)) {
        std::cout << "error\n";
        continue;
      }
      requests.Add(id, course, priority);
    } else if (cmd == "print") {
      if (!NoExtra(line_stream)) {
        std::cout << "error\n";
        continue;
      }
      requests.Print();
    } else if (cmd == "filter_course") {
      int c = 0;
      if (!(line_stream >> c) || !NoExtra(line_stream)) {
        std::cout << "error\n";
        continue;
      }
      requests.Filter(IsCourse(c));
    } else if (cmd == "sort_priority") {
      if (!NoExtra(line_stream)) {
        std::cout << "error\n";
        continue;
      }
      requests.SortPriority();
    } else if (cmd == "filter_priority") {
      int k = 0;
      if (!(line_stream >> k) || !NoExtra(line_stream)) {
        std::cout << "error\n";
        continue;
      }
      requests.FilterPriority(k);
    } else {
      std::cout << "error\n";
    }
  }
}