#include "Firewall.h"

#include "Request.h"

#include <stdexcept>

void Firewall::addRange(const std::string& rangeText) {
    const std::size_t dash = rangeText.find('-');
    if (dash == std::string::npos || dash == 0 || dash == rangeText.size() - 1) {
        throw std::invalid_argument("Invalid IP range format: " + rangeText);
    }

    const std::string startIp = rangeText.substr(0, dash);
    const std::string endIp = rangeText.substr(dash + 1);

    IpRange range;
    range.start = Request::ipToInt(startIp);
    range.end = Request::ipToInt(endIp);

    if (range.start > range.end) {
        throw std::invalid_argument("Range start > end: " + rangeText);
    }

    ranges_.push_back(range);
}

bool Firewall::isBlocked(const std::string& ip) const {
    const std::uint32_t value = Request::ipToInt(ip);
    for (const IpRange& r : ranges_) {
        if (value >= r.start && value <= r.end) {
            return true;
        }
    }
    return false;
}

std::size_t Firewall::rangeCount() const {
    return ranges_.size();
}
