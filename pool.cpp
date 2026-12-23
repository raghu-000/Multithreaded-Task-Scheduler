#include <string>
#include <iostream>
#include <queue>
#include <vector>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <chrono>
#include <stdexcept>
using namespace std;

struct Task {
    int priority, id, ms;
    bool operator<(const Task& b) const {
        if (priority != b.priority) return priority < b.priority;
        return id > b.id;
    }
};

struct Pool {
    mutex m;
    condition_variable ready;
    priority_queue<Task> jobs;
    bool closed = false;
    vector<int> dispatched, finished;
    vector<thread> workers;

    void work() {
        for (;;) {
            unique_lock<mutex> lock(m);
            ready.wait(lock, [&]{ return closed || !jobs.empty(); });
            if (jobs.empty()) return;
            Task t = jobs.top();
            jobs.pop();
            dispatched.push_back(t.id);
            lock.unlock();
            this_thread::sleep_for(chrono::milliseconds(t.ms));
            lock.lock();
            finished.push_back(t.id);
        }
    }

    void submit(Task t) {
        lock_guard<mutex> lock(m);
        if (closed) throw logic_error("closed");
        jobs.push(t);
        ready.notify_one();
    }
    void stop() {
        {
            lock_guard<mutex> lock(m);
            closed = true;
        }
        ready.notify_all();
        for (auto& w : workers) if (w.joinable()) w.join();
    }
    ~Pool() { stop(); }
};

int main(int argc, char** argv) try {
    int count = argc == 2 ? stoi(argv[1]) : 2;
    if (count < 1 || count > 32) return 1;
    Pool pool;
    int priority, delay, id = 0;
    while (cin >> priority >> delay) {
        if (delay < 0 || delay > 10000 || id == 100000) return 1;
        pool.submit({priority, ++id, delay});
    }
    pool.dispatched.reserve(id);
    pool.finished.reserve(id);
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < count; ++i)
        pool.workers.emplace_back(&Pool::work, &pool);
    pool.stop();
    auto elapsed = chrono::steady_clock::now() - start;
    cout << "dispatch";
    for (int x : pool.dispatched) cout << ' ' << x;
    cout << "\nfinish";
    for (int x : pool.finished) cout << ' ' << x;
    cout << "\nms " << chrono::duration<double,milli>(elapsed).count()
         << '\n';
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
