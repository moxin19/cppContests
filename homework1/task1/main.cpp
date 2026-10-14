#include <iomanip>
#include <iostream>

double Average(const int* temps, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += temps[i];
  }
  return sum / n;
}

void MinMax(const int* temps, int n, int& min, int& max) {
  min = temps[0];
  max = temps[0];
  for (int i = 1; i < n; i++) {
    if (temps[i] < min) {
      min = temps[i];
    }
    if (temps[i] > max) {
      max = temps[i];
    }
  }
}

int ColdDays(const int* temps, int n) {
  int count = 0;
  for (int i = 0; i < n; i++) {
    if (temps[i] < 0) {
      count++;
    }
  }
  return count;
}

int main() {
  int n = 0;
  std::cin >> n;
  int* temps = new int[n];
  for (int i = 0; i < n; i++) {
    std::cin >> temps[i];
  }
  int min = 0;
  int max = 0;
  MinMax(temps, n, min, max);
  std::cout << std::fixed << std::setprecision(1) << Average(temps, n) << "\n";
  std::cout << min << " " << max << "\n";
  std::cout << ColdDays(temps, n) << "\n";
  delete[] temps;
}