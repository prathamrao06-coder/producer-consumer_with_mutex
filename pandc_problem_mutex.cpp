#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
using namespace std;

queue<int> buffer;
int MAX = 5;
std::mutex mtx;
std::condition_variable cv;

void producer(){
    int i=0;
    while(true){
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock,[](){return buffer.size() < MAX;});
        buffer.push(i);
        cout<<"Produced: "<<i++<<endl;
        lock.unlock();
        cv.notify_all();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
void consumer(){
    while(true){
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock,[](){return !buffer.empty();});
        cout<<"Consumed: "<<buffer.front()<<endl;
        buffer.pop();
        lock.unlock();
        cv.notify_all();
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}

int main(){
    thread t1(producer);
    thread t2(consumer);
    if(t1.joinable()){
        t1.join();
    }
    if(t2.joinable()){
        t2.join();
    }
}