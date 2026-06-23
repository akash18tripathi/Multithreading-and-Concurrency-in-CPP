#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <iostream>
#include <queue>
// #include <bits/stdc++.h>
#include <unordered_set>

using namespace std;


// ➡ Multithreaded Web Crawler
// Build a crawler that:
// ● Takes a starting URL.
// ● Crawls links in parallel.
// ● Avoids visiting same URL twice.

// Focus:
// Thread-safe set, executor framework, blocking queues.

vector<string> fetchLinks(string url){
    // fetch urls on the page
    cout << "Fetching " << url << endl;
    this_thread::sleep_for(chrono::milliseconds(200));

    if(url=="https://example.com") return {"https://example.com/page1","https://example.com/page2"};
    if(url=="https://example.com/page1") return {"https://example.com/page3", "https://example.com/page2"};
    if(url=="https://example.com/page2") return {"https://example.com/page3"};
    return {};
}

class WebCrawler{
private:
    queue<string> urls;
    vector<thread> workers;
    unordered_set<string> visited;
    mutex mtx;
    condition_variable cv;
    bool done;
    int activeWorkers;

    void crawlThread(int id){
        while(true){
            string url;
           {
                unique_lock<mutex> lock(mtx);
                cv.wait(lock,[this]{return !urls.empty() || done;});
                if(urls.empty() && done){
                    return;
                }
                url = urls.front();
                urls.pop();
                if(visited.count(url)) continue;
                visited.insert(url);
                activeWorkers++;
    
           }
           cout << "Thread: " << id <<": ";
           vector<string> results = fetchLinks(url);
           {
                lock_guard<mutex> lock(mtx);
                for(auto link: results){
                    if(visited.count(link)>0) continue;
                    urls.push(link);
                }
                activeWorkers--;
                if(activeWorkers==0 && urls.empty()){
                    done=true;
                }
                cv.notify_all();
            
           }
        }
    }

public:
    WebCrawler(int numWorkers){
        activeWorkers=0;
        done=false;
        for(int i=0;i<numWorkers;i++){
            workers.emplace_back(&WebCrawler::crawlThread, this, i);
        }
    }

    ~WebCrawler(){
        for(auto& t: workers){
            if(t.joinable()){
                t.join();
            }
        }
    }

    void start(string &startURL){
        {
            lock_guard<mutex> lock(mtx);
            urls.push(startURL);
            cv.notify_all();
        }
    }

};

int main() {
    string startURL ="https://example.com";
    
    WebCrawler crawler(2);
    crawler.start(startURL);
    
    
    return 0;
}