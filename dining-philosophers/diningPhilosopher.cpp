#include <condition_variable>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <bits/stdc++.h>
#include <vector>

using namespace std;

// ➡ Dining Philosophers Problem
// Simulate 5 philosophers:
// ● Each needs two forks.
// ● Avoid deadlock and starvation.
// Focus:
// Deadlock prevention strategies, ordering locks.
int N=5;
mutex forks[5];

void philosopher(int i){
    while(true){
        // eats
        scoped_lock lock(forks[(i+1)%N],forks[i]); // locks both atomically
        cout << "Philosopher " << i << " eating\n";
        cout << "Philosopher " << i << " Thinking\n"; // thinks;
        this_thread::sleep_for(chrono::milliseconds(100)); // sleep thread syntax.
    }
}

// Sol2: Odd even switches order of locking.
// Sol3: Counting semaphores - allow only N-1 to eat.

int main() {

    thread t[5];
    for(int i=0;i<N;i++){
        t[i] = thread(philosopher,i);
    }
    for(int i=0;i<N;i++){
        t[i].join();
    }
    
    return 0;
}