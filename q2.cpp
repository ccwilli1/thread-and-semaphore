#include <iostream>
#include <semaphore.h>
#include <thread>

sem_t orderSemaphore;

void runMeFirst() {
    std::cout << "Run me first" << std::endl;
    sem_post(&orderSemaphore);
}

void runMeSecond() {
    sem_wait(&orderSemaphore);
    std::cout << "I run second" << std::endl;
}

int main() {
    sem_init(&orderSemaphore, 0, 0);

    std::thread firstThread(runMeFirst);
    std::thread secondThread(runMeSecond);

    firstThread.join();
    secondThread.join();

    sem_destroy(&orderSemaphore);
    return 0;
}
