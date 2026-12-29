#pragma once
#include "clubhub/event.hpp"
#include <string>
#include <vector>

namespace clubhub {

enum class ClubStatus { Pending, Approved, Rejected };

class Club {
public:
    Club(int id, std::string name, std::string description = {}, std::vector<std::string> memberStudentIds = {});
    int id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }
    const std::string& description() const noexcept { return description_; }
    ClubStatus status() const noexcept { return status_; }
    const std::vector<Event>& events() const noexcept { return events_; }
    const std::vector<std::string>& memberStudentIds() const noexcept { return memberStudentIds_; }
    void approve() noexcept;
    void publish(Event event);
private:
    int id_;
    std::string name_;
    std::string description_;
    ClubStatus status_ = ClubStatus::Pending;
    std::vector<Event> events_;
    std::vector<std::string> memberStudentIds_;
};

} // namespace clubhub
