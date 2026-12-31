
// MFCApplication1Dlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "MFCApplication1.h"
#include "MFCApplication1Dlg.h"
#include "afxdialogex.h"
#include "FileParamsDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void UpdateIsoValueDisplay(double value);
	void OnBnClickedBtnOpen();
	void LoadFile(int index);
	void OnLvnItemchangedFileList(NMHDR* pNMHDR, LRESULT* pResult);

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CMFCApplication1Dlg 对话框



CMFCApplication1Dlg::CMFCApplication1Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFCAPPLICATION1_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

CMFCApplication1Dlg::~CMFCApplication1Dlg()
{
	if (m_backBrush.GetSafeHandle())
		m_backBrush.DeleteObject();

	if (m_font.GetSafeHandle())
		m_font.DeleteObject();
}

void CMFCApplication1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, vtk_view, m_VtkView);
	DDX_Control(pDX, IDC_SLIDER_ISO, m_sliderIso);
	DDX_Control(pDX, IDC_FILE_LIST, m_fileList);
	DDX_Control(pDX, IDC_VTK_PREVIEW, m_histogramView);
}

void CMFCApplication1Dlg::UpdateIsoValueDisplay(double value)
{
	CString display;

	if (value > 1000) {
		// 科学计数法显示大数值
		display.Format(_T("Isovalue: %.2e"), value);
	}
	else {
		// 常规显示
		int precision = (value < 1) ? 3 : (value < 10) ? 2 : (value < 100) ? 1 : 0;
		CString format;
		format.Format(_T("%%.%df"), precision);
		CString valueStr;
		valueStr.Format(format, value);
		display.Format(_T("Isovalue: %s"), valueStr);
	}

	SetDlgItemText(IDC_STATIC_ISO_VALUE, display);
}

//void CMFCApplication1Dlg::OnBnClickedBtnOpen()
//{
//	CFileDialog dlg(TRUE, _T("raw"), NULL,
//		OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST,
//		_T("RAW Files (*.raw)|*.raw||"), this);
//
//	// 设置缓冲区大小以支持多选
//	const DWORD MAX_FILES = 100;
//	const DWORD BUFFER_SIZE = MAX_FILES * MAX_PATH + 1;
//	CString fileNameBuffer;
//	LPTSTR buffer = fileNameBuffer.GetBufferSetLength(BUFFER_SIZE);
//	dlg.GetOFN().lpstrFile = buffer;
//	dlg.GetOFN().nMaxFile = BUFFER_SIZE;
//
//	if (dlg.DoModal() == IDOK)
//	{
//		POSITION pos = dlg.GetStartPosition();
//		while (pos != NULL)
//		{
//			CString filePath = dlg.GetNextPathName(pos);
//
//			// 添加到文件列表
//			FileInfo info;
//			info.path = filePath;
//
//			// 解析文件名获取尺寸信息（示例：aneurism_256x256x256_uint8.raw）
//			CString fileName = PathFindFileName(filePath);
//			int xPos = fileName.Find('_');
//			int yPos = fileName.Find('x', xPos + 1);
//			int zPos = fileName.Find('x', yPos + 1);
//			int endPos = fileName.Find('_', zPos + 1);
//
//			if (xPos != -1 && yPos != -1 && zPos != -1 && endPos != -1)
//			{
//				//info.dimX = _ttoi(fileName.Mid(xPos-1, yPos + 1));
//				//info.dimY = _ttoi(fileName.Mid(yPos + 1, zPos - yPos - 1));
//				//info.dimZ = _ttoi(fileName.Mid(zPos + 1, endPos - zPos - 1));
//				info.dimX = _ttoi(fileName.Mid(xPos + 1, yPos - xPos - 1));
//				info.dimY = _ttoi(fileName.Mid(yPos + 1, zPos - yPos - 1));
//				info.dimZ = _ttoi(fileName.Mid(zPos + 1, endPos - zPos - 1));
//		/*		if (info.dimX != 0 && info.dimY != 0 && info.dimZ != 0)
//				{
//					info.dimX -= 1; info.dimY -= 1; info.dimZ -= 1;
//				}
//				else*/
//				{
//					if (info.dimX != 0)
//					{
//						info.dimX -= 1;
//					}
//					if (info.dimY != 0)
//					{
//						info.dimY -= 1;
//					}
//					if (info.dimZ != 0)
//					{
//						info.dimZ -= 1;
//					}
//				}
//				// info.dimY = info.dimZ = info.dimX ;
//			}
//			else
//			{
//				// 默认尺寸
//				info.dimX = info.dimY = info.dimZ = 255;
//			}
//
//			m_files.Add(info);
//
//			// 添加到列表控件
//			int index = m_fileList.GetItemCount();
//			m_fileList.InsertItem(index, PathFindFileName(filePath));
//
//			CString size;
//			size.Format(_T("%dx%dx%d"), info.dimX, info.dimY, info.dimZ);
//			m_fileList.SetItemText(index, 1, size);
//
//			// 初始范围设置为未知
//			m_fileList.SetItemText(index, 2, _T("计算中..."));
//		}
//
//		// 加载第一个文件
//		if (m_files.GetSize() > 0)
//		{
//			m_currentFileIndex = 0;
//			m_fileList.SetItemState(0, LVIS_SELECTED, LVIS_SELECTED);
//			LoadFile(m_currentFileIndex);
//		}
//	}
//
//	fileNameBuffer.ReleaseBuffer();
//}
//
//void CMFCApplication1Dlg::LoadFile(int index)
//{
//	if (index < 0 || index >= m_files.GetSize())
//		return;
//
//	FileInfo& info = m_files[index];
//
//	// 加载文件到VTK视图
//	m_VtkView.EnableWindow(TRUE);
//	m_VtkView.LoadRawFile(info.path, info.dimX, info.dimY, info.dimZ);
//
//	// 获取实际数据范围
//	double range[2];
//	m_VtkView.GetScalarRange(range);
//	info.minVal = range[0];
//	info.maxVal = range[1];
//
//	// 更新列表显示
//	CString rangeStr;
//	rangeStr.Format(_T("%.1f - %.1f"), info.minVal, info.maxVal);
//	m_fileList.SetItemText(index, 2, rangeStr);
//
//	// 更新滑动条范围
//	m_sliderIso.SetRange(static_cast<int>(info.minVal), static_cast<int>(info.maxVal));
//	m_sliderIso.SetPos(static_cast<int>((info.minVal + info.maxVal) / 2.0));
//
//	// 更新静态文本
//	CString strValue;
//	strValue.Format(_T("Isovalue: %.1f"), (info.minVal + info.maxVal) / 2.0);
//	SetDlgItemText(IDC_STATIC_ISO_VALUE, strValue);
//
//	// 设置初始等值面
//	m_VtkView.SetIsoValue((info.minVal + info.maxVal) / 2.0);
//}

void CMFCApplication1Dlg::OnBnClickedBtnOpen()
{
	// 显示参数设置对话框
	CFileParamsDialog paramDlg;
	paramDlg.m_filePath = _T(""); // 初始为空

	if (paramDlg.DoModal() == IDOK) {
		CString filePath = paramDlg.m_filePath;
		int dimX = paramDlg.m_dimX;
		int dimY = paramDlg.m_dimY;
		int dimZ = paramDlg.m_dimZ;
		CString dataType = paramDlg.m_dataType;

		// 添加到文件列表
		FileInfo info;
		info.path = filePath;
		info.dimX = dimX;
		info.dimY = dimY;
		info.dimZ = dimZ;

		info.dataType = dataType; // 需要修改FileInfo结构体添加dataType成员

		m_files.Add(info);

		// 添加到列表控件
		int index = m_fileList.GetItemCount();
		m_fileList.InsertItem(index, PathFindFileName(filePath));

		CString size;
		size.Format(_T("%dx%dx%d"), dimX, dimY, dimZ);
		m_fileList.SetItemText(index, 1, size);

		CString type;
		type.Format(_T("%s"), dataType);
		m_fileList.SetItemText(index, 2, type);

		// 初始范围设置为未知
		m_fileList.SetItemText(index, 3, _T("计算中..."));

		// 加载文件
		m_currentFileIndex = index;
		m_fileList.SetItemState(index, LVIS_SELECTED, LVIS_SELECTED);
		LoadFile(m_currentFileIndex);
	}
}

void CMFCApplication1Dlg::LoadFile(int index)
{
	if (index < 0 || index >= m_files.GetSize())
		return;

	FileInfo info = m_files[index];

	// 根据数据类型设置标量类型
	int scalarType = VTK_UNSIGNED_CHAR;
	if (info.dataType == _T("uint16")) scalarType = VTK_UNSIGNED_SHORT;
	else if (info.dataType == _T("uint32")) scalarType = VTK_UNSIGNED_INT;
	else if (info.dataType == _T("float")) scalarType = VTK_FLOAT;

	// 加载文件
	m_VtkView.LoadRawFile(info.path, info.dimX, info.dimY, info.dimZ, scalarType);

	// 更新滑动条范围
	double range[2];
	m_VtkView.GetScalarRange(range);
	m_sliderIso.SetRange(static_cast<int>(range[0]), static_cast<int>(range[1]));
	m_sliderIso.SetPos(static_cast<int>((range[0] + range[1]) / 2));

	// 更新文件列表中的范围信息
	CString rangeStr;
	rangeStr.Format(_T("%.0f-%.0f"), range[0], range[1]);
	m_fileList.SetItemText(index, 3, rangeStr);
}

void CMFCApplication1Dlg::OnLvnItemchangedFileList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	if ((pNMLV->uChanged & LVIF_STATE) && (pNMLV->uNewState & LVIS_SELECTED))
	{
		m_currentFileIndex = pNMLV->iItem;
		LoadFile(m_currentFileIndex);
	}
	*pResult = 0;
}

void CMFCApplication1Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (pScrollBar != nullptr && pScrollBar->GetDlgCtrlID() == IDC_SLIDER_ISO)
	{
		int pos = m_sliderIso.GetPos();
		double value = static_cast<double>(pos);

		// 设置等值面
		m_VtkView.SetIsoValue(value);


		//int pos = m_sliderIso.GetPos();
		//double minRange, maxRange;
		//m_VtkView.GetScalarRange(&minRange, &maxRange);
		//double isoValue = minRange + (maxRange - minRange) * pos / 100.0;
		// 更新主视图
		//m_VtkView.SetIsoValue(isoValue);

		// 更新预览窗口
		//m_previewView.SetIsoValue(value);
		// 更新直方图标记
		m_histogramView.SetIsoValue(value);
		m_histogramView.Invalidate(); // 重绘直方图

		m_sliderIso.RedrawWindow();


		UpdateIsoValueDisplay(value);

		// 更新显示值
		//CString strValue;
		//strValue.Format(_T("Isovalue: %.1f"), value);
		//SetDlgItemText(IDC_STATIC_ISO_VALUE, strValue);

		// 优化：滑动结束时强制高质量渲染
		if (nSBCode == SB_ENDSCROLL)
		{
			m_VtkView.UpdateAllViews();
		}
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}



BEGIN_MESSAGE_MAP(CMFCApplication1Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_HSCROLL()
	//ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_ISO, &CMFCApplication1Dlg::)OnNMCustomdrawSliderIso
	// ON_STN_CLICKED(IDC_STATIC_ISO_VALUE, &CMFCApplication1Dlg::OnStnClickedStaticIsoValue)
	//ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST1, &CMFCApplication1Dlg::OnLvnItemchangedList1)
	//ON_BN_CLICKED(IDC_BUTTON1, &CMFCApplication1Dlg::OnBnClickedButton1)
	//ON_BN_CLICKED(IDC_BUTTON2, &CMFCApplication1Dlg::OnBnClickedButton2)
	ON_WM_SIZE()
	ON_WM_GETMINMAXINFO()
	ON_BN_CLICKED(IDC_BTN_OPEN, &CMFCApplication1Dlg::OnBnClickedBtnOpen)
	ON_BN_CLICKED(IDC_BTN_TOGGLE, &CMFCApplication1Dlg::OnBnClickedBtnToggle)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_FILE_LIST, &CMFCApplication1Dlg::OnLvnItemchangedFileList)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_ISO, &CMFCApplication1Dlg::OnNMCustomdrawSliderIso)
END_MESSAGE_MAP()


// CMFCApplication1Dlg 消息处理程序

BOOL CMFCApplication1Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// 添加最小化和最大化按钮
	ModifyStyle(0, WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU);
	SetIcon(m_hIcon, TRUE);     // 设置大图标
	SetIcon(m_hIcon, FALSE);    // 设置小图标
	CRect rect;
	SystemParametersInfo(SPI_GETWORKAREA, 0, &rect, 0);
	SetWindowPos(NULL, 0, 0,
		rect.Width() * 0.8,   // 初始宽度为工作区的80%
		rect.Height() * 0.8,  // 初始高度为工作区的80%
		SWP_NOMOVE | SWP_NOZORDER);

	//// 强制设置焦点到 VTK 控件
	//m_VtkView.SetFocus();

	//// 强制重绘
	//m_VtkView.Invalidate();
	//m_VtkView.UpdateWindow();

		// 创建并设置字体
	m_font.CreatePointFont(105, _T("Segoe UI"));  // 稍大的现代字体

	// 应用字体到所有控件
	CWnd* pChild = GetWindow(GW_CHILD);
	while (pChild)
	{
		pChild->SetFont(&m_font);
		pChild = pChild->GetNextWindow();
	}


	m_backBrush.CreateSolidBrush(RGB(0, 0, 0));
	// 设置滑动条颜色
	m_sliderChannelColor = RGB(80, 80, 80);   // 灰色通道
	m_sliderThumbColor = RGB(70, 130, 180);   // 蓝色滑块

	// 初始化滑动条
	double range[2];
	m_VtkView.GetScalarRange(range);

	// 设置直方图控件位置
	CRect histRect;
	GetDlgItem(IDC_VTK_PREVIEW)->GetWindowRect(&histRect);
	ScreenToClient(&histRect);
	m_histogramView.MoveWindow(histRect);

	//m_previewView.SetPreviewMode(true); // 设置为预览模式
	m_histogramView.SetScalarRange(range[0], range[1]);
	//m_previewView.LoadRawFile(_T("same_file_as_main.raw"), 256, 256, 256);

	m_sliderIso.SetRange(static_cast<int>(range[0]), static_cast<int>(range[1]));
	m_sliderIso.SetPos(static_cast<int>((range[0] + range[1]) / 2.0));


	m_btnOpen.SetFaceColor(RGB(70, 130, 180));    // 钢蓝色
	m_btnOpen.SetTextColor(RGB(255, 255, 255));

	m_btnToggle.SetFaceColor(RGB(70, 130, 180));  // 钢蓝色
	m_btnToggle.SetTextColor(RGB(255, 255, 255));
	//CString defaultText = _T("Default Value");
	//GetDlgItem(IDC_EDIT_TEXT)->SetWindowText(defaultText);

	// 显示当前值
	CString strValue;
	strValue.Format(_T("Isovalue: %.1f"), (range[0] + range[1]) / 2.0);
	SetDlgItemText(IDC_STATIC_ISO_VALUE, strValue);
	// GetDlgItem(IDC_STATIC_ISO_VALUE)->SetWindowText(strValue);
	// std::cout<<"-----------" << (range[0] + range[1]) / 2.0 << std::endl;

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码
	m_fileList.InsertColumn(0, _T("文件名"), LVCFMT_LEFT, 200);
	m_fileList.InsertColumn(1, _T("尺寸"), LVCFMT_LEFT, 100);
	m_fileList.InsertColumn(2, _T("范围"), LVCFMT_LEFT, 150);
	m_fileList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	// 创建黑色背景刷
	// m_backBrush.CreateSolidBrush(RGB(0, 0, 0));

	// 创建新字体
	m_font.CreatePointFont(100, _T("Segoe UI"));  // 使用更现代字体

	// 应用新字体到所有控件
	//CWnd* pChild = GetWindow(GW_CHILD);
	while (pChild)
	{
		pChild->SetFont(&m_font);
		pChild = pChild->GetNextWindow();
	}

	// 美化文件列表
	m_fileList.SetBkColor(RGB(30, 30, 30));       // 深灰背景
	m_fileList.SetTextBkColor(RGB(30, 30, 30));   // 深灰背景
	m_fileList.SetTextColor(RGB(255, 255, 255));  // 白色文本


	// 美化按钮
	//m_btnOpen.SetFaceColor(RGB(70, 130, 180));    // 钢蓝色
	//m_btnOpen.SetTextColor(RGB(255, 255, 255));
	//m_btnOpen.RedrawWindow();

	//m_btnToggle.SetFaceColor(RGB(70, 130, 180));  // 钢蓝色
	//m_btnToggle.SetTextColor(RGB(255, 255, 255));
	//m_btnToggle.RedrawWindow();

	// 设置滑动条样式
	// m_sliderIso.SetChannelColor(RGB(80, 80, 80)); // 灰色通道
	// m_sliderIso.SetThumbColor(RGB(70, 130, 180)); // 蓝色滑块

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CMFCApplication1Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CMFCApplication1Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CMFCApplication1Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CMFCApplication1Dlg::OnNMCustomdrawSliderIso(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	*pResult = CDRF_DODEFAULT;

	if (pNMCD->dwDrawStage == CDDS_PREPAINT)
	{
		*pResult = CDRF_NOTIFYITEMDRAW; // 请求逐项绘制通知
	}
	else if (pNMCD->dwDrawStage == CDDS_ITEMPREPAINT)
	{
		// 绘制通道
		if (pNMCD->dwItemSpec == TBCD_CHANNEL)
		{
			CDC* pDC = CDC::FromHandle(pNMCD->hdc);
			CRect rc;
			m_sliderIso.GetChannelRect(&rc);

			// 填充通道
			CBrush brush(m_sliderChannelColor);
			pDC->FillRect(&rc, &brush);

			*pResult = CDRF_SKIPDEFAULT;
		}
		// 绘制滑块
		else if (pNMCD->dwItemSpec == TBCD_THUMB)
		{
			CDC* pDC = CDC::FromHandle(pNMCD->hdc);
			CRect rc;
			m_sliderIso.GetThumbRect(&rc);

			// 填充滑块
			CBrush brush(m_sliderThumbColor);
			pDC->FillRect(&rc, &brush);

			// 绘制滑块边框
			pDC->Draw3dRect(&rc, RGB(150, 150, 150), RGB(50, 50, 50));

			*pResult = CDRF_SKIPDEFAULT;
		}
	}
}


void CMFCApplication1Dlg::OnLvnItemchangedList1(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
}

void CMFCApplication1Dlg::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
}

void CMFCApplication1Dlg::OnBnClickedButton2()
{
	// TODO: 在此添加控件通知处理程序代码
}

void CMFCApplication1Dlg::OnBnClickedBtnToggle()
{
	//return;
	if(m_currentFileIndex !=-1)
		LoadFile(m_currentFileIndex);
	


	//static bool isVisible = true;
	//isVisible = !isVisible;

	//// 隐藏/显示文件列表和相关按钮
	//m_fileList.ShowWindow(isVisible ? SW_SHOW : SW_HIDE);
	//m_btnOpen.ShowWindow(isVisible ? SW_SHOW : SW_HIDE);

	//// 调整VTK视图大小
	//CRect rc;
	//GetDlgItem(vtk_view)->GetWindowRect(&rc);
	//ScreenToClient(&rc);

	//if (isVisible)
	//{
	//	// 显示文件列表时，缩小VTK视图
	//	GetDlgItem(vtk_view)->MoveWindow(rc.left, rc.top, rc.Width() - 250, rc.Height());
	//}
	//else
	//{
	//	// 隐藏文件列表时，扩大VTK视图
	//	GetDlgItem(vtk_view)->MoveWindow(rc.left, rc.top, rc.Width() + 250, rc.Height());
	//}

	//// 重绘
	//GetDlgItem(vtk_view)->Invalidate();
}

void CMFCApplication1Dlg::UpdateHistogram(const std::vector<int>& histogram)
{
	m_histogramView.SetData(histogram);
}

void CMFCApplication1Dlg::LayoutControls(int cx, int cy)
{
	// 定义边距
	const int margin = 10;

	// 获取控件指针
	CWnd* pHistogram = GetDlgItem(IDC_VTK_PREVIEW);
	CWnd* pSlider = GetDlgItem(IDC_SLIDER_ISO);
	CWnd* pFileList = GetDlgItem(IDC_FILE_LIST);
	CWnd* pVtkView = GetDlgItem(vtk_view);

	if (!pHistogram || !pSlider || !pFileList || !pVtkView)
		return;

	// 计算控件位置
	CRect rect;

	// 直方图控件（顶部）
	rect.SetRect(margin, margin, cx - margin, 200);
	pHistogram->MoveWindow(rect);

	// 滑动条（直方图下方）
	rect.SetRect(margin, rect.bottom + margin, cx - margin, rect.bottom + margin + 30);
	pSlider->MoveWindow(rect);

	// 文件列表（左侧）
	rect.SetRect(margin, rect.bottom + margin, cx / 3, cy - margin);
	pFileList->MoveWindow(rect);

	// VTK视图（右侧）
	rect.SetRect(cx / 3 + margin, rect.top, cx - margin, cy - margin);
	pVtkView->MoveWindow(rect);

	// 通知VTK视图大小变化
	if (m_VtkView.GetSafeHwnd()) {
		m_VtkView.OnSize(0, rect.Width(), rect.Height());
	}
}

void CMFCApplication1Dlg::OnSize(UINT nType, int cx, int cy)
{
	//return;
	//CDialogEx::OnSize(nType, cx, cy);

	//// 仅当窗口已初始化且不是最小化状态时
	//if (nType != SIZE_MINIMIZED && IsWindow(m_VtkView))
	//{
	//	// 重新布局控件
	//	LayoutControls(cx, cy);
	//}
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
	CWnd* pWnd;
	int id = 0;
	HWND  hwndChild = ::GetWindow(m_hWnd, GW_CHILD);
	if (!cx || !cy)
	{
		return;
	}
	else
	{
		while (hwndChild)
		{
			id = ::GetDlgCtrlID(hwndChild);//获得控件的ID
			pWnd = GetDlgItem(id); //获取ID为woc的空间的句柄			
			if (pWnd)
			{
				CRect rect;
				//获取当前控件大小
				pWnd->GetWindowRect(&rect);
				//将控件大小转换为在对话框中的区域坐标
				ScreenToClient(&rect);
				key = tar.find(id);
				end = tar.end();
				if (key == end)
				{
					vector<double> scale;
					scale.push_back((double)rect.left / m_rect.Width());//注意类型转换，不然保存成long型就直接为0了
					scale.push_back((double)rect.right / m_rect.Width());
					scale.push_back((double)rect.top / m_rect.Height());
					scale.push_back((double)rect.bottom / m_rect.Height());
					tar[id] = scale;
				}

				rect.left = tar[id][0] * cx;
				rect.right = tar[id][1] * cx;
				rect.top = tar[id][2] * cy;
				rect.bottom = tar[id][3] * cy;
				//设置控件大小
				pWnd->MoveWindow(rect);
			}
			hwndChild = ::GetWindow(hwndChild, GW_HWNDNEXT);
		}
		//将变化后的对话框大小设为旧大小
		GetClientRect(&m_rect);
	}
}

void CMFCApplication1Dlg::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
	// 设置最小窗口大小
	lpMMI->ptMinTrackSize.x = 800;  // 最小宽度
	lpMMI->ptMinTrackSize.y = 600;  // 最小高度

	CDialogEx::OnGetMinMaxInfo(lpMMI);
}

HBRUSH CMFCApplication1Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// 设置对话框背景为黑色
	if (nCtlColor == CTLCOLOR_DLG)
	{
		return m_backBrush;
	}

	// 设置静态文本为白色
	if (nCtlColor == CTLCOLOR_STATIC)
	{
		pDC->SetTextColor(RGB(255, 255, 255));  // 白色文本
		pDC->SetBkMode(TRANSPARENT);             // 透明背景
		return m_backBrush;
	}

	// 设置按钮样式
	if (nCtlColor == CTLCOLOR_BTN)
	{
		pDC->SetTextColor(RGB(255, 255, 255));  // 白色文本
		pDC->SetBkColor(RGB(45, 45, 45));       // 深灰色背景
		return (HBRUSH)GetStockObject(BLACK_BRUSH);
	}

	// 设置列表控件样式
	if (pWnd->GetDlgCtrlID() == IDC_FILE_LIST)
	{
		pDC->SetTextColor(RGB(255, 255, 255));  // 白色文本
		pDC->SetBkColor(RGB(30, 30, 30));       // 深灰背景

		// 自定义列表控件背景
		static CBrush listBrush(RGB(30, 30, 30));
		return listBrush;
	}

	return hbr;
}

void CColorButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rect = lpDrawItemStruct->rcItem;
	UINT state = lpDrawItemStruct->itemState;

	// 绘制按钮背景
	CBrush brush(m_faceColor);
	pDC->FillRect(&rect, &brush);

	// 绘制边框
	if (state & ODS_SELECTED)
	{
		// 按下状态
		pDC->Draw3dRect(rect, RGB(50, 50, 50), RGB(150, 150, 150));
	}
	else if (state & ODS_FOCUS)
	{
		// 焦点状态
		CPen pen(PS_SOLID, 2, RGB(100, 180, 255));
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->Rectangle(rect);
		pDC->SelectObject(pOldPen);
	}
	else
	{
		// 正常状态
		pDC->Draw3dRect(rect, RGB(150, 150, 150), RGB(50, 50, 50));
	}

	// 绘制文本
	CString strText;
	GetWindowText(strText);

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_textColor);

	CFont* pOldFont = pDC->SelectObject(GetFont());
	pDC->DrawText(strText, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	pDC->SelectObject(pOldFont);
}
