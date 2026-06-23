
#include <condition_variable>
#include <cstdlib>
#include <thread>
#include <iostream>
#include <queue>
#include <mutex>

using namespace std;

// ➡ Implement a Thread-Safe Message Queue (HLD)
// ● Multiple producers.
// ● Multiple consumers.
// ● Blocking behavior.
// ● Graceful shutdown.
// Focus:
// Condition variables, fairness, throughput.

class MessageQueue{
private:
    queue<int> q;
    int capacity;
    bool shutDown;
    mutex mtx;
    condition_variable cv_notFull;
    condition_variable cv_notEmpty;

public:

    MessageQueue(int capacity){
        this->capacity = capacity;
        this->shutDown = false;
    }

    void shutdown(){
        {
            unique_lock<mutex> lock(mtx);
            shutDown = true;
        }
        cv_notEmpty.notify_all();
        cv_notFull.notify_all();

    }

    ~MessageQueue(){
        shutdown();
    }

    void enqueue(int item){
        unique_lock<mutex> lock(mtx);
        cv_notFull.wait(lock,[this]{return q.size()<capacity || shutDown;});
        if(shutDown) return;
        q.push(item);
        cv_notEmpty.notify_one();
    }

    int dequeue(){
        unique_lock<mutex> lock(mtx);
        cv_notEmpty.wait(lock,[this]{return !q.empty() || shutDown;});
        if(q.empty() && shutDown) return -1;
        int item = q.front();
        q.pop();
        cv_notFull.notify_one();
        return item;
    }

    int size(){
        unique_lock<mutex> lock(mtx);
        return q.size();
    }

};

void producer(MessageQueue& mq, int id, int count) {
    for (int i = 0; i < count; i++) {
        int k = rand();
        cout << "Producer " << id << " pushing: " << i * 10 + k  << endl;
        mq.enqueue(i * 10 + k );
        this_thread::sleep_for(chrono::milliseconds(100));
    }
};

void consumer(MessageQueue& mq, int id) {
    while (true) {
        int msg = mq.dequeue();   // blocking wait
        if (msg == -1) break;     // exit if shutdown & empty
        cout << "Consumer " << id << " got: " << msg << endl;
        this_thread::sleep_for(chrono::milliseconds(150));
    }
    cout << "Consumer " << id << " exiting." << endl;
}

int main() {

    MessageQueue mq(5);

    vector<thread> producers, consumers;
      // Launch 2 producers
      for (int i = 0; i < 2; i++)
      producers.emplace_back(producer, ref(mq), i, 10);

        // Launch 3 consumers
        for (int i = 0; i < 3; i++)
            consumers.emplace_back(consumer, ref(mq), i);

        // Wait for producers to finish
        for (auto& t : producers) t.join();

        // Shutdown the queue and wake consumers
        mq.shutdown();

        // Wait for consumers to finish
        for (auto& t : consumers) t.join();

        cout << "All producers and consumers exited." << endl;
    
    return 0;
}
