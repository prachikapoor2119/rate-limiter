#include "FixedWindowLimiter.h"
#include <chrono>

FixedWindowLimiter::FixedWindowLimiter(int maxReq, int windowSec) {
    maxRequests = maxReq;
    windowSeconds = windowSec;
}

bool FixedWindowLimiter::allowRequest(const std::string& clientId) {

    long currentTime = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    if(clients.find(clientId) == clients.end()) {
        clients[clientId] = {currentTime, 0};
    }

    ClientData &data = clients[clientId];

    if(currentTime - data.windowStart >= windowSeconds) {
        data.windowStart = currentTime;
        data.count = 0;
    }

    if(data.count < maxRequests) {
        data.count++;
        return true;
    }

    return false;
}