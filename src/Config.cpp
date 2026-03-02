#include "Config.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

bool parseBool(const std::string& value) {
    const std::string lower = [&]() {
        std::string out = value;
        std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        return out;
    }();

    if (lower == "1" || lower == "true" || lower == "yes" || lower == "on") {
        return true;
    }
    if (lower == "0" || lower == "false" || lower == "no" || lower == "off") {
        return false;
    }
    throw std::invalid_argument("Invalid bool value: " + value);
}

std::vector<std::string> splitComma(const std::string& text) {
    std::vector<std::string> out;
    std::istringstream iss(text);
    std::string token;
    while (std::getline(iss, token, ',')) {
        token = trim(token);
        if (!token.empty()) {
            out.push_back(token);
        }
    }
    return out;
}

}  // namespace

Config Config::fromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Could not open config file: " + path);
    }

    Config cfg;
    std::string line;
    int lineNumber = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }

        const std::size_t eq = line.find('=');
        if (eq == std::string::npos || eq == 0 || eq == line.size() - 1) {
            throw std::runtime_error("Invalid config at line " + std::to_string(lineNumber));
        }

        const std::string key = trim(line.substr(0, eq));
        const std::string value = trim(line.substr(eq + 1));

        if (key == "initial_servers") cfg.initialServers = std::stoi(value);
        else if (key == "clock_cycles") cfg.clockCycles = std::stoi(value);
        else if (key == "queue_fill_factor") cfg.queueFillFactor = std::stoi(value);
        else if (key == "min_queue_per_server") cfg.minQueuePerServer = std::stoi(value);
        else if (key == "max_queue_per_server") cfg.maxQueuePerServer = std::stoi(value);
        else if (key == "adjust_cooldown") cfg.adjustCooldown = std::stoi(value);
        else if (key == "min_request_time") cfg.minRequestTime = std::stoi(value);
        else if (key == "max_request_time") cfg.maxRequestTime = std::stoi(value);
        else if (key == "min_arrivals_per_cycle") cfg.minArrivalsPerCycle = std::stoi(value);
        else if (key == "max_arrivals_per_cycle") cfg.maxArrivalsPerCycle = std::stoi(value);
        else if (key == "processing_probability") cfg.processingProbability = std::stod(value);
        else if (key == "enable_switch") cfg.enableSwitch = parseBool(value);
        else if (key == "processing_initial_servers") cfg.processingInitialServers = std::stoi(value);
        else if (key == "streaming_initial_servers") cfg.streamingInitialServers = std::stoi(value);
        else if (key == "use_color") cfg.useColor = parseBool(value);
        else if (key == "seed") cfg.seed = static_cast<unsigned int>(std::stoul(value));
        else if (key == "log_path") cfg.logPath = value;
        else if (key == "blocked_ranges") cfg.blockedRanges = splitComma(value);
        else throw std::runtime_error("Unknown config key at line " + std::to_string(lineNumber) + ": " + key);
    }

    if (cfg.minRequestTime <= 0 || cfg.maxRequestTime < cfg.minRequestTime) {
        throw std::runtime_error("Invalid request time range in config");
    }
    if (cfg.maxArrivalsPerCycle < cfg.minArrivalsPerCycle) {
        throw std::runtime_error("Invalid arrival range in config");
    }
    if (cfg.minQueuePerServer <= 0 || cfg.maxQueuePerServer < cfg.minQueuePerServer) {
        throw std::runtime_error("Invalid queue threshold values in config");
    }
    if (cfg.processingProbability < 0.0 || cfg.processingProbability > 1.0) {
        throw std::runtime_error("processing_probability must be in [0,1]");
    }

    return cfg;
}
