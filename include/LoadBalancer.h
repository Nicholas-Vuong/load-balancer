#ifndef LOADBALANCER_H
#define LOADBALANCER_H

#include "Firewall.h"
#include "Request.h"
#include "WebServer.h"

#include <functional>
#include <queue>
#include <random>
#include <string>
#include <vector>

/**
 * @brief Captures simulation metrics for one load balancer.
 */
struct BalancerStats {
    std::uint64_t accepted = 0;
    std::uint64_t blocked = 0;
    std::uint64_t processed = 0;

    std::uint64_t addEvents = 0;
    std::uint64_t removeEvents = 0;

    std::uint64_t maxQueue = 0;
    std::uint64_t totalQueue = 0;
    std::uint64_t samples = 0;
};

/**
 * @brief Simulates a load balancer with dynamic server scaling.
 */
class LoadBalancer {
public:
    /**
     * @brief Construct one load balancer.
     * @param name Name used in logs.
     * @param initialServers Initial number of web servers.
     * @param minQueuePerServer Lower threshold multiplier.
     * @param maxQueuePerServer Upper threshold multiplier.
     * @param adjustCooldown Cycles to wait between scaling actions.
     */
    LoadBalancer(
        std::string name,
        int initialServers,
        int minQueuePerServer,
        int maxQueuePerServer,
        int adjustCooldown
    );

    /**
     * @brief Add blocked IP range to local firewall.
     * @param range Range text "a.b.c.d-e.f.g.h".
     */
    void addBlockedRange(const std::string& range);

    /**
     * @brief Try to enqueue request, dropping if firewall blocks source IP.
     * @param req Request candidate.
     * @return True if accepted.
     */
    bool enqueue(const Request& req);

    /**
     * @brief Advance one full simulation cycle.
     * @param cycle Current cycle index.
     * @param log Logger callback.
     */
    void tick(int cycle, const std::function<void(const std::string&)>& log);

    /**
     * @brief Add randomized arrivals directly to this load balancer.
     * @param count Number of candidate requests.
     * @param rng Shared random engine.
     * @param timeDist Request-time distribution.
     * @param processingProbability Probability of 'P' request generation.
     * @param nextId Request id counter.
     */
    void generateArrivals(
        int count,
        std::mt19937& rng,
        std::uniform_int_distribution<int>& timeDist,
        double processingProbability,
        std::uint64_t& nextId
    );

    /**
     * @brief Get immutable stats snapshot.
     * @return Stats structure.
     */
    const BalancerStats& stats() const;

    /**
     * @brief Get current queue size.
     * @return Queue size.
     */
    std::size_t queueSize() const;

    /**
     * @brief Get active server count.
     * @return Number of servers.
     */
    std::size_t serverCount() const;

    /**
     * @brief Get balancer name.
     * @return Name.
     */
    const std::string& name() const;

private:
    void dispatch();
    void processServers(const std::function<void(const std::string&)>& log, int cycle);
    void rebalance(const std::function<void(const std::string&)>& log, int cycle);

    std::string name_;
    std::queue<Request> queue_;
    std::vector<WebServer> servers_;
    int nextServerId_;

    int minQueuePerServer_;
    int maxQueuePerServer_;
    int adjustCooldown_;
    int lastAdjustCycle_;

    Firewall firewall_;
    BalancerStats stats_;
};

#endif
