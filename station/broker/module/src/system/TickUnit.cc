export module push.broker:system.TickUnit;

import std;
import cppism.stc;

namespace push {
using cppism::stc::Task;
using cppism::stc::units::Unit;

namespace broker::system {
class TickUnit : public Unit {
  public:
    virtual Task<bool> await() = 0;
};
}
}