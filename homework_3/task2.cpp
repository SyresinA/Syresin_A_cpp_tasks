// concept Printable - у типа определен operator<< для std::ostream;
// concept Comparable - у типа определён operator==;
// Pair<std::vector<int>,int> - не скомпилируется;
// Добавлен метод Pair SwapParts - возвращает объект с поменеными местами
// значениями;

#include <iostream>
#include <map>
#include <sstream>
#include <vector>

template <typename Type>
concept Printable =
    requires(std::ostream& os, const Type& value) { os << value; };

template <typename Type>
concept Comparable =
    requires(const Type& value1, const Type& value2) { value1 == value2; };

template <typename FirstType, typename SecondType>
  requires Printable<FirstType> && Printable<SecondType> &&
           Comparable<FirstType> && Comparable<SecondType>
class Pair {
 public:
  FirstType first;
  SecondType second;
  Pair(FirstType first_value, SecondType second_value)
      : first{first_value}, second{second_value} {}
  bool operator==(const Pair& other) const {
    return other.first == this->first && other.second == this->second;
  }
  friend std::ostream& operator<<(std::ostream& stream,
                                  const Pair<FirstType, SecondType>& pair) {
    stream << '(' << pair.first << ", " << pair.second << ')';
    return stream;
  }
  Pair<SecondType, FirstType> SwapParts() {
    return Pair<SecondType, FirstType>(second, first);
  }
};

template <typename FirstType, typename SecondType>
class Registry {
 private:
  std::vector<Pair<FirstType, SecondType>> records;

 public:
  void AddRecord(FirstType first_value, SecondType second_value) {
    records.emplace_back(first_value, second_value);
  }
  void List() {
    if (records.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (auto it = records.begin(); it != records.end(); ++it) {
      if (it != records.begin()) {
        std::cout << ' ';
      }
      std::cout << *it;
    }
    std::cout << '\n';
  }
  void IsEqual(int index1, int index2) {
    if (records.at(index1) == records.at(index2)) {
      std::cout << "equal\n";
    } else {
      std::cout << "not equal\n";
    }
  }
  void Find(FirstType first) {
    for (auto& pair : records) {
      if (first == pair.first) {
        std::cout << pair << '\n';
        return;
      }
    }
    throw std::exception();
  }
};

class CommandHandler {
 private:
  bool end_ = false;

  int ParseIntType(const std::string& str) {
    std::size_t pos;
    int value = std::stoi(str, &pos);
    if (pos != str.size()) {
      throw std::exception();
    }
    return value;
  }

  void ArgumentNumberCheck(unsigned excpected, unsigned got) {
    if (excpected != got) {
      throw std::exception();
    }
  }

  void ParsePut(const std::vector<std::string>& arguments,
                Registry<int, std::string>& course_registry,
                Registry<std::string, int>& room_registry) {
    ArgumentNumberCheck(3, arguments.size());
    if (arguments[0] == "room") {
      room_registry.AddRecord(arguments[1], ParseIntType(arguments[2]));
    } else if (arguments[0] == "course") {
      course_registry.AddRecord(ParseIntType(arguments[1]), arguments[2]);
    } else {
      throw std::exception();
    }
  }

  void ParsePrint(const std::vector<std::string>& arguments,
                  Registry<int, std::string>& course_registry,
                  Registry<std::string, int>& room_registry) {
    ArgumentNumberCheck(1, arguments.size());
    if (arguments[0] == "room") {
      room_registry.List();
    } else if (arguments[0] == "course") {
      course_registry.List();
    } else {
      throw std::exception();
    }
  }

  void ParseEq(const std::vector<std::string>& arguments,
               Registry<int, std::string>& course_registry,
               Registry<std::string, int>& room_registry) {
    ArgumentNumberCheck(3, arguments.size());
    if (arguments[0] == "room") {
      room_registry.IsEqual(ParseIntType(arguments[1]),
                            ParseIntType(arguments[2]));
    } else if (arguments[0] == "course") {
      course_registry.IsEqual(ParseIntType(arguments[1]),
                              ParseIntType(arguments[2]));
    } else {
      throw std::exception();
    }
  }

  void ParseFind(const std::vector<std::string>& arguments,
                 Registry<int, std::string>&,
                 Registry<std::string, int>& room_registry) {
    ArgumentNumberCheck(2, arguments.size());
    if (arguments[0] != "room") {
      throw std::exception();
    }
    room_registry.Find(arguments[1]);
  }

  void ParseQuit(const std::vector<std::string>& arguments,
                 Registry<int, std::string>&, Registry<std::string, int>&) {
    ArgumentNumberCheck(0, arguments.size());
    end_ = true;
  }

  std::map<std::string,
           void (CommandHandler::*)(const std::vector<std::string>&,
                                    Registry<int, std::string>&,
                                    Registry<std::string, int>&)>
      command_map{{"put", &CommandHandler::ParsePut},
                  {"print", &CommandHandler::ParsePrint},
                  {"eq", &CommandHandler::ParseEq},
                  {"find", &CommandHandler::ParseFind},
                  {"quit", &CommandHandler::ParseQuit}};

 public:
  bool End() { return end_; }

  void ParseCommand(std::string line,
                    Registry<int, std::string>& course_registry,
                    Registry<std::string, int>& room_registry) {
    std::string command;
    std::istringstream stream(line);
    stream >> command;
    if (command == "") {
      return;
    }
    auto it = command_map.find(command);
    if (it == command_map.end()) {
      throw std::exception();
    }

    std::vector<std::string> arguments;
    std::string argument;
    while (stream >> argument) {
      arguments.push_back(argument);
    }
    (this->*(it->second))(arguments, course_registry, room_registry);
  }
};

int main() {
  Registry<int, std::string> course_registry;
  Registry<std::string, int> room_registry;
  CommandHandler handler;
  std::string current_line;
  while (!handler.End() && std::getline(std::cin, current_line)) {
    try {
      handler.ParseCommand(current_line, course_registry, room_registry);
    } catch (std::exception&) {
      std::cout << "error" << '\n';
    }
  }
}