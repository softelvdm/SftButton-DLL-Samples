/****************************************************************************/
/* SftButton/DLL 3.0 - Button Control for C/C++                             */
/* Copyright (C) 2026  Softel vdm, Inc. All Rights Reserved.                */
/****************************************************************************/

#include "stdafx.h"
#include "Simple.h"
#include "Maindlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

CMainDlg::CMainDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CMainDlg::IDD, pParent)
    , m_pImg1(NULL)
    , m_pImg2(NULL)
{
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_SFTBUTTON1, m_Button1);
    DDX_Control(pDX, IDC_SFTBUTTON2, m_Button2);
    DDX_Control(pDX, IDC_SFTBUTTON3, m_Button3);
}

BEGIN_MESSAGE_MAP(CMainDlg, CDialog)
    ON_BN_CLICKED(IDC_SFTBUTTON1, OnButton1)
    ON_BN_CLICKED(IDC_SFTBUTTON2, OnButton2)
    ON_BN_CLICKED(IDC_SFTBUTTON3, OnButton3)
    ON_CONTROL(SFTBUTTONN_DROPDOWNCLICK, IDC_SFTBUTTON3, OnButton3DropDown)
    ON_BN_CLICKED(IDC_USE_THEMES, OnUseThemes)
    ON_BN_CLICKED(IDC_DARK_MODE, OnDarkMode)
    ON_WM_DESTROY()
    ON_WM_SETTINGCHANGE()
END_MESSAGE_MAP()

BOOL CMainDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    // Set dialog icon
    HICON hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
    SetIcon(hIcon, TRUE);
    SetIcon(hIcon, FALSE);

    // Apply dark mode to dialog
    SftDarkMode_ApplyToDialog(m_hWnd);

    // Configure SftButton control 1
    {
        SFTBUTTON_CONTROL Ctl;
        Ctl.cbSize = sizeof(SFTBUTTON_CONTROL);
        m_Button1.GetControlInfo(&Ctl);
        Ctl.nDarkMode = SFTBUTTON_DARKMODE_AUTO;/* automatic dark mode support */
        m_Button1.SetControlInfo(&Ctl);
    }

    // Configure SftButton control 2
    {
        SFTBUTTON_CONTROL Ctl;
        Ctl.cbSize = sizeof(SFTBUTTON_CONTROL);
        m_Button2.GetControlInfo(&Ctl);
        Ctl.nDarkMode = SFTBUTTON_DARKMODE_AUTO;/* automatic dark mode support */
        Ctl.Text.align = SFT_PICALIGN_LEFT;/* text horizontal alignment */
        m_pImg1 = SftButton_LoadGDIPlusImageFromFile(_T("Res\\pic_world_48.png"));
        if (m_pImg1) Sft_SetPictureGDIPlusImage(&Ctl.Picture1, m_pImg1);
        Ctl.Picture1.align = SFT_PICALIGN_CENTER;
        Ctl.Picture1.valign = SFT_PICALIGN_VCENTER;
        m_pImg2 = SftButton_LoadGDIPlusImageFromFile(_T("Res\\pic_go_32.png"));
        if (m_pImg2) Sft_SetPictureGDIPlusImage(&Ctl.Picture2, m_pImg2);
        Ctl.Picture2.align = SFT_PICALIGN_LEFT;
        Ctl.Picture2.valign = SFT_PICALIGN_VCENTER;
        m_Button2.SetControlInfo(&Ctl);
    }

    // Configure SftButton control 3
    {
        SFTBUTTON_CONTROL Ctl;
        Ctl.cbSize = sizeof(SFTBUTTON_CONTROL);
        m_Button3.GetControlInfo(&Ctl);
        Ctl.fShowDropDown = TRUE;/* show drop-down arrow */
        Ctl.nDarkMode = SFTBUTTON_DARKMODE_AUTO;/* automatic dark mode support */
        m_Button3.SetControlInfo(&Ctl);
    }

    CheckDlgButton(IDC_USE_THEMES, BST_CHECKED);
    CheckDlgButton(IDC_DARK_MODE, SftDarkMode_IsActive() ? BST_CHECKED : BST_UNCHECKED);

    return TRUE;
}

void CMainDlg::OnButton1()
{
    AfxMessageBox(_T("Button 1 clicked!"));
}

void CMainDlg::OnButton2()
{
    AfxMessageBox(_T("Button 2 clicked!"));
}

void CMainDlg::OnButton3()
{
    AfxMessageBox(_T("Button 3 clicked!"));
}

void CMainDlg::OnButton3DropDown()
{
    AfxMessageBox(_T("Button 3 drop-down clicked!"));
}

void CMainDlg::OnUseThemes()
{
    int useThemes = (IsDlgButtonChecked(IDC_USE_THEMES) == BST_CHECKED)
                  ? SFTBUTTON_THEME_YES : SFTBUTTON_THEME_NO;
    CSftButton* btns[] = { &m_Button1, &m_Button2, &m_Button3 };
    for (int i = 0; i < (int)(sizeof(btns) / sizeof(btns[0])); ++i) {
        SFTBUTTON_CONTROL Ctl;
        Ctl.cbSize = sizeof(SFTBUTTON_CONTROL);
        btns[i]->GetControlInfo(&Ctl);
        Ctl.nUseThemes = useThemes;
        btns[i]->SetControlInfo(&Ctl);
    }
}

void CMainDlg::OnDarkMode()
{
    BOOL fDark = (IsDlgButtonChecked(IDC_DARK_MODE) == BST_CHECKED);
    int btnMode = fDark ? SFTBUTTON_DARKMODE_ON : SFTBUTTON_DARKMODE_OFF;
    m_Button1.SetDarkMode(btnMode);
    m_Button2.SetDarkMode(btnMode);
    m_Button3.SetDarkMode(btnMode);
    SftDarkMode_SetActive(fDark);
    SftDarkMode_ApplyToDialog(m_hWnd);
    InvalidateRect(NULL, TRUE);
}

void CMainDlg::OnDestroy()
{
    // Free GDI+ images now that the controls no longer reference them.
    if (m_pImg1) { SftButton_FreeGDIPlusImageLoadedFromFile(m_pImg1); m_pImg1 = NULL; }
    if (m_pImg2) { SftButton_FreeGDIPlusImageLoadedFromFile(m_pImg2); m_pImg2 = NULL; }
    CDialog::OnDestroy();
}

LRESULT CMainDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    // Route through SftDarkMode first so it can handle WM_CTLCOLOR*, WM_ERASEBKGND, etc.
    INT_PTR dmResult;
    if (SftDarkMode_HandleDialogMessage(m_hWnd, message, wParam, lParam, &dmResult))
        return dmResult;
    return CDialog::WindowProc(message, wParam, lParam);
}

void CMainDlg::OnSettingChange(UINT uFlags, LPCTSTR lpszSection)
{
    CDialog::OnSettingChange(uFlags, lpszSection);
    // Forward to the SftButton controls so they can update (AUTO mode)
    if (lpszSection && lstrcmpW((LPCWSTR)lpszSection, L"ImmersiveColorSet") == 0) {
        SftDarkMode_Init();
        SftDarkMode_ApplyToDialog(m_hWnd);
        m_Button1.SendMessage(WM_SETTINGCHANGE, uFlags, (LPARAM)lpszSection);
        m_Button2.SendMessage(WM_SETTINGCHANGE, uFlags, (LPARAM)lpszSection);
        m_Button3.SendMessage(WM_SETTINGCHANGE, uFlags, (LPARAM)lpszSection);
        InvalidateRect(NULL, TRUE);
    }
}
