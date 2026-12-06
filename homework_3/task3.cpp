// В операторе копирующего присваивания используется copy-and-swap.
// В операторе перемещающего присваивания используется move-and-swap.
// При move a a содержимое черновика сохраняется.

#include <iostream>
#include <map>

class Draft {
 private:
  char* data;
  size_t size;
  size_t capasity;

 public:
  Draft() {
    size = 0;
    capasity = 0;
    data = nullptr;
  }
  Draft(const Draft& other) : size{other.size}, capasity{other.capasity} {
    data = new char[capasity];
    for (size_t i = 0; i < size; ++i) {
      data[i] = other.data[i];
    }
  }
  Draft(Draft&& other)
      : data{other.data}, size{other.size}, capasity{other.capasity} {
    other.data = nullptr;
    other.size = 0;
    other.capasity = 0;
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    std::swap(size, copy.size);
    std::swap(capasity, copy.capasity);
    std::swap(data, copy.data);
    return *this;
  }

  Draft& operator=(Draft&& other) {
    Draft copy(std::move(other));
    std::swap(size, copy.size);
    std::swap(capasity, copy.capasity);
    std::swap(data, copy.data);
    return *this;
  }
  ~Draft() { delete[] data; }

  void Append(const std::string& added_part) {
    size_t new_size = size + added_part.size();
    size_t new_capasity;
    if (capasity >= new_size) {
      for (size_t i = size; i < new_size; ++i) {
        data[i] = added_part[i - size];
      }
      size = new_size;
      return;
    }
    char* new_data;
    new_capasity = std::max(2 * capasity, new_size);
    new_data = new char[new_capasity];

    for (size_t i = 0; i < size; ++i) {
      new_data[i] = data[i];
    }
    for (size_t i = size; i < new_size; ++i) {
      new_data[i] = added_part[i - size];
    }
    size = new_size;
    capasity = new_capasity;
    std::swap(data, new_data);
    delete[] new_data;
  }
  friend std::ostream& operator<<(std::ostream& stream, const Draft& draft) {
    if (draft.size == 0) {
      stream << "(empty)";
      return stream;
    }
    for (size_t i = 0; i < draft.size; ++i) {
      stream << draft.data[i];
    }
    return stream;
  }

  void Clear() { size = 0; }
};

int main() {
  std::map<std::string, Draft> drafts;
  std::string command;

  while (std::cin >> command) {
    if (command == "new") {
      std::string name;
      std::cin >> name;
      drafts[name].Clear();
    } else if (command == "append") {
      std::string name;
      std::string text;
      std::cin >> name >> text;
      drafts.at(name).Append(text);
    } else if (command == "copy") {
      std::string dst;
      std::string src;
      std::cin >> dst >> src;
      drafts.at(dst) = drafts.at(src);
    } else if (command == "move") {
      std::string dst;
      std::string src;
      std::cin >> dst >> src;
      drafts.at(dst) = std::move(drafts.at(src));
    } else if (command == "show") {
      std::string name;
      std::cin >> name;
      std::cout << drafts.at(name) << '\n';
    } else if (command == "quit") {
      break;
    }
  }
}