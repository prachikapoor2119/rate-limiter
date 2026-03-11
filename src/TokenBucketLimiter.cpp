#include "TokenBucketLimiter.h"
#include <chrono>
#include <algorithm>

TokenBucketLimiter::TokenBucketLimiter(double cap, double rate) {
    capacity = cap;
    refillRate = rate;
}

bool TokenBucketLimiter::allowRequest(const std::string& clientId) {

    long currentTime = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    if(clients.find(clientId) == clients.end()) {
        clients[clientId] = {capacity, currentTime};
    }

    ClientData &data = clients[clientId];

    long elapsed = currentTime - data.lastRefill;

    double newTokens = elapsed * refillRate;

    data.tokens = std::min(capacity, data.tokens + newTokens);
    data.lastRefill = currentTime;

    if(data.tokens >= 1) {
        data.tokens -= 1;
        return true;
    }

    return false;
}