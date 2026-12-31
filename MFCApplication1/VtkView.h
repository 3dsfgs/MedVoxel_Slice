#pragma once
#include <afxwin.h>  // MFC??????????????
#include <vtkRenderer.h>
#include <vtkAutoInit.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkNamedColors.h>
#include <vtkCylinderSource.h>
#include <vtkCubeSource.h>
#include <vtkProperty.h>
#include <vtkPolyDataMapper.h>
#include <vtkPolyDataWriter.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkWin32RenderWindowInteractor.h>
#include <vtkCamera.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkAxesActor.h>
#include <vtkTextProperty.h>
#include <vtkTextActor.h>
#include <vtkCallbackCommand.h>
#include <vtkTransform.h>
#include <vtkImageReader.h>
#include <vtkVolumeProperty.h>
#include <vtkDataArray.h>
#include <vtkColorTransferFunction.h>
#include <vtkPiecewiseFunction.h>
#include <vtkGPUVolumeRayCastMapper.h>
#include <vtkPoints.h>
#include <vtkPointData.h>
#include <vtkImageData.h>
#include <vtkDICOMImageReader.h>
#include <vtkNew.h>
#include <vtkFloatArray.h>
#include <fstream>
#include <string>
#include <vtkRayCastImageDisplayHelper.h>
#include <vtkSmartPointer.h>
#include <vtkImageCast.h>
#include <vtkMarchingCubes.h>
#include <vtkStripper.h>
#include <vtkDataObject.h>
#include <vtkOutlineFilter.h>
#include <vtkImageReslice.h>
#include <vtkLookupTable.h>
#include <vtkImageMapToColors.h>
#include <vtkImageActor.h>
#include <vtkCellPicker.h>
#include <vtkInteractorStyleImage.h>
#include <vtkPlaneSource.h>
#include <vtkImageMapper3D.h>
#include <vtkPLYWriter.h>
#include <vtkImageThreshold.h>
#include <vtkImageWriter.h>
#include <vtkPNGWriter.h>
#include <vtkBMPWriter.h>
#include <vtkJPEGWriter.h>
#include <vtkTIFFWriter.h>

#include <vtkActor.h>
VTK_MODULE_INIT(vtkRenderingOpenGL2)
// ???????????????????
class VtkView;

// ????????????
class vtkImageInteractionCallback : public vtkCommand {
public:
    static vtkImageInteractionCallback* New() {
        return new vtkImageInteractionCallback;
    }

    vtkImageInteractionCallback() {
        this->Slicing = 0;
        this->ImageReslice = nullptr;
        this->Interactor = nullptr;
        this->mapToColors = nullptr;
        this->Renderer = nullptr;
        this->View = nullptr;
        this->SliceOrientation = 0; // 0: axial, 1: coronal, 2: sagittal
    }

    void SetImageReslice(vtkImageReslice* reslice) {
        this->ImageReslice = reslice;
    }

    void SetImageMapToColors(vtkImageMapToColors* map) {
        this->mapToColors = map;
    }

    void SetRenderer(vtkRenderer* renderer) {
        this->Renderer = renderer;
    }

    void SetInteractor(vtkRenderWindowInteractor* interactor) {
        this->Interactor = interactor;
    }

    void SetView(class VtkView* view) {
        this->View = view;
    }

    void SetSliceOrientation(int orientation) {
        this->SliceOrientation = orientation;
    }

    virtual void Execute(vtkObject*, unsigned long event, void*);

private:
    int Slicing;
    vtkImageReslice* ImageReslice;
    vtkImageMapToColors* mapToColors;
    vtkRenderWindowInteractor* Interactor;
    vtkRenderer* Renderer;
    class VtkView* View;
    int SliceOrientation; // 0: axial, 1: coronal, 2: sagittal
};

// ????彻?????????
class vtkCustomInteractorStyle : public vtkInteractorStyleTrackballCamera
{
public:
    static vtkCustomInteractorStyle* New();
    vtkTypeMacro(vtkCustomInteractorStyle, vtkInteractorStyleTrackballCamera);

    vtkCustomInteractorStyle();

    // ??д??????
    virtual void OnLeftButtonDown() override;
    virtual void OnLeftButtonUp() override;
    virtual void OnRightButtonDown() override;
    virtual void OnMouseMove() override;

    // ???ù?????VtkView
    void SetVtkView(VtkView* view) { m_vtkView = view; }

private:
    VtkView* m_vtkView = nullptr;
    int m_draggingPlane = -1; // ???????????????
    double m_startWorldPos[3]; // ?????????????????
    int m_rightClickPosition[2]; // 右键点击位置
};

class VtkView : public CStatic
{
    friend class vtkImageInteractionCallback;

public:
    CRect m_rect; // msc?????
    vtkNew<vtkRenderer> ren1;
    vtkNew<vtkRenderer> ren2;
    vtkNew<vtkRenderer> ren3;
    vtkNew<vtkRenderer> ren4;
    vtkNew<vtkRenderWindow> renWin;
    vtkNew<vtkWin32RenderWindowInteractor> iren; // ???????????????
    vtkSmartPointer<vtkImageData> m_imageData;

    int m_selectedPlane = -1; // ?????е???????? (-1???δ???)
    double m_dragStartWorldPos[3]; // ?????????????????
    vtkSmartPointer<vtkCellPicker> m_planePicker; // ???????
    vtkSmartPointer<vtkImageData> m_thresholdedData; // ????????????????

public:
    vtkWeakPointer<vtkRenderer> currentRenderer;
    vtkNew<vtkTransform> modelTransform;

    // ????????????
    vtkSmartPointer<vtkImageReslice> m_reslice[3];  // 0: Axial, 1: Coronal, 2: Sagittal
    vtkSmartPointer<vtkImageMapToColors> m_colorMap[3];
    vtkSmartPointer<vtkImageActor> m_sliceActor[3];
    vtkSmartPointer<vtkLookupTable> m_colorTable;
    double m_center[3]; // ???????λ??
    int m_imageDims[3]; // ??????

    // 3D????е???????
    vtkSmartPointer<vtkPlaneSource> m_planeSource[3];
    vtkSmartPointer<vtkPolyDataMapper> m_planeMapper[3];
    vtkSmartPointer<vtkActor> m_planeActor[3];

    // ??????
    vtkSmartPointer<vtkImageInteractionCallback> m_callback[3];


    // 显示切片保存菜单
    void ShowSliceSaveMenu(int x, int y, int sliceType);
    // 检查点是否在切片视图内
    bool IsPointInSliceView(int x, int y);
    // 获取当前切片类型（根据位置）
    int GetSliceTypeFromPosition(int x, int y);
    // 显示保存对话框
    void ShowSaveDialog(LPCTSTR format, int sliceType = -1);
    void SaveCurrentSlice(int sliceType, LPCTSTR filePath, LPCTSTR format);
public:
    VtkView();
    virtual ~VtkView();

public:
    void SetIsoValue(double value);
    void GetScalarRange(double range[2]);
    void LoadRawFile(LPCTSTR filePath, int dimX, int dimY, int dimZ, int scalarType);
    void UpdateSlicePosition(int updatedSlice); // ???????λ??
    //void SaveCurrentSlice(int sliceType, LPCTSTR filePath, LPCTSTR format);
    void SaveSliceAsRaw(vtkImageData* imageData, LPCTSTR filePath);

    vtkSmartPointer<vtkActor> m_mainActor;
    vtkSmartPointer<vtkActor> m_outlineActor;
    vtkSmartPointer<vtkPolyDataMapper> m_polyMapper;

    void CreateScene();
    void UpdateAllViews();
    void SetupViewLink();

    void SetPreviewMode(bool preview) { m_isPreview = preview; }
    void CalculateHistogram(std::vector<int>& histogram, int bins = 256);
    afx_msg void OnSize(UINT nType, int cx, int cy);

private:
    bool m_isPreview = false;   // ????????????
    double m_currentIsoValue = 0;
    int m_currentSliceType = -1;
    vtkSmartPointer<vtkMarchingCubes> m_marchingCubes;
    vtkSmartPointer<vtkCustomInteractorStyle> m_customStyle; // ????彻???????

protected:
    void PreSubclassWindow() override;
    void AddOrientationMarker(vtkRenderer* renderer);
    void AddViewTitle(vtkRenderer* renderer, const char* title);
    void SetupSlices(); // ??????????
    void Create3DPlanes(); // ????3D????е???????

   
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);

    afx_msg void OnSetFocus(CWnd* pOldWnd);
    afx_msg void OnKillFocus(CWnd* pNewWnd);

    // 菜单命令处理函数
    afx_msg void OnSaveTif();
    afx_msg void OnSavePng();
    afx_msg void OnSaveBmp();
    afx_msg void OnSaveJpg();
    afx_msg void OnSaveDcm();
    afx_msg void OnSaveRaw();

    // 辅助函数
    //void ShowSaveDialog(LPCTSTR format);


    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
    DECLARE_MESSAGE_MAP();
};
