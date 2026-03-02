#ifndef SWITCH_H
#define SWITCH_H

#include "LoadBalancer.h"

#include <functional>

/**
 * @brief Optional higher-level switch that routes by request type.
 */
class Switch {
public:
    /**
     * @brief Construct switch with two downstream load balancers.
     * @param processingLB LB dedicated to processing jobs.
     * @param streamingLB LB dedicated to streaming jobs.
     */
    Switch(LoadBalancer processingLB, LoadBalancer streamingLB);

    /**
     * @brief Route request by type: 'P' to processing, 'S' to streaming.
     * @param req Request.
     * @return True if downstream LB accepted request.
     */
    bool route(const Request& req);

    /**
     * @brief Tick both downstream load balancers in same cycle.
     * @param cycle Current cycle.
     * @param log Logger callback.
     */
    void tick(int cycle, const std::function<void(const std::string&)>& log);

    /**
     * @brief Access processing LB.
     * @return Const LB reference.
     */
    const LoadBalancer& processing() const;

    /**
     * @brief Access streaming LB.
     * @return Const LB reference.
     */
    const LoadBalancer& streaming() const;

private:
    LoadBalancer processing_;
    LoadBalancer streaming_;
};

#endif
