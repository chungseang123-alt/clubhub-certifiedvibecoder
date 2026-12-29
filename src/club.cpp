#include "clubhub/club.hpp"
#include <stdexcept>
#include <utility>

namespace clubhub {

Club::Club(int id, std::string name, std::string description, std::vector<std::string> memberStudentIds) : id_(id), name_(std::move(name)), description_(std::move(description)), memberStudentIds_(std::move(memberStudentIds)) {
    if (name_.empty()) throw std::invalid_argument("club name must not be empty");
}

void Club::approve() noexcept { status_ = ClubStatus::Approved; }

void Club::publish(Event event) {
    if (status_ != ClubStatus::Approved) {
        throw std::logic_error("only approved clubs may publish events");
    }
    events_.push_back(std::move(event));
}

} // namespace clubhub
