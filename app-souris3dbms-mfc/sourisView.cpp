// sourisView.cpp : implementation of the CSourisView class
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif

#ifndef SOURISDOC
	#include "sourisdoc.h"
#endif

#ifndef SOURISVIEW
	#include "sourisview.h"
#endif

#ifndef SZDOCDLG
	#include "SzDocDlg.h"
#endif

#ifndef MAINFRM
	#include "mainfrm.h"
#endif

#include <math.h>


#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif


int fldeb1=0, flfin1=0, fldeb2=0, flfin2=0;
CPoint	f1stpt, s2ndpt, p1, p2, p3, p4;
CRect	*ReLast=NULL, *Re=NULL;
short flag_resize=0;
short flag_mouse	=	TRUE;


/////////////////////////////////////////////////////////////////////////////
// CSourisView

IMPLEMENT_DYNCREATE(CSourisView, CScrollView)

BEGIN_MESSAGE_MAP(CSourisView, CScrollView)
	//{{AFX_MSG_MAP(CSourisView)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_COMMAND(ID_MENU_TEST_MODIF_m_SizeDoc, OnMENUTESTMODIFmSizeDoc)
	ON_UPDATE_COMMAND_UI(ID_MENU_TEST_MODIF_m_SizeDoc, OnUpdateMENUTESTMODIFmSizeDoc)
	ON_WM_SETCURSOR()
	ON_WM_SIZE()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
	ON_COMMAND(ID_VIEW_SELECT_TOOLBAR, OnViewSelectToolbar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_SELECT_TOOLBAR, OnUpdateViewSelectToolbar)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_KEYUP()
	ON_WM_KEYDOWN()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP


	// Gestion des bouttons de la barre de Selection des barres (3 bouttons)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MOD_COMMAND, ID_MOD_EDITVIEW, OnUpdateModDraw)
	ON_COMMAND_RANGE(ID_MOD_COMMAND, ID_MOD_EDITVIEW, OnModDraw)

	// Gestion des bouttons de la barre de dessin (14 bouttons)
	ON_UPDATE_COMMAND_UI_RANGE(IDB_DRAW_POLYLINE, IDB_DRAW_CHANGEMODE, OnUpdateDrawToolBar)
	ON_COMMAND_RANGE(IDB_DRAW_POLYLINE, IDB_DRAW_CHANGEMODE, OnDrawToolBar)

	// Gestion des bouttons de de selectipon des vues (14 bouttons)
	ON_UPDATE_COMMAND_UI_RANGE(IDB_VIEW_ZOOM_WinToWin, IDB_VIEW_CURSOR, OnUpdateViewToolBar)
	ON_COMMAND_RANGE(IDB_VIEW_ZOOM_WinToWin, IDB_VIEW_CURSOR, OnViewToolBar)

	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CScrollView::OnFilePrintPreview)
END_MESSAGE_MAP()



// Tableau de contrôle des commandes de saisies graphiques:
// On accède par le n° de bouton dans la BARRE à l'ID, lequel
// servira d'indicateur de saisie en cours dans tout le programme.
// Ainsi, si l'on recherche dans le texte un ID, on trouvera
// facilement ou est définie la gestion de la commande
#define		NONE	0		// pas de commande en cours
UINT SAISIE[NB_SAISIES]={
	IDB_DRAW_POLYLINE,
	IDB_DRAW_POLY_SURF,
	IDB_DRAW_LINE,
	IDB_DRAW_ELLIPSE,
	IDB_DRAW_ELLIPSE_SURF,
	IDB_DRAW_ARC,
	IDB_DRAW_RECTANGLE,
	IDB_DRAW_RECT_SURF,
	IDB_DRAW_TEXT,
	IDB_COLOR_SURF,
	IDB_DRAW_RESIZE,
	IDB_DRAW_SCALE,
	IDB_DRAW_ROTATE,
	IDB_DRAW_MOVE,
	IDB_DRAW_GRID,
	IDB_DRAW_DELETE,
	IDB_DRAW_CHANGEMODE
};

// Test de la nouvelle gestion des commandes: on crée des pointeurs
// sur la classe TSaisie qui serviront à la saisie des infos des commandes
// A FAIRE: mettre cette variable (et les autres comme membres de la classe
// de fenêtre.
static unsigned long WEvnt = 0;

// Tableau des commandes de vues:
UINT CMDVIEW[NB_CMDVIEW]={
	IDB_VIEW_ZOOM_WinToWin,
	IDB_VIEW_ZOOM_WINDOW,
	IDB_VIEW_ZOOM_PREC,
	IDB_VIEW_ZOOMPLUS,
	IDB_VIEW_ZOOMMOINS,
	IDB_VIEW_PANO,
	IDB_VIEW_EDIT_SCU,
	IDB_VIEW_EDIT_CURFONT,
	IDB_VIEW_OEIL,
	IDB_VIEW_CURSOR
};

/////////////////////////////////////////////////////////////////////////////
// Scanne toutes les commandes à la recherche de celle active et regarde
// si celle-ci évolue en fonction des évènements.
// Par la suite on pourra garder trace de la commande active, afin de ne pas
// scanner tout le tableau, mais d'y accéder directement.
// Tout dépend de si on veut pouvoir ou non laisser la possibilité de mener
// plusieurs commandes en parallèle (du momment que les évènements les gérant
// ne se téléscope pas!!)
/////////////////////////////////////////////////////////////////////////////
void CSourisView:: ScannActions()
{
	CSourisDoc	*pDoc	=	GetDocument();
	TList		*CtrlC	=	pDoc->CtrlC;
	TList		*CtrlV	=	pDoc->CtrlV;
	// Provoque l'exécution de tous les contenus TCmd de la liste des commandes
	// de saisie
	CtrlC->Execute(&WEvnt);
	// Provoque l'exécution de chaque objet commande de la liste des commandes
	// de visualisation:
	CtrlV->Execute(&WEvnt);
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSourisView :: VisuInit()
{
	// Initialisation de la taille par défaut du document:
	DocSysCo->SetDocSize(CSize(1000, 500));
	// Initialisation de l'origine par défaut du document:
	DocSysCo->SetDocOrig(CPoint(-500, 250));
	// Fixer l'origine du système de coordonnées de la caméra
	DocSysCo->GetCamera( )->SetOrig(TVect(0.0, 0.0, -1000.0));
	DocSysCo->GetCamera( )->RotXSys(TReel(0.0));
	DocSysCo->GetCamera( )->RotYSys(TReel(0.0));
	DocSysCo->GetCamera( )->RotZSys(TReel(0.0));
	// On va essayer de lier la taille de la caméra et la taille du document:
	DocSysCo->GetCamera()->ReSize(200.0, 500.0, 250.0);
	// DocSysCo->GetCamera( )->SetOrig(TVect(100.0, 300.0, 200.0));
	DocSysCo->SetScroll(CPoint(0,0));
	// Initialisation de la police par défaut associé à la vue:
	InitPolice();
	return;
}

/////////////////////////////////////////////////////////////////////////////
// Fonction d'initialisation première: appellée une fois après le constructeur
/////////////////////////////////////////////////////////////////////////////
void CSourisView:: OnInitialUpdate()
{
	// Appeler la fonction d'initialisation du repaire pour la fenêtre
	// en cours de création/initialisation, ainsi que les diverses
	// initialisations (entre autre la création d'un police par défaut)
	// de départ...
	VisuInit();
	// Initialisation de la taille de la zone "défilable"
	SetScrollSizes(MM_LOMETRIC,	DocSysCo->GetDocSize());
	// Initialisation de la position initiale de la souris:
	Mickey.SetMouse(CPoint(0, 0));
	// Couleur du fond pour la souris
	Mickey.SetBkS(RGB(0, 255, 255));
	// Couleur de texte de la position logique de la souris dans le rectangle
	Mickey.SetFoT(RGB(0, 0, 55));
	// Couleur de fond du texte de position logique de souris dans rectangle
	Mickey.SetBkT(RGB(255, 255, 0));
	// Appel à la version d'origine de la fonction qui par défaut va appeler
	// la méthode OnUpdate de l'objet "CView dérivé".
	CScrollView::OnInitialUpdate();
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CFont *CSourisView:: GetFont()
{
	return DefFont;
}
/////////////////////////////////////////////////////////////////////////////
// CSourisView construction/destruction
/////////////////////////////////////////////////////////////////////////////
CSourisView::CSourisView()
{
	// TODO: add construction code here
	selop		=	NONE;
	idrawpalette=	0;
	iviewpalette=	0;
	ipaletteSel	=	0;
	memset(FlgsSel, 0, sizeof(FlgsSel));

	// Création de la liste des états de viusualisation
	VisuLst	=	new TList();
	// On crée un nouveau système de coordonnées document
	DocSysCo	=	new TDocCoo(MM_LOMETRIC);
	// Que l'on ajoute comme 1er état de visu:
	VisuLst->Append(DocSysCo,NULL);
	// La souris est associée à la vue
	Mickey.SetView(this);
	// Création de l'objet FONTE par défaut de la vue:
	DefFont	=	new CFont;
}
/////////////////////////////////////////////////////////////////////////////
// Fonction d'initialisation de la FONTE par défaut.
// Remarque: cette fonction ne peut pas être appellée dans le constructeur
// de la fenêtre car la fonction GetDC() qui renvoie le contexte Graphique
// ne fonctionne pas déjà. En effet, peut-être le CDC est-il initialisé
// plus tard dans la construction de la vue ce qui semble probable.
//
// Alors que si on appelle la présente fonction après l'appel à la méthode
// OnInitialUpdate(), la View est alors suffisament initialisée pour utiliser
// un contexte Graphique valide.
/////////////////////////////////////////////////////////////////////////////
short CSourisView :: InitPolice()
{
	CDC	*pDC = GetDC();
	// Récupération de la FONTE à sauvegarder: la sélection de SYSTEM_FONT
	// ne sert à rien d'autre que de récupérer la FONTE active
	pOldFont = (CFont*)pDC->SelectStockObject(SYSTEM_FONT);
	// Variables de travail correspondant dans l'ordre aux paramêtres
	// de la fonction CreateFont.
	int nHeight = 40, nWidth = 40;	// En unités logiques
	int nEscapement		= 0;		// pente globale en "0.1-degree units"
	int nOrientatio		= 0;		// pente du caractère "individuel"
	int nWeight			= FW_NORMAL;// "poids" (+ ou - GRAS) entier [0...1000]
	// Italique, sousligné, barré:
	BYTE bItalic = 0, bUnderline = 0, cStrikeOut = 0;
	//
	BYTE nCharSet = ANSI_CHARSET, nOutPrecision = OUT_DEFAULT_PRECIS;
	BYTE nClipPrecision = CLIP_DEFAULT_PRECIS;
	BYTE nQuality = DEFAULT_QUALITY, nPitchAndFamily = FF_ROMAN;
	LPCTSTR lpszFacename = "Roman";
	// Création de la FONTE "logique"
	if (DefFont->CreateFont(
		nHeight, nWidth, nEscapement, nOrientatio,
		nWeight, bItalic, bUnderline, cStrikeOut,
		nCharSet, nOutPrecision, nClipPrecision,
		nQuality, nPitchAndFamily, lpszFacename)){
		// Retour différent de zéro <=> OK
	}
	pDC->SelectObject(&DefFont);

	return 0;	// OK
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CSourisView::~CSourisView()
{
	delete(VisuLst);
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
BOOL CSourisView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CScrollView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSourisView :: OnPrepareDC( CDC* pDC, CPrintInfo* pInfo)
{
	// Appel à la fonction de la classe de base:
	CScrollView::OnPrepareDC(pDC, pInfo);
	CSourisDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// REM: la fonction SetWindowOrg doit être appellée à chaque fois
	// que l'on dessine. En effet, il n'y a pas de persistance dans la
	// structure de CClientDC de l'origine.
	if (!pDC->IsPrinting( )){
		// pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig()); $$$
		pDC->SetWindowOrg(DocSysCo->GetDocOrig());
	}else{
		//pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig());
		//pDC->SetWindowOrg(GetPageOrig(pInfo));
	}
}
/////////////////////////////////////////////////////////////////////////////
// Clacul de l'origine d'impression pour un n° de page donné
// On calcule ce point en fonction:
// - De la taille du document (exprimé en MM_LOMETRIC soit 1/10ième de millimètre
///  par unité
// - De la taille d'une Page moins les marges que l'on connait gràce à la taille
//   initiale contenue dans pInfo->m_rectDraw
// - Du n° de page, permettant de calculer l'offset (le déplacement) en fonction du n°
//   de page. Les n° sont calculés en lignes, puis colones de pages
/////////////////////////////////////////////////////////////////////////////
CPoint CSourisView :: GetPageOrig(CPrintInfo* pInfo)
{
	CPoint	point;
	CSourisDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	//pInfo->m_nCurPage
	
	return point;
}

/////////////////////////////////////////////////////////////////////////////
// CSourisView drawing
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnDraw(CDC* pDC)
{
/*		((CSourisDoc *)GetDocument())->m_tracker.Draw(pDC);
  $$$$ */


	// Affichage des données du document "non volatiles".
	// Les données plus volatiles comme la position de la souris, ou bien des
	// objets graphiques temporaires, ou encore en cours de dessin, sont dessinés
	// à la "volée", grace à la séquence d'instructions CCLientDC, OnPrepareDC,
	// DCtoLP ...

	// Affichage du repaire avec un trait épais:
	Repaire(pDC);
	// Dessin du cadre de la caméra
	Cadre(pDC);
	// Dessin des objets du document
	DrawData(pDC);
	// Affichage de la position de la souris:

//	DrawDragg(s2ndpt);
//	ReFreshMouse(pDC);


	//Mickey.BarreOut("ONDRAW{OnDrM(");
	OnDrawMouse();
	//Mickey.BarreOut(")}");

	return;
}

/////////////////////////////////////////////////////////////////////////////
void CSourisView::Repaire(CDC* pDC)
{
	// Affichage du repaire 2D document avec un trait épais:
	TVect	Po(0.0, 0.0);		// point origine
	TVect	Px(200.0, 0.0);		// Vecteur unitaire x
	TVect	Py(0.0, 200.0);		// Vecteur unitaire y
	// Vecteurs 2D de travail
	TVect	v1(0.0,0.0), v2(0.0,0.0);

	// Crayon du repaire
	COLORREF cr = RGB(255, 0, 0);
	CPen	CrayonR(PS_SOLID, 6, cr);	// Rouge
    CPen*	oldcrayon	=	pDC->SelectObject(&CrayonR);
	//  Passage dans la base du système de coordonnées document:
	// Dessin du repaire
	DocSysCo->FromCoor(v1, Po);
	pDC->MoveTo(DocSysCo->GetPoint(v1));
	DocSysCo->FromCoor(v2, Px);
	pDC->LineTo(DocSysCo->GetPoint(v2));
	pDC->MoveTo(DocSysCo->GetPoint(v1));
	DocSysCo->FromCoor(v2, Py);
	pDC->LineTo(DocSysCo->GetPoint(v2));

	// Restitution du crayon initial
	pDC->SelectObject(oldcrayon);
	return;
}
/////////////////////////////////////////////////////////////////////////////
void CSourisView::Cadre(CDC* pDC)
{
	// Crayon du repaire
	COLORREF cr = RGB(255, 255, 0);
	CPen	CrayonR(PS_SOLID, 15, cr);
    CPen*	oldcrayon	=	pDC->SelectObject(&CrayonR);
	//  Passage dans la base du système de coordonnées document:
	TCameraP*	cam	= (TCameraP *)DocSysCo->CamDoc;	
	TVect p1(-cam->largeur,cam->hauteur);
	TVect p2(cam->largeur,cam->hauteur);
	TVect p3(cam->largeur,-cam->hauteur);
	TVect p4(-cam->largeur,-cam->hauteur);

	// Vecteurs 2D de travail
	TVect	v1(0.0,0.0);
	
	// Dessin du cadre
	DocSysCo->FromCoor(v1, p1);
	pDC->MoveTo(DocSysCo->GetPoint(v1));
	DocSysCo->FromCoor(v1, p2);
	pDC->LineTo(DocSysCo->GetPoint(v1));
	DocSysCo->FromCoor(v1, p3);
	pDC->LineTo(DocSysCo->GetPoint(v1));
	DocSysCo->FromCoor(v1, p4);
	pDC->LineTo(DocSysCo->GetPoint(v1));
	DocSysCo->FromCoor(v1, p1);
	pDC->LineTo(DocSysCo->GetPoint(v1));

	// Restitution du crayon initial
	pDC->SelectObject(oldcrayon);
	return;
}
/////////////////////////////////////////////////////////////////////////////
void CSourisView::DrawData(CDC* pDC)
{
	// Crayon des objets 3D
	COLORREF cr = RGB(35, 36, 187);
	CPen	Cray3D(PS_SOLID, 2, cr);
    CPen*	oldcrayon	=	pDC->SelectObject(&Cray3D);
	// Dessin de tous les objets graphiques du document:
	CSourisDoc	*doc = GetDocument();
	// fonction virtuelle de dessin d'un container
	doc->GrObj->Draw(pDC, DocSysCo);


	// Mise à jour des données en cours de saisie: en d'autre terme,
	// redessin des listes de commandes
	doc->CtrlC->Draw(pDC, DocSysCo);
	doc->CtrlV->Draw(pDC, DocSysCo);

	// Restitution du crayon initial
	pDC->SelectObject(oldcrayon);
	return;
}

/////////////////////////////////////////////////////////////////////////////
// CSourisView printing
/////////////////////////////////////////////////////////////////////////////
BOOL CSourisView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// Nombre de pages MAXIMUM du document: il serait bien que l'on sache
	// le calculer en fonction de la taille du document qui elle est connue
	// mai comment !!??

	// 1: Découper la surface du document en Pages et stocker le découpage pour usage
	//    dans la fonction OnPrinte fonction du n° de page courrante à imprimer ou
	//    prévisualiser
	pInfo->SetMaxPage(50);
  
	// default preparation
	return DoPreparePrinting(pInfo);
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: add extra initialization before printing
	int toto=0;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

/////////////////////////////////////////////////////////////////////////////
// CSourisView diagnostics
#ifdef _DEBUG
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSourisView::AssertValid() const
{
	CScrollView::AssertValid();
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSourisView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CSourisDoc* CSourisView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSourisDoc)));
	return (CSourisDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Récupération de l'objet système de coordonnées associé au document
/////////////////////////////////////////////////////////////////////////////
TDocCoo* CSourisView::GetDocSysCo()
{
	//return GetDocument()->DocSysCo; $$$
	return DocSysCo;
}

/////////////////////////////////////////////////////////////////////////////
// Fonction d'acquisition des paramètres d'une commande.
// Par exemple pour le zoom générique il faut saisir 2 rectangles successifs
// pour deplacerr un bitmap, il faut saisir un rectagle puis un point
// pour une polyligne il faudra saisir n point successifs...etc...
//
// A terme, il faudra définir une structure générique qui en interagissant
// avec MouveMouse et LeftButtonDown sera capable de surveiller lorsque
// la commande a tous les paramètres necessaires et de la déclencher.
// (et éventuellement de l'annuler avec des touches ESC et autres)
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
short CSourisView::OnDrawCircle(CPoint point) 
{
	CSourisDoc* pDoc = GetDocument();
	CClientDC uDC(this);
	CClientDC *pDC = &uDC;
	OnPrepareDC(pDC);
	// pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig()); $$$
	pDC->SetWindowOrg(DocSysCo->GetDocOrig());

	COLORREF cr = RGB(0, 0, 0);
	CPen	CrayonR(PS_SOLID, 6, cr);	// Noir
    CPen*	oldcrayon	=	pDC->SelectObject(&CrayonR);

	CPoint pt=point;
	pDC->DPtoLP(&pt);

	pDC->Ellipse(pt.x-50, pt.y+50, pt.x+50, pt.y-50 );
	
	CBrush	Brush(RGB(255,0,0));
	CBrush	*OldBrush	=	pDC->SelectObject(&Brush);
	pDC->FloodFill(pt.x, pt.y, RGB(0,0,0));
	pDC->SelectObject(OldBrush);

	pDC->SelectObject(oldcrayon);
	return 0;	// OK
}
/////////////////////////////////////////////////////////////////////////////
short CSourisView::OnGetZoomDown(CPoint point) 
{
	// Si la commande ZOOM est activée, continuer ou terminer
	// l'acquisition
	if (selop == IDB_VIEW_ZOOM_WinToWin){
		if (!fldeb1 && !flfin1){
			fldeb1 = 1;	// début 1er rectangle
			flfin1 = 0;
			f1stpt	=	point;	// point initial en coordonnées physiques
		}else{
			fldeb1 = 0;
		}
		if (flfin1 && !fldeb2){
			fldeb2 = 1;	// début 2nd rectangle
			//flfin2 = 0;
			f1stpt	=	point;	// point initial en coordonnées physiques
		}else{
			fldeb2 = 0;
		}
	}
	return 0;	// OK
}
/////////////////////////////////////////////////////////////////////////////
short CSourisView::OnGetZoomUp(CPoint point) 
{
	CSourisDoc* pDoc = GetDocument();
	CClientDC uDC(this);
	CClientDC *pDC = &uDC;
	OnPrepareDC(pDC);
		
	// pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig()); $$$
	pDC->SetWindowOrg(DocSysCo->GetDocOrig());

	if (fldeb1){
		flfin1 = 1;
		// Sauver le 1er rectangle
		p1 = f1stpt;
		p2 = s2ndpt;
		pDC->DPtoLP(&p1);
		pDC->DPtoLP(&p2);
		fldeb1 = 0;
	}
	if (fldeb2){
		flfin2 = 1;
		fldeb2 = fldeb1 = flfin1 = 0;
		// Sauver le 2nd rectangle
		p3 = f1stpt;
		p4 = s2ndpt;
		pDC->DPtoLP(&p3);
		pDC->DPtoLP(&p4);

		// Appeller la fonction de zoom
		OnZoomDoc(p1, p2, p3, p4);
		// Marquer la Fin de l'opération
		selop	=	NONE;
	}
	return 0;	// OK
}
/////////////////////////////////////////////////////////////////////////////
short CSourisView::OnGetZoomDrag(CPoint point) 
{
	DrawDragg(point);
	return 0;		// OK
}


/** $$$$ */
void CSourisView::XXLButtonDown(UINT nFlags, CPoint point)
{
	CSourisDoc* pDoc = GetDocument();
	CRect rectSave;
	pDoc->m_tracker.GetTrueRect(rectSave);
	if (pDoc->m_tracker.HitTest(point) < 0)
	{
		// just to demonstrate CRectTracker::TrackRubberBand
		CRectTracker tracker;
		if (tracker.TrackRubberBand(this, point, pDoc->m_bAllowInvert))
		{
			MessageBeep(0); // beep indicates TRUE

			// see if rubber band intersects with the doc's tracker
			CRect rectT;
			tracker.m_rect.NormalizeRect(); // so intersect rect works
			if (rectT.IntersectRect(tracker.m_rect, pDoc->m_tracker.m_rect))
			{
				// if so, put resize handles on it (ie. select it)
				if (pDoc->m_tracker.m_nStyle & CRectTracker::resizeInside)
				{
					// swap from resize inside to resize outside for effect
					pDoc->m_tracker.m_nStyle &= ~CRectTracker::resizeInside;
					pDoc->m_tracker.m_nStyle |= CRectTracker::resizeOutside;
				}
				else
				{
					// just use inside resize handles on first time
					pDoc->m_tracker.m_nStyle &= ~CRectTracker::resizeOutside;
					pDoc->m_tracker.m_nStyle |= CRectTracker::resizeInside;
				}
				pDoc->SetModifiedFlag();
				pDoc->UpdateAllViews(NULL, (LPARAM)(LPCRECT)rectSave);
				pDoc->UpdateAllViews(NULL);
			}
		}
	}
	else if (pDoc->m_tracker.Track(this, point, pDoc->m_bAllowInvert))
	{
		// normal tracking action, when tracker is "hit"
		pDoc->SetModifiedFlag();
		pDoc->UpdateAllViews(NULL, (LPARAM)(LPCRECT)rectSave);
		pDoc->UpdateAllViews(NULL);
	}
	//CView::OnLButtonDown(nFlags, point);
}

/////////////////////////////////////////////////////////////////////////////
// CSourisView message handlers
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnLButtonDown(UINT nFlags, CPoint point) 
{
//XXLButtonDown(nFlags, point);
	// Maintient du status des bouttons de la souris.
	// Evènement pilotant les commandes de saisie graphique.
	// Appel des la fonction de mise à jour du status avec le status
	// courrant comme status précédent:
	WEvnt	=	MajWinEvnt(WEvnt, SMPCLICG, 0);

	char	stst[300];
	StatusToString(WEvnt, stst);
	
	//Mickey.BarreOut("LBD");
	Mickey.BarreOut(stst);


	OnGetZoomDown(point);
	
/*

  $$$$
	if (selop == IDB_DRAW_ELLIPSE_SURF){
		OnDrawCircle(point);
	}

**/
	// invalider l'ancienne région texte de la souris afin 'éviter les
	// trainées:

	//Mickey.BarreOut("LBTDN{UnDrM(");
	UnDrawMouse(point);
	//Mickey.BarreOut(")");

	Mickey.SetMouse(point);

//	ScannActions( );


	//Mickey.BarreOut(")}");

	// Déclencher les commandes:
	ScannActions( );

	//Mickey.BarreOut("OnDrM(");
	OnDrawMouse( );

	return;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSourisView :: DrawDragg(CPoint point)
{
	if (fldeb1 || fldeb2 ){

		CSourisDoc* pDoc = GetDocument();
		CClientDC uDC(this);
		CClientDC *pDC = &uDC;
		OnPrepareDC(pDC);


		// pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig()); $$$
		pDC->SetWindowOrg(DocSysCo->GetDocOrig());

		// Calcul du rectangle courrant (haut gauche et bas droit)
		CPoint Hg, Bd;

		if (f1stpt.x < point.x){
			Hg.x	=	f1stpt.x;
			Bd.x	=	point.x;
		}else{
			Hg.x	=	point.x;
			Bd.x	=	f1stpt.x;
		}
		if (f1stpt.y < point.y){
			Hg.y	=	f1stpt.y;
			Bd.y	=	point.y;
		}else{
			Hg.y	=	point.y;
			Bd.y	=	f1stpt.y;
		}

		// Nouveau rectangle
		CRect*	Re = new CRect(Hg, Bd);
		// Nouvelle epaisseur
		CSize	ep(1, 1);
		// REM: Il semblerait que dans l'aide en ligne, ils se soient trompés.
		// En effet, ils disent que les coordonnées que l'on doit passer
		// doivent être des coordonnées logiques. Or il semblerait que ce soit
		// plutôt des device coordinates (physiques) qu'il faut passer !!!
		pDC->DrawDragRect(
			Re,
			ep,
			ReLast,
			ep,
			NULL, NULL);
		if (ReLast) delete(ReLast);
		ReLast	=	Re;
	}else{
		if (ReLast){
			delete(ReLast);
			ReLast	=	NULL;
		}
	}
	return;
}


/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnMouseMove(UINT nFlags, CPoint point) 
{
	// Maintient du status des bouttons de la souris.
	WEvnt	=	MajWinEvnt(WEvnt, MVTMOUSE, 0);


	char	stst[300];
	StatusToString(WEvnt, stst);

//	Mickey.BarreOut("LMM");
	Mickey.BarreOut(stst);

	// Nouveau point pour dragg
	s2ndpt	=	point;

	// invalider l'ancienne région texte de la souris afin 'éviter les
	// trainées: a la sortie, point est transfomé en coords logiques du
	// nouveau point de la souris
	//Mickey.BarreOut("MOVM{UnDrM(");
	UnDrawMouse(point);
	//Mickey.BarreOut(")");

	OnGetZoomDrag(s2ndpt); /* ùùùù */
	
	// Nouveau point logique de la souris
	Mickey.SetMouse(point);


	// Déclencher les commandes:
	ScannActions( );
	
	// Afficher nouvelle position

	// Ne pas faire le get si on est en train de retailler la fenêtre
	// lez message WM_MOUSEMOVE étant envoyé avant le OnDraw
	if (!flag_resize){
		//Mickey.BarreOut("OnDrM(");
		OnDrawMouse( );
	}else{	flag_resize = 0;}

	//Mickey.BarreOut(")}");

	//CScrollView::OnMouseMove(nFlags, point);
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Cette fonction effectuer 2 tâches:										//
// * Calcul du nouveau point de la souris en coordonnées logiques			//
// * Invalidation de la dernière position de la souris pour "GOMMER"		//
//////////////////////////////////////////////////////////////////////////////
void CSourisView :: UnDrawMouse(CPoint& point)
{

	if (!flag_mouse)return;

	CSourisDoc* pDoc = GetDocument();

	CClientDC uDC(this);
	CClientDC *pDC = &uDC;
	OnPrepareDC(pDC);

	// pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig()); $$$
	pDC->SetWindowOrg(DocSysCo->GetDocOrig());

	pDC->DPtoLP(&point);	// Nouveau point logique souris

	//Mickey.Put(pDC);
	Mickey.Put2(this);

	//return;
	// On a pas besoin de transformer la position précédente GetMouse()
	// en coordonnées logiques puisque ce point y est déjà.

	// Remarque: Il y avait un BUG.
	// En effet, pour calculer la taille maximum du pavé à invalider
	// pour "gommer" la position précédente, on se disait qu'en prenant
	// la taille du document et en formattant la chaîne, la taille ainsi
	// obtenue serait suffisante pour contenir le texte, quelque soit la
	// position de la souris.
	// MAIS, lorsque la fenêtre et l'application sont "maximisés" et que
	// la position de la souris sort du document, la chaîne correspondant
	// à la position de la souris devient+ grande que la chaîne
	// correspondant à la taille du document. AINSI, la taille invalidée
	// n'est plus suffisante pour gommer la position précédente..
	// Il faut donc faire une fonction GetMaxExtent(), qui de préférence
	// devrait être appelée une seule fois au début de progrmamme, qui
	// calculerait la taille maxi du pavé à gommer une bonne fois pour
	// toutes.
	// OU ENCORE, au lieu de passer pDoc->GetDocSize() comme textextent, on
	// passe les coordonnées exactes du curseur précédent.
	//
	// Quant à savoir si on doit calculer une bonne fois pour toutes la
	// taille maxi ou encore la calculer à chaque fois pour l'ajuster au +
	// près, c'est une question de performances: Dans un cas on ne fait le
	// calcul qu'une fois, mais la taille à invalider prend une marge
	// supplémentaire pour être sûr que le pavé est bien "gommé".
	//
	// Cependant, si l'interaction avec l'utilisateur vient à modifier la
	// taille du document, ou encore changer la police de caractères, on doit
	// alors mettre à jour cette taille maximum.
	// DONC, pour l'instant, on préferera faire le calcul en temps réel.

/*	CRect	Rgn	=	Mickey.GetRgn(pDC);
	pDC->LPtoDP(&Rgn);
	InvalidateRect(Rgn);*/

	return;
}

//////////////////////////////////////////////////////////////////////////////
// Cette fonction invalide la position du nouveau pavé de la souris afin	//
// que celui-ci soit redéssiné. Après avoir invalidé la position précédente	//
// qui a pour effet de "gommer" le texte précédent, l'invalidation de la	//
// nouvelle position provoque le dessin de celle ci.						//
//////////////////////////////////////////////////////////////////////////////
short CSourisView :: OnDrawMouse( )
{
	CSourisDoc* pDoc = GetDocument();

	//  Barre d'état avec infos multiples:
	//!!!!!!!! a remettre Mickey.ReDraw(pDoc->DocSysCo);

	if (!flag_mouse) return 0;

	CClientDC uDC(this), *pDC = &uDC;
	OnPrepareDC(pDC);
	// pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig()); $$$
	pDC->SetWindowOrg(DocSysCo->GetDocOrig());
	
	//	Mickey.Get(pDC, pDoc->DocSysCo);
	Mickey.Get2(pDC, this);
	// Redraw de la souris sur pointeur avec coordonnées:
	Mickey.ReDraw(pDC);

	return 0; // ok
}

//////////////////////////////////////////////////////////////////////////////
// Fonction de Zoom d'une fenêtre dans une autre fenêtre:
// Cette fonction est le zoom le plus général que l'on puisse effectuer.
// Il permet en effet d'effectuer des "zoom fenêtre", des "zoom arrière"
// des zoom précédent...
// p1,p2 représente le 1er rectangle (source) que l'on doit faire tenir dans le
// second rectangle p3,p4 (rectangle destination)
//////////////////////////////////////////////////////////////////////////////
short CSourisView::OnZoomDoc(CPoint& p1, CPoint& p2, CPoint& p3, CPoint& p4)
{
	// TDocCoo* doc = GetDocument()->DocSysCo; $$$
	TDocCoo* doc = DocSysCo;

	// 0: Avant tout, faire en sorte que les points haut/gauche
	// soient p1 et p3 !!!!!!!!!!

	// A: Calcul de la hauteur en unités logiques séparant p3 et le haut
	// de la zone client.
	// Normalement cela correspond au cacul suivant:
	// Origine (logique) en Y du système document - valeur du scrolling -
	// p3.y
	CPoint scrp = GetScrollPosition( );
	// Remarque: scrp.y est < 0 renvoyé par MFC

	CPoint o  = doc->GetDocOrig();
	o.y	=	abs(o.y);	o.x	=	abs(o.x);
	CSize pos2;
	// Les X ne sont pas traités de la même manière que les Y car
	// l'origine du document (coin haut gauche) s'exprime négativement pour les X
	// et positivement pour les Y
	pos2.cx	= o.x + p3.x - scrp.x;
	pos2.cy	= o.y - p3.y + scrp.y;
	// Rem: normalement pos2.cx et pos2.cy sont toujours >= 0

	// 1: calcul du rapport des hauteurs et largueurs
	double	rl, rh;
	rl	=	fabs(p1.x - p2.x)/fabs(p3.x - p4.x);
	rh	=	fabs(p1.y - p2.y)/fabs(p3.y - p4.y);
	// 2: on retient le + grand des 2 rapports
	double alf	=	(rl > rh) ? rl:rh;

	// 3: Mise à jour de l'échelle document:
	// L'appel suivant met à jour le système de coordonnées,
	// la taille et l'origine du document (mais pas SetSrcollSizes)
	// Rem: l'échelle est gérée en valeurs "doubles", car elle doit être précise.
	// contrairement au valeurs document/vue/view port qui elles ne peuvent
	// exéder des valeurs entières.
	// l'echelle en valeurs "doubles" peut différer temporairement de l'effet visuel
	// lorsque l'on atteint les limites du device system. L'effet visuel redevient
	// en phase avec l'échelle réelle lorsque le facteur "zoom" retrouve des valeurs
	// compatibles avec le device system.
	double	ret;
	if ((ret = doc->Scale(1/alf)) < 0){
		MessageBox( "Utiliser un zoom des objets",
			"Impossible de Zoomer + pour le document!", MB_ICONEXCLAMATION );
		Invalidate();
		return 1;

	}

	
	// 4 : Calcul de la nouvelle position de p1 après transformation qui doit aller
	// en p3 avant modif
	CPoint pos2P;
	pos2P.x = (long)(p1.x/alf);
	pos2P.y = (long)(p1.y/alf);

	// 5: Hauteur logique entre pos2P et le haut et la gauche du document
	o	=	doc->GetDocOrig();	// nouvelle origine
	CSize sz = o - pos2P;
	// Rem: sz.y est normalement toujours >= 0 par contre sz.x va toujours être
	// <=0 pour la même raison que + haut càd que orig(x) < 0

	// 6: Etablir si il existe un scroll positif ou non
	long scrx, scry;
	scry	=	-sz.cy + pos2.cy;	// toujours négatif
	scrx	=	-sz.cx - pos2.cx;	// toujours positif

	// 7: Modifier les ScrollSizes et ScrollPos
	// On peut en effet  être amené a augmenter le document vers le haut
	// car on voit le dessin en plus petit et une zone jusque la inactive
	// en dehors du document doit devenir visible
	// Rem: la valeur normale pour le scrolling en Y est négative
	if (scry > 0){
		// Augmenter la taille du document vers le haut:
		// Cependant, si l'on veut éviter les exceptions, il faut choisir entre
		// l'adaptation de la taille apparente des objets et la taille du document
		// lié à la vue, qui elle dépend des coordonnées device (donc limitée
		// à 65536). Donc, si le nouveau m_SizeDoc doit dépasser 65536 en x ou en
		// y, on limite l'augmentation du document: Mais en l'occurence, ici, on augmente
		// la taille du document, mais on remet le scroll à zéro, donc cela ne plante pas
		// C'est quand on grossit l'image et que SetScrollSizes() grossit trop que cela
		// pose problème.

		doc->m_SizeDoc.cy	=	(int)(doc->m_SizeDoc.cy	+ scry);
		// par contre l'origine du document doit continuer à être déplacée même si on a
		// un dépassement de capacité !

		doc->m_OrigDoc.y	=	(int)(doc->m_OrigDoc.y	+ scry);
		// Remettre le scrolling à 0
		scry	=	0;
	}
	if (scrx < 0){
		// Augmenter la taille du document vers la gauche

		doc->m_SizeDoc.cx	=	(int)(doc->m_SizeDoc.cx - scrx);
		// par contre l'origine du document doit continuer à être déplacée même si on a
		// un dépassement de capacité !

		doc->m_OrigDoc.x	=	(int)(doc->m_OrigDoc.x	+ scrx);
		// Remettre le scrolling à 0
		scrx	=	0;
	}

	// Si il y a une quantité de scrolling qui dépasse le bord du
	// rectangle caméra, on réduit à la fois le scrolling et la taille
	// du document WINDOWS pour eviter que des zooms successifs ne
	// grandissent indéfiniment le document
	// On change donc la taille, l'origine et la valeur du scrolling
	// C'est le comportement qui fait qu'après avoir découvert une zone
	// non-visible en dehors du cadre "document", on la rend à nouveau
	// inacessible si l'on re-grossit le facteur zoom.

	// Pour cela on calcule ou est le point haut-gauche de la caméra
	// en coordonnées document et on compare a l'origine du document
	// et a la valeurs des scrollings
	TCameraP* cam =	doc->GetCamera();
	TVect pc(-cam->largeur,cam->hauteur);
	TVect	v1(0.0,0.0);
	doc->FromCoor(v1, pc);	// v1 contient le coin haut gauche en coord doc
	CPoint	hg	=	doc->GetPoint(v1);
	// Si la différence entre l'origine du document et hg est inférieure
	// aux valeurs de scrolling, c'est que le coin hg n'est pas visible et que
	// le scrolling et la taille du doc peuvent être réduits
	o	=	doc->GetDocOrig();	// nouvelle origine
	CSize	ds	=	o - hg;

	if (ds.cy < -scry){
		scry += ds.cy;	// nouveau scrolling y
		// Modifier la taille y du document et l'origine
		doc->m_OrigDoc.y	-= ds.cy;

		doc->m_SizeDoc.cy	-= ds.cy;
	}else{
		// Le haut de la camera est visible on annule le scrolling
		// Modifier la taille y du document et l'origine
		doc->m_OrigDoc.y	+= scry;

		doc->m_SizeDoc.cy	+= scry;
		scry = 0;	// nouveau scrolling y
	}
	if (-ds.cx < scrx){
		scrx += ds.cx;	// nouveau scrolling x
		// Modifier la taille y du document et l'origine
		doc->m_OrigDoc.x	-= ds.cx;

		doc->m_SizeDoc.cx	+= ds.cx;
	}else{
		// La gauche de la camera est visible on annule le scrolling
		// Modifier la taille x du document et l'origine
		doc->m_OrigDoc.x	+= scrx;

		doc->m_SizeDoc.cx	-= scrx;
		scrx = 0;	// nouveau scrolling y
	}


	// Remarque: On peut être aussi amené à augmenter la taille
	// du document vers la fin. En effet, si la marge entre le coin
	// bas-droit du document et le coin bas droit de la zone client ne permet
	// pas le scrolling désiré
	CRect	rc;
	GetClientRect(&rc);
	CClientDC uDC(this);
	CClientDC *pDC = &uDC;
	OnPrepareDC(pDC);
	pDC->SetWindowOrg(doc->GetDocOrig());
	pDC->DPtoLP(&rc);
	// Calcul de la distance entre le coin bas droit du doc
	// et le coin bas droit de la zone client
	long a,b,c,d;
	a	= doc->m_SizeDoc.cy - doc->m_OrigDoc.y;
	b	= doc->m_SizeDoc.cx	+ doc->m_OrigDoc.x;
	c	=	a + rc.bottom; // longueur entre fin de fenetre et fin doc
	d	=	b - rc.right;  // longueur entre fin de fenetre et fin doc

	if ((c < -scry)){
		// Il n'y a pas assez de marge entre le bd de la fnetre et le bd
		// du document pour scroller
		// Augmenter le document en Y vers la fin
		doc->m_SizeDoc.cy	+= (-scry -c);
	}
	if ((d < scrx)){
		// Il n'y a pas assez de marge entre le bd de la fnetre et le bd
		// du document pour scroller
		// Augmenter le document en X vers la fin
		doc->m_SizeDoc.cx	+= (scrx - d);
	}


	// On peut être aussi amené à augmenter la taille du document
	// vers la bas droit si le bas droit de la caméra sort de la
	// zone client
	TVect pc2(cam->largeur,-cam->hauteur);
	doc->FromCoor(v1, pc2);	// v1 contient le coin haut gauche en coord doc
	CPoint	bd	=	doc->GetPoint(v1);
	// Différence entre Bd de zone client et Bd de caméra
	a	=	bd.y - rc.bottom;
	b	=	bd.x - rc.right;
	if (a < 0){
		// La caméra sort en bas de la zone client:
		// Calculer la diférence entre BD zone client et BD DOC
		c	=	doc->m_SizeDoc.cy - doc->m_OrigDoc.y + rc.bottom;
		// Faire en sorte que le document windows aille jusqu'en bas
		// de la cmaéra
		doc->m_SizeDoc.cy	-= (a+c);
	}else{
		// La caméra est à l'intérieur de la zone client:
		// Si la zone du document qui sort de la fenetre est plus elevee
		// que la quantité necessaire pour le scrolling, on, diminue la taille du doc
		a	= doc->m_SizeDoc.cy - doc->m_OrigDoc.y;
		c	=	a + rc.bottom; // longueur entre fin de fenetre et fin doc
		if ((c > -scry)){
			// diminuer le document en Y vers la fin
			doc->m_SizeDoc.cy	+= (-scry -c);
		}
	}
	if (b > 0){
		// La caméra sort en bas de la zone client:
		// Calculer la diférence entre BD zone client et BD DOC
		d	=	doc->m_SizeDoc.cx + doc->m_OrigDoc.x - rc.right;
		// Faire en sorte que le document windows aille jusqu'a droite
		// de la cmaéra
		doc->m_SizeDoc.cx	+= (b-d);
	}else{
		b	= doc->m_SizeDoc.cx	+ doc->m_OrigDoc.x;
		d	=	b - rc.right;  // longueur entre fin de fenetre et fin doc
		if ((d > scrx)){
			// diminuer le document en X vers la fin
			doc->m_SizeDoc.cx	+= (scrx - d);
		}
	}

/******* FIN TEST***


	a	= doc->m_SizeDoc.cy - doc->m_OrigDoc.y;
	b	= doc->m_SizeDoc.cx	+ doc->m_OrigDoc.x;
	c	=	a + rc.bottom; // longueur entre fin de fenetre et fin doc
	d	=	b - rc.right;  // longueur entre fin de fenetre et fin doc
	if ((c > -scry)){
		// diminuer le document en Y vers la fin
		doc->m_SizeDoc.cy	+= (-scry -c);
	}
	if ((d > scrx)){
		// diminuer le document en X vers la fin
		doc->m_SizeDoc.cx	+= (scrx - d);
	}********/

/**************** AJOUT a VALIDER ********
	// Si lbas droit de la caméra est visible, réduire la taille du
	// document à ce point:
	TVect pc2(cam->largeur,-cam->hauteur);
	doc->FromCoor(v1, pc2);	// v1 contient le coin haut gauche en coord doc
	CPoint	bd	=	doc->GetPoint(v1);
	// a et b contiennent toujour s y et x du coin bas droit de la zone
	// client en coordonnées logiques
	long	e,f;
	e	=	abs(rc.bottom) - abs(bd.y);
	f	=	abs(rc.right) - abs(bd.x);
	if (e > -scry){
		// on peut reduire la taille du document en bas
		doc->m_SizeDoc.cy	-= (e+scry);	// garder place srolling
	}
	if (f > scrx){
		// on peut reduire la taille du document a droite
		doc->m_SizeDoc.cx	-= (f-scrx);
	}

************ FIN AJOUT *********/


	SetScrollSizes(MM_LOMETRIC,	DocSysCo->GetDocSize());

	CPoint	newscroll((long)scrx, (long)scry);
	doc->SetScroll(newscroll);
	// Scrolling a la bonne position:
	ScrollToPosition(newscroll);

	// Invalider l'entiereté de la zone client
	Invalidate();
	return 0; // OK
}

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// Maintient du status des bouttons de la souris.
	WEvnt	=	MajWinEvnt(WEvnt, RELCLICG, 0);
	// Déclencher les commandes:
	ScannActions( );

	char	stst[300];
	StatusToString(WEvnt, stst);


	//	Mickey.BarreOut("LBU");
	//ckey.BarreOut("LMM");
	Mickey.BarreOut(stst);

	// TODO: Add your message handler code here and/or call default
	// Acquisition parametres
	OnGetZoomUp(point);

	CScrollView::OnLButtonUp(nFlags, point);
}



//////////////////////////////////////////////////////////////////////////////
// Typiquement, OnUpdate effectue une optimisation de re-dessin interactive,
// contrairement à l'invalidation d'un rectangle, qui elle correspond non pas
// à des modifications ponctuelles du dessin, mais à des portions de fenêtre
// deplacées ou scrollées et dont la réactualisation est prévisible et entière.
//////////////////////////////////////////////////////////////////////////////
void CSourisView :: OnUpdate( CView* pSender, LPARAM lHint, CObject* pHint )
{
	// L'implémentation par défaut invalide l'entièreté de la zone.
	// Donc, pour l'instant, on se contente d'appeler la version de base.
	// Ensuite, on essayera de RUSER.
	CView :: OnUpdate( pSender, lHint, pHint );

	// Penser éventuellement à changer ICI la Size du document car on a ajouté du dessin!!!
	return;
}

//////////////////////////////////////////////////////////////////////////////
// Exemple: je trace un trait dans la fenêtre et je veux que les autres vues
// soient mises à jour pour montrer ce nouvel élément.
//////////////////////////////////////////////////////////////////////////////
void CSourisView :: UneModifInterActive(void)
{
	// Une fois la modification interactive effectuée sur une des fenêtres
	// représentant le document, on marque le document comme instable, puis on
	// appelle la fonction de mise à jour de toutes les autres fenêtres susceptibles
	// de voir la même zone, avec éventuellement un critère de RUSE pour optimiser.
	CSourisDoc* pDoc = GetDocument();
	pDoc->SetModifiedFlag( TRUE );
//	pDoc->UpdateAllViews( this, LPARAM lHint = 0L, CObject* pHint = NULL );
	pDoc->UpdateAllViews(this);
	return;
}

void CSourisView::OnMENUTESTMODIFmSizeDoc() 
{
	// TODO: Add your command handler code here
	CSzDocDlg ModifSizeDocDlg;

	// Initialiser les variables du dialogue avec la taille du document
	CSize	SzDoc	=	DocSysCo->GetDocSize();
	ModifSizeDocDlg.m_SizeDocH	=	SzDoc.cy;
	ModifSizeDocDlg.m_SizeDocL	=	SzDoc.cx;
	if (ModifSizeDocDlg.DoModal() == IDOK){
		// Modifier la taille du document si le dialogue a été validé
		DocSysCo->SetDocSize(
			ModifSizeDocDlg.m_SizeDocL,
			ModifSizeDocDlg.m_SizeDocH
		);
		// Validation pour la vue de cette modification
		// Les scroll bars s'adaptent automatiquement
		SetScrollSizes(MM_LOMETRIC,	DocSysCo->GetDocSize());
	}else{
		// CANCEL
		int bidon = 0;
	}
}

void CSourisView::OnUpdateMENUTESTMODIFmSizeDoc(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}
/**
//////////////////////////////////////////////////////////////////////////////
// Handler du bouton de la barre d'outils des vues.
// Permet de switcher entre 2 apparences différentes du curseur
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnViewCursor() 
{
	if (selop == NONE){
		// On inverse la position de l'indicateur de présence du pavé
		// texte de la souris. N'est actif que si l'on est pas en train
		// de faire une saisie, et si on est en train de le faire,
		// le pavé sera de toute manière désactivé.
		flag_mouse	!=	flag_mouse;
	}
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnUpdateViewCursor(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	//Mickey.BarreOut("OnUpdateUI Get Position...");
}**/
//////////////////////////////////////////////////////////////////////////////
// (Fonction standarde MFC)
//////////////////////////////////////////////////////////////////////////////
BOOL CSourisView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	// forward to tracker

	/** $$$$ 
	CSourisDoc* pDoc = GetDocument();
	if (pWnd == this && pDoc->m_tracker.SetCursor(this, nHitTest))
		return TRUE; **/

	//Mickey.BarreOut("SETCURSOR...");
	Mickey.Put2(this);
	return CScrollView::OnSetCursor(pWnd, nHitTest, message);
}
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnSize(UINT nType, int cx, int cy) 
{
	CScrollView::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	//Mickey.BarreOut("ONSIZE...");
	Mickey.Put2(this);
	flag_resize = 1;
}
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	//Mickey.BarreOut("ONHSCROLL...");
	Mickey.Put2(this);
	
	CScrollView::OnHScroll(nSBCode, nPos, pScrollBar);
}
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	//Mickey.BarreOut("ONVSCROLL...");
	Mickey.Put2(this);
	
	CScrollView::OnVScroll(nSBCode, nPos, pScrollBar);
}
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
	// TODO: Add your specialized code here and/or call the base class
	// Print headers and/or footers, if desired.
	// Find portion of document corresponding to pInfo->m_nCurPage.

	// 1: Découper la surface du document en Pages pour pouvoir imprimmer/visualiser
	//    en fonction du n° de page courrante.
	//    La taille de la page en dehors des marges est le membre m_rectDraw de pInfo
	CSize	szFeuille, szDoc;
	szFeuille	=	pInfo->m_rectDraw.Size();
	// Déterminer en fonction du n° de page, la position à afficher
	// Pour cela déterminer le nombre de pages tenant dans le document en
	// horizontal et vertical:
	// Horizontal:
	szDoc	=	DocSysCo->GetDocSize();
	int	nHorizFeuilles	=	int(szDoc.cx / szFeuille.cx);
	if (szDoc.cx % szFeuille.cx){
		nHorizFeuilles++;
	}
	if (nHorizFeuilles == 0) nHorizFeuilles=1;

	int	nVertiFeuilles	=	int(szDoc.cy / (-szFeuille.cy));
	if (szDoc.cy % szFeuille.cy){
		nVertiFeuilles++;
	}
	if (nVertiFeuilles == 0) nVertiFeuilles=1;
	// Determiner les coordonnées du coin Haut Gauche de la feuille courrante
	int	CurFeuille	=	pInfo->m_nCurPage;
	int	LgnFeuille	=	int((CurFeuille-1)/nHorizFeuilles);
	int	ColFeuille	=	(CurFeuille % nHorizFeuilles)-1;
	if (ColFeuille<0) ColFeuille=nHorizFeuilles-1;

	CPoint	PtCurFeuille	=	CPoint(
			ColFeuille*szFeuille.cx,
			LgnFeuille*szFeuille.cy
		);

	//pDC->SetViewPortOrg()
	pDC->SetWindowOrg(DocSysCo->GetDocOrig() + PtCurFeuille);

	CScrollView::OnPrint(pDC, pInfo);
}
/////////////////////////////////////////////////////////////////////////////
// Handlers de ToolBar ET de MENU pour l'activation des ToolBars "Draw" et
// "View". Contrairement aux 2 autres ToolBars, les boutons ne sont pas
// exclusifs mais complémentaires. On traite cependant le handler sous forme
// de "RANGE handler".
// Pallette de SELECTION: déclenchement du boutton affichant la pallette DRAW
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnModDraw(UINT nID) 
{
	// Déclencher l'affichage ou le masquage de la tool barre des outils de dessin
	CSourisApp* appli	=	(CSourisApp*)AfxGetApp( );
	// Récupérer la Frame Window
	CMainFrame* frm  = (CMainFrame*)appli-> m_pMainWnd;
	// Inverser la visibilité de la DRAW TOLBAR
	CToolBar*	tool;
	switch (nID){
		case ID_MOD_DRAW:
			tool = &frm->m_wndDrawBar;
		break;
		case ID_MOD_EDITVIEW:
			tool = &frm->m_wndViewBar;
		break;
		default:
			tool = NULL;
		break;
	}
	if (tool){
		BOOL bVisible = ((tool->GetStyle() & WS_VISIBLE) != 0);
		frm->ShowControlBar(tool, !bVisible, FALSE);
	}
	// Inverser la position courrante dans la palette à l'aide de
	// l'indicede base:ID_MOD_COMMAND
	ipaletteSel = nID	-	ID_MOD_COMMAND;
	FlgsSel[ipaletteSel] = !FlgsSel[ipaletteSel];
}
/////////////////////////////////////////////////////////////////////////////
// Handler Update de ToolBar pour les boutons "Select"
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnUpdateModDraw(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck((UINT)(FlgsSel[pCmdUI->m_nID - ID_MOD_COMMAND]));
}
/////////////////////////////////////////////////////////////////////////////
// Handler de menu pour activer barre d'outils "Select"
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnViewSelectToolbar() 
{
	CSourisApp* appli	=	(CSourisApp*)AfxGetApp( );
	// Récupérer la Frame Window
	CMainFrame* frm  = (CMainFrame*)appli-> m_pMainWnd;
	BOOL bVisible = ((frm->m_wndSelectBar.GetStyle() & WS_VISIBLE) != 0);
	frm->ShowControlBar(&frm->m_wndSelectBar, !bVisible, FALSE);
}
/////////////////////////////////////////////////////////////////////////////
// Handler Update de menu pour activer barre d'outils "Select"
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnUpdateViewSelectToolbar(CCmdUI* pCmdUI) 
{
	CSourisApp* appli	=	(CSourisApp*)AfxGetApp( );
	// Récupérer la Frame Window
	CMainFrame* frm  = (CMainFrame*)appli-> m_pMainWnd;
	BOOL bVisible = ((frm->m_wndSelectBar.GetStyle() & WS_VISIBLE) != 0);
	pCmdUI->SetCheck(bVisible);
}
/////////////////////////////////////////////////////////////////////////////
// Handler Update de ToolBar pour les boutons "Draw"
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnUpdateDrawToolBar(CCmdUI* pCmdUI)
{

	CSourisDoc	*pDoc	=	GetDocument();
	TList		*CtrlC	=	pDoc->CtrlC;
	TCmd		*cmdi	=	(TCmd *)(CtrlC->GotObj(pCmdUI->m_nID - IDB_DRAW_POLYLINE));

	pCmdUI->SetCheck(
		((UINT)(IDB_DRAW_POLYLINE + idrawpalette) == pCmdUI->m_nID) &&
		(selop != NONE) &&
		((cmdi) && (cmdi->status))
	);
}
/////////////////////////////////////////////////////////////////////////////
// Handler de  ToolBar pour les boutons "Draw"
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnDrawToolBar(UINT nID)
{
	idrawpalette	=		nID	-	IDB_DRAW_POLYLINE;

	// Traitement de l'opération de saisie graphique selon le bouton:
	// Ultérieurement, on pourrait envisager un tableau de pointeurs
	// de fonctions indexé par idrawpalette

	// Pour toutes les saisies graphiques, si l'on clique sur un autre bouton
	// que la saisie en cours, on passe à la nouvelle commande sélectionnée,
	// avec éventuellement une demande de validation ou d'abandon de la commande
	// en cours si des données ont étées saisies.
	if ((selop != NONE)&&(selop!=SAISIE[idrawpalette])){
		selop = NONE;
	}
	selop = SAISIE[idrawpalette];

	CSourisDoc	*pDoc	=	GetDocument();

/*
	TSteiner *ts	=	(TSteiner *)(pDoc->GetObjApp("Objet de Steiner")->pObj);
	long i , j;

	i = 0;
	j = 0;

    ts->Optimize(this, i, j);**/


	TList		*CtrlC	=	pDoc->CtrlC;
	TCmd		*cmdi	=	(TCmd *)(CtrlC->GotObj(idrawpalette));
	// Déclencher la commande correspondante:
	if (cmdi) cmdi->ActiveCmd(this);
	// Remarque: pour les commandes mettant en jeu des saisies graphiques, on
	// avait pas besoin de lancer ScannActions(); ou CtrlC CtrlV->Execute(),
	// tout de suite, car il fallait un évènement (mouvement de souris, clic..)
	// qui lui appelait cette fonction et surveillait alors la progression de
	// la commande. Cependant, pour les commandes "à effet immédiat", càd
	// déclenchées au momment où l'on clique sur le bouton, dans le genre
	// de "Redraw" (redessin immédiat de la fenêtre sans saisie d'infos
	// supplémentaires), on doit appeler une des fonctions d'exécution en
	// réponse au bouton si l'on ne veut pas attendre l'évènement suivant.
	// CEPENDANT, on exécute la commande avec l'évènement ALLWAYS, car il ne
	// faut pas pour les commandes nécéssitant une réponse de l'utilisateur
	// que ce soit l'évènement dejà présent (le précédent WEvnt) qui soit
	// posté à la commande. L'évènement ALLWAYS est un évènement toujours
	// vérifié (bits à zéro), auquel seules les commandes à action immédiate
	// et inconditionelles (on clic ça part), réponderont de par le fait
	// qu'elles prennent en charge cet évènement spécial.
	// A l'heure actuelle, seule la commande SNAP to GRIDD, se comporte
	// comme cela et elle ne fait en fait que de redessiner la fenêtre pour
	// la "néttoyer" des parasites dus aux BUGS résiduels d'affivage.
	unsigned long	param	=	ALLWAYS;
	pDoc->CtrlC->Execute(&param);
}
/////////////////////////////////////////////////////////////////////////////
// Handler Update de  ToolBar pour les boutons  "View"
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnUpdateViewToolBar(CCmdUI* pCmdUI)
{
	// Récupérer la commande correspondante à l'Update
	CSourisDoc	*pDoc	=	GetDocument();
	TList		*CtrlV	=	pDoc->CtrlV;
	TCmd		*cmdi	=	(TCmd *)(CtrlV->GotObj(pCmdUI->m_nID - IDB_VIEW_ZOOM_WinToWin));

	pCmdUI->SetCheck(
		((UINT)(IDB_VIEW_ZOOM_WinToWin + iviewpalette) == pCmdUI->m_nID) &&
		(selop != NONE) &&
		((cmdi) && (cmdi->status))
	);
}
/////////////////////////////////////////////////////////////////////////////
// Handler de ToolBar pour les boutons "View"
/////////////////////////////////////////////////////////////////////////////
void CSourisView::OnViewToolBar(UINT nID)
{
	iviewpalette	=		nID	-	IDB_VIEW_ZOOM_WinToWin;

	// Si on a cliqué sur un bouton, et que l'on clique sur un autre alors
	// que la commande n'est pas terminée (selop!=NONE), on désactive le bouton
	// courrant. MAIS, il faudra dans ce cas penser aussi à désactiver la commande
	// correspondante !!
	// de plus, l'instruction qui suit après, annule l'effet du présent TEST !
	if ((selop != NONE)&&(selop!=CMDVIEW[iviewpalette])){
		selop = NONE;
	}
	selop = CMDVIEW[iviewpalette];

	CSourisDoc	*pDoc	=	GetDocument();
	TList		*CtrlV	=	pDoc->CtrlV;
	TCmd		*cmdi	=	(TCmd *)(CtrlV->GotObj(iviewpalette));
	// Déclencher la commande correspondante:
	if (cmdi) cmdi->ActiveCmd(this);
}
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// Maintient du status des bouttons de la souris.
	WEvnt	=	MajWinEvnt(WEvnt, DBLCLICG, 0);
	// Déclencher les commandes:
	ScannActions( );

	//ckey.BarreOut("LDB");
	char	stst[300];
	StatusToString(WEvnt, stst);
	Mickey.BarreOut(stst);

	CScrollView::OnLButtonDblClk(nFlags, point);
}
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnRButtonDblClk(UINT nFlags, CPoint point) 
{
	// Maintient du status des bouttons de la souris.
	WEvnt	=	MajWinEvnt(WEvnt, DBLCLICD, 0);
	// Déclencher les commandes:
	ScannActions( );

	//Mickey.BarreOut("RDB");

	char	stst[300];
	StatusToString(WEvnt, stst);
	Mickey.BarreOut(stst);

	
	CScrollView::OnRButtonDblClk(nFlags, point);
}
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// Maintient du status des bouttons de la souris.
	WEvnt	=	MajWinEvnt(WEvnt, SMPCLICD, 0);
	// Déclencher les commandes:
	ScannActions( );
	//Mickey.BarreOut("RBD");

	char	stst[300];
	StatusToString(WEvnt, stst);
	Mickey.BarreOut(stst);
	

	CScrollView::OnRButtonDown(nFlags, point);
}
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnRButtonUp(UINT nFlags, CPoint point) 
{
	// Maintient du status des bouttons de la souris.
	WEvnt	=	MajWinEvnt(WEvnt, RELCLICD, 0);
	// Déclencher les commandes:
	ScannActions( );
	//Mickey.BarreOut("RBU");

	char	stst[300];
	StatusToString(WEvnt, stst);
	Mickey.BarreOut(stst);
	
	CScrollView::OnRButtonUp(nFlags, point);
}
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// Maintient du status des bouttons de la souris.
	//WEvnt	=	MajWinEvnt(WEvnt, KEYBRELE);
	//Mickey.BarreOut("KUP");

	char	stst[300];
	StatusToString(WEvnt, stst);
	Mickey.BarreOut(stst);
	

	CScrollView::OnKeyUp(nChar, nRepCnt, nFlags);
}
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// Maintient du status des bouttons de la souris.
	WEvnt	=	MajWinEvnt(WEvnt, KEYBDOWN, nChar);

	Mickey.Put2(this);
	
	// Déclencher les commandes:
	ScannActions( );
	//Mickey.BarreOut("KDN");

	//OnDrawMouse( );

	char	stst[300];
	StatusToString(WEvnt, stst);
	Mickey.BarreOut(stst);
	
	CScrollView::OnKeyDown(nChar, nRepCnt, nFlags);
}

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void CSourisView::OnDestroy() 
{
	CScrollView::OnDestroy();
	
	// TODO: Add your message handler code here
	// Désélectionner notre fonte (avant destructeur car
	// sinon GetDC() plante!
	CDC	*pDC = GetDC();
	pDC->SelectObject(pOldFont);
	// Détruire la fonte applicative créee
	delete DefFont;	
}
