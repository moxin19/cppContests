#pragma once
#include <stdexcept>
#include <string>

struct FleetError : std::runtime_error {
  explicit FleetError(const std::string& msg) : std::runtime_error(msg) {}
};

struct InspectionError : FleetError {
  explicit InspectionError(const std::string& msg) : FleetError(msg) {}
};

struct CmdError : FleetError {
  explicit CmdError(const std::string& msg) : FleetError(msg) {}
};