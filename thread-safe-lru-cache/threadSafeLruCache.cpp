#include <list>
#include <mutex>
#include <thread>
#include <iostream>
#include <unordered_map>
#include <utility>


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
                mp[key] = dll.begin();
            }
        }
};
    


LRUCache cache(3);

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