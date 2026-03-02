#include "Switch.h"

Switch::Switch(LoadBalancer processingLB, LoadBalancer streamingLB)
    : processing_(std::move(processingLB)), streaming_(std::move(streamingLB)) {}

bool Switch::route(const Request& req) {
    if (req.jobType == 'P') {
        return processing_.enqueue(req);
    }
    return streaming_.enqueue(req);
}

void Switch::tick(int cycle, const std::function<void(const std::string&)>& log) {
    processing_.tick(cycle, log);
    streaming_.tick(cycle, log);
}

const LoadBalancer& Switch::processing() const {
    return processing_;
}

const LoadBalancer& Switch::streaming() const {
    return streaming_;
}
