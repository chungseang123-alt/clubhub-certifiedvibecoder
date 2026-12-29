#pragma once
#include "clubhub/event.hpp"
#include <string>
#include <vector>

namespace clubhub {

enum class ClubStatus { Pending, Approved, Rejected };

class Club {
public:
    Club(int id, std::string name);
    int id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }
    ClubStatus status() const noexcept { return status_; }
    const std::vector<Event>& events() const noexcept { return events_; }
    void approve() noexcept;
    void publish(Event event);
private:
    int id_;
    std::string name_;
    ClubStatus status_ = ClubStatus::Pending;
    std::vector<Event> events_;
};

} // namespace clubhub
