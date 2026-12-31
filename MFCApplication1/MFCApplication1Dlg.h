
// MFCApplication1Dlg.h: 头文件
//

#pragma once
#include <map>
#include <vector>
#include "VtkView.h"
#include "HistogramView.h"
using std::map;
using std::vector;

// 在头文件中添加按钮美化类
class CColorButton : public CButton
{
public:
	void SetFaceColor(COLORREF color) { m_faceColor = color; }
	void SetTextColor(COLORREF color) { m_textColor = color; }

protected:
	// DECLARE_MESSAGE_MAP()
	afx_msg void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

private:
	COLORREF m_faceColor = RGB(70, 130, 180);  // 默认钢蓝色
	COLORREF m_textColor = RGB(255, 255, 255);  // 默认白色
};

// CMFCApplication1Dlg 对话框
class CMFCApplication1Dlg : public CDialogEx
{
// 构造
public:
	CMFCApplication1Dlg(CWnd* pParent = nullptr);	// 标准构造函数
	~CMFCApplication1Dlg();
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCAPPLICATION1_DIALOG };
#endif
private:
//    DocumentManager m_docManager;
	HistogramView m_histogramView;
	//VtkView m_previewView;
	CRect m_rect;
	map<int, vector<double>> tar;				//存储所有控件比例信息    key = 控件ID  value = 控件比例
	map<int, vector<double>>::iterator key;		//迭代器查找结果
	map<int, vector<double>>::iterator end;		//存储容器的最后一个元素

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void UpdateIsoValueDisplay(double value);
	void OnBnClickedBtnOpen();
	void LoadFile(int index);
	void OnLvnItemchangedFileList(NMHDR* pNMHDR, LRESULT* pResult);
	//BOOL OnInitDialog_();
	//virtual void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	VtkView m_VtkView;
	CSliderCtrl m_sliderIso;
	CListCtrl m_fileList;
	//CButton   m_btnToggle;
	//CButton   m_btnOpen;

	CColorButton m_btnToggle;
	CColorButton m_btnOpen;
	
	CBrush m_backBrush;
	CFont m_font;

	COLORREF m_sliderChannelColor;
	COLORREF m_sliderThumbColor;

	struct FileInfo {
		CString path;
		int dimX, dimY, dimZ;
		double minVal, maxVal;
		CString dataType;
	};
	CArray<FileInfo> m_files;
	int m_currentFileIndex = -1;

	afx_msg void OnNMCustomdrawSliderIso(NMHDR* pNMHDR, LRESULT* pResult);
	//afx_msg void OnStnClickedStaticIsoValue();
	afx_msg void OnLvnItemchangedList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	void LayoutControls(int cx, int cy);
	void OnBnClickedBtnToggle();
	void UpdateHistogram(const std::vector<int>& histogram);
};
//class DocumentManager
//{
//public:
//    struct Document {
//        CString path;
//        int dimX, dimY, dimZ;
//        double range[2];
//        vtkSmartPointer<vtkImageData> imageData;
//        vtkSmartPointer<vtkActor> mainActor;
//        vtkSmartPointer<vtkActor> outlineActor;
//    };
//
//    DocumentManager() {}
//
//    int AddDocument(LPCTSTR path, int dimX, int dimY, int dimZ)
//    {
//        Document doc;
//        doc.path = path;
//        doc.dimX = dimX;
//        doc.dimY = dimY;
//        doc.dimZ = dimZ;
//
//        // 加载数据
//        vtkSmartPointer<vtkImageReader> reader = vtkSmartPointer<vtkImageReader>::New();
//        reader->SetFileName(CT2A(path));
//        reader->SetFileDimensionality(3);
//        reader->SetDataScalarType(VTK_UNSIGNED_CHAR);
//        reader->SetDataExtent(0, dimX - 1, 0, dimY - 1, 0, dimZ - 1);
//        reader->SetDataSpacing(1, 1, 1);
//        reader->Update();
//
//        doc.imageData = reader->GetOutput();
//        //m_imageData->GetScalarRange(range);
//        doc.imageData->GetScalarRange(doc.range);
//
//        m_documents.Add(doc);
//        return m_documents.GetSize() - 1;
//    }
//
//    Document* GetDocument(int index)
//    {
//        if (index < 0 || index >= m_documents.GetSize())
//            return nullptr;
//        return &m_documents[index];
//    }
//
//    void RemoveDocument(int index)
//    {
//        if (index >= 0 && index < m_documents.GetSize())
//            m_documents.RemoveAt(index);
//    }
//
//private:
//    CArray<Document> m_documents;
//};
