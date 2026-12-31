#include "pch.h"
#include "FileParamsDialog.h"
#include "afxdialogex.h"
#include "resource.h"

// CFileParamsDialog 对话框
IMPLEMENT_DYNAMIC(CFileParamsDialog, CDialogEx)

CFileParamsDialog::CFileParamsDialog(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_FILE_PARAMS_DIALOG, pParent)
    , m_dimX(256)
    , m_dimY(256)
    , m_dimZ(256)
    , m_dataType(_T("uint8"))
    , m_filePath(_T(""))
{
}

CFileParamsDialog::~CFileParamsDialog()
{
}

void CFileParamsDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_DATATYPE, m_cbDataType);
    DDX_Control(pDX, IDC_EDIT_FILEPATH, m_editFilePath);
    DDX_Control(pDX, IDC_EDIT_DIMX, m_editDimX);
    DDX_Control(pDX, IDC_EDIT_DIMY, m_editDimY);
    DDX_Control(pDX, IDC_EDIT_DIMZ, m_editDimZ);
    DDX_CBString(pDX, IDC_COMBO_DATATYPE, m_dataType);
    DDX_Text(pDX, IDC_EDIT_DIMX, m_dimX);
    DDX_Text(pDX, IDC_EDIT_DIMY, m_dimY);
    DDX_Text(pDX, IDC_EDIT_DIMZ, m_dimZ);
    DDX_Text(pDX, IDC_EDIT_FILEPATH, m_filePath);
}

BEGIN_MESSAGE_MAP(CFileParamsDialog, CDialogEx)
    ON_BN_CLICKED(IDC_BTN_BROWSE, &CFileParamsDialog::OnBnClickedBtnBrowse)
END_MESSAGE_MAP()

BOOL CFileParamsDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 初始化数据类型组合框
    m_cbDataType.AddString(_T("uint8"));
    m_cbDataType.AddString(_T("uint16"));
    m_cbDataType.AddString(_T("uint32"));
    m_cbDataType.AddString(_T("float"));
    m_cbDataType.SetCurSel(0); // 默认选择uint8

    // 设置默认值
    m_editFilePath.SetWindowText(m_filePath);
    SetDlgItemInt(IDC_EDIT_DIMX, m_dimX);
    SetDlgItemInt(IDC_EDIT_DIMY, m_dimY);
    SetDlgItemInt(IDC_EDIT_DIMZ, m_dimZ);

    return TRUE;
}

void CFileParamsDialog::OnBnClickedBtnBrowse()
{
    CFileDialog dlg(TRUE, _T("raw"), NULL,
        OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST,
        _T("RAW Files (*.raw)|*.raw|All Files (*.*)|*.*||"), this);

    if (dlg.DoModal() == IDOK) 
    {
        m_filePath = dlg.GetPathName();
        m_editFilePath.SetWindowText(m_filePath);

        // 步骤1：查找关键分隔符位置
        int lastUnderscore = m_filePath.ReverseFind('_');
        int dotPos = m_filePath.ReverseFind('.');

        // 步骤2：提取数据类型和尺寸字符串
        CString dataTypeStr, dimStr;
        if (lastUnderscore != -1 && dotPos != -1 && dotPos > lastUnderscore) {
            // 提取数据类型部分 (例如 "ushort")
            int typeStart = m_filePath.Find('_') + 1;
            dataTypeStr = m_filePath.Mid(typeStart, lastUnderscore - typeStart);

            // 提取尺寸部分 (例如 "512x256x128")
            dimStr = m_filePath.Mid(lastUnderscore + 1, dotPos - lastUnderscore - 1);
        }

        // 步骤3：解析三维尺寸
        int dimX = 0, dimY = 0, dimZ = 0;
        int firstX = dimStr.Find('x');
        int lastX = dimStr.ReverseFind('x');

        if (firstX != -1 && lastX != -1 && lastX > firstX) 
        {
            m_dimX = _ttoi(dimStr.Mid(0, firstX));
            m_dimY = _ttoi(dimStr.Mid(firstX + 1, lastX - firstX - 1));
            m_dimZ = _ttoi(dimStr.Mid(lastX + 1));
            //    // 更新编辑框
            SetDlgItemInt(IDC_EDIT_DIMX, m_dimX);
            SetDlgItemInt(IDC_EDIT_DIMY, m_dimY);
            SetDlgItemInt(IDC_EDIT_DIMZ, m_dimZ);
        }
    }
}
