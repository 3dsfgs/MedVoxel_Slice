# Language

- [English](#english)
- [中文](#中文)

# 中文

## 背景

基于 MCP 的 医疗数据切片demo ,基础的技术路线流程已经走通，有些话，很难记录在这里，总之，这个个人项目，做出来挺不容易的不仅仅是技术，更多的是遇到复杂的政治以及人文问题，各种环境因素的侵袭

## 可能应用场景

    电池健康诊断：使用X射线 获取当前电池的数据，基于数据，分析当前电池每层的健康程度

## 已经实现的功能：


    -1.在界面基础上增加对应按钮功能(导入)
    -2.渲染三维体数据
    -3.渲染体数据对应的三视图
    -4.体数据基础交互、自定义交互等
    -5.基于体数据的2D切片、二维横截面功能
    -6.支持动态的调整，沿着特定的XYZ方向调整

## 演示

![image](./1.png)
![MP4](./demo%20Example.mp4)

### 备注：视频可下载观看

## 环境配置

    -1. 使用的原生的MCP 环境, vs2022 加载该组件
    -2. VTK 编译 添加环境变量

## 后续

    -1. 基于openGL 重构当前的交互
    -2. 重写当前的切片算法 


# English

## Background

This is a demo of medical data slicing built based on MCP. The core technical workflow has been fully implemented. Some complex issues are hard to elaborate in this document. All in all, this personal project was extremely challenging to complete — the difficulties extended far beyond technical hurdles, including complicated institutional and humanistic obstacles, as well as interference from various environmental constraints.

## maybe Application Scenarios

    Battery Health Diagnosis: Acquire battery internal data via X-ray scanning, and analyze the health status of each layer of the battery based on the obtained data.

## Implemented Features

    Added corresponding button functions (data import) on the UI interface
    3D volume data rendering
    Multiplanar reconstruction (MPR) three orthogonal views rendering for volume data
    Basic and custom interactive operations for volume data
    2D slicing and cross-section generation based on volume datasets
    Dynamic slicing adjustment along specified X/Y/Z axes


## Demo Video

![image](./1.png)
![MP4](./demo%20Example.mp4)

## Note: The video file can be downloaded for full viewing.

## Environment Setup

    Native MCP environment, loaded via Visual Studio 2022
    Compiled VTK libraries with corresponding environment variables configured

## Future Work

    Refactor all interactive modules based on OpenGL
    Rewrite the core slicing algorithm
