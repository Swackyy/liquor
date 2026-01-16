#pragma once
#include <vector>

namespace liquor {
    template<class ReturnType, class... Args>
    class Event {
    public:
        typedef ReturnType(*Listener)(Args...);
    private:
        ReturnType(*invoker)(const std::vector<Listener>&, Args...);
        std::vector<Listener> subscribers;
    public:
        explicit Event(ReturnType(*invoker)(const std::vector<Listener>&, Args...)) : invoker(invoker) {}

        void subscribe(Listener listener) {
            subscribers.push_back(listener);
        }

        ReturnType post(Args&&... args) const {
            return invoker(subscribers, args...);
        }
    };
}
