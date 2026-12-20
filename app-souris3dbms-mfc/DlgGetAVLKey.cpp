// DlgGetAVLKey.cpp : implementation file
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif
#define SOURIS

#ifndef SOURISDOC
	#include "sourisDoc.h"
#endif
#define SOURISDOC

#ifndef SOURISVIEW
	#include "sourisView.h"
#endif
#define SOURISVIEW

#ifndef CLASSB
	#include "classb.h"
#endif
#define CLASSB


#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif


	
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CDlgGetAVLKey :: ~CDlgGetAVLKey()
{
	int bidon = 1;
}
	
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
BOOL CDlgGetAVLKey:: OnInitDialog( )
{
	CDialog :: OnInitDialog();

	CButton *radio;
	radio = (CButton *)GetDlgItem(IDC_RADIO_AVL);
	radio->SetCheck(!IsAbT);
	radio = (CButton *)GetDlgItem(IDC_RADIO_ABT);
	radio->SetCheck(IsAbT);
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CDlgGetAVLKey dialog
CDlgGetAVLKey::CDlgGetAVLKey(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgGetAVLKey::IDD, pParent)
/////////////////////////////////////////////////////////////////////////////
{
	//{{AFX_DATA_INIT(CDlgGetAVLKey)
	m_KeyVal = 0.0;
	m_RepVal = 0.0;
	//}}AFX_DATA_INIT

	RefView	=	(CSourisView *)pParent;
	// Par défaut le dialogue "pointe" sur un objet
	// de type Arbre AVL et non AB
	IsAbT	=	0;
	CSourisDoc	*pDoc	=	RefView->GetDocument();
	Arbre	=	(TGenTree *)(pDoc->GetObjApp("Objet Arbre AVL n°1")->pObj);
}


void CDlgGetAVLKey::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgGetAVLKey)
	DDX_Text(pDX, IDC_EDIT_KEY_VALUE, m_KeyVal);
	DDX_Text(pDX, IDC_EDIT_KEY_REPLACE, m_RepVal);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgGetAVLKey, CDialog)
	//{{AFX_MSG_MAP(CDlgGetAVLKey)
	ON_BN_CLICKED(ID_INSKEY, OnInskey)
	ON_BN_CLICKED(ID_DELKEY, OnDelkey)
	ON_BN_CLICKED(IDC_RADIO_ABT, OnRadioAbt)
	ON_BN_CLICKED(IDC_RADIO_AVL, OnRadioAvl)
	ON_BN_CLICKED(ID_REPKEY, OnRepkey)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////////
// CDlgGetAVLKey message handlers											//
//////////////////////////////////////////////////////////////////////////////
void CDlgGetAVLKey::OnCancel() 
{
	// TODO: Add extra cleanup here
	CDialog::OnCancel();
}
//////////////////////////////////////////////////////////////////////////////
// Déclenchement de l'insertion de la clé dans l'arbre AVL ou bien AB selon	//
// la position des boutons de RADIO.										//
//////////////////////////////////////////////////////////////////////////////
void CDlgGetAVLKey::OnInskey() 
{
	short Retour;
	// TODO: Add your control notification handler code here
	// Récupérer les données du dialogue: retour=VRAI si ok
	BOOL bret = UpdateData( TRUE );

	TKeyObj *tko;

	// Remarque: l'arbre AB est indexé sur un TLong
	// alors que l'arbre AVL est indexé sur un TReel
	if (IsAbT){
		tko = new TKeyObj(new TLong((long)m_KeyVal), NULL);
	}else{
		tko = new TKeyObj(new TReel(m_KeyVal), NULL);
	}

	Retour = Arbre->InsKey(tko);

	if (Retour == KO){
		MessageBox( "Erreur d'insertion dans l'arbre AVL", "Erreur", 	MB_ICONEXCLAMATION);
	}else if (Retour == ADD_ATT){
		MessageBox( "Clé Existe déjà dans l'arbre AVL:Ajout ligne", "Information", MB_ICONINFORMATION);
	}
}
//////////////////////////////////////////////////////////////////////////////
// Déclenchement de l'effacement de la clé dans l'arbre AVL ou bien AB selon//
// la position des boutons de RADIO et selon que la clé existe ou non.		//
//////////////////////////////////////////////////////////////////////////////
void CDlgGetAVLKey::OnDelkey() 
{
	// TODO: Add your control notification handler code here
	// Récupérer les données du dialogue: retour=VRAI si ok
	BOOL bret = UpdateData( TRUE );
	TContenu *tc;

	if (IsAbT){
		tc = (TContenu *)new TLong((long)m_KeyVal);
	}else{
		tc = (TContenu *)new TReel(m_KeyVal);
	}
	if (Arbre->DelKey(tc) != OK){
		MessageBox( "Clé Inexistante dans l'arbre AVL", "Information", MB_ICONINFORMATION);
	}
	delete tc;
}
//////////////////////////////////////////////////////////////////////////////
// Déclenchement de la procédure de TEST de remplacement d'une valeur dans	//
// un arbre AVL dans un premier temps.										//
// Pour le remplacement dans un arbre AB, on attendra de voir si cela		//
// fonctionne dans le cas AVL.												//
// la position des boutons de RADIO et selon que la clé existe ou non.		//
//////////////////////////////////////////////////////////////////////////////
void CDlgGetAVLKey::OnRepkey() 
{
	// TODO: Add your control notification handler code here
	BOOL bret = UpdateData( TRUE );
	TContenu *tc1, *tc2;

	if (IsAbT){
		// Valeur à rechercher
		tc1 = (TContenu *)new TLong((long)m_KeyVal);
		// Valeur de remplacement
		tc2 = (TContenu *)new TLong((long)m_RepVal);
	}else{
		// Valeur à rechercher
		tc1 = (TContenu *)new TReel(m_KeyVal);
		// Valeur de remplacement
		tc2 = (TContenu *)new TReel(m_RepVal);
	}
	if (Arbre->RepKey(tc1, tc2) != OK){
		MessageBox( "Clé Inexistante dans l'arbre AVL", "Information", MB_ICONINFORMATION);
	}
	delete tc1;
	delete tc2;  // ???? pas delete tc2 car il est "pointé" :::::::
}
//////////////////////////////////////////////////////////////////////////////
// Lorsque l'on clique sur un des boutons de RADIO, cela "Switche" vers la	//
// position AVL ou bien AB selon le cas.									//
// ICI, on selectionne l'arbre AB.											//
//////////////////////////////////////////////////////////////////////////////
void CDlgGetAVLKey::OnRadioAbt() 
{
	// TODO: Add your control notification handler code here
	if (!IsAbT){
		IsAbT	=	!IsAbT;
		// Arbre AB:
		CSourisDoc	*pDoc	=	RefView->GetDocument();
		Arbre	=	(TGenTree *)(pDoc->GetObjApp("Objet Arbre AB n°1")->pObj);
		int bidon = 1;

	}
}
//////////////////////////////////////////////////////////////////////////////
// Lorsque l'on clique sur un des boutons de RADIO, cela "Switche" vers la	//
// position AVL ou bien AB selon le cas.									//
// ICI, on selectionne l'arbre AVL.											//
//////////////////////////////////////////////////////////////////////////////
void CDlgGetAVLKey::OnRadioAvl() 
{
	// TODO: Add your control notification handler code here
	if (IsAbT){
		IsAbT	=	!IsAbT;
		// Arbre AVL:
		CSourisDoc	*pDoc	=	RefView->GetDocument();
		Arbre	=	(TGenTree *)(pDoc->GetObjApp("Objet Arbre AVL n°1")->pObj);
		int bidon = 1;
	}
}
