#pragma once
#include <memory>

#include "Inventory.hpp"

struct ModelSpec {
  std::string category;
  int max_speed;
  ModelSpec(std::string cat, int speed) : category(cat), max_speed(speed) {}
};

struct ITransport : IInventoryItem {
  std::string id_;
  std::string name_;
  int score_;
  std::shared_ptr<ModelSpec> spec_;
  ITransport(std::string id, std::string name, int score,
             std::shared_ptr<ModelSpec> spec)
      : id_(id), name_(name), score_(score), spec_(spec) {}
  std::string InventoryId() const override { return id_; }
  std::string Name() const override { return name_; }
  std::string Describe() const override {
    std::string desc = id_ + " " + name_;
    return desc;
  }
  virtual bool IsForNovice() const { return score_ >= 6; }
};

struct IBike : ITransport {
  IBike(std::string id, std::string name, int score,
        std::shared_ptr<ModelSpec> spec)
      : ITransport(id, name, score, spec) {}
};

struct IElectricScooter : ITransport, IEnergyConsumer {
  double energy_;
  IElectricScooter(std::string id, std::string name, double energy, int score,
                   std::shared_ptr<ModelSpec> spec)
      : ITransport(id, name, score, spec), energy_(energy) {}
  double DailyEnergy() const override { return energy_; }
};

struct IElectricBike : ITransport, IEnergyConsumer {
  double energy_;
  IElectricBike(std::string id, std::string name, double energy, int score,
                std::shared_ptr<ModelSpec> spec)
      : ITransport(id, name, score, spec), energy_(energy) {}
  double DailyEnergy() const override { return energy_; }
};

struct IMonowheel : ITransport, IEnergyConsumer {
  double energy_;
  IMonowheel(std::string id, std::string name, double energy, int score,
             std::shared_ptr<ModelSpec> spec)
      : ITransport(id, name, score, spec), energy_(energy) {}
  double DailyEnergy() const override { return energy_; }
  bool IsForNovice() const override { return score_ >= 8; }
};
