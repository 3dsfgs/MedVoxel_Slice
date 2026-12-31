#pragma once
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <functional>

/**
 * 异步任务加载器
 * 用于在后台线程中执行数据加载任务，不阻塞主线程
 */
class AsyncTaskLoader
{
public:
    using TaskFunction = std::function<void()>;

    AsyncTaskLoader();
    ~AsyncTaskLoader();

    /**
     * 提交任务到队列
     * @param task 任务函数
     * @param priority 优先级（0-100，值越大优先级越高）
     */
    void SubmitTask(TaskFunction task, int priority = 50);

    /**
     * 等待所有任务完成
     */
    void WaitForAll();

    /**
     * 清空任务队列
     */
    void ClearQueue();

    /**
     * 获取队列中待处理任务数
     */
    size_t GetPendingTaskCount() const;

    /**
     * 是否正在处理任务
     */
    bool IsProcessing() const;

    /**
     * 停止加载器（阻止新任务提交）
     */
    void Stop();

protected:
    /**
     * 任务队列项
     */
    struct TaskItem
    {
        TaskFunction task;
        int priority;

        // 优先级队列比较
        bool operator<(const TaskItem& other) const
        {
            return priority < other.priority;  // 值大的优先
        }
    };

    /**
     * 工作线程函数
     */
    void WorkerThread();

private:
    std::priority_queue<TaskItem> m_taskQueue;
    mutable std::mutex m_queueMutex;
    std::condition_variable m_queueCV;
    std::condition_variable m_emptyCV;

    std::thread m_workerThread;
    bool m_running;
    bool m_shouldStop;
    int m_activeTaskCount;
};
