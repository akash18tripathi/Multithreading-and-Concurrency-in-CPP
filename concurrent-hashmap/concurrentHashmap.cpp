#include <mutex>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <shared_mutex>
#include <memory>

using namespace std;

class Bucket {
public:
    unordered_map<int, int> map;
    shared_mutex mtx;

    Bucket(){
        
    }; // default constructor
};

class ConcurrentHashMap {
private:
    int blocks;
    vector<Bucket> buckets;

    Bucket& getBucket(int k) {
        return buckets[k % blocks];
    }

public:
    ConcurrentHashMap(int blocks) : blocks(blocks) , buckets(blocks){

    }

    void put(int k, int v) {
        Bucket& b = getBucket(k);
        unique_lock<shared_mutex> lock(b.mtx);
        b.map[k] = v;
    }

    int get(int k) {
        Bucket& b = getBucket(k);
        shared_lock<shared_mutex> lock(b.mtx);
        auto it = b.map.find(k);
        if (it != b.map.end()) return it->second;
        return -1;
    }

    void remove(int k) {
        Bucket& b = getBucket(k);
        unique_lock<shared_mutex> lock(b.mtx);
        b.map.erase(k); // simpler than checking iterator
    }
};

int main() {
    ConcurrentHashMap mp(10);
    mp.put(1, 1);
    mp.put(2, 2);
    mp.put(3, 3);
    mp.put(200, 200);

    cout << "Getting 2 : " << mp.get(2) << endl;
    cout << "Getting 1 : " << mp.get(1) << endl;
    cout << "Getting 300 : " << mp.get(300) << endl;
    cout << "Getting 4 : " << mp.get(4) << endl;
    cout << "Getting 200 : " << mp.get(200) << endl;
    mp.remove(200);
    cout << "Getting 200 : " << mp.get(200) << endl;

    return 0;
}