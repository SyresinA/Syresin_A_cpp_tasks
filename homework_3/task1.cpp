// комманда avg - вывести средний балл всех работ

#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class LabError : public std::runtime_error {
 public:
  LabError(std::string message) : std::runtime_error{message} {}
};

class ParseError : public LabError {
 public:
  ParseError() : LabError{"incorrect input"} {};
};

class RangeError : public LabError {
 public:
  RangeError() : LabError{"score out of range"} {};
};

class StateError : public LabError {
 public:
  StateError() : LabError{"can not undo"} {}
};

class Registry {
 private:
  std::vector<std::pair<int, int>> records;

 public:
  void AddRecord(int id, int value) {
    if (value > 10 || value < 0) {
      throw RangeError();
    }
    records.emplace_back(id, value);
  }
  void Undo() {
    if (records.empty()) {
      throw StateError();
    }
    records.pop_back();
  }
  void List() {
    if (records.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (auto cur_it = records.begin(); cur_it != records.end(); ++cur_it) {
      if (cur_it != records.begin()) {
        std::cout << ' ';
      }
      std::cout << cur_it->first << ':' << cur_it->second;
    }
    std::cout << '\n';
  }
  void Avg() {
    if (records.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    double sum = 0;
    for (auto cur_it = records.begin(); cur_it != records.end(); ++cur_it) {
      sum += cur_it->second;
    }
    std::cout << std::fixed;
    std::cout.precision(1);
    std::cout << sum / records.size() << '\n';
  }
};

class CommandHandler {
 private:
  bool end_ = false;

  int ParseIntType(const std::string& str) {
    std::size_t pos;
    try {
      int value = std::stoi(str, &pos);
      if (pos != str.size()) {
        throw ParseError();
      }
      return value;

    } catch (const std::invalid_argument&) {
      throw ParseError();
    } catch (const std::out_of_range&) {
      throw ParseError();
    }
  }
  void ArgumentNumberCheck(unsigned excpected, unsigned got) {
    if (excpected != got) {
      throw ParseError();
    }
  }
  void ParseAdd(const std::vector<std::string>& arguments, Registry& registry) {
    ArgumentNumberCheck(2, arguments.size());
    registry.AddRecord(ParseIntType(arguments[0]), ParseIntType(arguments[1]));
  }
  void ParseUndo(const std::vector<std::string>& arguments,
                 Registry& registry) {
    ArgumentNumberCheck(0, arguments.size());
    registry.Undo();
  }
  void ParseList(const std::vector<std::string>& arguments,
                 Registry& registry) {
    ArgumentNumberCheck(0, arguments.size());
    registry.List();
  }
  void ParseAvg(const std::vector<std::string>& arguments, Registry& registry) {
    ArgumentNumberCheck(0, arguments.size());
    registry.Avg();
  }
  void ParseStop(const std::vector<std::string>& arguments, Registry&) {
    ArgumentNumberCheck(0, arguments.size());
    end_ = true;
  }

  std::map<std::string,
           void (CommandHandler::*)(const std::vector<std::string>&, Registry&)>
      command_map{{"add", &CommandHandler::ParseAdd},
                  {"undo", &CommandHandler::ParseUndo},
                  {"list", &CommandHandler::ParseList},
                  {"avg", &CommandHandler::ParseAvg},
                  {"stop", &CommandHandler::ParseStop}};

 public:
  bool End() { return end_; }
  void ParseCommand(std::string line, Registry& registry) {
    std::string command;
    std::istringstream stream(line);
    stream >> command;
    if (command == "") {
      return;
    }
    auto it = command_map.find(command);
    if (it == command_map.end()) {
      throw ParseError();
    }

    std::vector<std::string> arguments;
    std::string argument;
    while (stream >> argument) {
      arguments.push_back(argument);
    }
    (this->*(it->second))(arguments, registry);
  }
};

int main() {
  Registry registry;
  CommandHandler handler;
  std::string current_line;
  while (!handler.End() && std::getline(std::cin, current_line)) {
    try {
      handler.ParseCommand(current_line, registry);
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}