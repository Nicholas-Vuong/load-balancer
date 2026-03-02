#include "LoadBalancer.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

LoadBalancer::LoadBalancer(
    std::string name,
    int initialServers,
    int minQueuePerServer,
    int maxQueuePerServer,
    int adjustCooldown
)
    : name_(std::move(name)),
      nextServerId_(1),
      minQueuePerServer_(minQueuePerServer),
      maxQueuePerServer_(maxQueuePerServer),
      adjustCooldown_(adjustCooldown),
      lastAdjustCycle_(0) {
    if (initialServers <= 0) {
        throw std::invalid_argument("initialServers must be > 0");
    }
    servers_.reserve(static_cast<std::size_t>(initialServers));
    for (int i = 0; i < initialServers; ++i) {
        servers_.emplace_back(nextServerId_++);
    }
}

void LoadBalancer::addBlockedRange(const std::string& range) {
    firewall_.addRange(range);
}

bool LoadBalancer::enqueue(const Request& req) {
    if (firewall_.isBlocked(req.inIp)) {
        ++stats_.blocked;
        return false;
    }

    queue_.push(req);
    ++stats_.accepted;
    return true;
}

void LoadBalancer::tick(int cycle, const std::function<void(const std::string&)>& log) {
    processServers(log, cycle);
    dispatch();
    rebalance(log, cycle);

    stats_.maxQueue = std::max<std::uint64_t>(stats_.maxQueue, queue_.size());
    stats_.totalQueue += queue_.size();
    ++stats_.samples;
}

void LoadBalancer::generateArrivals(
    int count,
    std::mt19937& rng,
    std::uniform_int_distribution<int>& timeDist,
    double processingProbability,
    std::uint64_t& nextId
) {
    for (int i = 0; i < count; ++i) {
        Request req = Request::randomRequest(rng, timeDist, processingProbability, nextId++);
        enqueue(req);
    }
}

const BalancerStats& LoadBalancer::stats() const {
    return stats_;
}

std::size_t LoadBalancer::queueSize() const {
    return queue_.size();
}

std::size_t LoadBalancer::serverCount() const {
    return servers_.size();
}

const std::string& LoadBalancer::name() const {
    return name_;
}

void LoadBalancer::dispatch() {
    for (WebServer& server : servers_) {
        if (queue_.empty()) {
            break;
        }
        if (!server.busy()) {
            server.assign(queue_.front());
            queue_.pop();
        }
    }
}

void LoadBalancer::processServers(const std::function<void(const std::string&)>& log, int cycle) {
    for (WebServer& server : servers_) {
        const std::optional<Request> done = server.tick();
        if (done.has_value()) {
            ++stats_.processed;
            std::ostringstream oss;
            oss << "[cycle " << cycle << "] " << name_ << " server " << server.id()
                << " finished req#" << done->id << " (" << done->jobType << ", "
                << done->inIp << " -> " << done->outIp << ")";
            log(oss.str());
        }
    }
}

void LoadBalancer::rebalance(const std::function<void(const std::string&)>& log, int cycle) {
    if (cycle - lastAdjustCycle_ < adjustCooldown_) {
        return;
    }

    const std::size_t servers = servers_.size();
    if (servers == 0) {
        return;
    }

    const std::size_t qSize = queue_.size();
    const std::size_t lower = static_cast<std::size_t>(minQueuePerServer_) * servers;
    const std::size_t upper = static_cast<std::size_t>(maxQueuePerServer_) * servers;

    if (qSize > upper) {
        servers_.emplace_back(nextServerId_++);
        ++stats_.addEvents;
        lastAdjustCycle_ = cycle;

        std::ostringstream oss;
        oss << "[cycle " << cycle << "] " << name_ << " scale up -> " << servers_.size()
            << " servers (queue=" << qSize << ", upper=" << upper << ")";
        log(oss.str());
        return;
    }

    if (qSize < lower && servers_.size() > 1U) {
        auto idleIt = std::find_if(servers_.rbegin(), servers_.rend(), [](const WebServer& s) {
            return !s.busy();
        });

        if (idleIt != servers_.rend()) {
            const int removedId = idleIt->id();
            servers_.erase(std::next(idleIt).base());
            ++stats_.removeEvents;
            lastAdjustCycle_ = cycle;

            std::ostringstream oss;
            oss << "[cycle " << cycle << "] " << name_ << " scale down -> " << servers_.size()
                << " servers (removed " << removedId << ", queue=" << qSize
                << ", lower=" << lower << ")";
            log(oss.str());
        }
    }
}
