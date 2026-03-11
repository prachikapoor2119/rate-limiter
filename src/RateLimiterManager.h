#ifndef RATE_LIMITER_MANAGER_H
#define RATE_LIMITER_MANAGER_H

#include <mutex>
#include <string>
#include <unordered_map>

class RateLimiterManager {

private:
    std::mutex mtx;

public:

    int totalRequests = 0;
    int allowed = 0;
    int rejected = 0;

    std::unordered_map<std::string, std::pair<int,int>> clientStats;

    void recordRequest(const std::string& clientId, bool allowedResult);

    void printSummary();
};

#endif