# Language

- [English](#english)
- [中文](#中文)

# 中文

## 背景

这是一个基于MFC和VTK的医学图像三维可视化与切片查看器项目。支持导入RAW格式体数据，实现三维渲染、多平面重建(MPR)、切片查看等功能。

## 优化记录

### v3.0 - 2024（性能优化版本）
- **性能优化核心**：
  - 多分辨率数据管理（LOD）系统
  - 异步数据加载框架
  - 性能监控和指标追踪
- **目标性能**：
  - 加载时间：< 2 秒（从 10+ 秒）
  - 交互帧率：> 30 FPS（从 5-10 FPS）
  - 内存占用：< 2 GB（从 5+ GB）
  - 切片切换：< 100ms（从 1+ 秒）
- **新增文档**：
  - `PERFORMANCE_OPTIMIZATION.md` - 详细优化方案
  - `INTEGRATION_GUIDE.md` - 集成使用指南

### v2.0 - 2024
- **代码清理**：移除大量冗余注释代码，提高代码可读性
- **编码统一**：统一使用UTF-8编码
- **功能增强**：
  - 添加切片右键保存功能（支持TIFF/PNG/BMP/JPG/RAW格式）
  - 添加直方图显示视图
  - 改进的三视图联动交互
- **UI优化**：改进界面布局和颜色主题

## 可能应用场景

| 应用领域 | 描述 |
|----------|------|
| 电池健康诊断 | 使用X射线获取电池内部数据，分析每层健康程度 |
| 医学影像 | CT/MRI等医学图像的三维重建与切片查看 |
| 材料科学 | 材料内部结构的三维可视化分析 |

## 已实现的功能

| 功能 | 描述 |
|------|------|
| 数据导入 | 支持RAW格式体数据导入，可指定维度和数据类型 |
| 三维渲染 | 基于Marching Cubes算法的体数据三维重建 |
| 多平面重建 | 同时显示轴向/冠状/矢状三个方向的切片 |
| 切片调整 | 拖拽调整切片位置，三视图联动 |
| 直方图显示 | 显示体数据灰度直方图，辅助阈值选择 |
| 切片保存 | 右键保存当前切片为多种图像格式 |
| LOD系统 | 多分辨率数据管理，自动适应交互状态 |
| 异步加载 | 后台多线程数据加载，不阻塞主线程 |
| 性能监控 | 实时FPS、加载时间等关键指标追踪 |

## 演示

![界面截图](./1.png)

*图：软件主界面*

### 备注
- 视频演示文件：`demo Example.mp4`
- 测试数据文件：`test.vtk`

## 环境配置

### 开发环境

| 软件 | 版本 |
|------|------|
| Visual Studio | 2022 |
| VTK | 9.x |
| Windows | 10/11 |

### 配置步骤

1. 安装 Visual Studio 2022
2. 编译 VTK 库（建议启用 OpenGL 支持）
3. 将项目添加到 VS2022
4. 配置 VTK 环境变量：
   ```batch
   set PATH=%PATH%;<VTK安装目录>\bin
   ```

## 文档

- **[集成指南](./INTEGRATION_GUIDE.md)** - 如何使用性能优化组件
- **[优化方案](./PERFORMANCE_OPTIMIZATION.md)** - 详细的优化技术说明
- **[优化笔记](./OPTIMIZATION_NOTES.md)** - 初期优化思路和分析

## 后续优化方向

| 优先级 | 任务 | 描述 | 预期效果 |
|--------|------|------|---------|
| 高 | GPU 体渲染 | 使用 vtkGPUVolumeRayCastMapper | 5-10倍性能提升 |
| 高 | 点云分块 | 四叉树空间分割 | 2-5倍性能提升 |
| 中 | DICOM支持 | 添加DICOM格式支持 | 扩展应用范围 |
| 中 | 测量工具 | 距离/体积测量 | 增强分析功能 |
| 低 | 最近文件 | 添加最近打开文件列表 | 改善用户体验 |

---

# English

## Background

This is a medical image visualization and slicing viewer built with MFC and VTK. It supports importing RAW format volume data, enabling 3D rendering, multiplanar reconstruction (MPR), slice viewing, and more.

## Optimization History

### v3.0 - 2024 (Performance Optimization)
- **Core Optimization Features**:
  - Multi-resolution data management (LOD) system
  - Asynchronous data loading framework
  - Performance monitoring and metrics tracking
- **Performance Targets**:
  - Load time: < 2 seconds (from 10+ seconds)
  - Interactive FPS: > 30 FPS (from 5-10 FPS)
  - Memory usage: < 2 GB (from 5+ GB)
  - Slice switching: < 100ms (from 1+ seconds)
- **New Documentation**:
  - `PERFORMANCE_OPTIMIZATION.md` - Detailed optimization strategy
  - `INTEGRATION_GUIDE.md` - Integration and usage guide

### v2.0 - 2024
- **Code Cleanup**: Removed redundant comments for better readability
- **Encoding**: Unified to UTF-8 encoding
- **Enhancements**:
  - Slice right-click save (TIFF/PNG/BMP/JPG/RAW formats)
  - Histogram display view
  - Improved 3-view synced interaction
- **UI Improvements**: Better layout and color theme

## Application Scenarios

| Field | Description |
|-------|-------------|
| Battery Health | X-ray scanning for internal battery layer analysis |
| Medical Imaging | CT/MRI 3D reconstruction and slice viewing |
| Material Science | Internal structure visualization |

## Implemented Features

| Feature | Description |
|---------|-------------|
| Data Import | RAW format with configurable dimensions/data types |
| 3D Rendering | Marching Cubes algorithm for volume reconstruction |
| Multiplanar | Axial/Coronal/Sagittal views simultaneously |
| Slice Adjustment | Drag to adjust slice position with sync |
| Histogram | Gray-level histogram for threshold guidance |
| Slice Save | Right-click save to multiple image formats |
| LOD System | Multi-resolution data management with auto-switching |
| Async Loading | Background multi-threaded data loading |
| Performance Monitoring | Real-time FPS and load time tracking |

## Demo

![Interface](./1.png)

*Figure: Main application interface*

### Notes
- Demo video: `demo Example.mp4`
- Test data: `test.vtk`

## Environment Setup

### Development

| Software | Version |
|----------|---------|
| Visual Studio | 2022 |
| VTK | 9.x |
| Windows | 10/11 |

### Steps

1. Install Visual Studio 2022
2. Compile VTK with OpenGL support
3. Add project to VS2022
4. Configure VTK PATH:
   ```batch
   set PATH=%PATH%;<VTK_INSTALL_DIR>\bin
   ```

## Documentation

- **[Integration Guide](./INTEGRATION_GUIDE.md)** - How to use optimization components
- **[Optimization Strategy](./PERFORMANCE_OPTIMIZATION.md)** - Detailed optimization techniques
- **[Optimization Notes](./OPTIMIZATION_NOTES.md)** - Initial optimization analysis

## Future Work

| Priority | Task | Description | Expected Impact |
|----------|------|-------------|-----------------|
| High | GPU Volume Rendering | Use vtkGPUVolumeRayCastMapper | 5-10x performance |
| High | Point Cloud Chunking | Quadtree spatial partitioning | 2-5x performance |
| Medium | DICOM Support | Add DICOM format support | Expand usage |
| Medium | Measurement Tools | Distance/volume measurement | Enhanced analysis |
| Low | Recent Files | Add recent file list | Better UX |

## Project Statistics

| Metric | Value |
|--------|-------|
| Total Commits | 4 |
| Core Components | 3 (LOD, AsyncLoader, PerfMonitor) |
| Test Data Size | 4.9 GB (1800×1800×800) |
| Target Load Time | < 2 seconds |
| Target FPS | > 30 |

