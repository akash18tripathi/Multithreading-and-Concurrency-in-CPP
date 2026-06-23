#include <thread>
#include <iostream>

using namespace std;

// Thread-Safe Counter
// Implement:
// ● A counter incremented by 10 threads.
// ● Each thread increments it 1000 times.
// Final output should be accurate.
// Focus:
// Race conditions, atomic variables, synchronized blocks.

atomic<int> counter(0);
void incrementCounter(){
    for(int i = 0; i < 1000; i++){
        counter.fetch_add(1);
    }
}

int main() {
    vector<thread> threads;
    for(int i = 0; i < 10; i++){
        threads.emplace_back(incrementCounter);
    }
    for(int i = 0; i < 10; i++){
        threads[i].join();
    }
    cout << "Counter: " << counter << endl;
    
    return 0;
}