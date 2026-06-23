#include <iostream>
#include <vector>
#include <stack>
#include <thread>
#include <atomic>
#include <mutex>
#include <random>


using namespace std;




const int NUM_THREADS = 4;

vector<vector<int>> adj;
vector<atomic_bool> visited(1e5);
mutex stealMtx;

// Generate random graph
void generateGraph(int n, int edgesPerNode) {
    adj.resize(n);

    std::mt19937 rng(42); // fixed seed for reproducibility
    std::uniform_int_distribution<int> dist(0, n - 1);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < edgesPerNode; ++j) {
            int neighbor = dist(rng);
            if (neighbor != i)
                adj[i].push_back(neighbor);
        }
    }
}

void dfsWorker(int tid, vector<stack<int>>& localStacks) {
    while (true) {
        int node = -1;

        // 1. Try local stack (no lock)
        if (!localStacks[tid].empty()) {
            node = localStacks[tid].top();
            localStacks[tid].pop();
        } 
        else {
            // 2. Work stealing (rare lock)
            bool stolen = false;
            for (int i = 0; i < NUM_THREADS; ++i) {
                if (i == tid) continue;

                lock_guard<mutex> lock(stealMtx);
                if (!localStacks[i].empty()) {
                    node = localStacks[i].top();
                    localStacks[i].pop();
                    stolen = true;
                    break;
                }
            }
            if (!stolen) return;
        }

        cout << "Thread " << tid 
                  << " visited " << node << endl;

        // Explore neighbors
        for (int neighbor : adj[node]) {
            bool expected = false;

            // Lock-free visited check
            if (visited[neighbor].compare_exchange_strong(expected, true)) {
                localStacks[tid].push(neighbor);
            }
        }
    }
}

int main() {
    int n = 1000;

    for (int i = 0; i < n; ++i)
    visited[i] = false;

    int edgesPerNode = 10;      // connectivity

    generateGraph(n, edgesPerNode);

    vector<stack<int>> localStacks(NUM_THREADS);

    int start = 0;
    visited[start] = true;
    localStacks[0].push(start);

    vector<thread> threads;

    for (int i = 0; i < NUM_THREADS; ++i)
        threads.emplace_back(dfsWorker, i, ref(localStacks));

    for (auto& t : threads)
        t.join();

    return 0;
}