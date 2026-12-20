// TstBut.cpp : implementation file
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif

#ifndef TSTBUT
	#include "TstBut.h"
#endif


#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(TstBut, CButton)

/////////////////////////////////////////////////////////////////////////////
// TstBut

TstBut::TstBut()
{
}

TstBut::~TstBut()
{
}


BEGIN_MESSAGE_MAP(TstBut, CButton)
	//{{AFX_MSG_MAP(TstBut)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// TstBut message handlers

void TstBut::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your code to draw the specified item
	
}

void TstBut::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CButton::OnPaint() for painting messages
}
