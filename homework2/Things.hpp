#pragma once
#include "Inventory.hpp"

struct IHelmet : IInventoryItem {
  std::string id_;
  std::string name_;
  IHelmet(std::string id, std::string name) : id_(id), name_(name) {}
  std::string InventoryId() const override { return id_; }
  std::string Name() const override { return name_; }
  std::string Describe() const override {
    std::string desc = id_ + " " + name_;
    return desc;
  }
};

struct IDocStation : IInventoryItem, IEnergyConsumer {
  std::string id_;
  std::string name_;
  double energy_;
  IDocStation(std::string id, std::string name, double energy)
      : id_(id), name_(name), energy_(energy) {}
  std::string InventoryId() const override { return id_; }
  std::string Name() const override { return name_; }
  std::string Describe() const override {
    std::string desc = id_ + " " + name_;
    return desc;
  }
  double DailyEnergy() const override { return energy_; }
};