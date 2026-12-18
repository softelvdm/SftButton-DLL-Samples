/****************************************************************************/
/* SftButton/DLL 3.0 - Button Control for C/C++                             */
/* Copyright (C) 2026  Softel vdm, Inc. All Rights Reserved.                */
/****************************************************************************/

class CMainDlg : public CDialog
{
public:
    CMainDlg(CWnd* pParent = NULL);

    enum { IDD = IDD_MAIN };

    CSftButton m_Button1;
    CSftButton m_Button2;
    CSftButton m_Button3;

    LPVOID m_pImg1;                     // GDI+ image for Button2 Picture1
    LPVOID m_pImg2;                     // GDI+ image for Button2 Picture2

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnButton1();
    afx_msg void OnButton2();
    afx_msg void OnButton3();
    afx_msg void OnButton3DropDown();
    afx_msg void OnUseThemes();
    afx_msg void OnDarkMode();
    afx_msg void OnDestroy();
    afx_msg void OnSettingChange(UINT uFlags, LPCTSTR lpszSection);

    DECLARE_MESSAGE_MAP()
};
