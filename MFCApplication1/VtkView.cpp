#include "pch.h"
#include "VtkView.h"
#include "MFCApplication1Dlg.h"
#include "resource.h"


vtkStandardNewMacro(vtkCustomInteractorStyle);
vtkCustomInteractorStyle::vtkCustomInteractorStyle() = default;
void vtkCustomInteractorStyle::OnLeftButtonDown()
{
    if (!m_vtkView) {
        vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
        return;
    }

    // ??????λ??
    int* eventPos = this->GetInteractor()->GetEventPosition();

    // ???????????????????
    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.001);
    picker->Pick(eventPos[0], eventPos[1], 0, m_vtkView->ren1);

    vtkActor* pickedActor = picker->GetActor();

    // ???????????????
    for (int i = 0; i < 3; ++i) {
        if (pickedActor == m_vtkView->m_planeActor[i]) {
            m_draggingPlane = i;

            // ???????λ??
            double* pos = picker->GetPickPosition();
            m_startWorldPos[0] = pos[0];
            m_startWorldPos[1] = pos[1];
            m_startWorldPos[2] = pos[2];

            return; // ???????????????????????
        }
    }

    // ???????????棬????????????????????
    vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
}

void vtkCustomInteractorStyle::OnLeftButtonUp()
{
    if (m_draggingPlane != -1) {
        m_draggingPlane = -1;
    }
    else {
        vtkInteractorStyleTrackballCamera::OnLeftButtonUp();
    }
}

void vtkCustomInteractorStyle::OnRightButtonDown()
{
    if (!m_vtkView) {
        vtkInteractorStyleTrackballCamera::OnRightButtonDown();
        return;
    }

    //// 获取事件位置
    int* eventPos = this->GetInteractor()->GetEventPosition();

    //// 保存点击位置
    //m_rightClickPosition[0] = eventPos[0];
    //m_rightClickPosition[1] = eventPos[1];
    vtkRenderWindow* renWin = this->GetInteractor()->GetRenderWindow();
    int* renWinPos = renWin->GetPosition();

    // 转换为屏幕坐标
    int screenX = renWinPos[0] + eventPos[0];
    int screenY = renWinPos[1] + eventPos[1];

    // 使用拾取器检查是否选中平面
    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.001);
    picker->Pick(eventPos[0], eventPos[1], 0, m_vtkView->ren1);

    vtkActor* pickedActor = picker->GetActor();

    //// 检查是否选中切片平面
    //for (int i = 0; i < 3; ++i) {
    //    if (pickedActor == m_vtkView->m_planeActor[i]) {
    //        // 通知VtkView显示保存菜单
    //        //m_vtkView->ShowSliceSaveMenu(eventPos[0], eventPos[1], i);
    //        m_vtkView->ShowSliceSaveMenu(screenX, screenY, i);
    //        return; 
    //    }
    //}

    // 检查是否在切片视图上
    if (m_vtkView->IsPointInSliceView(eventPos[0], eventPos[1])) {
        // 通知VtkView显示保存菜单
        //m_vtkView->ShowSliceSaveMenu(screenX, screenY, -1);
        m_vtkView->ShowSliceSaveMenu(eventPos[0], eventPos[1], -1);
        return;
    }
    
    // 如果没有选中平面或切片视图，则调用基类处理（相机操作）
    vtkInteractorStyleTrackballCamera::OnRightButtonDown();
}

void vtkCustomInteractorStyle::OnMouseMove()
{
    if (m_draggingPlane != -1 && m_vtkView) {
        // ??????????
        int* eventPos = this->GetInteractor()->GetEventPosition();

        vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
        picker->SetTolerance(0.001);
        picker->Pick(eventPos[0], eventPos[1], 0, m_vtkView->ren1);
        double* currentWorldPos = picker->GetPickPosition();

        // ????λ??
        double delta[3] = {
            currentWorldPos[0] - m_startWorldPos[0],
            currentWorldPos[1] - m_startWorldPos[1],
            currentWorldPos[2] - m_startWorldPos[2]
        };

        // ???????λ??
        double* bounds = m_vtkView->m_imageData->GetBounds();
        vtkPlaneSource* planeSource = m_vtkView->m_planeSource[m_draggingPlane];
        if (!planeSource) return;
        double* origin = planeSource->GetOrigin();

        // ??????????????λ??
        double newPosition[3] = { origin[0], origin[1], origin[2] };
        switch (m_draggingPlane) {
        case 0: // Axial (XY??棬???Z)
            newPosition[2] += delta[2];
            break;
        case 1: // Coronal (XZ??棬???Y)
            newPosition[1] += delta[1];
            break;
        case 2: // Sagittal (YZ??棬???X)
            newPosition[0] += delta[0];
            break;
        }

        // ??????λ??
        switch (m_draggingPlane) {
        case 0:
            planeSource->SetOrigin(bounds[0], bounds[2], newPosition[2]);
            planeSource->SetPoint1(bounds[1], bounds[2], newPosition[2]);
            planeSource->SetPoint2(bounds[0], bounds[3], newPosition[2]);
            break;
        case 1:
            planeSource->SetOrigin(bounds[0], newPosition[1], bounds[4]);
            planeSource->SetPoint1(bounds[1], newPosition[1], bounds[4]);
            planeSource->SetPoint2(bounds[0], newPosition[1], bounds[5]);
            break;
        case 2:
            planeSource->SetOrigin(newPosition[0], bounds[2], bounds[4]);
            planeSource->SetPoint1(newPosition[0], bounds[3], bounds[4]);
            planeSource->SetPoint2(newPosition[0], bounds[2], bounds[5]);
            break;
        }

        planeSource->Update();

        // ???????λ??
        m_vtkView->UpdateSlicePosition(m_draggingPlane);

        // ???????λ??
        m_startWorldPos[0] = currentWorldPos[0];
        m_startWorldPos[1] = currentWorldPos[1];
        m_startWorldPos[2] = currentWorldPos[2];

        // ???????
        m_vtkView->renWin->Render();
        return;
    }

    // ??????????????棬????????????????????
    vtkInteractorStyleTrackballCamera::OnMouseMove();
}

bool VtkView::IsPointInSliceView(int x, int y)
{
    int* size = renWin->GetSize();
    double normalizedX = static_cast<double>(x) / size[0];
    double normalizedY = static_cast<double>(y) / size[1];

    // 检查是否在切片视图区域
    return (normalizedX < 0.5 && normalizedY < 0.5) ||   // 轴向切片 (右上)
        (normalizedX < 0.5 && normalizedY >= 0.5) ||  // 冠状切片 (左下)
        (normalizedX >= 0.5 && normalizedY >= 0.5);   // 矢状切片 (右下)
}

int VtkView::GetSliceTypeFromPosition(int x, int y)
{
    int* size = renWin->GetSize();
    double normalizedX = static_cast<double>(x) / size[0];
    double normalizedY = static_cast<double>(y) / size[1];

    //if (normalizedX >= 0.5 && normalizedY < 0.5) {
    if (normalizedX < 0.5 && normalizedY < 0.5) {
        return 0; // 轴向切片
    }
    else if (normalizedX < 0.5 && normalizedY >= 0.5) {
        return 1; // 冠状切片
    }
    else if (normalizedX >= 0.5 && normalizedY >= 0.5) {
        return 2; // 矢状切片
    }

    return -1; // 不在切片视图
}

void VtkView::ShowSliceSaveMenu(int x, int y, int sliceType)
{
    // 如果指定了切片类型，使用它
    // 否则根据位置确定切片类型
    if (sliceType < 0) {
        sliceType = GetSliceTypeFromPosition(x, y);

    }

    if (sliceType < 0) return;

    m_currentSliceType = sliceType;

    // 创建菜单
    HMENU hMenu = CreatePopupMenu();
    CMenu menuMain, menu1; //首先 定义CMenu对象
    menu1.CreatePopupMenu();     //动态创建弹出式菜单对象
    //menu1.AppendMenu(MF_STRING, ID_SAVE_AS, _T("save as"));
    // 添加菜单项
    AppendMenu(hMenu, MF_STRING, ID_SAVE_TIF, _T("TIFF (.tif)"));
    AppendMenu(hMenu, MF_STRING, ID_SAVE_PNG, _T("PNG (.png)"));
    AppendMenu(hMenu, MF_STRING, ID_SAVE_BMP, _T("BMP (.bmp)"));
    AppendMenu(hMenu, MF_STRING, ID_SAVE_JPG, _T("JPEG (.jpg)"));
    AppendMenu(hMenu, MF_STRING, ID_SAVE_RAW, _T("RAW (.raw)"));

    // menu1.AppendMenu(MF_STRING, ID_TEST2, " 菜单项2");
    menu1.AppendMenu(MF_BYPOSITION | MF_POPUP | MF_STRING,
        (UINT)hMenu, _T("save as"));
    //CPoint pt;
    //GetCursorPos(&pt);
    //menu1.TrackPopupMenu(TPM_RIGHTBUTTON, pt.x, pt.y, this);
    //menu1.DestroyMenu();



    CPoint point(x, y);
    // ClientToScreen(&point);
    if (sliceType == 0)
    {
        point.x = 324; point.y = 580;
    }
    switch (sliceType)
    {
    case 1:
        point.x = 329; point.y =233; 
        break;
    case 2:
        point.x = 1075.0; point.y = 290.0; break;
    }

    // 显示菜单
    int cmd = TrackPopupMenu(menu1,
        TPM_LEFTALIGN | TPM_RIGHTBUTTON | TPM_RETURNCMD,
        //x,y,
        point.x, point.y,
        0, m_hWnd, NULL);

    // 处理菜单选择
    switch (cmd)
    {
        case ID_SAVE_TIF: OnSaveTif(); break;
        case ID_SAVE_PNG: OnSavePng(); break;
        case ID_SAVE_BMP: OnSaveBmp(); break;
        case ID_SAVE_JPG: OnSaveJpg(); break;
        case ID_SAVE_RAW: OnSaveRaw(); break;
    }
    // 销毁菜单
    DestroyMenu(menu1);

    // 加载菜单资源
    //CMenu menu;
    //if (menu.LoadMenu(IDR_MENU1)) {
    //    CMenu* pPopup = menu.GetSubMenu(0);
    //    // SetMenu(&menu);
    //    if (pPopup)
    //    {
    //        // 转换坐标为屏幕坐标
    //        CPoint point(x, y);
    //        ClientToScreen(&point);

    //        // 显示菜单
    //        pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON,
    //            point.x, point.y,
    //            AfxGetMainWnd());
    //    }
    //}
}

// 菜单命令处理函数
void VtkView::OnSaveTif() { ShowSaveDialog(_T("tif")); }
void VtkView::OnSavePng() { ShowSaveDialog(_T("png")); }
void VtkView::OnSaveBmp() { ShowSaveDialog(_T("bmp")); }
void VtkView::OnSaveJpg() { ShowSaveDialog(_T("jpg")); }
void VtkView::OnSaveDcm() { ShowSaveDialog(_T("dcm")); }
void VtkView::OnSaveRaw() { ShowSaveDialog(_T("raw")); }

void VtkView::ShowSaveDialog(LPCTSTR format, int sliceType)
{
    if (sliceType < 0) {
        sliceType = m_currentSliceType;
    }

    if (sliceType < 0 || sliceType > 2) {
        AfxMessageBox(_T("请先在切片视图上右键点击选择切片"));
        return;
    }

    // 获取当前切片名称
    CString sliceName;
    switch (sliceType) {
    case 0: sliceName = _T("Axial"); break;
    case 1: sliceName = _T("Coronal"); break;
    case 2: sliceName = _T("Sagittal"); break;
    }

    // 创建文件对话框
    CString filter;
    CString defaultExt;
    CString dialogTitle = sliceName + _T("切片保存");

    if (format == _T("tif")) {
        filter = _T("TIFF Files (*.tif)|*.tif|All Files (*.*)|*.*||");
        defaultExt = _T("tif");
    }
    else if (format == _T("png")) {
        filter = _T("PNG Files (*.png)|*.png|All Files (*.*)|*.*||");
        defaultExt = _T("png");
    }
    else if (format == _T("bmp")) {
        filter = _T("BMP Files (*.bmp)|*.bmp|All Files (*.*)|*.*||");
        defaultExt = _T("bmp");
    }
    else if (format == _T("jpg")) {
        filter = _T("JPEG Files (*.jpg)|*.jpg|All Files (*.*)|*.*||");
        defaultExt = _T("jpg");
    }
    else if (format == _T("dcm")) {
        filter = _T("DICOM Files (*.dcm)|*.dcm|All Files (*.*)|*.*||");
        defaultExt = _T("dcm");
    }
    else if (format == _T("raw")) {
        filter = _T("RAW Files (*.raw)|*.raw|All Files (*.*)|*.*||");
        defaultExt = _T("raw");
    }
    else {
        AfxMessageBox(_T("不支持的格式: ") + CString(format));
        return;
    }

    // 生成默认文件名
    CTime currentTime = CTime::GetCurrentTime();
    CString defaultFileName;
    defaultFileName.Format(_T("%s_%s.%s"),
        sliceName,
        currentTime.Format(_T("%Y%m%d_%H%M%S")),
        defaultExt);

    // 创建文件对话框
    CFileDialog dlg(FALSE, defaultExt, defaultFileName,
        OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR,
        filter, this);
    dlg.m_ofn.lpstrTitle = dialogTitle;

    if (dlg.DoModal() == IDOK) {
        CString filePath = dlg.GetPathName();
        SaveCurrentSlice(sliceType, filePath, format);
        AfxMessageBox(_T("切片保存成功: ") + filePath);
    }
}

void VtkView::SaveCurrentSlice(int sliceType, LPCTSTR filePath, LPCTSTR format)
{
    if (sliceType < 0 || sliceType > 2) return;

    vtkImageData* sliceData = m_sliceActor[sliceType]->GetInput();
    if (!sliceData) {
        AfxMessageBox(_T("无法获取切片数据"));
        return;
    }

    CString strFormat(format);
    strFormat.MakeLower();

    if (strFormat == _T("raw")) {
        // 特殊处理 RAW 格式
        SaveSliceAsRaw(sliceData, filePath);
    }
    else {
        // 创建对应的写入器
        vtkSmartPointer<vtkImageWriter> writer;

        if (strFormat == _T("tif") || strFormat == _T("tiff")) {
            writer = vtkSmartPointer<vtkTIFFWriter>::New();
        }
        else if (strFormat == _T("png")) {
            writer = vtkSmartPointer<vtkPNGWriter>::New();
        }
        else if (strFormat == _T("bmp")) {
            writer = vtkSmartPointer<vtkBMPWriter>::New();
        }
        else if (strFormat == _T("jpg") || strFormat == _T("jpeg")) {
            writer = vtkSmartPointer<vtkJPEGWriter>::New();
        }
        //else if (strFormat == _T("dcm")) {
        //    writer = vtkSmartPointer<vtkDICOMWriter>::New();
        //    // 设置 DICOM 元数据
        //    SetDicomMetadata(vtkDICOMWriter::SafeDownCast(writer));
        //}
        else {
            AfxMessageBox(_T("不支持的格式: ") + strFormat);
            return;
        }

        // 设置文件名和输入数据
        writer->SetFileName(CT2A(filePath));
        writer->SetInputData(sliceData);

        // 执行写入
        try {
            writer->Write();
        }
        catch (...) {
            AfxMessageBox(_T("保存切片时出错"));
        }
    }
}

VtkView::VtkView()
{
    //vtkNew<vtkInteractorStyleTrackballCamera> style;
    //iren->SetInteractorStyle(style);

    m_customStyle = vtkSmartPointer<vtkCustomInteractorStyle>::New();
    m_customStyle->SetVtkView(this);

    // ?????????
    iren->SetInteractorStyle(m_customStyle);

    modelTransform->Identity();
    m_imageData = vtkSmartPointer<vtkImageData>::New();

    // ???????????
    for (int i = 0; i < 3; ++i) {
        m_callback[i] = vtkSmartPointer<vtkImageInteractionCallback>::New();
        m_callback[i]->SetView(this);
        m_callback[i]->SetSliceOrientation(i);
    }
    m_planePicker = vtkSmartPointer<vtkCellPicker>::New();
    // m_planePicker->SetTolerance(0.001); // ??????????
}

VtkView::~VtkView()
{
    if (iren->GetInitialized()) {
        iren->TerminateApp();
    }
}

// ?????????
void vtkImageInteractionCallback::Execute(vtkObject*, unsigned long event, void*) {
    if (!this->Renderer || !this->Interactor || !this->View) return;

    // ????????????????????
    int eventPos[2];
    this->Interactor->GetEventPosition(eventPos);
    double viewport[4];
    this->Renderer->GetViewport(viewport);

    int* size = this->Interactor->GetRenderWindow()->GetSize();
    double x = eventPos[0] / static_cast<double>(size[0]);
    double y = eventPos[1] / static_cast<double>(size[1]);

    if (x < viewport[0] || x > viewport[2] || y < viewport[1] || y > viewport[3]) {
        return; // ????????????
    }

    if (event == vtkCommand::LeftButtonPressEvent) {
        this->Slicing = 1;
    }
    else if (event == vtkCommand::LeftButtonReleaseEvent) {
        this->Slicing = 0;
    }
    else if (event == vtkCommand::MouseMoveEvent) {
        if (this->Slicing && this->ImageReslice && this->mapToColors) {
            int lastPos[2];
            this->Interactor->GetLastEventPosition(lastPos);
            int currPos[2];
            this->Interactor->GetEventPosition(currPos);

            int deltaY = lastPos[1] - currPos[1];

            this->ImageReslice->Update();
            double sliceSpacing = this->ImageReslice->GetOutput()->GetSpacing()[2];
            vtkMatrix4x4* matrix = this->ImageReslice->GetResliceAxes();

            // ?????????????????????
            double point[4] = { 0.0, 0.0, 0.0, 1.0 };
            double center[4];
            // ??????????????Z????????Y???????X
            if (this->SliceOrientation == 0) { // axial: move along Z
                point[2] = sliceSpacing * deltaY;
               
            }
            else if (this->SliceOrientation == 1) { // coronal: move along Y
                point[1] = sliceSpacing * deltaY;
            }
            else if (this->SliceOrientation == 2) { // sagittal: move along X
                point[0] = sliceSpacing * deltaY;
            }

            matrix->MultiplyPoint(point, center);

            matrix->SetElement(0, 3, center[0]);
            matrix->SetElement(1, 3, center[1]);
            matrix->SetElement(2, 3, center[2]);

            this->mapToColors->Update();
            this->Interactor->Render();

            // ????3D????е????λ??????
            this->View->UpdateSlicePosition(this->SliceOrientation);
        }
    }
}

void VtkView::GetScalarRange(double range[2])
{
    if (m_imageData)
    {
        m_imageData->GetScalarRange(range);
    }
    else
    {
        range[0] = 0;
        range[1] = 1;
    }
}

void VtkView::LoadRawFile(LPCTSTR filePath, int dimX, int dimY, int dimZ, int scalarType)
{
    ren1->RemoveAllViewProps();
    ren2->RemoveAllViewProps();
    ren3->RemoveAllViewProps();
    ren4->RemoveAllViewProps();

    if (m_mainActor) m_mainActor = nullptr;
    if (m_outlineActor) m_outlineActor = nullptr;
    if (m_marchingCubes) m_marchingCubes = nullptr;

    if (dimX != 0)
    {
        dimX -= 1;
    }
    if (dimY != 0)
    {
        dimY -= 1;
    }
    if (dimZ != 0)
    {
        dimZ -= 1;
    }
    vtkSmartPointer<vtkImageReader> reader = vtkSmartPointer<vtkImageReader>::New();
    reader->SetFileName(CT2A(filePath));
    reader->SetFileDimensionality(3);
    //#define VTK_VOID 0
    //#define VTK_BIT 1
    //#define VTK_CHAR 2
    //#define VTK_SIGNED_CHAR 15
    //#define VTK_UNSIGNED_CHAR 3
    //#define VTK_SHORT 4
    //#define VTK_UNSIGNED_SHORT 5
    //#define VTK_INT 6
    //#define VTK_UNSIGNED_INT 7
    //#define VTK_LONG 8
    //#define VTK_UNSIGNED_LONG 9
    //#define VTK_FLOAT 10
    //#define VTK_DOUBLE 11
    //#define VTK_ID_TYPE 12
    //reader->SetDataScalarType(VTK_UNSIGNED_SHORT);
    reader->SetDataScalarType(scalarType);
    reader->SetDataExtent(0, dimX, 0, dimY, 0, dimZ);
    reader->SetDataSpacing(1, 1, 1);

    try {
        reader->Update();
    }
    catch (std::exception& e) {
        AfxMessageBox(CA2CT(e.what()));
        return;
    }


    // ????????
    std::vector<int> histogram;
    CalculateHistogram(histogram, 256);

    // ???????????????????
    if (CMFCApplication1Dlg* pParent = dynamic_cast<CMFCApplication1Dlg*>(GetParent())) {
        pParent->UpdateHistogram(histogram);
    }

    m_imageData = reader->GetOutput();

    // ??????????
    m_imageDims[0] = dimX;
    m_imageDims[1] = dimY;
    m_imageDims[2] = dimZ;

    // ????????λ??
    double* bounds = m_imageData->GetBounds();
    m_center[0] = (bounds[0] + bounds[1]) / 2.0;
    m_center[1] = (bounds[2] + bounds[3]) / 2.0;
    m_center[2] = (bounds[4] + bounds[5]) / 2.0;

    double range[2];
    m_imageData->GetScalarRange(range);

    // ??????????????
    vtkNew<vtkImageThreshold> thresholdFilter;
    thresholdFilter->SetInputData(m_imageData);
    thresholdFilter->ThresholdByUpper((range[0] + range[1]) * 0.5);
    thresholdFilter->SetOutValue(0);
    thresholdFilter->Update();

    //// ????????????????????????
    //m_marchingCubes->SetInputData(thresholdFilter->GetOutput());
    //m_marchingCubes->SetValue(0, 1); // ??????????????????????1??????
    //m_marchingCubes->Update();

    // ?????????
    m_marchingCubes = vtkSmartPointer<vtkMarchingCubes>::New();
    // m_marchingCubes->SetInputData(m_imageData);
    m_marchingCubes->SetInputData(thresholdFilter->GetOutput());
    m_marchingCubes->SetValue(0, (range[0] + range[1]) * 0.5);
    m_currentIsoValue = (range[0] + range[1]) * 0.5;
    m_marchingCubes->Update();

    m_polyMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    m_polyMapper->SetInputConnection(m_marchingCubes->GetOutputPort());
    m_polyMapper->ScalarVisibilityOff();

    // ??????Actor
    m_mainActor = vtkSmartPointer<vtkActor>::New();
    m_mainActor->SetMapper(m_polyMapper);
    m_mainActor->GetProperty()->SetDiffuseColor(1, 0.19, 0.15);
    m_mainActor->GetProperty()->SetSpecular(0.5);
    m_mainActor->GetProperty()->SetSpecularPower(30);
    m_mainActor->GetProperty()->SetColor(1, 0, 0);
    m_mainActor->GetProperty()->SetOpacity(0.5); // ????????????????
    m_mainActor->PickableOff();

    // ????????Actor
    vtkSmartPointer<vtkOutlineFilter> outlinefilter = vtkSmartPointer<vtkOutlineFilter>::New();
    outlinefilter->SetInputData(m_imageData);

    vtkSmartPointer<vtkPolyDataMapper> outlineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    outlineMapper->SetInputConnection(outlinefilter->GetOutputPort());

    m_outlineActor = vtkSmartPointer<vtkActor>::New();
    m_outlineActor->SetMapper(outlineMapper);
    m_outlineActor->GetProperty()->SetColor(0, 0, 0);
    m_outlineActor->GetProperty()->SetLineWidth(2.0);
    m_outlineActor->PickableOff();

    // ?????????
    ren1->AddActor(m_mainActor);
    ren1->AddActor(m_outlineActor);
    // ren1->SetBackground(255 / 255.0, 245 / 255.0, 214 / 255.0);
    ren1->SetBackground(0.25, 0.25, 0.25);
    ren1->ResetCamera();

    // ??????????
    SetupSlices();

    // ????3D????е???????
    Create3DPlanes();

    // ?????????????
    AddOrientationMarker(ren1);
    AddOrientationMarker(ren2);
    AddOrientationMarker(ren3);
    AddOrientationMarker(ren4);

    AddViewTitle(ren1, "3D View");
    AddViewTitle(ren2, "Axial");
    AddViewTitle(ren3, "Coronal");
    AddViewTitle(ren4, "Sagittal");

    // SetupViewLink();

    renWin->Render();
}

// ??????????
void VtkView::SetupSlices()
{
    if (!m_imageData) return;

    // ???????????
    m_colorTable = vtkSmartPointer<vtkLookupTable>::New();
    double range[2];
    m_imageData->GetScalarRange(range);
    m_colorTable->SetRange(range[0], range[1]);
    m_colorTable->SetValueRange(0.0, 1.0);
    m_colorTable->SetSaturationRange(0.0, 0.0); // ???
    m_colorTable->SetRampToLinear();
    m_colorTable->Build();

    // ???????????????????
    double axialElements[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };

    double coronalElements[16] = {
        1, 0, 0, 0,
        0, 0, 1, 0,
        0,-1, 0, 0,
        0, 0, 0, 1
    };

    double sagittalElements[16] = {
        0, 0, 1, 0,
        1, 0, 0, 0,
        0,-1, 0, 0,
        0, 0, 0, 1
    };

    double* directions[3] = { axialElements, coronalElements, sagittalElements };

    for (int i = 0; i < 3; ++i) {
        // ?????????????
        m_reslice[i] = vtkSmartPointer<vtkImageReslice>::New();
        m_reslice[i]->SetInputData(m_imageData);

        //m_reslice[i] = vtkSmartPointer<vtkImageReslice>::New();
        //// ?????????????
        //m_reslice[i]->SetInputData(m_imageData);
        m_reslice[i]->SetOutputDimensionality(2);
        m_reslice[i]->SetInterpolationModeToLinear();

        // ???????????
        vtkSmartPointer<vtkMatrix4x4> resliceAxes = vtkSmartPointer<vtkMatrix4x4>::New();
        resliceAxes->DeepCopy(directions[i]);
        resliceAxes->SetElement(0, 3, m_center[0]);
        resliceAxes->SetElement(1, 3, m_center[1]);
        resliceAxes->SetElement(2, 3, m_center[2]);
        m_reslice[i]->SetResliceAxes(resliceAxes);

        // ??????????
        m_colorMap[i] = vtkSmartPointer<vtkImageMapToColors>::New();
        m_colorMap[i]->SetLookupTable(m_colorTable);
        m_colorMap[i]->SetInputConnection(m_reslice[i]->GetOutputPort());
        m_colorMap[i]->Update();

        // ????Actor
        m_sliceActor[i] = vtkSmartPointer<vtkImageActor>::New();
        m_sliceActor[i]->GetMapper()->SetInputConnection(m_colorMap[i]->GetOutputPort());
        // m_sliceActor[i]->PickableOn();

        // ??????????????
        if (i == 0) {
            ren2->AddActor(m_sliceActor[i]);
        }
        else if (i == 1) {
            ren3->AddActor(m_sliceActor[i]);
        }
        else if (i == 2) {
            ren4->AddActor(m_sliceActor[i]);
        }

        // ??????
        m_callback[i]->SetImageReslice(m_reslice[i]);
        m_callback[i]->SetImageMapToColors(m_colorMap[i]);
        m_callback[i]->SetInteractor(iren);
        m_callback[i]->SetRenderer(i == 0 ? ren2 : (i == 1 ? ren3 : ren4));

        // ????????????????????
        vtkInteractorStyleImage* style = vtkInteractorStyleImage::SafeDownCast(iren->GetInteractorStyle());
        if (style) {
            //style->AddObserver(vtkCommand::LeftButtonPressEvent, m_callback[i]);
            //style->AddObserver(vtkCommand::LeftButtonReleaseEvent, m_callback[i]);
            //style->AddObserver(vtkCommand::MouseMoveEvent, m_callback[i]);
        }
    }

    // ?????????????
    ren2->SetBackground(0.55, 0.55, 0.55);
    ren3->SetBackground(0.55, 0.55, 0.55);
    ren4->SetBackground(0.55, 0.55, 0.55);
    ren2->ResetCamera();
    ren3->ResetCamera();
    ren4->ResetCamera();
}

// ????3D????е???????
void VtkView::Create3DPlanes()
{
    double* bounds = m_imageData->GetBounds();

    // ??????? (XY???)
    m_planeSource[0] = vtkSmartPointer<vtkPlaneSource>::New();
    m_planeSource[0]->SetOrigin(bounds[0], bounds[2], m_center[2]);
    m_planeSource[0]->SetPoint1(bounds[1], bounds[2], m_center[2]);
    m_planeSource[0]->SetPoint2(bounds[0], bounds[3], m_center[2]);

    // ?????? (XZ???)
    m_planeSource[1] = vtkSmartPointer<vtkPlaneSource>::New();
    m_planeSource[1]->SetOrigin(bounds[0], m_center[1], bounds[4]);
    m_planeSource[1]->SetPoint1(bounds[1], m_center[1], bounds[4]);
    m_planeSource[1]->SetPoint2(bounds[0], m_center[1], bounds[5]);

    // ????? (YZ???)
    m_planeSource[2] = vtkSmartPointer<vtkPlaneSource>::New();
    m_planeSource[2]->SetOrigin(m_center[0], bounds[2], bounds[4]);
    m_planeSource[2]->SetPoint1(m_center[0], bounds[3], bounds[4]);
    m_planeSource[2]->SetPoint2(m_center[0], bounds[2], bounds[5]);

    for (int i = 0; i < 3; ++i) {
        m_planeMapper[i] = vtkSmartPointer<vtkPolyDataMapper>::New();
        m_planeMapper[i]->SetInputConnection(m_planeSource[i]->GetOutputPort());

        m_planeActor[i] = vtkSmartPointer<vtkActor>::New();
        m_planeActor[i]->SetMapper(m_planeMapper[i]);
        // ???ò????????????
        switch (i) {
        case 0: // Axial - ???
            m_planeActor[i]->GetProperty()->SetColor(0.0, 0.0, 1.0);
            break;
        case 1: // Coronal - ???
            m_planeActor[i]->GetProperty()->SetColor(0.0, 1.0, 0.0);
            break;
        case 2: // Sagittal - ???
            m_planeActor[i]->GetProperty()->SetColor(1.0, 0.0, 0.0);
            break;
        }
        m_planeActor[i]->GetProperty()->SetOpacity(0.5); // ?????
        m_planeActor[i]->GetProperty()->SetLineWidth(2.0);
        m_planeActor[i]->PickableOn();

        ren1->AddActor(m_planeActor[i]);
    }
}

// ???????λ??
//void VtkView::UpdateSlicePosition(int updatedSlice)
//{
//    // ???????λ??
//    vtkMatrix4x4* matrix = m_reslice[updatedSlice]->GetResliceAxes();
//
//    // ??????λ??
//    double position[3] = { 0, 0, 0 };
//    switch (updatedSlice) {
//    case 0: // Axial (Zλ??)
//        position[2] = m_planeSource[0]->GetOrigin()[2];
//        break;
//    case 1: // Coronal (Yλ??)
//        position[1] = m_planeSource[1]->GetOrigin()[1];
//        break;
//    case 2: // Sagittal (Xλ??)
//        position[0] = m_planeSource[2]->GetOrigin()[0];
//        break;
//    }
//
//    // ???????λ??
//    matrix->SetElement(0, 3, position[0]);
//    matrix->SetElement(1, 3, position[1]);
//    matrix->SetElement(2, 3, position[2]);
//
//    // ??????????
//    m_colorMap[updatedSlice]->Update();
//
//    // ????????????е????λ??
//    for (int i = 0; i < 3; ++i) {
//        if (i != updatedSlice) {
//            vtkMatrix4x4* otherMatrix = m_reslice[i]->GetResliceAxes();
//
//            // ???????????????λ??
//            switch (i) {
//            case 0: // Axial
//                otherMatrix->SetElement(2, 3, position[2]);
//                break;
//            case 1: // Coronal
//                otherMatrix->SetElement(1, 3, position[1]);
//                break;
//            case 2: // Sagittal
//                otherMatrix->SetElement(0, 3, position[0]);
//                break;
//            }
//
//            m_colorMap[i]->Update();
//        }
//    }
//
//    // ???????
//    renWin->Render();
//}

void VtkView::UpdateSlicePosition(int updatedSlice)
{
    // ??????λ??
    double position[3] = { 0, 0, 0 };
    switch (updatedSlice) {
    case 0: // Axial
        position[2] = m_planeSource[0]->GetOrigin()[2];
        break;
    case 1: // Coronal
        position[1] = m_planeSource[1]->GetOrigin()[1];
        break;
    case 2: // Sagittal
        position[0] = m_planeSource[2]->GetOrigin()[0];
        break;
    }

    // ??????????λ??
    for (int i = 0; i < 3; i++) {
        vtkMatrix4x4* matrix = m_reslice[i]->GetResliceAxes();

        // ???????????????λ??
        if (i == 0) { // Axial
            matrix->SetElement(0, 3, m_center[0]);
            matrix->SetElement(1, 3, m_center[1]);
            matrix->SetElement(2, 3, position[2]);
        }
        else if (i == 1) { // Coronal
            matrix->SetElement(0, 3, m_center[0]);
            matrix->SetElement(1, 3, position[1]);
            matrix->SetElement(2, 3, m_center[2]);
        }
        else if (i == 2) { // Sagittal
            matrix->SetElement(0, 3, position[0]);
            matrix->SetElement(1, 3, m_center[1]);
            matrix->SetElement(2, 3, m_center[2]);
        }

        m_reslice[i]->Update();
        m_colorMap[i]->Update();
    }

    // ????3D????е????λ???????????????????
    double* bounds = m_imageData->GetBounds();

    // ???????????
    m_planeSource[0]->SetOrigin(bounds[0], bounds[2], position[2]);
    m_planeSource[0]->SetPoint1(bounds[1], bounds[2], position[2]);
    m_planeSource[0]->SetPoint2(bounds[0], bounds[3], position[2]);

    // ?????????
    m_planeSource[1]->SetOrigin(bounds[0], position[1], bounds[4]);
    m_planeSource[1]->SetPoint1(bounds[1], position[1], bounds[4]);
    m_planeSource[1]->SetPoint2(bounds[0], position[1], bounds[5]);

    // ?????????
    m_planeSource[2]->SetOrigin(position[0], bounds[2], bounds[4]);
    m_planeSource[2]->SetPoint1(position[0], bounds[3], bounds[4]);
    m_planeSource[2]->SetPoint2(position[0], bounds[2], bounds[5]);

    // ??????????????
    renWin->Render();
}

//void VtkView::SaveCurrentSlice(int sliceType, LPCTSTR filePath, LPCTSTR format)
//{
//    if (sliceType < 0 || sliceType > 2) return;
//    if (!m_sliceActor[sliceType]) return;
//
//    vtkImageData* sliceData = m_sliceActor[sliceType]->GetInput();
//    if (!sliceData) return;
//
//    CString strFormat(format);
//    strFormat.MakeLower();
//
//    vtkSmartPointer<vtkImageWriter> writer;
//
//    if (strFormat == _T("tif") || strFormat == _T("tiff")) {
//        writer = vtkSmartPointer<vtkTIFFWriter>::New();
//    }
//    else if (strFormat == _T("png")) {
//        writer = vtkSmartPointer<vtkPNGWriter>::New();
//    }
//    else if (strFormat == _T("bmp")) {
//        writer = vtkSmartPointer<vtkBMPWriter>::New();
//    }
//    else if (strFormat == _T("jpg") || strFormat == _T("jpeg")) {
//        writer = vtkSmartPointer<vtkJPEGWriter>::New();
//    }
//    //else if (strFormat == _T("dcm")) {
//    //    writer = vtkSmartPointer<vtkDICOMWriter>::New();
//
//    //    // 设置DICOM元数据
//    //    vtkDICOMWriter* dicomWriter = vtkDICOMWriter::SafeDownCast(writer);
//    //    if (dicomWriter) {
//    //        vtkSmartPointer<vtkDICOMMetaData> metaData = vtkSmartPointer<vtkDICOMMetaData>::New();
//
//    //        // 设置患者信息
//    //        metaData->SetAttributeValue(DC::PatientName, "Anonymous");
//    //        metaData->SetAttributeValue(DC::PatientID, "000000");
//
//    //        // 设置研究信息
//    //        metaData->SetAttributeValue(DC::StudyDate, "20230722");
//    //        metaData->SetAttributeValue(DC::StudyTime, "120000");
//    //        metaData->SetAttributeValue(DC::StudyDescription, "Volume Slices");
//
//    //        // 设置序列信息
//    //        metaData->SetAttributeValue(DC::SeriesNumber, "1");
//    //        metaData->SetAttributeValue(DC::SeriesDescription, "Slice Export");
//
//    //        dicomWriter->SetMetaData(metaData);
//    //    }
//    //}
//    else if (strFormat == _T("raw")) {
//        // RAW格式需要特殊处理
//        SaveSliceAsRaw(sliceData, filePath);
//        return;
//    }
//    else {
//        AfxMessageBox(_T("Unsupported format: ") + strFormat);
//        return;
//    }
//
//    if (writer) {
//        writer->SetFileName(CT2A(filePath));
//        writer->SetInputData(sliceData);
//        writer->Write();
//    }
//}

void VtkView::SaveSliceAsRaw(vtkImageData* imageData, LPCTSTR filePath)
{
    if (!imageData) return;

    // 获取图像信息
    int* dims = imageData->GetDimensions();
    int scalarType = imageData->GetScalarType();
    int numComponents = imageData->GetNumberOfScalarComponents();

    // 计算数据大小
    vtkIdType numPixels = dims[0] * dims[1];
    vtkIdType bytesPerPixel = imageData->GetScalarSize() * numComponents;
    vtkIdType totalBytes = numPixels * bytesPerPixel;

    // 打开文件并写入数据
    CFile file;
    if (file.Open(filePath, CFile::modeCreate | CFile::modeWrite)) {
        // 写入原始像素数据
        void* dataPtr = imageData->GetScalarPointer();
        file.Write(dataPtr, totalBytes);
        file.Close();
    }
}

// ????????С?仯
void VtkView::OnSize(UINT nType, int cx, int cy)
{
    CStatic::OnSize(nType, cx, cy);

    if (cx > 0 && cy > 0 && renWin)
    {
        renWin->SetSize(cx, cy);
        ren1->ResetCameraClippingRange();
        renWin->Render();
    }
}

// ????????????PreSubclassWindow?????????????????
void VtkView::CreateScene()
{
    // ??????г???
    ren1->RemoveAllViewProps();
    ren2->RemoveAllViewProps();
    ren3->RemoveAllViewProps();
    ren4->RemoveAllViewProps();

    // ???RAW???
    //const CString filePath = _T("E:/c++_pro/MFCApplication1/MFCApplication1/aneurism_256x256x256_uint8.raw");
    //vtkSmartPointer<vtkImageReader> reader = vtkSmartPointer<vtkImageReader>::New();
    //reader->SetFileName(CT2A(filePath));
    //reader->SetFileDimensionality(3);
    //reader->SetDataScalarType(VTK_UNSIGNED_CHAR);
    //reader->SetDataExtent(0, 255, 0, 255, 0, 255);
    //reader->SetDataSpacing(1, 1, 1);
    //reader->Update();

    //image_data = vtk.vtkImageData()
    //    image_data.SetDimensions(50, 50, 50)
    //    image_data.AllocateScalars(vtk.VTK_UNSIGNED_CHAR, 1)

    //    # 填充体素值
    //    for z in range(50) :
    //        for y in range(50) :
    //            for x in range(50) :
    //                image_data.SetScalarComponentFromDouble(x, y, z, 0, (x + y + z) % 256)
    m_imageData->SetDimensions(50, 50, 50);
    m_imageData->AllocateScalars(VTK_UNSIGNED_CHAR,1);

    //m_imageData = reader->GetOutput();

    // ?????????Χ
    double range[2];
    m_imageData->GetScalarRange(range);

    // ????Marching Cubes
    m_marchingCubes = vtkSmartPointer<vtkMarchingCubes>::New();
    m_marchingCubes->SetInputData(m_imageData);
    m_marchingCubes->SetValue(0, (range[0] + range[1]) * 0.5);
    m_currentIsoValue = (range[0] + range[1]) * 0.5;
    m_marchingCubes->Update();

    // ????Mapper
    m_polyMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    m_polyMapper->SetInputConnection(m_marchingCubes->GetOutputPort());
    m_polyMapper->ScalarVisibilityOff();

    // ??????Actor
    m_mainActor = vtkSmartPointer<vtkActor>::New();
    m_mainActor->SetMapper(m_polyMapper);
    m_mainActor->GetProperty()->SetDiffuseColor(1, 0.19, 0.15);
    m_mainActor->GetProperty()->SetSpecular(0.5);
    m_mainActor->GetProperty()->SetSpecularPower(30);
    m_mainActor->GetProperty()->SetColor(1, 0, 0);
    m_mainActor->GetProperty()->SetOpacity(1.0); m_mainActor->PickableOff();

    // ????????Actor
    vtkSmartPointer<vtkOutlineFilter> outlinefilter = vtkSmartPointer<vtkOutlineFilter>::New();
    outlinefilter->SetInputData(m_imageData);

    vtkSmartPointer<vtkPolyDataMapper> outlineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    outlineMapper->SetInputConnection(outlinefilter->GetOutputPort());

    m_outlineActor = vtkSmartPointer<vtkActor>::New();
    m_outlineActor->SetMapper(outlineMapper);
    m_outlineActor->GetProperty()->SetColor(0, 0, 0);
    m_outlineActor->GetProperty()->SetLineWidth(2.0); m_outlineActor->PickableOff();

    // ?????????
    ren1->AddActor(m_mainActor);
    ren1->AddActor(m_outlineActor);
    // ren1->SetBackground(255 / 255.0, 245 / 255.0, 214 / 255.0);
    ren1->SetBackground(0.55, 0.55, 0.55);
    ren1->ResetCamera();

    // ??????????
    SetupSlices();

    // ?????????????
    AddOrientationMarker(ren1);
    AddOrientationMarker(ren2);
    AddOrientationMarker(ren3);
    AddOrientationMarker(ren4);

    AddViewTitle(ren1, "3D View");
    AddViewTitle(ren2, "Axial");
    AddViewTitle(ren3, "Coronal");
    AddViewTitle(ren4, "Sagittal");

    renWin->Render();
}

// ??????????
void VtkView::AddOrientationMarker(vtkRenderer* renderer)
{
    vtkNew<vtkAxesActor> axes;
    axes->SetShaftTypeToCylinder();
    axes->SetCylinderRadius(0.01);
    axes->SetConeRadius(0.02);
    axes->SetNormalizedTipLength(0.3, 0.3, 0.3);
    axes->SetNormalizedShaftLength(0.8, 0.8, 0.8);

    vtkNew<vtkOrientationMarkerWidget> marker;
    marker->SetOrientationMarker(axes);
    marker->SetViewport(0.0, 0.0, 0.2, 0.2);
    marker->SetInteractor(iren);
    marker->SetCurrentRenderer(renderer);
    marker->SetEnabled(1);
    marker->InteractiveOff();
}

// ??????????
void VtkView::AddViewTitle(vtkRenderer* renderer, const char* title)
{
    vtkNew<vtkTextActor> textActor;
    textActor->SetInput(title);
    textActor->GetTextProperty()->SetFontSize(16);
    textActor->GetTextProperty()->SetColor(0, 0, 0);
    textActor->GetTextProperty()->SetBackgroundColor(1, 1, 1);
    textActor->GetTextProperty()->SetBackgroundOpacity(0.5);
    textActor->SetPosition(10, 10);
    renderer->AddViewProp(textActor);
}

// ???????????
void VtkView::SetIsoValue(double value)
{
    if (!m_marchingCubes) return;

    if (fabs(m_currentIsoValue - value) > 1e-3)
    {
        //m_currentIsoValue = value;

        //// ????Marching Cubes???
        //m_marchingCubes->SetValue(0, value);
        //m_marchingCubes->Update();

        //// ???????????
        //UpdateAllViews();

        m_currentIsoValue = value;

        // ????Marching Cubes???
        m_marchingCubes->SetValue(0, value);
        m_marchingCubes->Update();

        // ????????????????????
        vtkNew<vtkImageThreshold> thresholdFilter;
        thresholdFilter->SetInputData(m_imageData);
        thresholdFilter->ThresholdByUpper(value); // ???????
        thresholdFilter->SetOutValue(0); // ????????????0
        thresholdFilter->Update();

        m_thresholdedData = thresholdFilter->GetOutput();

        // ????Marching Cubes
        m_marchingCubes->SetInputData(m_thresholdedData);
        m_marchingCubes->SetValue(0, 1); // ?????1??????
        m_marchingCubes->Update();

        //??????????
        for (int i = 0; i < 3; ++i) {
            m_reslice[i]->SetInputData(m_thresholdedData);
            m_reslice[i]->Update();
            m_colorMap[i]->Update();
        }

        //// ?????????????????
        //for (int i = 0; i < 3; ++i) {
        //    m_reslice[i]->SetInputData(thresholdFilter->GetOutput());
        //    m_reslice[i]->Update();
        //    m_colorMap[i]->Update();
        //}

        // ???????????
        UpdateAllViews();
    }
}

// ???????????
void VtkView::UpdateAllViews()
{
    // ?????????
    ren1->ResetCameraClippingRange();

    // ???????
    renWin->Render();
}

// ??PreSubclassWindow
void VtkView::PreSubclassWindow()
{
    //// ??????????????
    //CStatic::PreSubclassWindow();

    //// ???????????
    //if (!renWin->GetGenericWindowId()) {
    //    renWin->SetParentId(this->m_hWnd);
    //    renWin->SetSize(m_rect.Width(), m_rect.Height());
    //    renWin->SetPosition(0, 0); // ???????????????????
    //    renWin->BordersOff(); // ?????
    //}

    TRACE(_T("VtkView::PreSubclassWindow\n"));
    DWORD dwStyle = GetStyle();
    TRACE(_T("Current styles: 0x%08X\n"), dwStyle);


    ModifyStyle(0, SS_NOTIFY);
    GetClientRect(&m_rect);

    // ?????????????????
     renWin->SetParentId(this->m_hWnd);
     renWin->SetSize(m_rect.Width(), m_rect.Height());

    // ??????????
    //ren1->SetViewport(0.0, 0.0, 0.5, 0.5);    // ???? (3D???)
    //ren2->SetViewport(0.5, 0.0, 1.0, 0.5);    // ???? (???????)
    //ren3->SetViewport(0.0, 0.5, 0.5, 1.0);    // ???? (??????)
    //ren4->SetViewport(0.5, 0.5, 1.0, 1.0);    // ???? (?????)
    
    ren1->SetViewport(0.5, 0.0, 1.0, 0.5-0.001);    // ???? (3D???)
    ren2->SetViewport(0.0, 0.0, 0.5, 0.5-0.001);    // ???? (???????)
    ren3->SetViewport(0.0, 0.5, 0.5-0.0008, 1.0);    // ???? (??????)
    ren4->SetViewport(0.5, 0.5, 1.0, 1.0);    // ???? (?????)

    renWin->AddRenderer(ren1);
    renWin->AddRenderer(ren2);
    renWin->AddRenderer(ren3);
    renWin->AddRenderer(ren4);

    // ?????????
    iren->SetRenderWindow(renWin);
    iren->Initialize();

    // ????????
    CreateScene();

    CStatic::PreSubclassWindow();
}

// ???????????
void VtkView::SetupViewLink()
{
    // ???????????仯????????????
    // vtkNew<vtkCallbackCommand> cameraCallback;
    vtkSmartPointer<vtkCallbackCommand> cameraCallback = vtkSmartPointer<vtkCallbackCommand>::New();
    cameraCallback->SetCallback([](vtkObject* caller, long unsigned int, void* clientData, void*) {
        vtkRenderer* mainRenderer = static_cast<vtkRenderer*>(caller);
        VtkView* self = static_cast<VtkView*>(clientData);
        // self->UpdateOrthogonalProjections(mainRenderer->GetActiveCamera());
        self->UpdateSlicePosition(0);
        //self->UpdateSlicePosition(1);
        // self->UpdateSlicePosition(2);
        });
    cameraCallback->SetClientData(this);
    ren1->AddObserver(vtkCommand::EndEvent, cameraCallback);
}

void VtkView::CalculateHistogram(std::vector<int>& histogram, int bins)
{
    if (!m_imageData) return;

    histogram.resize(bins, 0);

    // ?????????Χ
    double range[2];
    m_imageData->GetScalarRange(range);
    double minVal = range[0];
    double maxVal = range[1];

    // ?????????
    int* dims = m_imageData->GetDimensions();

    // ????????????
    for (int z = 0; z < dims[2]; z++) {
        for (int y = 0; y < dims[1]; y++) {
            for (int x = 0; x < dims[0]; x++) {
                // ????????
                double* scalar = static_cast<double*>(m_imageData->GetScalarPointer(x, y, z));
                if (scalar == NULL) return;
                double value = *scalar;
                
                // ???? bin ????
                int bin = static_cast<int>((value - minVal) / (maxVal - minVal) * (bins - 1));
                if (bin >= 0 && bin < bins) {
                    histogram[bin]++;
                }
            }
        }
    }
}


// ?????????????????
BOOL VtkView::OnEraseBkgnd(CDC* pDC)
{
    return TRUE;
}

// ????????????????????
// ??????????????????????3D???????????????
void VtkView::OnLButtonDown(UINT nFlags, CPoint point)
{

    TRACE(_T("VtkView::OnLButtonDown called at (%d, %d)\n"), point.x, point.y);
    // ??????????????
    int* size = renWin->GetSize();
    // ??????λ????????????
    double x = static_cast<double>(point.x) / size[0];
    double y = static_cast<double>(point.y) / size[1];


    //vtkSmartPointer<vtkCubeSource> temp = vtkSmartPointer<vtkCubeSource>::New();
    //temp->SetXLength(10);
    
    // ????????3D?????
    if (x < 0.5 && y < 0.5) 
    {
        // ????????????????
        m_planePicker->Pick(point.x, point.y, 0, ren1);
        vtkActor* pickedActor = m_planePicker->GetActor();


        //if (true)
        //{
        //    vtkSmartPointer<vtkCubeSource> temp = vtkSmartPointer<vtkCubeSource>::New();
        //    temp->SetXLength(10);
        //
        //    vtkSmartPointer<vtkPLYWriter> w_ply =
        //        vtkSmartPointer<vtkPLYWriter>::New();
        //    w_ply->SetFileName("./test_123.ply");
        //    w_ply->SetInputConnection(temp->GetOutputPort());
        //    w_ply->Write();
        //}

        // ????????????
        for (int i = 0; i < 3; ++i) {
            if (pickedActor == m_planeActor[i]) {
                m_selectedPlane = i;

                //if (true)
                //{
                //    vtkSmartPointer<vtkPLYWriter> w_ply =
                //        vtkSmartPointer<vtkPLYWriter>::New();
                //    w_ply->SetFileName("./test_plane.ply");
                //    w_ply->SetInputData(vtkPolyData::SafeDownCast(pickedActor));
                //    w_ply->Write();

                //}

                // ??????λ??
                double* pos = m_planePicker->GetPickPosition();
                m_dragStartWorldPos[0] = pos[0];
                m_dragStartWorldPos[1] = pos[1];
                m_dragStartWorldPos[2] = pos[2];

                SetCapture();
                return; // ???????????????????
            }
        }
    }

    // ?????????????
    vtkWeakPointer<vtkRenderer> currentRenderer;
    if (x < 0.5 && y < 0.5) {
        currentRenderer = ren1; // 3D???
    }
    else if (x >= 0.5 && y < 0.5) {
        currentRenderer = ren2; // ???????
    }
    else if (x < 0.5 && y >= 0.5) {
        currentRenderer = ren3; // ??????
    }
    else {
        currentRenderer = ren4; // ?????
    }

    if (currentRenderer && iren->GetInitialized())
    {
        iren->SetRenderWindow(currentRenderer->GetRenderWindow());
    }

    iren->SetEventInformationFlipY(point.x, point.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->InvokeEvent(vtkCommand::LeftButtonPressEvent, nullptr);
    SetCapture();
    CStatic::OnLButtonDown(nFlags, point);
}

void VtkView::OnLButtonUp(UINT nFlags, CPoint point)
{

    if (m_selectedPlane >= 0) {
        m_selectedPlane = -1;
        ReleaseCapture();
        return; // ???????????????????
    }

    iren->SetEventInformationFlipY(point.x, point.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->InvokeEvent(vtkCommand::LeftButtonReleaseEvent, nullptr);
    ReleaseCapture();
    CStatic::OnLButtonUp(nFlags, point);
}

void VtkView::OnRButtonDown(UINT nFlags, CPoint point)
{
    //int* size = renWin->GetSize();
    //double x = static_cast<double>(point.x) / size[0];
    //double y = static_cast<double>(point.y) / size[1];

    //// 检查点击在哪个视图
    //if (x >= 0.5 && y < 0.5) {
    //    currentRenderer = ren2; // 轴向切片
    //    m_currentSliceView = 0;
    //}
    //else if (x < 0.5 && y >= 0.5) {
    //    currentRenderer = ren3; // 冠状切片
    //    m_currentSliceView = 1;
    //}
    //else if (x >= 0.5 && y >= 0.5) {
    //    currentRenderer = ren4; // 矢状切片
    //    m_currentSliceView = 2;
    //}
    //else {
    //    m_currentSliceView = -1; // 不在切片视图
    //}

    //if (m_currentSliceView >= 0) {
    //    // 弹出保存菜单
    //    CMenu menu;
    //    menu.LoadMenu(IDR_MENU1);
    //    CMenu* pPopup = menu.GetSubMenu(0);

    //    if (pPopup) {
    //        ClientToScreen(&point);
    //        pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
    //    }
    //}

    iren->SetEventInformationFlipY(point.x, point.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->InvokeEvent(vtkCommand::RightButtonPressEvent, nullptr);
    SetCapture();
    CStatic::OnRButtonDown(nFlags, point);
}

void VtkView::OnRButtonUp(UINT nFlags, CPoint point)
{
    iren->SetEventInformationFlipY(point.x, point.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->InvokeEvent(vtkCommand::RightButtonReleaseEvent, nullptr);
    ReleaseCapture();
    CStatic::OnRButtonUp(nFlags, point);
}

void VtkView::OnMButtonDown(UINT nFlags, CPoint point)
{
    iren->SetEventInformationFlipY(point.x, point.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->InvokeEvent(vtkCommand::MiddleButtonPressEvent, nullptr);
    SetCapture();
    CStatic::OnMButtonDown(nFlags, point);
}

void VtkView::OnMButtonUp(UINT nFlags, CPoint point)
{
    iren->SetEventInformationFlipY(point.x, point.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->InvokeEvent(vtkCommand::MiddleButtonReleaseEvent, nullptr);
    ReleaseCapture();
    CStatic::OnMButtonUp(nFlags, point);
}

void VtkView::OnMouseMove(UINT nFlags, CPoint point)
{

    // ??????????
    if (m_selectedPlane >= 0) {
        // ?????????λ???????????
        m_planePicker->Pick(point.x, point.y, 0, ren1);
        double* currentWorldPos = m_planePicker->GetPickPosition();

        // ????λ??
        double delta[3] = {
            currentWorldPos[0] - m_dragStartWorldPos[0],
            currentWorldPos[1] - m_dragStartWorldPos[1],
            currentWorldPos[2] - m_dragStartWorldPos[2]
        };

        // ???????λ??
        double* bounds = m_imageData->GetBounds();
        double newPosition[3] = {
            m_planeSource[m_selectedPlane]->GetOrigin()[0],
            m_planeSource[m_selectedPlane]->GetOrigin()[1],
            m_planeSource[m_selectedPlane]->GetOrigin()[2]
        };

        // ??????????????λ??
        switch (m_selectedPlane) {
        case 0: // Axial (XY??棬???Z)
            newPosition[2] += delta[2];
            break;
        case 1: // Coronal (XZ??棬???Y)
            newPosition[1] += delta[1];
            break;
        case 2: // Sagittal (YZ??棬???X)
            newPosition[0] += delta[0];
            break;
        }

        // ??????λ??
        switch (m_selectedPlane) {
        case 0:
            m_planeSource[0]->SetOrigin(bounds[0], bounds[2], newPosition[2]);
            m_planeSource[0]->SetPoint1(bounds[1], bounds[2], newPosition[2]);
            m_planeSource[0]->SetPoint2(bounds[0], bounds[3], newPosition[2]);
            break;
        case 1:
            m_planeSource[1]->SetOrigin(bounds[0], newPosition[1], bounds[4]);
            m_planeSource[1]->SetPoint1(bounds[1], newPosition[1], bounds[4]);
            m_planeSource[1]->SetPoint2(bounds[0], newPosition[1], bounds[5]);
            break;
        case 2:
            m_planeSource[2]->SetOrigin(newPosition[0], bounds[2], bounds[4]);
            m_planeSource[2]->SetPoint1(newPosition[0], bounds[3], bounds[4]);
            m_planeSource[2]->SetPoint2(newPosition[0], bounds[2], bounds[5]);
            break;
        }

        m_planeSource[m_selectedPlane]->Update();

        // ???????λ??
        UpdateSlicePosition(m_selectedPlane);

        // ???????λ??
        m_dragStartWorldPos[0] = currentWorldPos[0];
        m_dragStartWorldPos[1] = currentWorldPos[1];
        m_dragStartWorldPos[2] = currentWorldPos[2];

        renWin->Render();
        return; // ???????????????????
    }

    iren->SetEventInformationFlipY(point.x, point.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->InvokeEvent(vtkCommand::MouseMoveEvent, nullptr);
    CStatic::OnMouseMove(nFlags, point);
}

void VtkView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
    iren->SetEventInformationFlipY(pt.x, pt.y,
        nFlags & MK_CONTROL,
        nFlags & MK_SHIFT);
    iren->SetAltKey(GetKeyState(VK_MENU) & 0x8000);
    iren->InvokeEvent(vtkCommand::MouseWheelForwardEvent, zDelta > 0 ? nullptr : &zDelta);
    CStatic::OnMouseWheel(nFlags, zDelta, pt);
}

void VtkView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    iren->SetKeyEventInformation(
        GetKeyState(VK_CONTROL) & 0x8000,
        GetKeyState(VK_SHIFT) & 0x8000,
        nChar, nRepCnt);
    iren->InvokeEvent(vtkCommand::KeyPressEvent, nullptr);
    CStatic::OnKeyDown(nChar, nRepCnt, nFlags);
}

void VtkView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    iren->SetKeyEventInformation(
        GetKeyState(VK_CONTROL) & 0x8000,
        GetKeyState(VK_SHIFT) & 0x8000,
        nChar, nRepCnt);
    iren->InvokeEvent(vtkCommand::KeyReleaseEvent, nullptr);
    CStatic::OnKeyUp(nChar, nRepCnt, nFlags);
}

BOOL VtkView::PreTranslateMessage(MSG* pMsg)
{
    // ???????????????
    if (pMsg->message >= WM_MOUSEFIRST && pMsg->message <= WM_MOUSELAST) {
        // ????????????????
        if (pMsg->hwnd == m_hWnd) {
            return FALSE; // ????????????
        }
    }
    return CStatic::PreTranslateMessage(pMsg);
}

BOOL VtkView::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
    // 首先尝试处理菜单命令
    if (nCode == CN_COMMAND &&
        (nID == ID_SAVE_TIF || nID == ID_SAVE_PNG || nID == ID_SAVE_BMP ||
            nID == ID_SAVE_JPG  || nID == ID_SAVE_RAW))
    {
        if (pHandlerInfo == NULL)
        {
            // 路由菜单命令
            switch (nID)
            {
            case ID_SAVE_TIF: OnSaveTif(); break;
            case ID_SAVE_PNG: OnSavePng(); break;
            case ID_SAVE_BMP: OnSaveBmp(); break;
            case ID_SAVE_JPG: OnSaveJpg(); break;
            //case ID_SAVE_DCM: OnSaveDcm(); break;
            case ID_SAVE_RAW: OnSaveRaw(); break;
            }
            return TRUE;
        }
    }

    // 其他命令交给基类处理
    return CStatic::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

void VtkView::OnSetFocus(CWnd* pOldWnd)
{
    CStatic::OnSetFocus(pOldWnd);
    TRACE(_T("VtkView gained focus\n"));

    // ???????????????
    if (iren && iren->GetInitialized()) {
        iren->SetInteractorStyle(vtkNew<vtkInteractorStyleTrackballCamera>());
    }
}

void VtkView::OnKillFocus(CWnd* pNewWnd)
{
    CStatic::OnKillFocus(pNewWnd);
    TRACE(_T("VtkView lost focus\n"));
}

BOOL VtkView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    return TRUE;
    if (m_selectedPlane >= 0)
    {
        // ??????????????????
        ::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
        return TRUE;
    }

    // ?????
    return CStatic::OnSetCursor(pWnd, nHitTest, message);
}

//void VtkView::OnSaveTif() { ShowSaveDialog(_T("tif")); }
//void VtkView::OnSavePng() { ShowSaveDialog(_T("png")); }
//void VtkView::OnSaveBmp() { ShowSaveDialog(_T("bmp")); }
//void VtkView::OnSaveJpg() { ShowSaveDialog(_T("jpg")); }
//void VtkView::OnSaveDcm() { ShowSaveDialog(_T("dcm")); }
//void VtkView::OnSaveRaw() { ShowSaveDialog(_T("raw")); }
//
//void VtkView::ShowSaveDialog(LPCTSTR format)
//{
//    if (m_currentSliceView < 0) {
//        AfxMessageBox(_T("请先在切片视图上右键点击选择切片"));
//        return;
//    }
//
//    // 获取当前切片名称
//    CString sliceName;
//    switch (m_currentSliceView) {
//    case 0: sliceName = _T("Axial"); break;
//    case 1: sliceName = _T("Coronal"); break;
//    case 2: sliceName = _T("Sagittal"); break;
//    }
//
//    // 创建文件对话框
//    CString filter;
//    CString defaultExt;
//    CString dialogTitle = sliceName + _T("切片保存");
//
//    if (format == _T("tif")) {
//        filter = _T("TIFF Files (*.tif)|*.tif|All Files (*.*)|*.*||");
//        defaultExt = _T("tif");
//    }
//    else if (format == _T("png")) {
//        filter = _T("PNG Files (*.png)|*.png|All Files (*.*)|*.*||");
//        defaultExt = _T("png");
//    }
//    else if (format == _T("bmp")) {
//        filter = _T("BMP Files (*.bmp)|*.bmp|All Files (*.*)|*.*||");
//        defaultExt = _T("bmp");
//    }
//    else if (format == _T("jpg")) {
//        filter = _T("JPEG Files (*.jpg)|*.jpg|All Files (*.*)|*.*||");
//        defaultExt = _T("jpg");
//    }
//    else if (format == _T("dcm")) {
//        filter = _T("DICOM Files (*.dcm)|*.dcm|All Files (*.*)|*.*||");
//        defaultExt = _T("dcm");
//    }
//    else if (format == _T("raw")) {
//        filter = _T("RAW Files (*.raw)|*.raw|All Files (*.*)|*.*||");
//        defaultExt = _T("raw");
//    }
//    else {
//        AfxMessageBox(_T("不支持的格式: ") + CString(format));
//        return;
//    }
//
//    // 生成默认文件名
//    CTime currentTime = CTime::GetCurrentTime();
//    CString defaultFileName;
//    defaultFileName.Format(_T("%s_%s.%s"),
//        sliceName,
//        currentTime.Format(_T("%Y%m%d_%H%M%S")),
//        defaultExt);
//
//    // 创建文件对话框
//    CFileDialog dlg(FALSE, defaultExt, defaultFileName,
//        OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR,
//        filter, this);
//    dlg.m_ofn.lpstrTitle = dialogTitle;
//
//    if (dlg.DoModal() == IDOK) {
//        CString filePath = dlg.GetPathName();
//        SaveCurrentSlice(m_currentSliceView, filePath, format);
//        AfxMessageBox(_T("切片保存成功: ") + filePath);
//    }
//}

BEGIN_MESSAGE_MAP(VtkView, CStatic)
    ON_WM_SIZE()
    ON_WM_ERASEBKGND()
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_RBUTTONDOWN()
    ON_WM_RBUTTONUP()
    ON_WM_MBUTTONDOWN()
    ON_WM_MBUTTONUP()
    ON_WM_MOUSEMOVE()
    //ON_WM_MOUSEWHEEL()
    ON_WM_SETFOCUS()
    ON_WM_KILLFOCUS()
    ON_WM_KEYDOWN()
    ON_WM_KEYUP()
    ON_WM_SETCURSOR() // ????????????????
    ON_COMMAND(ID_SAVE_TIF, &VtkView::OnSaveTif)
    ON_COMMAND(ID_SAVE_PNG, &VtkView::OnSavePng)
    ON_COMMAND(ID_SAVE_BMP, &VtkView::OnSaveBmp)
    ON_COMMAND(ID_SAVE_JPG, &VtkView::OnSaveJpg)
    // ON_COMMAND(ID_SAVE_DCM, &VtkView::OnSaveDcm)
    ON_COMMAND(ID_SAVE_RAW, &VtkView::OnSaveRaw)
END_MESSAGE_MAP()