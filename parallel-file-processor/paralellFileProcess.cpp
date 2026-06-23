#include <condition_variable>
#include <fstream>
#include <functional>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <iostream>
#include <unordered_map>
#include <queue>

using namespace std;

// ➡ Parallel File Processor
// Given:
// ● Large file with millions of lines.
// ● Process file in parallel using worker threads.
// ● Return aggregated result (e.g., word count).
// Focus:
// Divide-and-conquer, thread-safe aggregation.

class ParalellFileProcessor{
private:
    queue<string> lines;
    bool done;
    mutex queueMtx;
    condition_variable cv;
    vector<thread> workers;

    int numProcesses;


    void worker(unordered_map<string, int>& localMap){

        while(true){
            string line;
            {
                unique_lock<mutex> lock(queueMtx);
                cv.wait(lock,[this]{return !lines.empty() || done;});
                if(lines.empty() && done){
                    break;
                }
    
                line = lines.front();
                lines.pop();
            }
            stringstream ss(line); // Put line in stream.
            string word;
            while(ss >> word){
                localMap[word]++;
            }
        }
    }

public:

    ParalellFileProcessor(int numOfParalells){
        workers.resize(numOfParalells);
        this->numProcesses = numOfParalells;
    }

    
    
    unordered_map<string, int> process(string filename){
        done = false;
        vector<unordered_map<string, int>> localMaps(numProcesses);
        
        for(int i=0;i<numProcesses;i++){
            workers[i] = thread(&ParalellFileProcessor::worker, this, ref(localMaps[i])); // Wraps a variable so it is passed BY REFERENCE to a thread
        }

        ifstream f(filename); // To read a file.
        string line;
    
        while(getline(f, line)){
            {
                unique_lock<mutex> lock(queueMtx);
                lines.push(line);
            }
            cv.notify_one();
        }
     
        {
            lock_guard<mutex> lock(queueMtx);
            done = true;
        }
        cv.notify_all();
    
        for(auto& t : workers){
            t.join();
        }
    
        unordered_map<string, int> results;
    
        for(int i=0;i<numProcesses;i++){
            for(auto [word,count]: localMaps[i]){
                results[word]+=count;
            }
        }
        return results;
    }

};


int main() {
    
    ParalellFileProcessor obj(5);
    unordered_map<string, int> results = obj.process("../thread-safe-lru-cache/threadSafeLruCache.cpp");
    
    for (auto &[word, count] : results) {
        cout << word << " : " << count << endl;
    }
    
    return 0;
}