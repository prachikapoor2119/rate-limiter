#ifndef FIXED_WINDOW_LIMITER_H
#define FIXED_WINDOW_LIMITER_H

#include <unordered_map>
#include <string>

class FixedWindowLimiter {

private:
    int maxRequests;
    int windowSeconds;

    struct ClientData {
        long windowStart;
        int count;
    };

    std::unordered_map<std::string, ClientData> clients;

public:
    FixedWindowLimiter(int maxReq, int windowSec);

    bool allowRequest(const std::string& clientId);
};

#endif