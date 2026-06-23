#include <iostream>
#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <functional>

using namespace std;

// ➡ Build a Concurrent Task Scheduler
// ● Tasks have execution time.
// ● Scheduler runs them at correct time.
// ● Supports multiple worker threads.
// Focus:
// Priority queue + scheduler thread + workers.

class Task{
    public:
    chrono::steady_clock::time_point executionTime;
    function<void()> func;

};

struct TaskCompare{
    bool operator()(const Task& a,const Task& b){
        return a.executionTime > b.executionTime;
    };
};

class Scheduler{
private:
    priority_queue<Task, vector<Task>,TaskCompare> tasks;
    mutex mtx;
    condition_variable cv;
    vector<thread> workers;
    bool done;


    void worker(int ind){
        while(true){
            Task t;
            {
                unique_lock<mutex> lock(mtx);
                cv.wait(lock,[this]{
                    return !tasks.empty() || done;
                });
                if(tasks.empty() && done){
                    break;
                }
                t = tasks.top();
                auto now = chrono::steady_clock::now();
                if(t.executionTime > now){
                    cv.wait_until(lock,t.executionTime);
                    continue;
                }
                tasks.pop();
            }
            t.func(); // Execute function. 
            cout << "by Thread " << ind <<endl;

        }
    }

public:
    Scheduler(int numOfWorkers){
        for(int i=0;i<numOfWorkers;i++){
            workers.push_back( thread(&Scheduler::worker,this,i));
        }
        done=false;
    }

    void schedule(Task t){
        {
            unique_lock<mutex> lock(mtx);
            tasks.push(t);
        }
        cv.notify_all();
    }

    void shutdown(){
        {
            unique_lock<mutex> lock(mtx);
            done=true;
        }
        cv.notify_all();
        for(auto& t: workers){
            t.join();
        }
    }

    ~Scheduler(){
         shutdown();
    }
};

int main() {
   Scheduler scheduler(5);
   
   chrono::steady_clock::time_point now =  chrono::steady_clock::now();
   for(int i=0;i<10;i++){
        Task t;
        t.executionTime = now + chrono::seconds(i);
        t.func = [i](){
            cout << "Task " << i << " executed at "
                    << chrono::duration_cast<chrono::seconds>(
                            chrono::steady_clock::now().time_since_epoch()).count()
                    << " seconds since start";
        };
        scheduler.schedule(t);

   }
    
    return 0;
}