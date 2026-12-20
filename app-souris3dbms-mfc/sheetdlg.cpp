// AllControlsSheet.cpp : implementation file
//

#include "stdafx.h"

#ifndef SHEETDLG
	#include "sheetdlg.h"
#endif
#define SHEETDLG

#ifndef SHEET1
	#include "sheet1.h"
#endif
#define SHEET1

#ifndef SHEET2
	#include "sheet2.h"
#endif
#define SHEET2


#ifndef SOURISVIEW
	#include "sourisview.h"
#endif
#define SOURISVIEW



#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPsheets
/////////////////////////////////////////////////////////////////////////////
//IMPLEMENT_DYNAMIC(CPsheets, CPropertySheet)
IMPLEMENT_DYNCREATE(CPsheets, CPropertySheet)

/////////////////////////////////////////////////////////////////////////////
// Constructeur:
/////////////////////////////////////////////////////////////////////////////
CPsheets::CPsheets(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
	m_sheet1	=	new CSheet1(this);
	m_sheet2	=	new CSheet2(this);
	AddControlPages();
	pSview	=	(CSourisView *)pParentWnd;

	// TODO :: Add the pages for the rest of the controls here.
}

/////////////////////////////////////////////////////////////////////////////
// Constructeur:
// Remarque: pour pouvoir remonter les infos saisies depuis les pages
// vers la feuille, puis vers la vue, on crée dynamiquement les pages en
// les faisant pointer sur la feuille "mère".
// Ainsi, on possède une référence des pages vers la feuille.
// De plus, la feuille elle, possède une référence vers la vue CSourisView, qui
// permettra de remonter les saisies encore d'un cran.
/////////////////////////////////////////////////////////////////////////////
CPsheets::CPsheets(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	m_sheet1	=	new CSheet1(this);
	m_sheet2	=	new CSheet2(this);
	AddControlPages();
	pSview	=	(CSourisView *)pParentWnd;
}
/////////////////////////////////////////////////////////////////////////////
// Destruction: on libère les pages.
/////////////////////////////////////////////////////////////////////////////
CPsheets::~CPsheets()
{
	if (m_sheet1) delete m_sheet1;
	if (m_sheet2) delete m_sheet2;
}
/////////////////////////////////////////////////////////////////////////////
// Ajout des pages à la feuille.
/////////////////////////////////////////////////////////////////////////////
void CPsheets::AddControlPages()
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_psh.dwFlags |= PSP_USEHICON;
	m_psh.hIcon = m_hIcon;

	AddPage(m_sheet1);
	AddPage(m_sheet2);
}

BEGIN_MESSAGE_MAP(CPsheets, CPropertySheet)
	//{{AFX_MSG_MAP(CPsheets)
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPsheets message handlers
/////////////////////////////////////////////////////////////////////////////
BOOL CPsheets::OnInitDialog()
{
	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);
	return CPropertySheet::OnInitDialog();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CPsheets::EndDialog( int nEndID )
{
	/// ?????
	CPropertySheet::EndDialog(nEndID);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
HCURSOR CPsheets::OnQueryDragIcon() 
{
	return (HCURSOR) m_hIcon;
}
