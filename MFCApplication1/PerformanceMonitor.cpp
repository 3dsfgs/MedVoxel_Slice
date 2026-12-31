#include "PerformanceMonitor.h"
#include <iostream>
#include <iomanip>

PerformanceMonitor::PerformanceMonitor()
    : m_lastFrameTime(0.0), m_currentFPS(0.0)
{
}

void PerformanceMonitor::StartTimer(const std::string& label)
{
    m_timers[label] = std::chrono::high_resolution_clock::now();
}

double PerformanceMonitor::EndTimer(const std::string& label)
{
    auto it = m_timers.find(label);
    if (it == m_timers.end())
    {
        return 0.0;
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - it->second
    );

    double ms = static_cast<double>(duration.count());
    m_timers.erase(it);

    return ms;
}

void PerformanceMonitor::RecordMetric(MetricType type, double value)
{
    if (m_metrics.find(type) == m_metrics.end())
    {
        m_metrics[type] = Metric();
    }

    m_metrics[type].AddValue(value);

    // 更新 FPS 计算
    if (type == RENDER_TIME)
    {
        if (value > 0)
        {
            m_currentFPS = 1000.0 / value;  // ms 转换为 FPS
        }
    }
}

double PerformanceMonitor::GetAverageMetric(MetricType type) const
{
    auto it = m_metrics.find(type);
    if (it == m_metrics.end())
    {
        return 0.0;
    }

    return it->second.GetAverage();
}

double PerformanceMonitor::GetMaxMetric(MetricType type) const
{
    auto it = m_metrics.find(type);
    if (it == m_metrics.end())
    {
        return 0.0;
    }

    return it->second.max;
}

double PerformanceMonitor::GetMinMetric(MetricType type) const
{
    auto it = m_metrics.find(type);
    if (it == m_metrics.end())
    {
        return 0.0;
    }

    return it->second.min == std::numeric_limits<double>::max() ? 0.0 : it->second.min;
}

double PerformanceMonitor::GetAverageFPS() const
{
    double renderTime = GetAverageMetric(RENDER_TIME);
    if (renderTime > 0)
    {
        return 1000.0 / renderTime;
    }
    return 0.0;
}

double PerformanceMonitor::GetCurrentFPS() const
{
    return m_currentFPS;
}

void PerformanceMonitor::Reset()
{
    m_timers.clear();
    m_metrics.clear();
    m_lastFrameTime = 0.0;
    m_currentFPS = 0.0;
}

void PerformanceMonitor::PrintReport() const
{
    std::cout << "\n=== Performance Report ===" << std::endl;
    std::cout << std::fixed << std::setprecision(2);

    // 渲染时间
    if (m_metrics.find(RENDER_TIME) != m_metrics.end())
    {
        const auto& metric = m_metrics.at(RENDER_TIME);
        std::cout << "Render Time: Avg=" << metric.GetAverage() << "ms "
                  << "Min=" << (metric.min == std::numeric_limits<double>::max() ? 0 : metric.min) << "ms "
                  << "Max=" << metric.max << "ms" << std::endl;
        std::cout << "Average FPS: " << (1000.0 / metric.GetAverage()) << " fps" << std::endl;
    }

    // 加载时间
    if (m_metrics.find(LOAD_TIME) != m_metrics.end())
    {
        const auto& metric = m_metrics.at(LOAD_TIME);
        std::cout << "Load Time: Avg=" << metric.GetAverage() << "ms "
                  << "Max=" << metric.max << "ms" << std::endl;
    }

    // 切片切换时间
    if (m_metrics.find(SLICE_SWITCH_TIME) != m_metrics.end())
    {
        const auto& metric = m_metrics.at(SLICE_SWITCH_TIME);
        std::cout << "Slice Switch: Avg=" << metric.GetAverage() << "ms "
                  << "Max=" << metric.max << "ms" << std::endl;
    }

    // 内存使用
    if (m_metrics.find(MEMORY_USAGE) != m_metrics.end())
    {
        const auto& metric = m_metrics.at(MEMORY_USAGE);
        std::cout << "Memory Usage: Avg=" << metric.GetAverage() << "MB "
                  << "Max=" << metric.max << "MB" << std::endl;
    }

    std::cout << "=========================\n" << std::endl;
}
