#include "AsyncTaskLoader.h"

AsyncTaskLoader::AsyncTaskLoader()
    : m_running(false), m_shouldStop(false), m_activeTaskCount(0)
{
    m_running = true;
    m_workerThread = std::thread(&AsyncTaskLoader::WorkerThread, this);
}

AsyncTaskLoader::~AsyncTaskLoader()
{
    Stop();

    if (m_workerThread.joinable())
    {
        m_workerThread.join();
    }
}

void AsyncTaskLoader::SubmitTask(TaskFunction task, int priority)
{
    if (!m_running || m_shouldStop || !task)
        return;

    {
        std::lock_guard<std::mutex> lock(m_queueMutex);

        if (m_shouldStop)
            return;

        m_taskQueue.push({ task, std::clamp(priority, 0, 100) });
    }

    m_queueCV.notify_one();
}

void AsyncTaskLoader::WaitForAll()
{
    std::unique_lock<std::mutex> lock(m_queueMutex);

    // 等待队列为空且没有活动任务
    m_emptyCV.wait(lock, [this]
    {
        return m_taskQueue.empty() && m_activeTaskCount == 0;
    });
}

void AsyncTaskLoader::ClearQueue()
{
    std::lock_guard<std::mutex> lock(m_queueMutex);

    // 清空队列（不影响当前正在执行的任务）
    while (!m_taskQueue.empty())
    {
        m_taskQueue.pop();
    }
}

size_t AsyncTaskLoader::GetPendingTaskCount() const
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return m_taskQueue.size();
}

bool AsyncTaskLoader::IsProcessing() const
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return m_activeTaskCount > 0 || !m_taskQueue.empty();
}

void AsyncTaskLoader::Stop()
{
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_shouldStop = true;
        m_running = false;
    }

    m_queueCV.notify_one();
}

void AsyncTaskLoader::WorkerThread()
{
    while (m_running)
    {
        TaskItem task;
        bool hasTask = false;

        {
            std::unique_lock<std::mutex> lock(m_queueMutex);

            // 等待任务或停止信号
            m_queueCV.wait(lock, [this]
            {
                return !m_taskQueue.empty() || m_shouldStop;
            });

            if (!m_taskQueue.empty())
            {
                task = m_taskQueue.top();
                m_taskQueue.pop();
                hasTask = true;
                m_activeTaskCount++;
            }
            else if (m_shouldStop)
            {
                break;
            }
        }

        if (hasTask && task.task)
        {
            try
            {
                task.task();
            }
            catch (const std::exception& e)
            {
                // 记录异常但继续处理其他任务
                // TODO: 添加日志记录
            }

            {
                std::lock_guard<std::mutex> lock(m_queueMutex);
                m_activeTaskCount--;

                if (m_activeTaskCount == 0 && m_taskQueue.empty())
                {
                    m_emptyCV.notify_all();
                }
            }
        }
    }
}
