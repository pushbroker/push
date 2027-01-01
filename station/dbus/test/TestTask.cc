export module push.dbus.test:TestTask;

import std;
import push.dbus;

namespace push::dbus::test {
export class TestTask {
  public:
    struct promise_type {
      private:
        std::shared_ptr<bool> _isReady;

      public:
        promise_type() :
            _isReady(std::make_shared<bool>(false)) {
        }

        static std::suspend_never initial_suspend() noexcept {
            return std::suspend_never();
        }

        static std::suspend_never final_suspend() noexcept {
            return std::suspend_never();
        }

        [[nodiscard]]
        TestTask get_return_object() const {
            return TestTask(_isReady);
        }

        void return_void() const {
            *_isReady = true;
        }

        static void unhandled_exception() {
            std::rethrow_exception(std::current_exception());
        }
    };

  private:
    std::shared_ptr<bool> _isCompleted;

  public:
    explicit TestTask(std::shared_ptr<bool> isCompleted) :
        _isCompleted(std::move(isCompleted)) {
    }

    [[nodiscard]]
    bool isCompleted() const {
        return *_isCompleted;
    }
};
}