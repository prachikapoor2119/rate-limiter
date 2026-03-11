#ifndef TOKEN_BUCKET_LIMITER_H
#define TOKEN_BUCKET_LIMITER_H

#include <unordered_map>
#include <string>

class TokenBucketLimiter {

private:
    double capacity;
    double refillRate;

    struct ClientData {
        double tokens;
        long lastRefill;
    };

    std::unordered_map<std::string, ClientData> clients;

public:
    TokenBucketLimiter(double cap, double rate);

    bool allowRequest(const std::string& clientId);
};

#endif