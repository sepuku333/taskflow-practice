#include "events.hpp"

namespace taskflow {
    void EventBus::subscribe(const std::string& event, TaskCallback cb) {
        subs_[event].push_back(std::move(cb));
    }

    void EventBus::emit(const std::string& event, const Task& payload) const {
        auto it = subs_.find(event);
        if (it != subs_.end()) {
            for (const auto& cb : it->second) {
                cb(payload);
            }
        }
    }
}
