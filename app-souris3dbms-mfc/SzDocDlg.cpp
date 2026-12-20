// SzDocDlg.cpp : implementation file
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif
#define SOURIS


#ifndef SZDOCDLG
	#include "SzDocDlg.h"
#endif
#define SZDOCDLG


#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSzDocDlg dialog


CSzDocDlg::CSzDocDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSzDocDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSzDocDlg)
	m_SizeDocH = 0;
	m_SizeDocL = 0;
	//}}AFX_DATA_INIT
}


void CSzDocDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSzDocDlg)
	DDX_Text(pDX, IDC_DLG_EDIT_m_SizeDocH, m_SizeDocH);
	DDV_MinMaxInt(pDX, m_SizeDocH, 100, 2000000000);
	DDX_Text(pDX, IDC_DLG_EDIT_m_SizeDocL, m_SizeDocL);
	DDV_MinMaxInt(pDX, m_SizeDocL, 100, 2000000000);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSzDocDlg, CDialog)
	//{{AFX_MSG_MAP(CSzDocDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSzDocDlg message handlers

void CSzDocDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

void CSzDocDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	CDialog::OnOK();
}
