
#include <chrono>
#include <condition_variable>
#include <thread>
#include <iostream>
#include <mutex>

using namespace std;


class ReaderWriterLock{

private:
    mutex mtx;
    condition_variable cv;
    int activeReaders=0;
    int waitingWriters=0;
    bool writerActive=false;

public:
    void readLock(){
        unique_lock<mutex> lock(mtx);
        cv.wait(lock,[this]{return !writerActive && waitingWriters==0;});
        activeReaders++;
    }
    void readUnlock(){
        unique_lock<mutex> lock(mtx);
        activeReaders--;
        if(activeReaders==0){
            cv.notify_all(); // writer is also notified.
        }
    }

    void writeLock(){
        unique_lock<mutex> lock(mtx);
        waitingWriters++;
        cv.wait(lock,[this]{ return !writerActive && activeReaders==0 ;});
        waitingWriters--;
        writerActive=true;
        cv.notify_all(); // wake readers and writers.
    }

    void writeUnlock(){
        unique_lock<mutex> lock(mtx);
        writerActive=false;
        cv.notify_all(); // wake readers and writers.
    }

};

int sharedCounter=0;
ReaderWriterLock rwLock;

void reader(int id){
    for(int i=0;i<5;i++){
        rwLock.readLock();
        cout << "Reader " << id <<" reads: " << sharedCounter << endl;
        rwLock.readUnlock();
        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

void writer(int id){
    for(int i=0;i<3;i++){
        rwLock.writeLock();
        sharedCounter+=10;
        cout << "Writer " << id <<" writes: " << sharedCounter << endl;
        rwLock.writeUnlock();
        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

int main() {
    vector<thread> readers,writers;
    for(int i=0;i<3;i++){
        readers.emplace_back(reader,i+1);
    }
    for(int i=0;i<2;i++){
        writers.emplace_back(writer,i+1);
    }
    for(auto& t: readers){
        t.join();
    }

    for(auto& t: writers){
        t.join();
    }
    cout << "End Value: " <<  sharedCounter <<endl;

    return 0;
}
