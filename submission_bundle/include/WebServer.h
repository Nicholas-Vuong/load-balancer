#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Request.h"

#include <optional>

/**
 * @brief Simulates one web server processing one request at a time.
 */
class WebServer {
public:
    /**
     * @brief Construct a server with immutable id.
     * @param id Server id.
     */
    explicit WebServer(int id);

    /**
     * @brief Attempt to assign a request if server is idle.
     * @param request Request to assign.
     * @return True on successful assignment.
     */
    bool assign(const Request& request);

    /**
     * @brief Advance one clock cycle.
     * @return Completed request if finished this cycle.
     */
    std::optional<Request> tick();

    /**
     * @brief Check busy status.
     * @return True if currently handling a request.
     */
    bool busy() const;

    /**
     * @brief Get server id.
     * @return Server id.
     */
    int id() const;

private:
    int id_;
    int timeRemaining_;
    std::optional<Request> current_;
};

#endif
