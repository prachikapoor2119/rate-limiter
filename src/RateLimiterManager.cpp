#include "RateLimiterManager.h"
#include <iostream>

void RateLimiterManager::recordRequest(const std::string& clientId, bool allowedResult) {

    std::lock_guard<std::mutex> lock(mtx);

    totalRequests++;

    if(clientStats.find(clientId) == clientStats.end()) {
        clientStats[clientId] = {0,0};
    }

    if(allowedResult) {
        allowed++;
        clientStats[clientId].first++;
        std::cout << clientId << " ALLOWED\n";
    } else {
        rejected++;
        clientStats[clientId].second++;
        std::cout << clientId << " RATE_LIMITED\n";
    }
}

void RateLimiterManager::printSummary() {

    std::cout << "\n===== SUMMARY =====\n";

    std::cout << "Total Requests: " << totalRequests << "\n";
    std::cout << "Allowed: " << allowed << "\n";
    std::cout << "Rejected: " << rejected << "\n\n";

    for(auto &it : clientStats) {

        std::cout << it.first
                  << " → allowed " << it.second.first
                  << " rejected " << it.second.second << "\n";
    }
}