#include <chrono>
#include <mutex>
#include <thread>
#include <iostream>
// #include <bits/stdc++.h>

using namespace std;

// Rate Limiter (Multithreaded Environment)
// Design a rate limiter that:
// ● Allows only N requests per second.
// ● Works correctly with multiple threads hitting it.
// Focus:
// Token bucket / leaky bucket algorithm.

class RateLimiter{
private:
    double maxTokens;
    double availableTokens;
    double refillRate;
    chrono::steady_clock::time_point lastRefilled; // syntax to store time.
    mutex mtx;
    
public:
    void refill(){
        chrono::duration<double> elapsedSinceLastRefill = chrono::steady_clock::now() - lastRefilled;
        double newTokens = (elapsedSinceLastRefill*refillRate).count();
        this->availableTokens = min(maxTokens,this->availableTokens+newTokens);
    }
    RateLimiter(int bucketSize){
        this->maxTokens = bucketSize;
        this->availableTokens = bucketSize;
        this->refillRate = bucketSize;
        this->lastRefilled = chrono::steady_clock::now(); // Get current time.
    }

    bool allowRequest(){
        lock_guard<mutex> lock(mtx);
        refill();
        if(availableTokens>=1.0){
            // allow
            this->availableTokens--;
            return true;
        }
        return false;
    }
    
};

void consumerThread(int id){
    RateLimiter limiter(2);
    for(int i=0;i<10;i++){
        if(limiter.allowRequest()){
            cout << "Thread " << id << " allowed\n";
        }else{
            cout << "Thread " << id << " rejected\n";
        }
        this_thread::sleep_for(chrono::milliseconds(100));
    }
};

int main() {
    vector<thread> threads;
    for(int i=0;i<3;i++){
        threads.emplace_back(consumerThread,i);
    }

    for (auto &t : threads) t.join();

    
    return 0;
}