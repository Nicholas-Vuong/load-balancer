#include "Request.h"

#include <array>
#include <sstream>
#include <stdexcept>

Request Request::randomRequest(
    std::mt19937& rng,
    std::uniform_int_distribution<int>& timeDist,
    double processingProbability,
    std::uint64_t nextId
) {
    std::bernoulli_distribution typePick(processingProbability);

    Request req;
    req.inIp = randomIp(rng);
    req.outIp = randomIp(rng);
    req.time = timeDist(rng);
    req.jobType = typePick(rng) ? 'P' : 'S';
    req.id = nextId;
    return req;
}

std::uint32_t Request::ipToInt(const std::string& ip) {
    std::array<unsigned int, 4> parts{0, 0, 0, 0};
    char dot1 = 0;
    char dot2 = 0;
    char dot3 = 0;

    std::istringstream iss(ip);
    if (!(iss >> parts[0] >> dot1 >> parts[1] >> dot2 >> parts[2] >> dot3 >> parts[3]) ||
        dot1 != '.' || dot2 != '.' || dot3 != '.') {
        throw std::invalid_argument("Invalid IPv4 format: " + ip);
    }

    for (unsigned int part : parts) {
        if (part > 255U) {
            throw std::invalid_argument("IPv4 segment out of range: " + ip);
        }
    }

    return (parts[0] << 24U) | (parts[1] << 16U) | (parts[2] << 8U) | parts[3];
}

std::string Request::randomIp(std::mt19937& rng) {
    std::uniform_int_distribution<int> octet(0, 255);
    std::ostringstream oss;
    oss << octet(rng) << '.' << octet(rng) << '.' << octet(rng) << '.' << octet(rng);
    return oss.str();
}
