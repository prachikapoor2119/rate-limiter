#include <iostream>
#include <thread>
#include <vector>

#include "FixedWindowLimiter.h"
#include "RateLimiterManager.h"

void simulateClient(std::string clientId,
                    FixedWindowLimiter &limiter,
                    RateLimiterManager &manager)
{
    std::cout << "Thread started for " << clientId << std::endl;
    for(int i=0;i<20;i++)
    {
        bool result = limiter.allowRequest(clientId);

        manager.recordRequest(clientId,result);

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

int main()

{
  std::cout << "Program started" << std::endl;
    std::cout << "Starting Rate Limiter Simulation\n";

    FixedWindowLimiter limiter(10,5);
    RateLimiterManager manager;

    std::vector<std::thread> threads;

    std::vector<std::string> clients =
    {"client1","client2","client3","client4","client5"};

    for(auto &c : clients)
    {
        threads.push_back(std::thread(simulateClient,
                                      c,
                                      std::ref(limiter),
                                      std::ref(manager)));
    }

    for(auto &t : threads)
    {
        t.join();
    }

    manager.printSummary();

    return 0;
}