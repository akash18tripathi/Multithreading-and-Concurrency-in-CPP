#include <iostream>
#include <unordered_map>
#include <vector>
#include <chrono>
#include <mutex>
#include <memory>
#include <string>

using namespace std;

// ------------------- RollingCounter -------------------
class RollingCounter {
private:
    vector<int> buckets;
    int numBuckets;
    chrono::milliseconds bucketDuration;
    chrono::steady_clock::time_point startTime;
    mutex mtx;

    int getCurrentBucket() {
        auto now = chrono::steady_clock::now();
        auto ms = chrono::duration_cast<chrono::milliseconds>(now - startTime).count();
        return (ms / bucketDuration.count()) % numBuckets;
    }

public:
    RollingCounter(int numBuckets_, chrono::milliseconds bucketDuration_)
        : numBuckets(numBuckets_), bucketDuration(bucketDuration_), buckets(numBuckets_, 0) {
        startTime = chrono::steady_clock::now();
    }

    void increment() {
        lock_guard<mutex> lock(mtx);
        int idx = getCurrentBucket();
        buckets[idx]++;
    }

    int getCount() {
        lock_guard<mutex> lock(mtx);
        int sum = 0;
        for (int count : buckets) sum += count;
        return sum;
    }
};

// ------------------- RequestCounter per IP -------------------
class RequestCounter {
private:
    unordered_map<string, shared_ptr<RollingCounter>> counters;
    int numBuckets;
    chrono::milliseconds bucketDuration;
    mutex mapMtx;

public:
    RequestCounter(int numBuckets_, chrono::milliseconds bucketDuration_)
        : numBuckets(numBuckets_), bucketDuration(bucketDuration_) {}

    void increment(const string& ip) {
        shared_ptr<RollingCounter> counter;
        {
            lock_guard<mutex> lock(mapMtx);
            auto it = counters.find(ip);
            if (it == counters.end()) {
                counter = make_shared<RollingCounter>(numBuckets, bucketDuration);
                counters[ip] = counter;
            } else {
                counter = it->second;
            }
        }
        counter->increment();
    }

    int getCount(const string& ip) {
        lock_guard<mutex> lock(mapMtx);
        auto it = counters.find(ip);
        if (it == counters.end()) return 0;
        return it->second->getCount();
    }
};

// ------------------- Demo -------------------
int main() {
    RequestCounter rc(5, chrono::milliseconds(1000)); // 5 buckets, 1 sec each

    rc.increment("192.168.1.1");
    rc.increment("192.168.1.1");
    rc.increment("192.168.1.2");

    cout << "Count for 192.168.1.1: " << rc.getCount("192.168.1.1") << endl;
    cout << "Count for 192.168.1.2: " << rc.getCount("192.168.1.2") << endl;
    cout << "Count for 192.168.1.3: " << rc.getCount("192.168.1.3") << endl;

    return 0;
}