/////////////////////////////////////////////////////////////////////////////
// sourisView.h : interface of the CSourisView class
//
/////////////////////////////////////////////////////////////////////////////
#ifndef IGRAPH
	#include	"igraph.h"
	#define		IGRAPH
#endif

#ifndef DLGGETALVKEY
	#include	"DlgGetAVLKey.h"
	#define		DLGGETALVKEY
#endif


#define SOURISVIEW


class CSourisDoc;
/////////////////////////////////////////////////////////////////////////////
class CSourisView : public CScrollView
{
protected: // create from serialization only
	CSourisView();
	DECLARE_DYNCREATE(CSourisView)

	// Attributes
	public:

	TMouse	Mickey;			// Objet Souris de la fenêtre
	CFont	*DefFont;		// Objet "Fonte par défaut"
	CFont	*pOldFont;		// Fonte initale à restituer


	UINT	selop;	// Controle commande
	UINT	ipalette;
	UINT	idrawpalette;
	UINT	iviewpalette;

	UINT	ipaletteSel;
	short	FlgsSel[4];

	// Objet de visualisation du document
	TDocCoo	*DocSysCo;
	// Liste des états de visualisation composée de différents TDocCoo
	TList	*VisuLst;

	// Operations
	public:

	// Récupération du Document MFC
	CSourisDoc* GetDocument();
	// Récupération de la FONTE courante
	CFont *GetFont();
	// Initialisation de la police par défaut:
	short InitPolice();
	// Récupération de l' "Objet de visualisation du document"
	TDocCoo* GetDocSysCo();
	void DrawDragg(CPoint point);
	void ScannActions();

	void XXLButtonDown(UINT nFlags, CPoint point);

	virtual void OnInitialUpdate( );
	void	VisuInit();
	void	Repaire(CDC* pDC);
	void	Cadre(CDC* pDC);
	void	DrawData(CDC* pDC);
	void	UnDrawMouse(CPoint& point);
	short	OnDrawMouse( );

	// Fonctions d'acquisition des paramêtres de la commande en cours
	short	OnGetZoomDown(CPoint point);
	short	OnGetZoomUp(CPoint point);
	short	OnGetZoomDrag(CPoint point);
	short	OnDrawCircle(CPoint point);

	short	OnZoomDoc(CPoint& p1, CPoint& p2, CPoint& p3, CPoint& p4);
	

// SURCHARGE:


	// La fonction virtuelle OnUpdate est normalement appelée lorsque
	// une partie du dessin est modifiée "en direct" sur la fenêtre
	// par exemple si on trace un trait à la souris en INTERACTIF.
	// Dans ce cas, la classe DOCUMENT dérivée, appelle explicitement la fonction
	// void UpdateAllViews( CView* pSender, LPARAM lHint = 0L, CObject* pHint = NULL );
	// après avoir positionné le flag de modification du document par
	// void SetModifiedFlag( BOOL bModified = TRUE );
	// Donc c'est au programmeur d'initier cette séquence. Par contre le OnUpdate de chaque
	// fenêtre, hormis celle (pSender) qui est déjà à jour car celle où l'utilisateur a dejà
	// effectué la modification manuelle (tracé).
	// Si la modif n'est pas interactive mais provoquée pour toutes les fenêtres, alors,
	//pSender vaut NULL et toutes les fenêtres, vues sur les données du document seront
	// mises à jour.
	// La fonction par défaut invalide la fenêtre en entier.
	virtual void OnUpdate( CView* pSender, LPARAM lHint, CObject* pHint );

	// Exemple: un panneau de dialoguer déclenche le début du tracé d'un trait dans
	// la fenêtre active, une des vues sur les données du document.
	void	UneModifInterActive(void);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSourisView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

	CPoint	GetPageOrig(CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CSourisView();

	// OVERRIDE de la fonction de préparation du device contex selon qu'on imprimme ou non
	virtual void OnPrepareDC( CDC* pDC, CPrintInfo* pInfo = NULL );


#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CSourisView)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMENUTESTMODIFmSizeDoc();
	afx_msg void OnUpdateMENUTESTMODIFmSizeDoc(CCmdUI* pCmdUI);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnViewSelectToolbar();
	afx_msg void OnUpdateViewSelectToolbar(CCmdUI* pCmdUI);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnDestroy();
	//}}AFX_MSG

	afx_msg void OnModDraw(UINT nID);
	afx_msg void OnUpdateModDraw(CCmdUI* pCmdUI);

	afx_msg void OnUpdateDrawToolBar(CCmdUI* pCmdUI);
	afx_msg void OnDrawToolBar(UINT nID);

	afx_msg void OnUpdateViewToolBar(CCmdUI* pCmdUI);
	afx_msg void OnViewToolBar(UINT nID);

	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in sourisView.cpp
inline CSourisDoc* CSourisView::GetDocument()
   { return (CSourisDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
