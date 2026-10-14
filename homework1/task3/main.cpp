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

void Clear(char* board, int rows, int cols) {
  for (int y = 0; y < rows; y++) {
    for (int x = 0; x < cols; x++) {
      board[y * cols + x] = ' ';
    }
  }
}
bool Put(char* board, int rows, int cols, char c, int x, int y) {
  if (x < cols && y < rows && x >= 0 && y >= 0) {
    board[y * cols + x] = c;
    return true;
  }
  return false;
}

int LenStr(const char* s) {
  int len = 0;
  while (s[len] != '\0') {
    len++;
  }
  return len;
}

bool Text(char* board, int rows, int cols, int x, int y, const char* word) {
  int len = LenStr(word);
  if (y < 0 || x < 0 || y >= rows || x + len > cols) {
    return false;
  }
  for (int i = 0; i < len; i++) {
    Put(board, rows, cols, word[i], x + i, y);
  }
  return true;
}

void Print(char* board, int rows, int cols) {
  for (int y = 0; y < rows; y++) {
    for (int x = 0; x < cols; x++) {
      std::cout << board[y * cols + x];
    }
    std::cout << "\n";
  }
}

int main() {
  const int rows = 5;
  const int cols = 10;
  char board[rows][cols];
  Clear(&board[0][0], rows, cols);
  char cmd[16];
  while (std::cin >> cmd) {
    if (Equals(cmd, "quit")) {
      break;
    }

    if (Equals(cmd, "clear")) {
      Clear(&board[0][0], rows, cols);
    } else if (Equals(cmd, "print")) {
      Print(&board[0][0], rows, cols);
    } else if (Equals(cmd, "put")) {
      int x = 0;
      int y = 0;
      char c = ' ';
      std::cin >> x >> y >> c;
      if (!Put(&board[0][0], rows, cols, c, x, y)) {
        std::cout << "error" << "\n";
      }
    } else if (Equals(cmd, "text")) {
      int x = 0;
      int y = 0;
      char word[32];
      std::cin >> x >> y >> word;
      if (!Text(&board[0][0], rows, cols, x, y, word)) {
        std::cout << "error" << "\n";
      }
    }
  }
}