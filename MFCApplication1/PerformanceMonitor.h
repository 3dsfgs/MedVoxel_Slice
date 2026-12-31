#pragma once
#include <chrono>
#include <map>
#include <string>

/**
 * 性能监控器
 * 用于跟踪渲染性能、加载时间等关键指标
 */
class PerformanceMonitor
{
public:
    /**
     * 性能指标类型
     */
    enum MetricType
    {
        LOAD_TIME,           // 数据加载时间（ms）
        RENDER_TIME,         // 单帧渲染时间（ms）
        MEMORY_USAGE,        // 内存使用量（MB）
        SLICE_SWITCH_TIME,   // 切片切换时间（ms）
        LOD_CHANGE_TIME,     // LOD 切换时间（ms）
        FRAME_COUNT          // 帧计数
    };

    PerformanceMonitor();
    ~PerformanceMonitor() = default;

    /**
     * 开始计时
     */
    void StartTimer(const std::string& label);

    /**
     * 结束计时并记录
     */
    double EndTimer(const std::string& label);

    /**
     * 记录性能指标
     */
    void RecordMetric(MetricType type, double value);

    /**
     * 获取平均指标
     */
    double GetAverageMetric(MetricType type) const;

    /**
     * 获取最大指标
     */
    double GetMaxMetric(MetricType type) const;

    /**
     * 获取最小指标
     */
    double GetMinMetric(MetricType type) const;

    /**
     * 获取平均FPS
     */
    double GetAverageFPS() const;

    /**
     * 获取当前FPS
     */
    double GetCurrentFPS() const;

    /**
     * 重置所有指标
     */
    void Reset();

    /**
     * 打印性能报告
     */
    void PrintReport() const;

protected:
    struct Metric
    {
        double sum = 0.0;
        double max = 0.0;
        double min = std::numeric_limits<double>::max();
        int count = 0;

        void AddValue(double value)
        {
            sum += value;
            max = std::max(max, value);
            min = std::min(min, value);
            count++;
        }

        double GetAverage() const
        {
            return count > 0 ? sum / count : 0.0;
        }
    };

private:
    std::map<std::string, std::chrono::high_resolution_clock::time_point> m_timers;
    std::map<MetricType, Metric> m_metrics;

    double m_lastFrameTime;
    double m_currentFPS;
};
