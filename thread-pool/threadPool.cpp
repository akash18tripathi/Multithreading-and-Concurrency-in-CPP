#include <condition_variable>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <bits/stdc++.h>
#include <vector>

using namespace std;

// ➡ Implement a Custom Thread Pool
// Build a simple thread pool that:
// ● Has fixed number of worker threads.
// ● Accepts tasks via a queue.
// ● Workers continuously pick tasks and execute.
// Focus:
// Blocking queue, worker lifecycle, graceful shutdown (via destructor)

class ThreadPool{
private:
    vector<thread> workers;
    mutex mtx;
    condition_variable cv;
    queue<function<void()>> tasks;
    bool stop;

    void worker(){
        while(true){
            function<void()> task;
            {
                unique_lock<mutex> lock(mtx);
                //We capture this so the lambda can access class members like the task queue and stop flag.
                cv.wait(lock,[this]{return !tasks.empty() || stop;});
                if(stop && tasks.empty()){
                    return; // end worker
                }
                task = tasks.front();
                tasks.pop();
            }

            task(); // This doesn't need lock
        }
    }

public:

    ThreadPool(int N){
        stop = false;
        workers.resize(N);
        for(int i=0;i<N;i++){
            //Since worker is a member function, we pass both the function pointer and the object (this) to the thread
            workers[i] = thread(&ThreadPool::worker, this);
        }
    }


    //template<typename F>
    //void addTask(F&& task) - this is fast and better but hard to remember
    void addTasks(function<void()> task){
       {
            unique_lock<mutex> lock(mtx);
            if(stop==true){
                throw runtime_error("Threadpool is stopped");
            }
            tasks.push(move(task));  // move -Transfers ownership (no copy), otherwise copy.
       }
        cv.notify_one();
    }

    // graceful shutdown.
    ~ThreadPool(){
        {
            unique_lock<mutex> lock(mtx);
            stop = true;
        }
        cv.notify_all();
    
        for(thread &worker: workers){
            if(worker.joinable()){
                worker.join();
            }
        }
    }
};


int main() {
    ThreadPool pool(4); // 4 worker threads

    for (int i = 1; i <= 10; i++) {
        pool.addTasks([i]() {
            cout << "Task " << i << " executed by thread "
                 << this_thread::get_id() << endl; //Returns ID of current thread
        });
    }
    
    return 0;
}