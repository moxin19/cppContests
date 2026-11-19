#pragma once
#include <ostream>
#include <string>

struct IInventoryItem {
  virtual ~IInventoryItem() = default;
  virtual std::string InventoryId() const = 0;
  virtual std::string Name() const = 0;
  virtual std::string Describe() const = 0;
};

struct IEnergyConsumer {
  virtual ~IEnergyConsumer() = default;
  virtual double DailyEnergy() const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const IInventoryItem& item) {
  return os << item.Describe();
}
inline bool operator<(const IInventoryItem& a, const IInventoryItem& b) {
  return a.InventoryId() < b.InventoryId();
}
inline bool operator==(const IInventoryItem& a, const IInventoryItem& b) {
  return a.InventoryId() == b.InventoryId();
}