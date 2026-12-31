#pragma once
#include <vtkSmartPointer.h>
#include <vtkImageData.h>
#include <vtkImageResample.h>
#include <memory>
#include <map>

/**
 * LOD (Level of Detail) 体数据管理器
 * 用于处理大型医学图像数据的多分辨率渲染
 */
class LODVolumeManager
{
public:
    enum ResolutionLevel
    {
        FULL = 0,      // 100% 原始分辨率
        HALF = 1,      // 50% 分辨率
        QUARTER = 2,   // 25% 分辨率
        EIGHTH = 3     // 12.5% 分辨率
    };

    LODVolumeManager();
    ~LODVolumeManager();

    /**
     * 设置源数据
     */
    void SetSourceData(vtkSmartPointer<vtkImageData> imageData);

    /**
     * 获取指定分辨率的数据
     */
    vtkSmartPointer<vtkImageData> GetLODData(ResolutionLevel level);

    /**
     * 自动选择合适的分辨率
     */
    ResolutionLevel SelectAutoLOD(double zoomLevel, bool isInteracting);

    /**
     * 获取当前活跃的分辨率等级
     */
    ResolutionLevel GetCurrentLevel() const { return m_currentLevel; }

    /**
     * 获取数据内存占用（字节）
     */
    size_t GetMemoryUsage(ResolutionLevel level) const;

    /**
     * 获取总内存占用
     */
    size_t GetTotalMemoryUsage() const;

    /**
     * 清空所有缓存数据
     */
    void ClearCache();

    /**
     * 预加载所有分辨率（异步）
     */
    void PreloadAllLevels();

protected:
    /**
     * 创建下采样数据
     */
    vtkSmartPointer<vtkImageData> CreateDownsampledData(
        vtkSmartPointer<vtkImageData> source,
        int sampleRate
    );

private:
    vtkSmartPointer<vtkImageData> m_sourceData;

    // LOD 缓存
    std::map<ResolutionLevel, vtkSmartPointer<vtkImageData>> m_lodCache;
    std::map<ResolutionLevel, bool> m_lodLoaded;

    ResolutionLevel m_currentLevel;

    // 下采样系数
    static const int LOD_SAMPLE_RATES[];
};
