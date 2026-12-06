// новая комманда - filter_priority k - оставляет только заявки
// c приоритетом >= k

#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
  friend std::ostream& operator<<(std::ostream& stream,
                                  const Request& request) {
    stream << request.id << ':' << request.course << ':' << request.priority;
    return stream;
  }
  Request(int get_id, int get_course, int get_priority)
      : id{get_id}, course{get_course}, priority{get_priority} {}
};

class IsCourse {
 private:
  int course_;

 public:
  IsCourse(int course) : course_{course} {}
  bool operator()(const Request& request) const {
    return request.course == course_;
  }
};

class Registry {
 private:
  std::vector<Request> requests;

 public:
  void Add(int id, int course, int priority) {
    requests.emplace_back(id, course, priority);
  }
  void Print() const {
    if (requests.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (auto request = requests.begin(); request != requests.end();
         ++request) {
      if (request != requests.begin()) {
        std::cout << " ";
      }
      std::cout << *request;
    }
    std::cout << '\n';
  }
  void Filter(std::function<bool(const Request&)> predicate) {
    std::erase_if(requests, std::not_fn(predicate));
  }
  void Sort(std::function<bool(const Request&, const Request&)> comparator) {
    std::sort(requests.begin(), requests.end(), comparator);
  }
};

int main() {
  Registry registry;
  std::string command;
  while (std::cin >> command) {
    if (command == "add") {
      int id, course, priority;
      std::cin >> id >> course >> priority;
      registry.Add(id, course, priority);
    } else if (command == "print") {
      registry.Print();
    } else if (command == "filter_course") {
      int course;
      std::cin >> course;
      IsCourse is_course(course);
      registry.Filter(is_course);
    } else if (command == "sort_priority") {
      registry.Sort([](const Request& first, const Request& second) {
        return first.priority > second.priority;
      });
    } else if (command == "filter_priority") {
      int priority;
      std::cin >> priority;
      registry.Filter([priority](const Request& request) {
        return request.priority >= priority;
      });
    } else if (command == "quit") {
      break;
    } else {
      std::cout << "error\n";
    }
  }
}
