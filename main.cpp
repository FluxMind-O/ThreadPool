#include"Thread.h"
#include<iostream>
#include<string>

int add(int a,int b){
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
  return a+b;
}

int main(){

      ThreadPool pool(4);
      
      //提交多个任务并立刻要求结果
      auto f1=pool.enqueue(add,1,2);
      auto f2=pool.enqueue(add,3,4);
      auto f3=pool.enqueue([](int x){return(x*x);},5);

      //get()阻塞到准备好
      std::cout<< "1+2="<< f1.get()<<std::endl;
      std::cout<< "3+4="<< f2.get()<<std::endl;
      std::cout<< "5*5="<< f3.get()<<std::endl;

      return 0;
     
    

}