#ifndef FIREWALL_H
#define FIREWALL_H

#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief Represents one blocked IPv4 range [start, end].
 */
struct IpRange {
    std::uint32_t start; /**< Start IPv4 integer value. */
    std::uint32_t end;   /**< End IPv4 integer value. */
};

/**
 * @brief Simple IP range blocker used by load balancer ingress.
 */
class Firewall {
public:
    /**
     * @brief Add blocked range expressed as "a.b.c.d-e.f.g.h".
     * @param rangeText Range string.
     */
    void addRange(const std::string& rangeText);

    /**
     * @brief Check if an IP is blocked by any configured range.
     * @param ip IPv4 string.
     * @return True if blocked.
     */
    bool isBlocked(const std::string& ip) const;

    /**
     * @brief Return configured range count.
     * @return Number of blocked ranges.
     */
    std::size_t rangeCount() const;

private:
    std::vector<IpRange> ranges_;
};

#endif
