// моделирую доступ к телескопу.
// Пользователь может выставлять координаты наблюдаемого объекта
// При исключении released выводится раньше error,
// free подтверждает освобождение ресурса.

#include <iostream>
#include <stdexcept>

class TelescopeGuard {
 private:
  inline static bool acquired_ = false;
  std::string name_;
  double right_ascension_ = 0;
  double declination_ = 0;

 public:
  TelescopeGuard(std::string name) : name_{name} {
    if (acquired_) {
      throw std::runtime_error("telescope is busy");
    }
    std::cout << "acquired " << name_ << '\n';
    acquired_ = true;
  }

  TelescopeGuard(const TelescopeGuard& other) = delete;
  TelescopeGuard& operator=(const TelescopeGuard& other) = delete;

  void SetCoordinates(double ra, double dec) {
    right_ascension_ = ra;
    declination_ = dec;
  }

  void Use() {
    if (acquired_) {
      std::cout << "using " << name_ << '\n';
      std::cout << right_ascension_ << ' ' << declination_ << '\n';
    }
  }

  static bool IsFree() { return !acquired_; }

  ~TelescopeGuard() {
    acquired_ = false;
    std::cout << "released " << name_ << '\n';
  }
};

int main() {
  // нормальный сценарий
  {
    TelescopeGuard telescope("Hubble");
    telescope.SetCoordinates(15, 30);
    telescope.Use();
  }

  std::cout << (TelescopeGuard::IsFree() ? "free" : "busy") << '\n';

  // аварийный сценарий
  try {
    TelescopeGuard telescope("Hubble");
    telescope.SetCoordinates(15, 30);
    telescope.Use();
    throw std::runtime_error("observation failed");
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << '\n';
  }

  std::cout << (TelescopeGuard::IsFree() ? "free" : "busy") << '\n';
}