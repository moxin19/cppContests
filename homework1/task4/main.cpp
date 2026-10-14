#include <iostream>

/*
 * Задача: поиск максимальной температуры в трёхмерной сетке комнаты.
 *
 * 1. Зачем int***:
 * Комната разбита на зоны не только по полу, но и по высоте (3D-пространство).
 * Получается массив этажей/слоёв, каждый слой — это массив строк, а строка —
 * массив чисел. Динамический 3D-массив в C++ создаётся именно как int***.
 *
 * 2. Зачем void*:
 * Представим, что мы передаём данные в общий блок обработки через
 * нетипизированный указатель void*, чтобы скрыть тип данных (универсальный
 * буфер). Внутри блока мы приводим void* обратно к int*** и работаем с
 * температурами.
 *
 * 3. Что делает программа:
 * Выделяет память под 3D-комнату (2x2x2), заполняет её значениями, передаёт
 * через void*, находит самую горячую точку и аккуратно удаляет память.
 */

int main() {
  const int levels = 2;
  const int rows = 2;
  const int cols = 2;

  int*** room = new int**[levels];
  for (int z = 0; z < levels; ++z) {
    room[z] = new int*[rows];
    for (int y = 0; y < rows; ++y) {
      room[z][y] = new int[cols];
    }
  }

  room[0][0][0] = 20;
  room[0][0][1] = 21;
  room[0][1][0] = 22;
  room[0][1][1] = 23;

  room[1][0][0] = 24;
  room[1][0][1] = 25;
  room[1][1][0] = 30;
  room[1][1][1] = 26;

  void* buffer = static_cast<void*>(room);

  int*** data = static_cast<int***>(buffer);

  int max_temp = data[0][0][0];
  int best_z = 0;
  int best_y = 0;
  int best_x = 0;

  for (int z = 0; z < levels; ++z) {
    for (int y = 0; y < rows; ++y) {
      for (int x = 0; x < cols; ++x) {
        if (data[z][y][x] > max_temp) {
          max_temp = data[z][y][x];
          best_z = z;
          best_y = y;
          best_x = x;
        }
      }
    }
  }

  std::cout << "Max temp: " << max_temp << "\n";
  std::cout << "Coordinates: z = " << best_z << ", y = " << best_y
            << ", x = " << best_x << "\n";
  for (int z = 0; z < levels; ++z) {
    for (int y = 0; y < rows; ++y) {
      delete[] room[z][y];
    }
    delete[] room[z];
  }
  delete[] room;

  return 0;
}