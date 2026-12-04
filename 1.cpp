#include <iostream>
#include <thread>
using namespace std;
void fun1(int x){
    while(x-- > 0){
        cout<<x<<endl;
    }
}
void fun2(int x){
    while(x-- > 0){
        cout<<"Hello Nuts"<<endl<<endl;
    }
}
int amount=0;
void f1(){
    amount++;
}
int main()
{
    std::thread t1(f1);
    thread t2(f1);
    t2.join();
    t1.join();
    cout<<amount<<endl;
    cout<<"Main FUn";

    return 0;
}