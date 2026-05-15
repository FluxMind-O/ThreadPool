#ifndef THREAD_H
#define THREAD_H

#include<queue>
#include<functional>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<vector>
#include<atomic>
#include<stdexcept>  //std::runtime_error()所需要的
#include<utility>  //std::forward()所需要的

class ThreadPool{

    private:
     std::vector<std::thread> workers;  //工作线程池
     std::queue<std::function<void()>> tasks;  //任务队列
     std::mutex queue_mutex;  //锁,用来保护队列（而且用的是rall版）
     std::condition_variable condition;  
     std::atomic<bool> stop{false};  //停止标志

    
    public:
     ThreadPool(size_t threads);
     
     template<typename F>
     void enqueue(F &&f){  //添加任务 (模板方法不能放在.cpp，要放在.h)， 万能引用(好东西)
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            if(stop) throw std::runtime_error("Cannot enqueue on stopped ThreadPool");
            tasks.emplace(std::forward<F>(f));  //push()的升级版,forward()是万能转发
        }
        condition.notify_one();
     }

     ~ThreadPool();


};

#endif