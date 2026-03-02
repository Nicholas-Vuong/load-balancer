#include "Config.h"
#include "LoadBalancer.h"
#include "Request.h"
#include "Switch.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

constexpr const char* RESET = "\033[0m";
constexpr const char* GREEN = "\033[32m";
constexpr const char* YELLOW = "\033[33m";
constexpr const char* RED = "\033[31m";
constexpr const char* CYAN = "\033[36m";

std::string style(const std::string& text, const char* color, bool enableColor) {
    if (!enableColor) {
        return text;
    }
    return std::string(color) + text + RESET;
}

void printBalancerSummary(const LoadBalancer& lb, std::ostream& out) {
    const BalancerStats& st = lb.stats();
    const double avgQueue = (st.samples == 0) ? 0.0 : static_cast<double>(st.totalQueue) / st.samples;

    out << "\n=== " << lb.name() << " Summary ===\n";
    out << "Accepted Requests : " << st.accepted << '\n';
    out << "Blocked Requests  : " << st.blocked << '\n';
    out << "Processed Requests: " << st.processed << '\n';
    out << "Scale Up Events   : " << st.addEvents << '\n';
    out << "Scale Down Events : " << st.removeEvents << '\n';
    out << "Max Queue Size    : " << st.maxQueue << '\n';
    out << "Avg Queue Size    : " << std::fixed << std::setprecision(2) << avgQueue << '\n';
    out << "Final Queue Size  : " << lb.queueSize() << '\n';
    out << "Final Servers     : " << lb.serverCount() << '\n';
}

}  // namespace

/**
 * @brief Driver for load balancer simulation.
 *
 * Usage:
 *   ./load_balancer [config_path]
 */
int main(int argc, char* argv[]) {
    try {
        const std::string configPath = (argc > 1) ? argv[1] : "config/config.txt";
        const Config cfg = Config::fromFile(configPath);

        std::filesystem::path logPath(cfg.logPath);
        if (logPath.has_parent_path()) {
            std::filesystem::create_directories(logPath.parent_path());
        }
        std::ofstream logFile(cfg.logPath);
        if (!logFile) {
            throw std::runtime_error("Failed to open log file: " + cfg.logPath);
        }

        auto log = [&](const std::string& line) {
            logFile << line << '\n';

            if (line.find("scale up") != std::string::npos) {
                std::cout << style(line, YELLOW, cfg.useColor) << '\n';
            } else if (line.find("scale down") != std::string::npos) {
                std::cout << style(line, CYAN, cfg.useColor) << '\n';
            } else if (line.find("blocked") != std::string::npos) {
                std::cout << style(line, RED, cfg.useColor) << '\n';
            } else {
                std::cout << style(line, GREEN, cfg.useColor) << '\n';
            }
        };

        std::cout << style("Load balancer simulation starting...", CYAN, cfg.useColor) << '\n';
        std::cout << "Config: " << configPath << '\n';
        std::cout << "Log   : " << cfg.logPath << '\n';

        std::mt19937 rng(cfg.seed);
        std::uniform_int_distribution<int> timeDist(cfg.minRequestTime, cfg.maxRequestTime);
        std::uniform_int_distribution<int> arrivalsDist(cfg.minArrivalsPerCycle, cfg.maxArrivalsPerCycle);
        std::uint64_t nextId = 1;

        if (cfg.enableSwitch) {
            LoadBalancer processing("Processing-LB", cfg.processingInitialServers, cfg.minQueuePerServer,
                                   cfg.maxQueuePerServer, cfg.adjustCooldown);
            LoadBalancer streaming("Streaming-LB", cfg.streamingInitialServers, cfg.minQueuePerServer,
                                  cfg.maxQueuePerServer, cfg.adjustCooldown);

            for (const std::string& range : cfg.blockedRanges) {
                processing.addBlockedRange(range);
                streaming.addBlockedRange(range);
            }

            Switch router(std::move(processing), std::move(streaming));

            const int initialQueueTarget =
                (cfg.processingInitialServers + cfg.streamingInitialServers) * cfg.queueFillFactor;
            for (int i = 0; i < initialQueueTarget; ++i) {
                Request req = Request::randomRequest(rng, timeDist, cfg.processingProbability, nextId++);
                router.route(req);
            }

            for (int cycle = 1; cycle <= cfg.clockCycles; ++cycle) {
                const int arrivals = arrivalsDist(rng);
                for (int i = 0; i < arrivals; ++i) {
                    Request req = Request::randomRequest(rng, timeDist, cfg.processingProbability, nextId++);
                    if (!router.route(req)) {
                        std::ostringstream oss;
                        oss << "[cycle " << cycle << "] blocked request #" << req.id << " from " << req.inIp;
                        log(oss.str());
                    }
                }

                router.tick(cycle, log);
            }

            printBalancerSummary(router.processing(), std::cout);
            printBalancerSummary(router.streaming(), std::cout);
            printBalancerSummary(router.processing(), logFile);
            printBalancerSummary(router.streaming(), logFile);
        } else {
            LoadBalancer single("Main-LB", cfg.initialServers, cfg.minQueuePerServer, cfg.maxQueuePerServer,
                               cfg.adjustCooldown);

            for (const std::string& range : cfg.blockedRanges) {
                single.addBlockedRange(range);
            }

            single.generateArrivals(cfg.initialServers * cfg.queueFillFactor, rng, timeDist,
                                    cfg.processingProbability, nextId);

            for (int cycle = 1; cycle <= cfg.clockCycles; ++cycle) {
                const int arrivals = arrivalsDist(rng);
                for (int i = 0; i < arrivals; ++i) {
                    Request req = Request::randomRequest(rng, timeDist, cfg.processingProbability, nextId++);
                    if (!single.enqueue(req)) {
                        std::ostringstream oss;
                        oss << "[cycle " << cycle << "] blocked request #" << req.id << " from " << req.inIp;
                        log(oss.str());
                    }
                }
                single.tick(cycle, log);
            }

            printBalancerSummary(single, std::cout);
            printBalancerSummary(single, logFile);
        }

        std::cout << style("Simulation complete.", CYAN, cfg.useColor) << '\n';
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
