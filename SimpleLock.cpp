#include <iostream>
#include <mutex>
#include <thread>

int balance = 200;
std::mutex balanceLock;

void f1() {
    std::lock_guard<std::mutex> guard(balanceLock);
    balance += 10;
}

void f2() {
    std::lock_guard<std::mutex> guard(balanceLock);
    balance -= 5;
}

int main() {
    std::thread t1(f1);
    std::thread t2(f1);
    std::thread t3(f2);
    std::thread t4(f2);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    std::cout << "Final balance: " << balance << std::endl;
    return 0;
}
