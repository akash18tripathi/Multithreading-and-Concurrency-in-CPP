#include <list>
#include <mutex>
#include <thread>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <utility>


// Improvement:
// To improve concurrency beyond lock-based LRU, we can decouple storage and recency tracking. 
// Instead of updating a shared doubly linked list on every access (which requires locking), 
// we maintain a concurrent hashmap for storage and append access events to a queue. 
// A background eviction thread processes this queue asynchronously and removes least-recently-used items. 
// Since the queue may contain stale entries, we use versioning per key to ensure correctness. 
// This approach avoids contention on reads and enables high scalability, at the cost of approximate LRU behavior.

// Background eviction:
// void evict() {
//     while (true) {
//         pair<int,int> entry;

//         {
//             lock_guard<mutex> lock(queueMtx);
//             if (accessQueue.empty()) continue;
//             entry = accessQueue.front();
//             accessQueue.pop();
//         }

//         int key = entry.first;
//         int version = entry.second;

//         lock_guard<mutex> lock(mapMtx);

//         if (mp.size() <= capacity) continue;

//         if (mp.count(key) && mp[key]->version == version) {
//             delete mp[key];
//             mp.erase(key);
//         }
//     }
// }

using namespace std;

class LRUCache {
    public:
        list<pair<int,int>> dll; // key, val
        unordered_map<int,list<pair<int, int>>::iterator> mp;
        int capacity;
        mutex mtx;
    
        void moveToFront(list<pair<int,int>>::iterator it){
            this->dll.splice(dll.begin(),dll,it); // Syntax to move item to front of the list.
        }
    
        LRUCache(int capacity) {
            this->capacity = capacity;
        }
        
        int get(int key) {
            lock_guard<mutex> lock(mtx);
            
            if(mp.find(key)==mp.end()){
                return -1;
            }
            auto it = mp[key];
            moveToFront(it);
            return it->second;
        }
        
        void put(int key, int value) {
             pair<int,int> newNode = {key,value};
             lock_guard<mutex> lock(mtx);
            if(mp.find(key)==mp.end()){
                if(this->dll.size()>=capacity){
                    //eliminate and then add
                    auto it = dll.back();
                    mp.erase(it.first);
                    dll.pop_back();
                }
                dll.push_front(newNode);
                mp[key] = dll.begin();
            }else{
                //update and move to front
                auto it = mp[key];
                it->second = value;
                moveToFront(it);
            }
        }
};
    

// Not a true LRU because eviction happens per shard.
class ConcurrentLRU{
    public:
    int numShards;
    vector<LRUCache*> shards;

    ConcurrentLRU(int capacity,int totalShards){
        numShards = totalShards;
        int perShard = capacity/totalShards;
        for(int i=0;i<totalShards;i++){
            shards.push_back(new LRUCache(perShard));
        }
    }

    int getShard(int key){
        return key%this->numShards;
    }

    int get(int key){
        return shards[getShard(key)]->get(key);
    };

    void put(int key,int value){
        shards[getShard(key)]->put(key, value); 
    };
};

// Not a True LRU.
ConcurrentLRU cache(3,2);

void worker(int id) {
    for (int i = 0; i < 5; i++) {
        cache.put(i, i*10);
        cout << "Thread " << id << " get(" << i << ") = "
             << cache.get(i) << endl;
    }
}

int main() {
    thread t1(worker, 1);
    thread t2(worker, 2);

    t1.join();
    t2.join();
}