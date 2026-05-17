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
#include<future>

class ThreadPool{

    private:
     std::vector<std::thread> workers;  //工作线程池
     std::queue<std::function<void()>> tasks;  //任务队列
     std::mutex queue_mutex;  //锁,用来保护队列（而且用的是rall版）
     std::condition_variable condition;  
     std::atomic<bool> stop{false};  //停止标志

    
    public:
     ThreadPool(size_t threads);
     
     template<typename F,typename... Args>  //新增Args这个模板参数包
     auto enqueue(F&& f,Args&& ...args)     //添加任务 (模板方法不能放在.cpp，要放在.h)， 万能引用(好东西)
        ->std::future<typename std::result_of<F(Args...)>::type>    //std::future取异步结果
    {   
        using return_type = typename std::result_of<F(Args...)>::type;

        auto task = std::make_shared<std::packaged_task<return_type()>>(   //make_shared创建智能指针  packaged_task包装一个可用对象
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)   //bind()绑住调用的对象和它的参数，生成一个新的可调用对象
        );
        
        std::future<return_type> res = task->get_future();

        {
        
            std::unique_lock<std::mutex> lock(queue_mutex);
            if(stop) throw std::runtime_error("Cannot enqueue on stopped ThreadPool");
            tasks.emplace([task](){ (*task)(); });  // 把 packaged_task 包装成无参数的 function<void()>  （Ai改的错）

        }
        condition.notify_one();
        return res;
     }

     ~ThreadPool();


};

#endif