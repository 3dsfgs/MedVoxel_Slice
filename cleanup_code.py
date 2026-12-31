#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
清理VTK代码中的注释代码
"""

import re

def clean_vtk_cpp_file(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()

    original_content = content

    # 删除SetIsoValue中的大量注释代码
    content = re.sub(
        r'        //m_currentIsoValue = value;\s*\n\s*\n\s*//m_marchingCubes->SetValue\(0, value\);\s*\n\s*//m_marchingCubes->Update\(\);\s*\n\s*\n\s*//UpdateAllViews\(\);',
        '',
        content
    )

    # 删除SetupSlices中的注释代码（m_reslice重复创建的部分）
    content = re.sub(
        r'        //m_reslice\[i\] = vtkSmartPointer<vtkImageReslice>::New\(\);\s*\n\s*//m_reslice\[i\]->SetInputData\(m_imageData\);\s*\n',
        '',
        content
    )

    # 删除PreSubclassWindow中的注释代码块
    content = re.sub(
        r'    //CStatic::PreSubclassWindow\(\);[^}]+?//renWin->BordersOff\(\);[^}]+?\}\s*\n\s*\n',
        '',
        content,
        flags=re.DOTALL
    )

    # 删除OnLButtonDown中的测试代码注释块
    content = re.sub(
        r'        //if \(true\)\s*\n\s*\{\s*\n\s*//vtkSmartPointer<vtkCubeSource> temp = vtkSmartPointer<vtkCubeSource>::New\(\);[^}]+?//w_ply->Write\(\);[^}]+?\}\s*\n',
        '',
        content,
        flags=re.DOTALL
    )

    # 删除SetupViewLink中的注释代码
    content = re.sub(
        r'    // vtkNew<vtkCallbackCommand> cameraCallback;\s*\n',
        '',
        content
    )

    # 删除CreateScene中的测试代码注释
    content = re.sub(
        r'    // 读取RAW文件\s*\n\s*//const CString filePath = _T\("E:/c\+\+_pro/MFCApplication1/MFCApplication1/aneurism_256x256x256_uint8.raw"\);\s*\n\s*//vtkSmartPointer<vtkImageReader> reader = vtkSmartPointer<vtkImageReader>::New\(\);[^}]+?//reader->Update\(\);\s*\n\s*\n\s*//image_data = vtk\.vtkImageData\(\)[^}]+?\}\s*\n\s*\n\s*m_imageData->SetDimensions\(50, 50, 50\);[^}]+?m_imageData->AllocateScalars\(VTK_UNSIGNED_CHAR,1\);',
        '',
        content,
        flags=re.DOTALL
    )

    # 删除SaveCurrentSlice中的注释代码
    content = re.sub(
        r'    //vtkSmartPointer<vtkDICOMWriter>::New\(\);[^}]+?//SetDicomMetadata\([^}]+?\}\s*\n',
        '',
        content,
        flags=re.DOTALL
    )

    # 删除OnLButtonDown中PLY writer的注释
    content = re.sub(
        r'        //vtkSmartPointer<vtkPLYWriter> w_ply =[^}]+?//w_ply->Write\(\);[^}]+?\}\s*\n',
        '',
        content,
        flags=re.DOTALL
    )

    # 删除大量SetIsoValue中的注释代码块
    content = re.sub(
        r'        //m_thresholdedData = thresholdFilter->GetOutput\(\);\s*\n\s*\n\s*m_marchingCubes->SetInputData\(m_thresholdedData\);[^}]+?m_marchingCubes->Update\(\);[^}]+?\}\s*\n',
        '',
        content,
        flags=re.DOTALL
    )

    # 删除SetupSlices中的注释代码（第二次处理）
    content = re.sub(
        r'        //m_reslice\[i\]->SetInputData\(thresholdFilter->GetOutput\(\)\);[^}]+?m_colorMap\[i\]->Update\(\);[^}]+?\}\s*\n\s*\n\s*//UpdateAllViews\(\);[^}]+?\}\s*\n',
        '',
        content,
        flags=re.DOTALL
    )

    if content != original_content:
        print(f"Updated: {filepath}")
        with open(filepath, 'w', encoding='utf-8') as f:
            f.write(content)
        return True
    return False

if __name__ == '__main__':
    import sys
    if len(sys.argv) < 2:
        print("Usage: python cleanup_code.py <filepath>")
        sys.exit(1)

    filepath = sys.argv[1]
    clean_vtk_cpp_file(filepath)
