#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <vector>

/**
 * @brief Runtime configuration for simulation behavior.
 */
struct Config {
    int initialServers = 10;
    int clockCycles = 10000;
    int queueFillFactor = 100;

    int minQueuePerServer = 50;
    int maxQueuePerServer = 80;
    int adjustCooldown = 25;

    int minRequestTime = 2;
    int maxRequestTime = 20;
    int minArrivalsPerCycle = 0;
    int maxArrivalsPerCycle = 4;
    double processingProbability = 0.5;

    bool enableSwitch = true;
    int processingInitialServers = 5;
    int streamingInitialServers = 5;

    bool useColor = true;
    unsigned int seed = 412;

    std::string logPath = "logs/simulation.log";
    std::vector<std::string> blockedRanges;

    /**
     * @brief Parse key=value configuration file.
     * @param path File path.
     * @return Parsed config.
     */
    static Config fromFile(const std::string& path);
};

#endif
