#pragma once

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

#include "Errors.hpp"
#include "Inventory.hpp"
#include "Registry.hpp"
#include "Things.hpp"
#include "Transport.hpp"

inline bool CompareById(const std::shared_ptr<IInventoryItem>& a,
                        const std::shared_ptr<IInventoryItem>& b) {
  return *a < *b;
}

class ServiceCenter {
 private:
  std::vector<std::shared_ptr<IInventoryItem>> fleet_;
  std::weak_ptr<IInventoryItem> focus_;

  std::shared_ptr<ModelSpec> scooter_spec_ =
      std::make_shared<ModelSpec>("Scooter", 25);
  std::shared_ptr<ModelSpec> bike_spec_ =
      std::make_shared<ModelSpec>("Bike", 20);
  std::shared_ptr<ModelSpec> ebike_spec_ =
      std::make_shared<ModelSpec>("E-Bike", 30);
  std::shared_ptr<ModelSpec> monowheel_spec_ =
      std::make_shared<ModelSpec>("Monowheel", 35);

  static const int kLogCap = 100;
  static const int kHisCap = 100;
  Registry<std::string, kLogCap> event_log_;
  Registry<std::weak_ptr<IInventoryItem>, kHisCap> focus_history_;

  static std::string ToLower(std::string s) {
    for (char& c : s) {
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
  }

  void Check(const std::string& id, const std::string& name, int score,
             double energy) {
    if (ToLower(name).find("broken") != std::string::npos) {
      throw InspectionError("item is broken");
    }
    if (score < 1 || score > 10) {
      throw CmdError("score must be between 1 and 10");
    }
    if (energy < 0) {
      throw CmdError("energy cannot be negative");
    }
    if (id.empty()) {
      throw CmdError("id cannot be empty");
    }
  }
  template <typename T>
  void AcceptItem(std::unique_ptr<T> item, const std::string& id,
                  const std::string& name, int score, double energy) {
    Check(id, name, score, energy);
    for (const auto& existing : fleet_) {
      if (*existing == *item) {
        throw CmdError("duplicate id");
      }
    }
    fleet_.push_back(std::move(item));
    event_log_.Add("ADD " + id);
  }

 public:
  void AddElectricScooter(const std::string& id, const std::string& name,
                          double energy, int score) {
    auto item = std::make_unique<IElectricScooter>(id, name, energy, score,
                                                   scooter_spec_);
    AcceptItem(std::move(item), id, name, score, energy);
  }
  void AddBike(const std::string& id, const std::string& name, int score) {
    auto item = std::make_unique<IBike>(id, name, score, bike_spec_);
    AcceptItem(std::move(item), id, name, score, 0);
  }
  void AddElectricBike(const std::string& id, const std::string& name,
                       double energy, int score) {
    auto item =
        std::make_unique<IElectricBike>(id, name, energy, score, ebike_spec_);
    AcceptItem(std::move(item), id, name, score, energy);
  }
  void AddHelmet(const std::string& id, const std::string& name) {
    auto item = std::make_unique<IHelmet>(id, name);
    AcceptItem(std::move(item), id, name, 1, 0);
  }
  void AddDocStation(const std::string& id, const std::string& name,
                     double energy) {
    auto item = std::make_unique<IDocStation>(id, name, energy);
    AcceptItem(std::move(item), id, name, 1, energy);
  }
  void AddMonowheel(const std::string& id, const std::string& name,
                    double energy, int score) {
    auto item =
        std::make_unique<IMonowheel>(id, name, energy, score, monowheel_spec_);
    AcceptItem(std::move(item), id, name, score, energy);
  }

  void PrintList() const {
    auto copy = fleet_;
    std::sort(copy.begin(), copy.end(), CompareById);
    for (const auto& item : copy) {
      std::cout << *item << "\n";
    }
  }
  void PrintEnergy() const {
    double total = 0;
    for (const auto& item : fleet_) {
      if (auto* ec = dynamic_cast<const IEnergyConsumer*>(item.get())) {
        total += ec->DailyEnergy();
      }
    }
    std::cout << std::fixed << std::setprecision(1) << total << "\n";
  }
  void PrintNovice() const {
    for (const auto& item : fleet_) {
      if (auto* tr = dynamic_cast<const ITransport*>(item.get())) {
        if (tr->IsForNovice()) {
          std::cout << *item << "\n";
        }
      }
    }
  }
  void Focus(const std::string& id) {
    bool is_in_fleet = false;
    for (const auto& item : fleet_) {
      if (item->InventoryId() == id) {
        is_in_fleet = true;
        focus_ = item;
        focus_history_.Add(item);
        event_log_.Add("FOCUS " + id);
        break;
      }
    }
    if (!is_in_fleet) {
      throw CmdError("id not found");
    }
  }
  void ShowFocus() const {
    if (auto item = focus_.lock()) {
      std::cout << *item << "\n";
    } else {
      std::cout << "expired\n";
    }
  }
  void Remove(const std::string& id) {
    bool is_in_fleet = false;
    for (size_t i = 0; i < fleet_.size(); ++i) {
      if (fleet_[i]->InventoryId() == id) {
        fleet_[i] = std::move(fleet_.back());
        fleet_.pop_back();
        is_in_fleet = true;
        event_log_.Add("REMOVE " + id);
        break;
      }
    }
    if (!is_in_fleet) {
      throw CmdError("id not found");
    }
  }
  void PrintLog() const { std::cout << event_log_; }
  void PrintFocus() const { std::cout << focus_history_; }
  void PrintMaxEnergy() const {
    std::shared_ptr<IInventoryItem> best = nullptr;
    double max_energy = -1.0;
    for (const auto& item : fleet_) {
      if (auto* ec = dynamic_cast<const IEnergyConsumer*>(item.get())) {
        if (ec->DailyEnergy() > max_energy) {
          max_energy = ec->DailyEnergy();
          best = item;
        }
      }
    }
    if (best == nullptr) {
      std::cout << "none\n";
      return;
    }
    std::cout << *best << " " << std::fixed << std::setprecision(1)
              << max_energy << "\n";
  }

  void PrintInfo(const std::string& id) const {
    for (const auto& item : fleet_) {
      if (item->InventoryId() == id) {
        std::cout << *item;
        if (auto* tr = dynamic_cast<const ITransport*>(item.get())) {
          std::cout << tr->spec_->category
                    << ", max_speed=" << tr->spec_->max_speed;
        }
        if (auto* ec = dynamic_cast<const IEnergyConsumer*>(item.get())) {
          std::cout << " energy=" << std::fixed << std::setprecision(1)
                    << ec->DailyEnergy();
        }
        std::cout << "\n";
        return;
      }
    }
    throw CmdError("id not found");
  }
};
