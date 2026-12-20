// sheet2.cpp : implementation file
//

#include "stdafx.h"

#ifndef SHEET2
	#include "sheet2.h"
#endif
#define SHEET2

#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSheet2 property page

IMPLEMENT_DYNCREATE(CSheet2, CPropertyPage)

CSheet2::CSheet2(CPsheets *ps) : CPropertyPage(CSheet2::IDD)
{
	pSheet	=	ps;
	//{{AFX_DATA_INIT(CSheet2)
	m_epaiss = 0;
	//}}AFX_DATA_INIT
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CSheet2::~CSheet2()
{
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSheet2)
	DDX_Text(pDX, IDC_EDIT1, m_epaiss);
	DDV_MinMaxLong(pDX, m_epaiss, 0, 200);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSheet2, CPropertyPage)
	//{{AFX_MSG_MAP(CSheet2)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSheet2 message handlers
// FEUILLE des caractéristiques pour l'édition des POLYLIGNES
/////////////////////////////////////////////////////////////////////////////
void CSheet2::OnOK() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CPropertyPage::OnOK();
}
