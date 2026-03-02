#ifndef REQUEST_H
#define REQUEST_H

#include <cstdint>
#include <random>
#include <string>

/**
 * @brief Represents one web request handled by the load balancer.
 */
struct Request {
    std::string inIp;   /**< Source IP address. */
    std::string outIp;  /**< Destination IP address. */
    int time;           /**< Processing time in clock cycles. */
    char jobType;       /**< Job type: 'P' (processing) or 'S' (streaming). */
    std::uint64_t id;   /**< Monotonic request identifier for tracing/logging. */

    /**
     * @brief Build a random request using provided distributions.
     * @param rng Shared random engine.
     * @param timeDist Distribution for request processing time.
     * @param processingProbability Probability of assigning type 'P'.
     * @param nextId Next request id value (incremented by caller).
     * @return Randomized request.
     */
    static Request randomRequest(
        std::mt19937& rng,
        std::uniform_int_distribution<int>& timeDist,
        double processingProbability,
        std::uint64_t nextId
    );

    /**
     * @brief Convert IPv4 text to 32-bit integer.
     * @param ip Dotted IPv4 string.
     * @return Integer representation.
     */
    static std::uint32_t ipToInt(const std::string& ip);

    /**
     * @brief Generate a random IPv4 address string.
     * @param rng Shared random engine.
     * @return Random IP in dotted format.
     */
    static std::string randomIp(std::mt19937& rng);
};

#endif
