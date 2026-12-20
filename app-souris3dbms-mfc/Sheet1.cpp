// Sheet1.cpp : implementation file
//

#include "stdafx.h"

#ifndef SHEET1
	#include "Sheet1.h"
#endif
#define SHEET1

#ifndef SOURISVIEW
	#include "sourisview.h"
#endif
#define SOURISVIEW

#ifndef SHEETDLG
	#include "sheetdlg.h"
#endif
#define SHEETDLG


#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CSheet1 property page

IMPLEMENT_DYNCREATE(CSheet1, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Constructeur:
/////////////////////////////////////////////////////////////////////////////
CSheet1::CSheet1(CPsheets *ps) : CPropertyPage(CSheet1::IDD)
{
	// Sauvegarde du pointeur de feuille:
	pSheet	=	ps;
}
/////////////////////////////////////////////////////////////////////////////
// Destructeur:
/////////////////////////////////////////////////////////////////////////////
CSheet1::~CSheet1()
{
	int bidon = 0;
}

IMPLEMENT_DYNCREATE(CBmpBut, CBitmapButton)

/////////////////////////////////////////////////////////////////////////////
BEGIN_MESSAGE_MAP(CBmpBut, CBitmapButton)
	//{{AFX_MSG_MAP(CBmpBut)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_DRAWITEM()
	ON_WM_NCPAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
CBmpBut::CBmpBut( ) : CBitmapButton()
{
	int bidon = 0;
}
/////////////////////////////////////////////////////////////////////////////
CBmpBut:: ~CBmpBut( )
{
	int bidon = 0;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CBmpBut::ModifBut(CDC *pDC) 
{
	// On récupère un des bitmap pour avoir la taille du rectangle
	CBitmap *pBmpNor	=	&m_bitmap;
	int		rcode;
	BITMAP	BmpNor;
	if ((rcode	=	pBmpNor->GetObject(sizeof (BITMAP), &BmpNor)) == 0){
		int bidon = 0;	// Erreur
	}
	// Utilisation du constexte graphique du bouton pour y effectuer des dessins particuliers:
	BOOL bret;
	CDC memDC;
	// Essai de création d'un contexte mémoire compatible avec le CPaintDC
	if (!(bret = memDC.CreateCompatibleDC(pDC))){
		int bidon = 0;			// Erreur si retour est égal à 0 (ou FALSE)
	}
	CBitmap bmpmem;
	// Création d'un BitMap compatible avec le bitmap du bouton.
	if (!(bret = bmpmem.CreateCompatibleBitmap(pDC, BmpNor.bmWidth/*Bytes*/, BmpNor.bmHeight))){
		// retour = zero <=> Erreur
		int bidon = 0;
	}
	BITMAP bb;
	bmpmem.GetBitmap(&bb);

	// Selection du bitmap compatible dans le contexte mémoire:
	CBitmap* pOld;
	if (!(pOld = memDC.SelectObject(&bmpmem))){
		// Erreur:
		int bidon = 0;
	}
	// Copier le bitmap boutton dans le contexte mémoire:
	int		dstx	=	0,	dsty	=	0;
	int		Width, Height;			// hauteur/largeur de copie en unit log (ici des pixels)
	Width	=	BmpNor.bmWidth;		// Largeur du bouton en pixels
	Height	=	BmpNor.bmHeight;	// Hauteur du bouton en pixels
	int		srcx	=	0,	srcy	=	0;
	memDC.BitBlt(
		dstx,	dsty,		// Position destination dans le Bitmap
		Width,	Height,		// Largeur/Hauteur de copie (source et desti)
		pDC,				// Pointeur du CDC source
		srcx,	srcy,		// Position x, y de la source de copie
		SRCCOPY				// Type de copie = copie simple bit à bit
	);
	// Le bitmap du bouton est normalement maintenant copié dans son
	// intégralité dans le bitmap du contexte mémoire et compatible
	// On peut donc nomrmalement maintenant dessiner dans le contexte
	// mémoire
	//memDC.SetROP2(R2_XORPEN);
	CPalette	*cpal = memDC.GetCurrentPalette( );

	CPen	cr(PS_SOLID, 2, RGB(0, 255, 0));
//	CPen	*oldcr	= memDC.SelectObject(&cr);
	CBrush	br(RGB(0,255,0));
//    CBrush	*oldbr	=	memDC.SelectObject(&br);
	// Desinner un carré arrondi de la bonne couleur au milieu du bouton
	//memDC.RoundRect(CRect(10,9, 20, 19), CPoint(2, 2));
//	memDC.RoundRect(CRect(5,7, 25, 21), CPoint(2, 2));
	// On effectue ensuite l'opération inverse, c'est à dire:
	// Copier le bitmap mémoire vers bouton écran:
	// Remarque: les positions sources/desti et tailles sont les mêmes
	// dans les 2 sens, puisque l'on part dans tous les cas de la postion
	// (0,0) pour aller vers la position (0,0)
	pDC->BitBlt(
		dstx,	dsty,		// Position destination dans le Bitmap
		Width,	Height,		// Largeur/Hauteur de copie (source et desti)
		&memDC,				// Cette fois-ci depuis le memdc vers dc
		srcx,	srcy,		// Position x, y de la source de copie
		SRCCOPY				// Type de copie = copie simple bit à bit
	);

	CPen	*oldcr	= pDC->SelectObject(&cr);
    CBrush	*oldbr	=	pDC->SelectObject(&br);
	pDC->RoundRect(CRect(5,7, 25, 21), CPoint(2, 2));
	
	// Une fois fini, on désélectionne le bitmap bmpmem
//	memDC.SelectObject(oldcr);
//	memDC.SelectObject(oldbr);
	pDC->SelectObject(oldcr);
	pDC->SelectObject(oldbr);
}


/////////////////////////////////////////////////////////////////////////////
// Test de "détournement de la fonction de "peinture" du bouton.
// Gràce à la dérivation d'une classe personnelle CBmpBut de la classe
// CBitmapButton, cela permet de modifier la manière dont va être affiché
// le bouton
/////////////////////////////////////////////////////////////////////////////
void CBmpBut::OnPaint() 
{
	CPaintDC dc(this);						// device context for painting
	// Récupérer à tritre de TEST, les infos spécifiques de CPaintDC:
	// CPaintDC, possède un membre de structure PAINTSTRUC qui a la
	// forme suivante:
	//   HDC  hdc;
	//	BOOL fErase;		différent de 0 si l'appli doit redessiner le fond !!
	//	RECT rcPaint;		rectangle dans lequel on va peindre (upperleft lowerright)
	//	BOOL fRestore;
	//	BOOL fIncUpdate;
	//	BYTE rgbReserved[16];
	// PAINTSTRUCT			*ps	=	&(pDC->m_ps);
//	ModifBut(&dc);
	int bidon = 0;
}

/////////////////////////////////////////////////////////////////////////////
// Initialisation du dialogue:
// On doit initialiser:
// - La couleur courrante de remplissage
// - L'épaisseur courrante des contours des formes (avec le SPIN associé)
// - La couleur des contours:
/////////////////////////////////////////////////////////////////////////////
BOOL CSheet1::OnInitDialog()
{
	// load bitmaps for all the bitmap buttons (does SubclassButton as well)
	VERIFY(button.AutoLoad(IDC_BUTTON1, this));

	// Initialiser l'Edit Box:
	EpaissBox	=	(CEdit *)GetDlgItem(IDC_EDIT1);
	ASSERT(EpaissBox != NULL);
	char	tampon[300];
	// A FAIRE: récupérer les atttribut depuis la fenêtre mère du dialogue
	// membre TDocCoo->GrAttr de la fenêtre
	CSourisView	*pView	=	pSheet->pSview;
	TGraAttr	*GrAtt = pView->DocSysCo->GrAtt;
/*
		// Epaisseurs à Activer:
		short		PolyEpais;		// Epaisseur/defaut des polylignes
		short		ContEpais;		// Epaisseur/defaut des contours de formes
		short		TextEpais;		// Epaisseur/defaut des textes

		COLORREF	Contours;
		COLORREF	PolyColor;
		COLORREF	Rempliss;
		COLORREF	Textes;
*/
	// Mise à jour de l'épaisseur des contours des surfaces:
	sprintf(tampon, "%d",  GrAtt->ContEpais);
	EpaissBox->SetWindowText(tampon);
	// Et reflet de l'objet SPIN:
	EpaissSpin = (CSpinButtonCtrl*)GetDlgItem(IDC_SPIN1);
	ASSERT(EpaissSpin != NULL);
	EpaissSpin->SetPos(GrAtt->ContEpais);

	// Appel de la méthode de la classe de base:
	return CPropertyPage::OnInitDialog();
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnOK( )
{
	int bidon	=	1;
	CPropertyPage::OnOK();
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnCancel( )
{
	int bidon	=	1;
	CPropertyPage::OnCancel();
}


/////////////////////////////////////////////////////////////////////////////
// Echange d'infos dans les 2 sens: DDV = Valid
// DDx = initialisation
/////////////////////////////////////////////////////////////////////////////
void CSheet1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);

	int bindon = 1;
}
/////////////////////////////////////////////////////////////////////////////
BEGIN_MESSAGE_MAP(CSheet1, CPropertyPage)
	//{{AFX_MSG_MAP(CSheet1)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN1, OnDeltaposSpin1)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	ON_EN_UPDATE(IDC_EDIT1, OnUpdateEdit1)
	ON_EN_CHANGE(IDC_EDIT1, OnChangeEdit1)
	ON_EN_KILLFOCUS(IDC_EDIT1, OnKillfocusEdit1)
	ON_NOTIFY(NM_SETFOCUS, IDC_SPIN1, OnSetfocusSpin1)
	ON_NOTIFY(NM_CLICK, IDC_SPIN1, OnClickSpin1)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Changement de position du SPIN d'épaisseur:
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnDeltaposSpin1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// pNMUpDown->Ipos = valeur courrante:
	// pNMUpDown->Idelta = delta proposé
	int	newvalue	=	pNMUpDown->iPos + pNMUpDown->iDelta ;

	// Regarder si on est en phase avec l'edit box et si
	// non se mettre en phase:
	EpaissBox	=	(CEdit *)GetDlgItem(IDC_EDIT1);
	ASSERT(EpaissBox != NULL);
	CString stval;
	EpaissBox->GetWindowText(stval);
	int edtval	=	atoi(stval);
	if (edtval != pNMUpDown->iPos){
		if ((edtval >= 0) && (edtval<=200)){
			newvalue	=	edtval + pNMUpDown->iDelta ;
			EpaissSpin = (CSpinButtonCtrl*)GetDlgItem(IDC_SPIN1);
			ASSERT(EpaissSpin != NULL);
			EpaissSpin->SetPos(newvalue);
		}else{
			// Au contraire, on remet la chaîne à la valeur du SPIN:
			stval.Format("%d", pNMUpDown->iPos);
			EpaissBox->SetWindowText(stval);
			MessageBox("Saisie anullée!", "Valeur incorrecte", MB_ICONEXCLAMATION );
			return;
		}
	}
	if ( (newvalue <= 200) && (newvalue  >= 0)){
		// Mettre à jour le SPIN et l'edit box:
		stval.Format("%d", newvalue);
		// Mise à jour de l'épaisseur des contours des surfaces:
		EpaissBox->SetWindowText(stval);
		*pResult = 0;	// FALSE = autoriser le changement
	}else{
		*pResult = 1;	// TRUE = interdire le changement
	}
}
/////////////////////////////////////////////////////////////////////////////
// Choix de la couleur de remplissage des surfaces:
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnButton1() 
{
	// TODO: Add your control notification handler code here
	// Déclencher le dialogue de choix de la couleur:
	CSourisView	*pView	=	pSheet->pSview;
	TGraAttr	*GrAtt = pView->DocSysCo->GrAtt;
	CColorDialog ColDlg(GrAtt->Rempliss, 0, NULL);
	int ret;
	ret = ColDlg.DoModal();
	if (ret == IDOK){
		// Couleur choisie:
		GrAtt->Rempliss = ColDlg.GetColor( );
	}else if (ret == IDCANCEL){
		int bidon = 2;
	}
}
/////////////////////////////////////////////////////////////////////////////
// Choix de la couleur des contours des surfaces:
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnButton2() 
{
	// TODO: Add your control notification handler code here
	CSourisView	*pView	=	pSheet->pSview;
	TGraAttr	*GrAtt = pView->DocSysCo->GrAtt;
	CColorDialog ColDlg(GrAtt->Contours, 0, NULL);
	int ret;
	ret = ColDlg.DoModal();
	if (ret == IDOK){
		// Couleur choisie:
		GrAtt->Contours = ColDlg.GetColor( );
	}else if (ret == IDCANCEL){
		int bidon = 2;
	}	
}
/////////////////////////////////////////////////////////////////////////////
// On vient de changer la valeur de l'Edit box mais on l'a pas encore
// affichée: c'est le momment de contrôler si la valeur est ok et de la
// transmettre le cas échéant au SPIN.
// L'epaisseur des contours des surfaces est ainsi toujours à jour entre
// les é contrôles.
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnUpdateEdit1() 
{
	int bidon = 0;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnChangeEdit1() 
{
	int bidon = 0;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnKillfocusEdit1() 
{
	// TODO: Add your control notification handler code here
	EpaissBox	=	(CEdit *)GetDlgItem(IDC_EDIT1);
	ASSERT(EpaissBox != NULL);
	CString	stval;
	EpaissBox->GetWindowText(stval);
	int newvalue	=	atoi(stval);

	EpaissSpin = (CSpinButtonCtrl*)GetDlgItem(IDC_SPIN1);
	ASSERT(EpaissSpin != NULL);
	if ( (newvalue <= 200) && (newvalue  >= 0)){
		// On met ) jour l'objet SPIN avec la valeur de la chaîne
		EpaissSpin->SetPos(newvalue);
	}else{
		// Au contraire, on remet la chaîne à la valeur du SPIN:
		newvalue = EpaissSpin->GetPos( );
		stval.Format("%d", newvalue);
		EpaissBox->SetWindowText(stval);
		MessageBox("Saisie anullée!", "Valeur incorrecte", MB_ICONEXCLAMATION );
	}	
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnSetfocusSpin1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	// TODO: Add your control notification handler code here
	EpaissBox	=	(CEdit *)GetDlgItem(IDC_EDIT1);
	ASSERT(EpaissBox != NULL);
	CString	stval;
	EpaissBox->GetWindowText(stval);
	int newvalue	=	atoi(stval);

	EpaissSpin = (CSpinButtonCtrl*)GetDlgItem(IDC_SPIN1);
	ASSERT(EpaissSpin != NULL);
	if ( (newvalue <= 200) && (newvalue  >= 0)){
		// On met ) jour l'objet SPIN avec la valeur de la chaîne
		EpaissSpin->SetPos(newvalue);
	}else{
		MessageBox("Saisie anullée!", "Valeur incorrecte", MB_ICONEXCLAMATION );
		// Au contraire, on remet la chaîne à la valeur du SPIN:
		newvalue = EpaissSpin->GetPos( );
		stval.Format("%d", newvalue);
		EpaissBox->SetWindowText(stval);
	}	
	*pResult = 0;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnClickSpin1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here	
	*pResult = 0;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CSheet1::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
/*	CPen CrayonR(PS_SOLID, 5, COLORREF(255,0,0));
	CPen *oldcrayon = dc.SelectObject(&CrayonR);
	dc.MoveTo(0,0);
	dc.LineTo(50,50);
	dc.SelectObject(oldcrayon);*/


	// Do not call CPropertyPage::OnPaint() for painting messages
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CBmpBut::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your code to draw the specified item
	int bidon = 0;
	CBitmapButton::DrawItem(lpDrawItemStruct);
	CDC	dc, *pDC;

	pDC	=	dc.FromHandle(lpDrawItemStruct->hDC);
	ModifBut(pDC);
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
HBRUSH CBmpBut::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CBitmapButton::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CBmpBut::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your message handler code here and/or call default
	
	CBitmapButton::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CBmpBut::OnNcPaint() 
{
	// TODO: Add your message handler code here
	int bidon = 0;	
	// Do not call CBitmapButton::OnNcPaint() for painting messages
}
