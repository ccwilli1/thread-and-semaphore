#include <iostream>
#include <semaphore.h>
#include <thread>

sem_t semFirstToSecond;
sem_t semSecondToThird;

void runMeFirst() {
    std::cout << "Run me first" << std::endl;
    sem_post(&semFirstToSecond);
}

void runMeSecond() {
    sem_wait(&semFirstToSecond);
    std::cout << "I run second" << std::endl;
    sem_post(&semSecondToThird);
}

void runMeThird() {
    sem_wait(&semSecondToThird);
    std::cout << "I run third" << std::endl;
}

int main() {
    sem_init(&semFirstToSecond, 0, 0);
    sem_init(&semSecondToThird, 0, 0);

    std::thread firstThread(runMeFirst);
    std::thread secondThread(runMeSecond);
    std::thread thirdThread(runMeThird);

    firstThread.join();
    secondThread.join();
    thirdThread.join();

    sem_destroy(&semFirstToSecond);
    sem_destroy(&semSecondToThird);
    return 0;
}
