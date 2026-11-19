#include <iostream>
#include <sstream>
#include <string>

#include "Errors.hpp"
#include "ServiceCenter.hpp"

int main() {
  std::string line;
  ServiceCenter serv_c;
  while (std::getline(std::cin, line)) {
    std::istringstream line_stream(line);
    std::string cmd;
    if (!(line_stream >> cmd)) {
      continue;
    }
    if (cmd == "quit") {
      break;
    }
    try {
      if (cmd == "list") {
        serv_c.PrintList();
      } else if (cmd == "energy") {
        serv_c.PrintEnergy();
      } else if (cmd == "novice") {
        serv_c.PrintNovice();
      } else if (cmd == "focus") {
        std::string id;
        if (!(line_stream >> id)) {
          throw CmdError("missing id");
        }
        serv_c.Focus(id);
      } else if (cmd == "show_focus") {
        serv_c.ShowFocus();
      } else if (cmd == "remove") {
        std::string id;
        if (!(line_stream >> id)) {
          throw CmdError("missing id");
        }
        serv_c.Remove(id);
      } else if (cmd == "add") {
        std::string type;
        std::string id;
        std::string name;
        if (!(line_stream >> type >> id >> name)) {
          throw CmdError("invalid add arguments");
        }
        if (type == "scooter") {
          double energy = 0;
          int score = 0;
          if (!(line_stream >> energy >> score)) {
            throw CmdError("invalid scooter arguments");
          }
          serv_c.AddElectricScooter(id, name, energy, score);
        } else if (type == "bike") {
          int score = 0;
          if (!(line_stream >> score)) {
            throw CmdError("invalid bike arguments");
          }
          serv_c.AddBike(id, name, score);
        } else if (type == "ebike") {
          double energy = 0;
          int score = 0;
          if (!(line_stream >> energy >> score)) {
            throw CmdError("invalid scooter arguments");
          }
          serv_c.AddElectricBike(id, name, energy, score);
        } else if (type == "helmet") {
          serv_c.AddHelmet(id, name);
        } else if (type == "dock") {
          double energy = 0;
          if (!(line_stream >> energy)) {
            throw CmdError("invalid dock arguments");
          }
          serv_c.AddDocStation(id, name, energy);
        } else if (type == "monowheel") {
          double energy = 0;
          int score = 0;
          if (!(line_stream >> energy >> score)) {
            throw CmdError("invalid monowheel arguments");
          }
          serv_c.AddMonowheel(id, name, energy, score);
        } else {
          throw CmdError("unknown item type");
        }
      } else if (cmd == "event_log") {
        std::cout << "event log:\n";
        serv_c.PrintLog();
      } else if (cmd == "focus_history") {
        std::cout << "focus history:\n";
        serv_c.PrintFocus();
      } else if (cmd == "max_energy") {
        serv_c.PrintMaxEnergy();
      } else if (cmd == "info") {
        std::string id;
        if (!(line_stream >> id)) {
          throw CmdError("missing id");
        }
        serv_c.PrintInfo(id);
      } else {
        throw CmdError("unknown command");
      }
    } catch (const std::exception& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
}