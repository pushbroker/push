export module push.broker:system.PollUnit;

import cppism.stc;

namespace push {
using cppism::stc::Task;
using cppism::stc::units::Unit;

namespace broker::system {
class PollUnit : public Unit {
  public:
    virtual Task<int> await(int descriptor) = 0;
};
}
}