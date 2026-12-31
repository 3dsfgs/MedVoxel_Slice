#include "LODVolumeManager.h"
#include <algorithm>

const int LODVolumeManager::LOD_SAMPLE_RATES[] = { 1, 2, 4, 8 };

LODVolumeManager::LODVolumeManager()
    : m_currentLevel(FULL)
{
    // 初始化加载状态
    for (int i = FULL; i <= EIGHTH; i++)
    {
        m_lodLoaded[static_cast<ResolutionLevel>(i)] = false;
    }
}

LODVolumeManager::~LODVolumeManager()
{
    ClearCache();
}

void LODVolumeManager::SetSourceData(vtkSmartPointer<vtkImageData> imageData)
{
    if (!imageData)
        return;

    m_sourceData = imageData;
    ClearCache();

    // 自动生成全分辨率缓存
    m_lodCache[FULL] = m_sourceData;
    m_lodLoaded[FULL] = true;
}

vtkSmartPointer<vtkImageData> LODVolumeManager::GetLODData(ResolutionLevel level)
{
    if (!m_sourceData)
        return nullptr;

    // 检查缓存
    if (m_lodLoaded[level] && m_lodCache.find(level) != m_lodCache.end())
    {
        return m_lodCache[level];
    }

    // 创建下采样数据
    vtkSmartPointer<vtkImageData> lodData = CreateDownsampledData(
        m_sourceData,
        LOD_SAMPLE_RATES[level]
    );

    if (lodData)
    {
        m_lodCache[level] = lodData;
        m_lodLoaded[level] = true;
    }

    return lodData;
}

LODVolumeManager::ResolutionLevel LODVolumeManager::SelectAutoLOD(
    double zoomLevel,
    bool isInteracting
)
{
    ResolutionLevel selectedLevel = FULL;

    if (isInteracting)
    {
        // 交互时使用更低的分辨率以提高响应速度
        if (zoomLevel < 0.3)
            selectedLevel = EIGHTH;
        else if (zoomLevel < 0.6)
            selectedLevel = QUARTER;
        else if (zoomLevel < 0.8)
            selectedLevel = HALF;
        else
            selectedLevel = FULL;
    }
    else
    {
        // 非交互时使用更高分辨率
        if (zoomLevel < 0.5)
            selectedLevel = QUARTER;
        else if (zoomLevel < 0.9)
            selectedLevel = HALF;
        else
            selectedLevel = FULL;
    }

    m_currentLevel = selectedLevel;
    return selectedLevel;
}

size_t LODVolumeManager::GetMemoryUsage(ResolutionLevel level) const
{
    if (m_lodCache.find(level) == m_lodCache.end())
        return 0;

    vtkSmartPointer<vtkImageData> data = m_lodCache.at(level);
    if (!data)
        return 0;

    int* dims = data->GetDimensions();
    size_t numVoxels = static_cast<size_t>(dims[0]) * dims[1] * dims[2];
    size_t bytesPerVoxel = data->GetScalarSize() * data->GetNumberOfScalarComponents();

    return numVoxels * bytesPerVoxel;
}

size_t LODVolumeManager::GetTotalMemoryUsage() const
{
    size_t total = 0;
    for (int i = FULL; i <= EIGHTH; i++)
    {
        total += GetMemoryUsage(static_cast<ResolutionLevel>(i));
    }
    return total;
}

void LODVolumeManager::ClearCache()
{
    for (auto& pair : m_lodCache)
    {
        pair.second = nullptr;
        m_lodLoaded[pair.first] = false;
    }
    m_lodCache.clear();
}

void LODVolumeManager::PreloadAllLevels()
{
    if (!m_sourceData)
        return;

    // 按顺序预加载所有分辨率
    for (int i = FULL; i <= EIGHTH; i++)
    {
        GetLODData(static_cast<ResolutionLevel>(i));
    }
}

vtkSmartPointer<vtkImageData> LODVolumeManager::CreateDownsampledData(
    vtkSmartPointer<vtkImageData> source,
    int sampleRate
)
{
    if (!source || sampleRate <= 0)
        return nullptr;

    if (sampleRate == 1)
    {
        // 返回原始数据的副本
        vtkSmartPointer<vtkImageData> copy = vtkSmartPointer<vtkImageData>::New();
        copy->DeepCopy(source);
        return copy;
    }

    // 使用 vtkImageResample 进行下采样
    vtkSmartPointer<vtkImageResample> resampler = vtkSmartPointer<vtkImageResample>::New();
    resampler->SetInputData(source);

    // 设置采样因子
    double factor = 1.0 / sampleRate;
    resampler->SetAxisMagnificationFactor(0, factor);
    resampler->SetAxisMagnificationFactor(1, factor);
    resampler->SetAxisMagnificationFactor(2, factor);

    // 使用线性插值
    resampler->InterpolateOn();

    try
    {
        resampler->Update();
        vtkSmartPointer<vtkImageData> result = vtkSmartPointer<vtkImageData>::New();
        result->DeepCopy(resampler->GetOutput());
        return result;
    }
    catch (...)
    {
        return nullptr;
    }
}
