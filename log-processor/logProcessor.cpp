#include <iostream>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <string>
#include <atomic>

using namespace std;

class LogProcessor {
private:
    queue<string> logQueue;
    mutex mtx;
    condition_variable cv;
    vector<thread> workers;
    atomic<bool> stop{false};

    void worker() {
        while (true) {
            string log;
            {
                unique_lock<mutex> lock(mtx);
                cv.wait(lock, [this] { return stop || !logQueue.empty(); });
                if (stop && logQueue.empty()) return;
                log = move(logQueue.front());
                logQueue.pop();
            }
            // Process the log
            cout << "Processed: " << log << " by thread "
                 << this_thread::get_id() << endl;
        }
    }

public:
    LogProcessor(size_t numThreads) {
        for (size_t i = 0; i < numThreads; ++i) {
            workers.emplace_back(&LogProcessor::worker, this);
        }
    }

    void submitLog(const string &log) {
        {
            lock_guard<mutex> lock(mtx);
            logQueue.push(log);
        }
        cv.notify_one();
    }

    void shutdown() {
        stop = true;
        cv.notify_all();
        for (auto &t : workers) {
            if (t.joinable()) t.join();
        }
    }

    ~LogProcessor() {
        shutdown();
    }
};

// ------------------ Demo ------------------
int main() {
    LogProcessor processor(4);

    for (int i = 0; i < 20; ++i) {
        processor.submitLog("Log entry " + to_string(i));
    }

    processor.shutdown();
    return 0;
}