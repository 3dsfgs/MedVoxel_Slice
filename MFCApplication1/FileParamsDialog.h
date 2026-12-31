#pragma once
#include "afxdialogex.h"

// CFileParamsDialog 对话框
class CFileParamsDialog : public CDialogEx
{
    DECLARE_DYNAMIC(CFileParamsDialog)

public:
    CFileParamsDialog(CWnd* pParent = nullptr);   // 标准构造函数
    virtual ~CFileParamsDialog();

    // 对话框数据
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_FILE_PARAMS_DIALOG };
#endif

    int m_dimX;
    int m_dimY;
    int m_dimZ;
    CString m_dataType;
    CString m_filePath;

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedBtnBrowse();
    CComboBox m_cbDataType;
    CEdit m_editFilePath;
    CEdit m_editDimX;
    CEdit m_editDimY;
    CEdit m_editDimZ;
};
