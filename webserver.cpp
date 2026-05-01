#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace std;

struct requestStructure {
    int request_id;
    string ip_address;
    string page_requested;
};

queue<requestStructure> msg_queue;
mutex queue_mutex;
mutex print_mutex;
condition_variable cv;

int request_counter = 1;
bool producer_done = false;

string webPages[10] = {
    "google.com", "yahoo.com", "bing.com", "wikipedia.org", "github.com",
    "stackoverflow.com", "reddit.com", "amazon.com", "linkedin.com", "x.com"
};

void listen(int total_requests) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> sleep_dist(1, 3);
    uniform_int_distribution<int> page_dist(0, 9);

    for (int i = 0; i < total_requests; ++i) {
        this_thread::sleep_for(chrono::seconds(sleep_dist(gen)));

        requestStructure req;
        {
            lock_guard<mutex> lock(queue_mutex);
            req.request_id = request_counter++;
            req.ip_address = "";
            req.page_requested = webPages[page_dist(gen)];
            msg_queue.push(req);
        }

        cv.notify_one();
    }

    {
        lock_guard<mutex> lock(queue_mutex);
        producer_done = true;
    }
    cv.notify_all();
}

void do_request(int thread_id) {
    while (true) {
        requestStructure req;

        {
            unique_lock<mutex> lock(queue_mutex);
            cv.wait(lock, [] { return !msg_queue.empty() || producer_done; });

            if (msg_queue.empty() && producer_done) {
                return;
            }

            req = msg_queue.front();
            msg_queue.pop();
        }

        lock_guard<mutex> print_lock(print_mutex);
        cout << "thread " << thread_id << " completed request " << req.request_id
             << " requesting webpage " << req.page_requested << '\n';
    }
}

int main() {
    const int n = 4;               // Number of consumer threads
    const int total_requests = 20; // Number of generated requests

    thread producer(listen, total_requests);

    vector<thread> workers;
    workers.reserve(n);
    for (int i = 0; i < n; ++i) {
        workers.emplace_back(do_request, i + 1);
    }

    producer.join();
    for (auto &worker : workers) {
        worker.join();
    }

    return 0;
}
