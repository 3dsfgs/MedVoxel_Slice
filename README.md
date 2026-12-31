# Language

- [English](#english)
- [中文](#中文)

# 中文

## 背景

这是一个基于MFC和VTK的医学图像三维可视化与切片查看器项目。支持导入RAW格式体数据，实现三维渲染、多平面重建(MPR)、切片查看等功能。

## 优化记录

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

## 后续优化方向

| 优先级 | 任务 | 描述 |
|--------|------|------|
| 高 | 快捷键支持 | 添加常用操作快捷键 |
| 中 | DICOM支持 | 添加DICOM格式支持 |
| 中 | 最近文件 | 添加最近打开文件列表 |
| 低 | 多线程 | 数据加载和直方图计算异步化 |
| 低 | OpenGL重构 | 使用现代OpenGL重写交互模块 |


# English

## Background

This is a medical image visualization and slicing viewer built with MFC and VTK. It supports importing RAW format volume data, enabling 3D rendering, multiplanar reconstruction (MPR), slice viewing, and more.

## Optimization History

### v2.0 - 2024
- **Code Cleanup**: Removed redundant comments for better readability
- **Encoding**: Unified to UTF-8 encoding
- **Enhancements**:
  - Slice right-click save (TIFF/PNG/BMP/JPG/RAW formats)
  - Histogram display view
  - Improved 3-view联动 interaction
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
| Slice Adjustment | Drag to adjust slice position with联动 |
| Histogram | Gray-level histogram for threshold guidance |
| Slice Save | Right-click save to multiple image formats |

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

## Future Work

| Priority | Task | Description |
|----------|------|-------------|
| High | Shortcuts | Add common operation shortcuts |
| Medium | DICOM | Add DICOM format support |
| Medium | Recent Files | Add recent file list |
| Low | Multithreading | Async data loading/histogram |
| Low | OpenGL | Modern OpenGL refactoring |

## 优化记录更新日志

| 版本 | 日期 | 说明 |
|------|------|------|
| v2.0 | 2024 | 代码清理，编码统一，UI优化 |
| v1.0 | 2023 | 初始版本，基础功能实现 |
