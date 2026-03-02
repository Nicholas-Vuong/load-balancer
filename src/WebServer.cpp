#include "WebServer.h"

WebServer::WebServer(int id) : id_(id), timeRemaining_(0), current_(std::nullopt) {}

bool WebServer::assign(const Request& request) {
    if (busy()) {
        return false;
    }
    current_ = request;
    timeRemaining_ = request.time;
    return true;
}

std::optional<Request> WebServer::tick() {
    if (!busy()) {
        return std::nullopt;
    }

    --timeRemaining_;
    if (timeRemaining_ <= 0) {
        std::optional<Request> done = current_;
        current_ = std::nullopt;
        timeRemaining_ = 0;
        return done;
    }

    return std::nullopt;
}

bool WebServer::busy() const {
    return current_.has_value();
}

int WebServer::id() const {
    return id_;
}
