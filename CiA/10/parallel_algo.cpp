#include <algorithm>
#include <execution>
#include <mutex>
#include <vector>

// parallel algo on class with internal synchronization
class X {
  mutable std::mutex m;
  int data;

public:
  X() : data(0) {}
  int get_value() const {
    std::lock_guard guard(m);
    return data;
  }
  void increment() {
    std::lock_guard guard(m);
    ++data;
  }
};

void increment_all(std::vector<X> &v) {
  std::for_each(std::execution::par, v.begin(), v.end(),
                [](X &x) { x.increment(); });
}

// parallel algo on class without internal synchronization
class Y {
  int data;

public:
  Y() : data(0) {}
  int get_value() const { return data; }
  void increment() { ++data; }
};

class ProtectedY {
  std::mutex m;
  std::vector<Y> v;

public:
  void lock() { m.lock(); }
  void unlock() { m.unlock(); }
  std::vector<Y> &get_vec() { return v; }
};

void increment_all(ProtectedY &data) {
  std::lock_guard guard(data);
  auto &v = data.get_vec();
  std::for_each(std::execution::par_unseq, v.begin(), v.end(),
                [](Y &y) { y.increment(); });
}
