/****************************************************************************/
/* SftButton/DLL 3.0 - Button Control for C/C++                             */
/* Copyright (C) 2026  Softel vdm, Inc. All Rights Reserved.                */
/****************************************************************************/
/* SftButton/DLL 3.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftButton-DLL-3.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftButton-DLL-3.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "Simple.h"
#include "Maindlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(CSimpleApp, CWinApp)
END_MESSAGE_MAP()

CSimpleApp::CSimpleApp()
{
}

CSimpleApp NEAR theApp;

BOOL CSimpleApp::InitInstance()
{
    SftDarkMode_Init();                  // Dark mode support
    CSftButton::RegisterApp();           // Register with SftButton/DLL

    CMainDlg dlg;
    m_pMainWnd = &dlg;
    dlg.DoModal();

    return FALSE;
}

int CSimpleApp::ExitInstance()
{
    CSftButton::UnregisterApp();         // Unregister from SftButton/DLL
    return CWinApp::ExitInstance();
}
