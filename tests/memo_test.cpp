#include "src.hpp"
#include <cassert>
#include <sstream>

int calls = 0;
std::string Generate(int n) {
  ++calls;
  return "custom " + std::to_string(n);
}

int main() {
  std::ostringstream output;
  auto *original = std::cout.rdbuf(output.rdbuf());
  NormalEvent normal("normal", 3);
  NormalEvent completed("completed", 2);
  NotifyBeforeEvent before("before", 3, 2);
  CustomNotifyLateEvent late("late", 1, 2, Generate);
  {
    Memo memo(5);
    memo.AddEvent(&normal);
    memo.AddEvent(&late);
    memo.AddEvent(&completed);
    assert(calls == 0);
    memo.Tick();
    memo.AddEvent(&before);
    completed.SetComplete();
    memo.Tick();
    memo.Tick();
    late.SetComplete();
    memo.Tick();
    memo.Tick();
  }
  assert(calls == 2);
  const std::string expected = late.GetNotification(0) + "\n" +
      before.GetNotification(0) + "\n" + normal.GetNotification(0) + "\n" +
      late.GetNotification(1) + "\n" + before.GetNotification(1) + "\n";
  assert(output.str() == expected);
  // Destroying a partially simulated memo must release pending nodes.
  {
    Memo memo(10);
    memo.AddEvent(&normal);
    memo.AddEvent(&before);
  }
  std::cout.rdbuf(original);
}
