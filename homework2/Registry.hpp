#pragma once

#include <iostream>
#include <memory>

#include "Inventory.hpp"
template <typename T, int Cap>
struct Registry {
  T data_[Cap]{};
  int size_ = 0;
  void Add(const T& item) {
    if (size_ < Cap) {
      data_[size_] = item;
      size_ += 1;
    }
  }
  int Size() const { return size_; }
  const T& operator[](int index) const { return data_[index]; }
};

template <typename T, int Cap>
std::ostream& operator<<(std::ostream& os, const Registry<T, Cap>& reg) {
  for (int i = 0; i < reg.Size(); ++i) {
    os << reg[i] << "\n";
  }
  return os;
}

template <int Cap>
struct Registry<std::weak_ptr<IInventoryItem>, Cap> {
  std::weak_ptr<IInventoryItem> data_[Cap]{};
  int size_ = 0;

  void Add(const std::weak_ptr<IInventoryItem>& item) {
    if (!item.expired() && size_ < Cap) {
      data_[size_] = item;
      size_ += 1;
    }
  }

  int Size() const { return size_; }

  const std::weak_ptr<IInventoryItem>& operator[](int index) const {
    return data_[index];
  }
};
template <int Cap>
inline std::ostream& operator<<(
    std::ostream& os, const Registry<std::weak_ptr<IInventoryItem>, Cap>& reg) {
  for (int i = 0; i < reg.Size(); ++i) {
    if (auto ptr = reg[i].lock()) {
      os << *ptr << "\n";
    } else {
      os << "expired\n";
    }
  }
  return os;
}