// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif
#define SOURIS

#ifndef MAINFRM
	#include "MainFrm.h"
#endif
#define MAINFRM

#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};


/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction
/////////////////////////////////////////////////////////////////////////////
CMainFrame::CMainFrame()
{
	m_nPaletteCol = 3;
	// TODO: add member initialization code here
	
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CMainFrame::~CMainFrame()
{
}
/////////////////////////////////////////////////////////////////////////////
// Fonction de création etd'initialisation des Barres de contrôles de
// l'application.
// On peut spécifier les paramètres suivants:
// - pos: position initiale de la ToolBar si non "Docked"
// - nl,nc : nmbre delignes, colonnes de la ToolBar si non "Dockée"
// - id: identificateur de la ressource.
// - isdock: VRAI ou FAUX selon que l'on veut que la ToolBar soit initialement
//   "Dockée" ou non.
// - visible: VRAI ou FAUX selon que l'on veut que la barre soit active au démarrage.
// Retour: 0 si ok.
/////////////////////////////////////////////////////////////////////////////
int CMainFrame::BarCreate(
			CToolBar* bar, CPoint pos, short nl, short nc,
			UINT id, BOOL isdock, BOOL visible)
{

	if (!bar->Create(this) || !bar->LoadToolBar(id)){
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}
	bar->SetBarStyle(bar->GetBarStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);
	// Permettre le "Docking" de cette toolbar
	bar->EnableDocking(CBRS_ALIGN_ANY);
	CDC*	pDC	=	GetDC();
	pos	=	pDC->GetViewportOrg();
	CPoint p2	=	pDC->GetWindowOrg();
	ClientToScreen(&p2);

	//CClientDC	pDC2(this);
	CWindowDC	pDC2(this);
	//GetDC GetWindowDC CClientDC
	CPoint p3	=	pDC2.GetWindowOrg();
	CPoint p4	=	pDC2.GetViewportOrg();
	pDC2.LPtoDP(&p3);
	pDC2.LPtoDP(&p4);

	// Normalement d'après la doc on devrait faire un CWND::ReleaseDC()

	CRect r = CRect(pos.x,pos.y, pos.x+150,pos.y+100);
	if (isdock){
		DockControlBar(bar,AFX_IDW_DOCKBAR_TOP, r);
	}else{
		bar->EnableDocking(0);
		int nLength=63;
		DWORD dwMode=LM_LENGTHY /* LM_HORZ*/;
		CSize toto = bar->CalcDynamicLayout(nLength, dwMode );
		//bar->SetHeight(toto.cy);
		bar->SetButtonStyle(0, bar->GetButtonStyle(0) | TBBS_WRAPPED);
		bar->Invalidate();
		RecalcLayout();
		FloatControlBar(bar, CPoint(p2.x-50,p2.y));
		//virtual CSize CalcFixedLayout( BOOL bStretch, BOOL bHorz );
	}
	ShowControlBar(bar, visible, FALSE);
	return 0;	// ok
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	// Appel à la fonction de la classe de base
	if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1) return -1;

	// Rendre "DockAble" la main frame window  pour les barre de contrôle
	EnableDocking(CBRS_ALIGN_ANY);
	// "ToolBar" principale de la MainFrame Window avec les outils classiques
	// tels que couper, copier/coller...
	if (BarCreate(&m_wndToolBar, CPoint(0,0), 0, 0, IDR_MAINFRAME, TRUE, TRUE)) return  -1;
	// Activation de la DRAW TOOLBAR
	if (BarCreate(&m_wndDrawBar, CPoint(0,0), 0, 0, IDR_DRAW_TOOLBAR, TRUE, FALSE)) return  -1;;
	// Activation de la SELECT TOOLBAR
	if (BarCreate(&m_wndSelectBar, CPoint(0,0), 0, 0, IDR_SELECT_TOOLBAR, FALSE, TRUE)) return  -1;;
	// Activation de la VIEW TOOLBAR
	if (BarCreate(&m_wndViewBar, CPoint(0,0), 0, 0, IDR_VIEW_TOOLBAR, TRUE, FALSE)) return  -1;;

	// "StatusBar" de la MainFrame Window
	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,sizeof(indicators)/sizeof(UINT))){
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	return 0;	// ok
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	if (!CMDIFrameWnd::PreCreateWindow(cs)) return FALSE;

	// Rajouté par moiu pour opti mouve bitmaps:
	cs.lpszClass = AfxRegisterWndClass(CS_BYTEALIGNCLIENT | CS_BYTEALIGNWINDOW);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers
