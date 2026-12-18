/****************************************************************************/
/* SftButton/DLL 3.0 - Button Control for C/C++                             */
/* Copyright (C) 2026  Softel vdm, Inc. All Rights Reserved.                */
/****************************************************************************/

#ifndef __AFXWIN_H__
    #error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

class CSimpleApp : public CWinApp
{
public:
    CSimpleApp();

    virtual BOOL InitInstance();
    virtual int  ExitInstance();

    DECLARE_MESSAGE_MAP()
};
