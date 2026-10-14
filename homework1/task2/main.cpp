#include <iostream>

bool Equals(const char* a, const char* b) {
  int i = 0;
  while (a[i] != '\0' && b[i] != '\0') {
    if (a[i] != b[i]) {
      return false;
    }
    i++;
  }
  return a[i] == b[i];
}

void Deposit(int& sum) {
  int k = 0;
  if (std::cin >> k && k > 0) {
    sum += k;
  } else {
    std::cout << "error" << "\n";
  }
}
void Withdraw(int& sum) {
  int k = 0;
  if (std::cin >> k && k > 0) {
    if (sum >= k) {
      sum -= k;
    } else {
      std::cout << "error" << "\n";
    }
  } else {
    std::cout << "error" << "\n";
  }
}
void Balance(int& sum) { std::cout << sum << "\n"; }
void Reset(int& sum) { sum = 0; }
void Add(int& sum) { sum++; }

using CmdPointer = void (*)(int&);
struct Command {
  const char* name;
  CmdPointer func;
};
const Command kCommands[] = {{"deposit", Deposit},
                             {"withdraw", Withdraw},
                             {"balance", Balance},
                             {"reset", Reset},
                             {"add", Add}};

int main() {
  int sum = 0;
  char cmd[16];
  while (std::cin >> cmd) {
    if (Equals(cmd, "stop")) {
      break;
    }
    bool flag = false;
    for (int i = 0; i < 5; i++) {
      if (Equals(cmd, kCommands[i].name)) {
        kCommands[i].func(sum);
        flag = true;
        break;
      }
    }
    if (!flag) {
      std::cout << "error" << "\n";
    }
  }
}