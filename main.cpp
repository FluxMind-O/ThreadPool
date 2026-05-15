#include"Thread.h"
#include<iostream>
#include<string>

int main(){

      ThreadPool pool(4);

      for (int i = 0; i < 10; i++)
      {
        pool.enqueue([i]{
            std::cout<<"任务"<<i<<"在线程"
                     <<std::this_thread::get_id()<<"执行"<<std::endl;   //获取标识符
            std::this_thread::sleep_for(std::chrono::milliseconds(2));  //当前线程休眠 2毫秒
        });
      }

      std::this_thread::sleep_for(std::chrono::seconds(2)); //当前线程休眠 2秒
      return 0;
      
    
    

}