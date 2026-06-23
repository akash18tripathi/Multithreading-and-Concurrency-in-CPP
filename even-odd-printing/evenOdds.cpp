#include <mutex>
#include <thread>
#include <condition_variable>
#include <iostream>

using namespace std;


// Print Even and Odd Numbers Using Two Threads
// ● One thread prints even numbers.
// ● One thread prints odd numbers.
// ● Output must be in sequence (1 2 3 4 5...).
// Focus:
// Thread coordination and signaling.

mutex mtx;
condition_variable cv;
int counter = 0;
int N=20;

void printEven(){
    while(true){
        unique_lock<mutex> lock(mtx);
        cv.wait(lock,[] {return counter%2 == 0 || counter>N ;});
        if(counter>N){
            break;
        }
        cout << counter << endl;
        counter++;
        cv.notify_one();
    }
}

void printOdd(){
    while(true){
        unique_lock<mutex> lock(mtx);
        cv.wait(lock,[] {return counter%2 != 0 || counter>N ;});
        if(counter>N){
            break;
        }
        cout << counter << endl;
        counter++;
        cv.notify_one();
    }
}

int main() {
    thread t1(printEven);
    thread t2(printOdd);
    t1.join();
    t2.join();
    return 0;
}