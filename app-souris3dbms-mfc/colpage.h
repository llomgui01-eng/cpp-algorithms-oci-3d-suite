//{{NO_DEPENDENCIES}}
// Microsoft Developer Studio generated include file.
// Used by catalog2.rc
//
#define IDD_ABOUTBOX                    100
#define IDR_MAINFRAME                   128
#define IDR_CATALOTYPE                  129
#define IDD_COLUMNPAGE                  130
#define IDD_TABLEPAGE                   133
#define IDC_SYSTABLES                   1000
#define IDC_ALIAI                       1001
#define IDC_VIEWS                       1002
#define IDC_LENGTH                      1003
#define IDC_PRECISION                   1004
#define IDC_NULLABILITY                 1005
#define ID_VIEW_TABLES                  32771
#define ID_VIEW_COLUMNINFO              32772
#define ID_VIEW_TABLELEVEL              32773
#define ID_VIEW_SETTINGS                32774

// Next default values for new objects
//
#ifdef APSTUDIO_INVOKED
#ifndef APSTUDIO_READONLY_SYMBOLS
#define _APS_3D_CONTROLS                     1
#define _APS_NEXT_RESOURCE_VALUE        131
#define _APS_NEXT_COMMAND_VALUE         32775
#define _APS_NEXT_CONTROL_VALUE         1006
#define _APS_NEXT_SYMED_VALUE           101
#endif
#endif
// ColumnPage.h : header file
//
// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (C) 1992-1998 Microsoft Corporation
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

/////////////////////////////////////////////////////////////////////////////
// CColumnPage dialog

class CColumnPage : public CPropertyPage
{
	DECLARE_DYNCREATE(CColumnPage)

// Construction
public:
	CColumnPage();
	~CColumnPage();

// Dialog Data
	//{{AFX_DATA(CColumnPage)
	enum { IDD = IDD_COLUMNPAGE };
	BOOL    m_bLength;
	BOOL    m_bNullability;
	BOOL    m_bPrecision;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CColumnPage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CColumnPage)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
