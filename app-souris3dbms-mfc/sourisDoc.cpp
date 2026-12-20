// sourisDoc.cpp : implementation of the CSourisDoc class
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif
#define SOURIS

#ifndef SOURISDOC
	#include "sourisdoc.h"
#endif
#define SOURISDOC

#ifndef SOURISVIEW
	#include "sourisview.h"
#endif
#define SOURISVIEW

#ifndef PROCESS
	#include "process.h"
#endif
#define PROCESS


#ifndef APPLIRDBMS
	#include "applirdbms.h"
#endif



#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSourisDoc

IMPLEMENT_DYNCREATE(CSourisDoc, CDocument)

BEGIN_MESSAGE_MAP(CSourisDoc, CDocument)
	//{{AFX_MSG_MAP(CSourisDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSourisDoc construction/destruction
CSourisDoc::CSourisDoc()
{
	// TODO: add one-time construction code here
	GrObj	=	NULL;
	CtrlV	=	NULL;
	CtrlC	=	NULL;

	DicoNames	=	new TGBTree();
	DicoIdent	=	new TGBTree();

	m_tracker.m_rect.left = 10;
	m_tracker.m_rect.top = 10;
	m_tracker.m_rect.right = 101;
	m_tracker.m_rect.bottom = 101;
	m_bAllowInvert = FALSE;

	m_tracker.m_nStyle &= ~CRectTracker::dottedLine;
	m_tracker.m_nStyle ^= CRectTracker::solidLine;

	m_tracker.m_nStyle &= ~CRectTracker::solidLine;
	m_tracker.m_nStyle ^= CRectTracker::dottedLine;

	m_tracker.m_nStyle ^= CRectTracker::hatchedBorder;


	m_tracker.m_nStyle &= ~CRectTracker::resizeOutside;
	m_tracker.m_nStyle ^= CRectTracker::resizeInside;

	m_tracker.m_nStyle &= ~CRectTracker::resizeInside;
	m_tracker.m_nStyle ^= CRectTracker::resizeOutside;

}
/////////////////////////////////////////////////////////////////////////////
CSourisDoc::~CSourisDoc()
{
	if (GrObj) delete GrObj;
	if (CtrlV) delete CtrlV;
	if (CtrlC) delete CtrlC;
	// Destruction des dictionnaires:
	if (DicoIdent) delete DicoIdent;
	if (DicoNames) delete DicoNames;
}
/////////////////////////////////////////////////////////////////////////////
void CSourisDoc::DeleteContents( )
{
	return;
}

//////////////////////////////////////////////////////////////////////////////
// Création des diverses commandes utilisées.								//
// Elle sont crées 1 seule fois initialement, puis seront ensuite appelées	//
// en fonction des évènements. De même, elle ne seront détruites qu'une		//
// seule fois en fin de programme.											//
// - Les commandes de visualisation CtrlV.									//
// - Les commandes de saisies CtrlC.										//
//////////////////////////////////////////////////////////////////////////////
int CSourisDoc :: NewCommands ( )
{
	CtrlC	=	new TList();
	CtrlV	=	new TList();
	CtrlC->Append(NB_SAISIES);
	CtrlV->Append(NB_CMDVIEW);
	// Création des commandes:
	TCmd	*cmdi;
	// Polyline
	cmdi	=	PolyLigneCmd();
	CtrlC->SetAt(0, cmdi);

	// Circle
	cmdi	=	CircleCmd();
	CtrlC->SetAt(4, cmdi);

	// SNAP Mode
	cmdi	=	SnapCmd();
	CtrlC->SetAt(14, cmdi);

	// CHOOSE Color
	cmdi	=	ChooseColorCmd();
	CtrlC->SetAt(16, cmdi);


	// Zoom Win to Win
	cmdi	=	ZoomGenCmd();
	CtrlV->SetAt(6, cmdi);

	// Zoom précédent
	cmdi	=	ZoomPrevCmd();
	CtrlV->SetAt(7, cmdi);

	// Choix de la FONTE courante
	cmdi	=	ChooseFontCmd();
	CtrlV->SetAt(5, cmdi);

	// Selection d'une clé à Insérer ou Détruire dans l'arbre AVL
	cmdi	=	AddDelTreeKeyCmd();
	CtrlV->SetAt(2, cmdi);

	// Selection d'une clé à Insérer ou Détruire dans l'arbre AB
	cmdi	=	AddDelABKeyCmd();
	CtrlV->SetAt(3, cmdi);

	return 0;	// Ok
}

#define		BLACK	0
#define		WHITE	1


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
class TRINODE2 : public TGraphNode
{
	public:
		short	Color;

		TRINODE2(CString st, TGBTree *DicI, TGBTree *DicN, short col = WHITE):
			TGraphNode(st, DicI, DicN)
		{
			Color = col;
		};
};
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
class SOLUTION : public TContenu
{
	public:
		// Pour chaque Solution:
		short	np[2],		//	Nombre Node de chaque Couleur (WHITHE & BLACK)
				eq1,		//	Nombre d'équations de type 1
				eq2,		//	Nombre d'équations de type 2
				eq3,		//	Nombre d'équations de type 3
				eq4;		//	Nombre d'équations de type 4

		SOLUTION(short *npt = NULL, short ne1 = 0, short ne2 = 0, short ne3 = 0, short ne4 = 0){
			if (!npt) return;
			np[WHITE]	=	npt[WHITE];
			np[BLACK]	=	npt[BLACK];
			eq1	=	ne1;
			eq2	=	ne2;
			eq3	=	ne3;
			eq4	=	ne4;
		};
		virtual	short	operator ==	(TContenu& obj);

		// ------- pour l'instanciabilité -------
		// Pas de fonctionnalité implémentée pour les virtuelles pures
		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};

};
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
short SOLUTION :: operator ==	(TContenu& obj)
{
	SOLUTION	*sol	=	(SOLUTION *)&obj;

	if (
		(np[WHITE] == sol->np[WHITE]) &&
		(np[BLACK] == sol->np[BLACK]) &&
		(eq1 == sol->eq1) &&
		(eq2 == sol->eq2) &&
		(eq3 == sol->eq3) &&
		(eq4 == sol->eq4)
	   ){
		return 1;	// Egales donc VRAI
	}else{
		return 0;	// différentes donc FAUX
	}
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
class STEINGRAPH : public TGraphe
{
	public:
		short	nvr;	// Nombre de villes "réélles"
		short	np[2],	//	Nombre Node de chaque Couleur (WHITHE & BLACK)
				eq1,		//	Nombre d'équations de type 1
				eq2,		//	Nombre d'équations de type 2
				eq3,		//	Nombre d'équations de type 3
				eq4;		//	Nombre d'équations de type 4

		// Liste des solutions possibles et distinctes:
		// De classe "SOLUTION"
		TList	*LsSol;

		// Constructeur
		STEINGRAPH(short nvilles)
		{
			nvr			=	nvilles;
			Oriented	=	1;
			eq1 = eq2	=	eq3 = eq4 = 0;
			np[WHITE]	=	np[BLACK]	=	0;
			LsSol		=	new TList();
		};

		// Constructeur
		~STEINGRAPH( )
		{
			delete LsSol;
		};
		short MakeTriConnect(TRINODE2 *ctrc, int color1, int color2, TGraphArc **a1, TGraphArc **a2, TRINODE2 **e1, TRINODE2 **e2);
		// Fonction récusrsive d'extension du graphe des équations de STEINER:
		short GenNext3(
				TAtom* ArcC,
				short npt[2],
				short ne1, 
				short ne2, 
				short ne3, 
				short ne4);
		// Initialisation du Graphe de STEINER: 1ere possibilité
		short STEINER1();
		// Initialisation du Graphe de STEINER: 2nde possibilité
		short STEINER2();
		short STEINER3();
		short	VerifStockeSol(short npt[2], short ne1, short ne2, short ne3, short ne4);
		
		short	DelOldArcs (TGraphArc	*a1, TGraphArc	*a2, short flg);
		short	DelOldNodes(TRINODE2	*n1, TRINODE2	*n2, short *npt);

		// Vider le Graphe sans supprimer les solutions déjà acquises et
		// sans remettre le compteur de solutions à zéro:
		short	EmptyGraph();
};

//////////////////////////////////////////////////////////////////////////////
// Détruit le Graphe associé à l'objet de STEINER.							//
// Par contre, les caractéristiques de l'objet restent intactes.			//
// Quant aux solutions déjà stockées, elles ne disparaissent pas.			//
//////////////////////////////////////////////////////////////////////////////
short	STEINGRAPH :: EmptyGraph( )
{
	// Destruction des Dictionnaires et Listes:
	// Ceci a pour conséquence la destruction complète du Graphe
	delete DicoNodesI;
	delete DicoNodesN;
	delete DicoArcsI;
	delete DicoArcsN;
	delete Nodes;
	delete Arcs;
	// Recrééer des Dictionnaires et listes Vides:
	Nodes			=	new TList();
	Arcs			=	new TList();
	DicoNodesI		=	new TGBTree();	// Arbre AVL dico recherche Nodes by Id
	DicoNodesN		=	new TGBTree();	// Arbre AVL dico recherche Nodes by Name
	DicoArcsI		=	new TGBTree();
	DicoArcsN		=	new TGBTree();


	return OK;
}

//////////////////////////////////////////////////////////////////////////////
// Scanne le Graphe et compte le nombre de point "blancs" et d'extremités	//
// "Noires" qui seraient non connectées.									//
// Retourne:																//
// 0 : le graphe est possible et OK.										//
// 1 : le graphe n'est pas complet, il est encore possible de le compléter.	// 
// 2 : le graphe n'est pas possible											//
//																			//
//																			//
// Le princeipe est le suivant:												//
// - Le nombre de blancs doit être exactement de "nvr" villes réelles.		//
// - Tous les nodes "Noirs" doivent posséder au - 3 connexions. Pour cela	//
//   il suffira de sommer Cardinal() des arcs entrants et sortants. Comme	//
//   le graphe est orienté, on doit avoir un nombre >=3.					//
//   Dans ce cas c'est OK et on doit stocker:								//
//   - le nombre de villes "Noires"											//
//   - Les nombres d'équations rencontrées pour les cas 1,2,3,4.			//
//																			//
// - Si npt[WHITE] est < nvr et que npt[BLACK] < nvr-2, on peut continuer	//
//   et on considère que l'on a pas encore planté.							//
//																			//
// - Si npt[BLACK] > nvr-2, c'est planté, ou encore si on a la formule:		//
//   Nblancs + NbExtBlacks*2 > nvr, car cela signifie que les extrémités	//
//   "Noire" finissent au mieu par rajouter 2 blancs.						//
//////////////////////////////////////////////////////////////////////////////
short	STEINGRAPH :: VerifStockeSol(short npt[2], short ne1, short ne2, short ne3, short ne4)
{
	long		i, nb;
	TList		*LsN; //, *LstLig, *LstAtt;
	TRINODE2	*ti;
	short		NextBlk = 0;
	long		narc;


	// On ne peut pas avoir plus de point BLACK que WHITE car
	// on a toujours une équation BETA au début (au - une).
	// Et ensuite on a soit des BETA soit une ou plusieurs GAMA
	if (npt[BLACK] > npt[WHITE]) return STOP;
	if (npt[BLACK] > nvr-2) return STOP;						// KO
	if (npt[WHITE] > nvr)	return STOP;						// KO

//	if (ne2 >= 2*(ne3+1))	return STOP;						// KO


	if ((npt[WHITE] == nvr) && (npt[BLACK] <= nvr-2)){
		nb = nb;
	}
	
	
	LsN	=	(TList *)DicoNodesI->LsNode;
	nb	=	LsN->Cardinal();
	TKeyObj	*ki;
/*
	for (i = 0; i < nb; i++){
		ki	=	(TKeyObj *)DicoNodesI->GotObj(i);
		ti	=	(TRINODE2 *)(&((*ki->LstData)[0][0]));
		if (ti->Color == BLACK){
			// Contrôller le nombre d'arcs entrants/sortant du node
			narc = ti->ArcIn->Cardinal() + ti->ArcOut->Cardinal();
			if (narc < 3){
				NextBlk++;
			}
		}
	}*/
	if (2*NextBlk + npt[WHITE] > nvr) return STOP;				// KO
	if ((npt[WHITE] == nvr) && (NextBlk == 0)){
		// Contrôle de cohérence: normalement toutes les solutions
		// SAUF ERREUR doivent vérifier les caractéristiques suivantes
		// ne1+ne2+ne3 == npt[BLACK] (nombre de points de STEINER)
		// 3*ne1+2*ne2+1*ne3-2*ne4 == nvr (nombre de villes réelles)
		if (ne1+ne2+ne3 != npt[BLACK]){
			int bidon = 1; // Problème
		}
		if (3*ne1+2*ne2+1*ne3-2*ne4 != nvr){
			int bidon = 1; // Problème
		}


		// Sotcker la solution n° nsol:
		SOLUTION	*soli;
		soli	=	new SOLUTION(npt, ne1, ne2, ne3, ne4);
		long	i, n = LsSol->Cardinal();
		for (i = n-1; i >=0; i--){
			if (*soli == (*LsSol)[i]){
				i	=	-2;
				break;	// Existe déjà=> ne pas la "doubler"
			}
		}
		if (i >=-1){
			// La solution n'existe pas déjà => la sauvegarder
			LsSol->Append(new TAtom(soli));
		}else{
			// La solution a déjà été stockée => l'effacer
			delete soli;
		}
		return OK;	// OK
	}
	return NEXT;		// CONTINUER
}

//////////////////////////////////////////////////////////////////////////////
//																			//
// DESTRUCTION des 2 Nodes créés précedement dans l'algorithme de calcul des//
// Equations de STEINER.													//
//																			//
// Pour détruire physiquement les Nodes, il faut détruire toutes leur		//
// références:																//
// OR, ils sont référencés dans:											//
// - Le Dictionnaire indexé par Id numérique.								//
// - Le Dictionnaire indexé par Id texte.									//
//																			//
// Eventuellement, ils pourraient être référencés dans le "container liste"	//
// globale des Nodes du Graphe "Nodes", MAIS ces liste "Nodes" (et "Arcs")	//
// ne sont pas gérées et remplies lorsque l'on décide d'utiliser les Graphes//
// avec des Dictionnaires de recherche plutôt que des listes.				//
//																			//
// En conclusion, un Node est référencé par:								//
// - Une fois dans le dictionnaire de recherche des Arcs, indexé par Id		//
//   numérique "DicoArcsI"													//
// - Une fois dans le dictionnaire de recherche des Arcs, indexé par texte	//
//   "DicoArcsN"															//
// SOIT, 2 fois au TOTAL.													//
//																			//
// Par ailleurs, il faut noter que la destruction des objets de classe		//
// TGraphNode effectue une destruction des "Containers Listes" "ArcOut" et	//
// "ArcIn", qui ne détruisent pas forcément physiquement les Arcs car ils	//
// sont référencés ailleurs, mais qui réduisent le nombre de références des	//
// Arcs.																	//
//////////////////////////////////////////////////////////////////////////////
short	STEINGRAPH :: DelOldNodes(TRINODE2 *n1, TRINODE2 *n2, short *npt)
{
	TContenu	*tcl, *tcs;
	TLong		tl;
	TString		ts;
	short		Retour = 0;

	tcl = (TContenu *)(&tl);
	tcs = (TContenu *)(&ts);

	// Remarque: on ne détruit le Node que si il ne possède plus d'arc sortant:

	if (n1->ArcOut->Cardinal() == 0){
		npt[n1->Color]--;
		// Destruction de l'Id numérique du Node n°1 dans le dictionnaire
		// de recherche des Nodes indexé par Id numériques:
		tl	=	TLong(n1->IdNode);
		DicoNodesI->DelKey(tcl);
		// Destruction de l'Id texte du Node n°1 dans le dictionnaire
		// de recherche des Nodes indexé par Id texte:
		ts	=	TString(n1->NmNode);
		DicoNodesN->DelKey(tcs);
		Retour += 1;
	}

	if (!n2){
		return Retour;
	}
	if (n2->ArcOut->Cardinal() == 0){
		npt[n2->Color]--;
		// Destruction de l'Id numérique du Node n°2 dans le dictionnaire
		// de recherche des Nodes indexé par Id numériques:
		tl	=	TLong(n2->IdNode);
		DicoNodesI->DelKey(tcl);
		// Destruction de l'Id texte du Node n°2 dans le dictionnaire
		// de recherche des Nodes indexé par Id texte:
		ts	=	TString(n2->NmNode);
		DicoNodesN->DelKey(tcs);
		Retour+=2;
	}
	return Retour;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
// DESTRUCTION des 2 Arcs créés précedement dans l'algorithme de calcul des	//
// Equations de STEINER.													//
//																			//
// Pour détruire physiquement les Arcs, il faut détruire toutes leur		//
// références:																//
// OR, ils sont référencés dans:											//
// - Le Dictionnaire indexé par Id numérique.								//
// - Le Dictionnaire indexé par Id texte.									//
// - Le "Container liste" des Arcs En sortie du Node "FromNode"				//
// - Le "Container liste" des Arcs En Entrée du Node "ToNode"				//
//																			//
// Eventuellement, ils pourraient être référencés dans le "container liste"	//
// globale des Arcs du Graphe "Arcs", MAIS ces liste "Arcs" (et "Nodes") ne	//
// sont pas gérées et remplies lorsque l'on décide d'utiliser les Graphes	//
// avec des Dictionnaires de recherche plutôt que des listes.				//
//																			//
// En conclusion, un Arc est référencé par:									//
// - Une fois dans la liste des Arcs Sortants (ArcOut) du Node "FromNode",	//
//   soit, "FromNode->ArcOut".												//
// - Une fois dans la liste des Arcs Entrants (ArcIn) du Node "ToNode",		//
//   soit, "ToNode->ArcIn".													//
// - Une fois dans le dictionnaire de recherche des Arcs, indexé par Id		//
//   numérique "DicoArcsI"													//
// - Une fois dans le dictionnaire de recherche des Arcs, indexé par texte	//
//   "DicoArcsN"															//
//																			//
// SOIT, 4 fois au TOTAL.													//
// Par ailleurs, le destructeur de la classe TGraphArc ne procède pas à la	//
// destruction des Nodes "FromNode" et "ToNode" qu'il faut détruire			//
// explicitement.															//
//																			//
// Comme on a 2 Arcs:														//
// - Un qui va du centre--->a1												//
// - Un qui va du centre--->a2												//
// Et que l'on ne veut pas détruire le node centre, il en résulte que les	//
// 2 Arcs restent référencés par le "Container Liste" "ArcOut" du Node du	//
// Centre.																	//
// Outre la destruction des 2 arcs (dans la présente fonction) et des 2		//
// Nodes (dans la fonction DelOdlNodes()), il est nécessaire de retrouver	//
// Les 2 Arcs dans le Node "FromNode" Commun à a1 et a2 (liste				//
// FromNode->ArcOut), et de détruire ces référecnes d'arc de sortie.		//
//////////////////////////////////////////////////////////////////////////////
static long ttt = 0;
short	STEINGRAPH :: DelOldArcs(TGraphArc *a1, TGraphArc *a2, short flg)
{
	ttt++;
	// Destruction de l'Arc n°1:
	if ((flg == 1) || (flg == 3)) DelArc(a1);
	// Destruction de l'Arc n°2:
	if ((flg == 3) || (flg == 2)) DelArc(a2);
	return OK;
}
/////////////////////////////////////////////////////////////////////////////
// le TAtom ArcC est un TAtom cotenant l'Arc courrant.
/////////////////////////////////////////////////////////////////////////////
short	STEINGRAPH :: GenNext3(
				TAtom *ArcC,
				short npt[2],
				short ne1, 
				short ne2, 
				short ne3, 
				short ne4)
{
	short		Ret = 2;
	TGraphArc	*a1, *a2;
	CString		stn1, stn2, sta1, sta2;
	TRINODE2	*n1, *n2, *ctnext, *center;
	TGraphArc	*Ac;
	TAtom		*As = NULL;


	if (npt[WHITE] >= nvr) return Ret;
	Ac	=	(TGraphArc *)ArcC->fils;
	if (ArcC->os){
		As	=	ArcC->os;
	}
	center	=	(TRINODE2 *)Ac->FromNode;
	ctnext	=	(TRINODE2 *)Ac->ToNode;

	if (center->Color == BLACK){
		if (ctnext->Color == BLACK){
			// Précédent=BLACK center= BLACK: On peut avoir un des
			// cas de figure suivants avec toujours un centre noir:
			// - Equation GAMA (3 noirs 1 blanc) : 'ne3'
			// - Equation BETA (2 noirs 2 blancs): 'ne2' 

			// On essaye une BETA:
			MakeTriConnect(ctnext, WHITE, WHITE, &a1, &a2, &n1, &n2);
			ne2++;

			// Vérification si on doit dépiler ou continuer:
			if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == NEXT){
				// On appelle la récursivité pour l'Arc suivant du même centre
				if (As) GenNext3(As, npt, ne1, ne2, ne3, ne4);
			}else{
				DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
				ne2--;
				return Ret;
			}


			// Si la solution est à poursuivre, on appelle la récursivité
			// sur le 1er des 2 Arc créés sur le centre ctnext
			if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == NEXT){
				ArcC	=	(TAtom *)ctnext->ArcOut->GotAt(0);
				GenNext3(ArcC, npt, ne1, ne2, ne3, ne4);
			}else{
				// Si c'est 2=KO, ce n'est pas la peine d'essayer blanc+noir
				// donc on sort!
				DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
				ne2--;
				return Ret;
			}
			if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == STOP){
				DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
				ne2--;
				return Ret;
			}

			// On détruit les 2 Nodes et on essaye la solution suivante:
			// 1 Noir+ 1 Blanc:
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			ne2--;

			MakeTriConnect(ctnext, BLACK, WHITE, &a1, &a2, &n1, &n2);
			ne3++;
			
			if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == 1){
				// On appelle la récursivité pour l'Arc suivant du même centre
				if (As) GenNext3(As, npt, ne1, ne2, ne3, ne4);
			}else{
				DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
				ne3--;
				return Ret;
			}
			// Si la solution est à poursuivre, on appelle la récursivité
			// sur le 1er des 2 Arc créés sur le centre ctnext
			if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == 1){
				ArcC	=	(TAtom *)ctnext->ArcOut->GotAt(0);
				GenNext3(ArcC, npt, ne1, ne2, ne3, ne4);
			}else{
				// Si c'est 2=KO, ce n'est pas la peine d'essayer blanc+noir
				// donc on sort!
				DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
				ne3--;
				return Ret;
			}
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			ne3--;
			return Ret;
		}else{
			// Le centre précédent est NOIR le nouveau Blanc:
			// Cas particulier on ne crée qu'un ARC entre le BLANC et
			// le suivant qui ne peut être que NOIR: changement
			// d'equi-potentielle

			MakeTriConnect(ctnext, BLACK, WHITE, &a1, &a2, &n1, &n2);

			if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == 1){
				// On appelle la récursivité pour l'Arc suivant du même centre
				if (As) GenNext3(As, npt, ne1, ne2, ne3, ne4);
			}else{
				DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
				return Ret;
			}
			// Si la solution est à poursuivre, on appelle la récursivité
			// sur le 1er des 2 Arc créés sur le centre ctnext
			if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == 1){
				ArcC	=	(TAtom *)ctnext->ArcOut->GotAt(0);
				GenNext3(ArcC, npt, ne1, ne2, ne3, ne4);
			}else{
				// Si c'est 2=KO, ce n'est pas la peine d'essayer blanc+noir
				// donc on sort!
				DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
				return Ret;
			}
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			return Ret;
		}
	}else{
		// Le centre precedent est Blanc, le centre courant Noir
		// Pour le Node suivant, on peut donc avoir, 2 Noirs ou
		// 1 Blanc + 1 Noir
		MakeTriConnect(ctnext, BLACK, WHITE, &a1, &a2, &n1, &n2);
		ne2++;
		
		if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == 1){
			// On appelle la récursivité pour l'Arc suivant du même centre
			if (As) GenNext3(As, npt, ne1, ne2, ne3, ne4);
		}else{
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			ne2--;
			return Ret;
		}

		if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == NEXT){
			ArcC	=	(TAtom *)ctnext->ArcOut->GotAt(0);
			GenNext3(ArcC, npt, ne1, ne2, ne3, ne4);
		}else{
			// Si c'est 2=KO, ce n'est pas la peine d'essayer blanc+noir
			// donc on sort!
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			ne2--;
			return Ret;
		}

		DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
		ne2--;
		MakeTriConnect(ctnext, BLACK, BLACK, &a1, &a2, &n1, &n2);
		ne3++;
		if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == NEXT){
			// On appelle la récursivité pour l'Arc suivant du même centre
			if (As) GenNext3(As, npt, ne1, ne2, ne3, ne4);
		}else{
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			ne3--;
			return Ret;
		}
		
		// Si la solution est à poursuivre, on appelle la récursivité
		// sur le 1er des 2 Arc créés sur le centre ctnext
		if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == NEXT){
			ArcC	=	(TAtom *)ctnext->ArcOut->GotAt(0);
			GenNext3(ArcC, npt, ne1, ne2, ne3, ne4);
		}else{
			// Si c'est 2=KO, ce n'est pas la peine d'essayer blanc+noir
			// donc on sort!
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			ne3--;
			return Ret;
		}
		if ((Ret = VerifStockeSol(npt, ne1, ne2, ne3, ne4)) == STOP){
			DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
			ne3--;
			return Ret;
		}
		DelOldArcs (a1, a2, DelOldNodes(n1, n2, npt));
		ne3--;
	}
	return Ret;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
short TESTSTEIN()
{
	FILE	*f;
	short	nv	=	13, i;

	STEINGRAPH *stgr = new STEINGRAPH(nv);

	for (i = nv; i < 17; i++){
		// Mettre à jour le nombre de villes "réeeles"
		stgr->nvr	=	i;
		// Recherche des Solutions avec les 3 cas de figure initiaux:

/*		stgr->STEINER1();
		stgr->EmptyGraph( );
		ttt = 0;
		TGraphNode::nxt = 0;
		TGraphArc::nxt = 0;*/

		stgr->STEINER2();
		stgr->EmptyGraph( );

/*		TGraphNode::nxt = 0;
		TGraphArc::nxt = 0;
		stgr->STEINER3();
		stgr->EmptyGraph( );*/
	}
	
	f = (FILE *)fopen("C:\\Msdev\\Projects\\Souris2DBMS\\STEINBIS.DAT", "w+");

	if (nv <= 4){
		fprintf(f, " --------------------------------------------------------------------\n");
		fprintf(f, "\t\t\t\t RAPPORT des SOLUTIONS de STEINER\n");
		fprintf(f, " --------------------------------------------------------------------\n\n");
		fprintf(f, " ====================================================================\n");
		fprintf(f, "| i  | NV | NP |Type 1  |Type 2  |Type 3  |Type 4  |Ctrl 1  |Ctrl 2  |\n");
		fprintf(f, " ====================================================================\n");
	}

	TList		*lsout = stgr->LsSol;
	long		s, ns = lsout->Cardinal();
	SOLUTION	*si;
	short		lastnb = -1, isol;
	for (s = 0; s < ns; s++){
		si	=	(SOLUTION *)(&(*lsout)[s]);
		if (lastnb != si->np[WHITE]){
			isol = 0;
			if (lastnb != -1){
				fprintf(f, " --------------------------------------------------------------------\n");
			}
		}
		fprintf(f, "| %0.2d | %0.2d | %0.2d |  %0.3d   |  %0.3d   |  %0.3d   |  %0.3d   |  %0.3d   |  %0.3d   |\n",
			isol++, si->np[WHITE], si->np[BLACK],
			si->eq1, si->eq2, si->eq3, si->eq4,
			si->eq1 + si->eq2 + si->eq3,
			si->eq1*3 + si->eq2*2 + si->eq3*1 - si->eq4*2);
		lastnb = si->np[WHITE];
	}
	fprintf(f, " ====================================================================\n");

	fclose(f);
	delete stgr;
	return OK;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
short STEINGRAPH :: STEINER1()
{
	short	Ret = KO;
	TRINODE2	*e1, *e2, *e3, *ctrc;
	// Combinaison initiale=cas 1: 1 "Noir" entouré de 3 "Blancs"
	ctrc	=	new TRINODE2("Center1", DicoNodesI, DicoNodesN, BLACK);
	e1		=	new TRINODE2("Extrem1", DicoNodesI, DicoNodesN);
	e2		=	new TRINODE2("Extrem2", DicoNodesI, DicoNodesN);
	e3		=	new TRINODE2("Extrem3", DicoNodesI, DicoNodesN);
	AddArc(ctrc, e1, "(ce->e1)");
	AddArc(ctrc, e2, "(ce->e2)");
	AddArc(ctrc, e3, "(ce->e3)");
	eq1	=	eq2	=	eq3	=	eq4	=	0;
	eq1 = 1;			// On commence avec une équation de type 1
	np[WHITE]	=	3;	// Et avec 3 point Blancs
	np[BLACK]	=	1;	// Et un point Noir au centre
	Ret	=	GenNext3((TAtom *)ctrc->ArcOut->GotAt(0), np, eq1, eq2, eq3, eq4);
	return OK;
}

/////////////////////////////////////////////////////////////////////////////
// Construire la connnection du centre existant avec deux nouveaux noeuds
// à créer
/////////////////////////////////////////////////////////////////////////////
short STEINGRAPH :: MakeTriConnect(TRINODE2 *ctrc, int color1, int color2,
								   TGraphArc **a1, TGraphArc **a2,
								   TRINODE2	 **e1, TRINODE2  **e2)
{
	CString		stn1, stn2, sta1, sta2, stcol2;
	int stop = FALSE;
	
	// Ne pas créer de centre blanc
	if (ctrc->Color == WHITE){
		color1 = BLACK;
		stop = TRUE;
	}

	if (color1 == WHITE){
		stcol2 = "W";
	}else{
		stcol2 = "B";
	}
	sta1.Format("(%s->%s%0.3ld",	ctrc->NmNode, stcol2, np[color1]);
	stn1.Format("%s%0.3d",	stcol2, np[color1]);
	*e1		=	new TRINODE2(stn1,	DicoNodesI,	DicoNodesN, color1);
	np[color1]++;
	*a1	=	AddArc(ctrc, *e1, sta1);

	if (stop){
		*e2 = NULL; *a2 = NULL;
		return OK;
	}

	if (color2 == WHITE){
		stcol2 = "W";
	}else{
		stcol2 = "B";
	}
	sta2.Format("(%s->%s%0.3ld",	ctrc->NmNode, stcol2, np[color2]);
	stn2.Format("%s%0.3d",	stcol2, np[color2]);
	*e2		=	new TRINODE2(stn2,	DicoNodesI,	DicoNodesN, color2);
	np[color2]++;
	*a2	=	AddArc(ctrc, *e2, sta2);

	return OK;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
short STEINGRAPH :: STEINER2()
{
	short	Ret = KO;
	TRINODE2	*e1, *e2, *e3, *ctrc;
	CString		stnc, stn1, stn2, stn3, sta1, sta2, sta3;


	// Combinaison initiale=cas 2: 1 "Noir" entouré de 2 "Blancs" + 1 Noir
	stnc.Format("B%0.3d",	np[BLACK]);
	ctrc	=	new TRINODE2(stnc,	DicoNodesI,	DicoNodesN, BLACK);
	np[BLACK]++;

	sta1.Format("(B%0.3d->B%0.3ld",	np[BLACK]-1, np[BLACK]);

	stn1.Format("B%0.3d",	np[BLACK]);
	e1		=	new TRINODE2(stn1,	DicoNodesI,	DicoNodesN, BLACK);
	np[BLACK]++;

	sta2.Format("(B%0.3d->W%0.3ld",	np[BLACK]-2, np[WHITE]);

	stn2.Format("W%0.3d",	np[WHITE]);
	e2		=	new TRINODE2(stn2,	DicoNodesI,	DicoNodesN);
	np[WHITE]++;

	sta3.Format("(B%0.3d->W%0.3ld",	np[BLACK]-2, np[WHITE]);

	stn3.Format("W%0.3d",	np[WHITE]);
	e3		=	new TRINODE2(stn3,	DicoNodesI,	DicoNodesN);
	np[WHITE]++;


	// Nouveau: pour les 2 point blanc initiaux on crée des arcs entrant
	// et non sortants du centre, pour que lors des explorations suivantes
	// on ne reparte pas vers les blancs qui sont les extremités d'une
	// equipotentielle.
	AddArc(ctrc, e1,   sta1);
	AddArc(e2,   ctrc, sta2);
	AddArc(e3,   ctrc, sta3);
	eq1	=	eq2	=	eq3	=	eq4	=	0;
	eq2 = 1;			// On commence avec une équation de type 2
	np[WHITE]	=	2;	// Et avec 2 points Blancs
	np[BLACK]	=	2;	// Et 2 points Noirs (dont le centre)
	Ret	=	GenNext3((TAtom *)ctrc->ArcOut->GotAt(0), np, eq1, eq2, eq3, eq4);
	return OK;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
short STEINGRAPH :: STEINER3()
{
	short	Ret = KO;
	TRINODE2	*e1, *e2, *e3, *ctrc;
	// Combinaison initiale=cas 3: 1 "Noir" entouré de 3 "Noirs" + 1 Blanc
	ctrc	=	new TRINODE2("Center",	DicoNodesI,	DicoNodesN, BLACK);
	e1		=	new TRINODE2("Extrem1",	DicoNodesI,	DicoNodesN, BLACK);
	e2		=	new TRINODE2("Extrem2",	DicoNodesI,	DicoNodesN, BLACK);
	e3		=	new TRINODE2("Extrem3",	DicoNodesI,	DicoNodesN);
	AddArc(ctrc, e1, "(ce->e1)");
	AddArc(ctrc, e2, "(ce->e2)");
	AddArc(ctrc, e3, "(ce->e3)");
	eq1	=	eq2	=	eq3	=	eq4	=	0;
	eq3 = 1;			// On commence avec une équation de type 3
	np[WHITE]	=	1;	// Et avec 1 point Blanc
	np[BLACK]	=	3;	// Et 3 points Noirs (dont le centre)
	Ret	=	GenNext3((TAtom *)ctrc->ArcOut->GotAt(0), np, eq1, eq2, eq3, eq4);
	return OK;
}



#include <io.h>
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void TestFindFile( void )
{
	char	toto[3500];
    struct _finddata_t c_file;
    long hFile;
	CString	*st	=	new CString('\0', 3000);
	
	CFileDialog	fdlg( TRUE, "*", *st, 
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_LONGNAMES | OFN_EXPLORER | OFN_ALLOWMULTISELECT,
		NULL, NULL );
  
	fdlg.m_ofn.nMaxFile	=	3000;
	fdlg.DoModal();

	POSITION curpos = fdlg.GetStartPosition( );
	if (!curpos) return;
	CString curfile, curdir, reste;
	int		pfind, nfic = 0;


	CString	complet	= fdlg.GetPathName();
	pfind	=	complet.Find(fdlg.GetFileTitle());
	strncpy(toto, complet, pfind);
	toto[pfind] = '\0';
	while (curpos){
		nfic++;
		curfile =	fdlg.GetNextPathName( curpos );
		curdir	=	fdlg.GetPathName();
		pfind	=	curfile.Find(curdir);
		pfind	+=	curdir.GetLength();
		reste	=	curfile.Mid(pfind + 1);
	}

	char	mask[260];
	char	ficout[260];

	if (toto[strlen(toto) - 1] != '\\'){
		sprintf(mask, "%s\\*.*", toto);
		sprintf(ficout, "%s\\liste.txt", toto);
	}else{
		sprintf(mask, "%s*.*", toto);
		toto[strlen(toto)-1] = '\0';
		sprintf(ficout, "%s\\liste.txt", toto);
	}
	FILE *F = fopen(ficout, "w");

	// Find first any files in current directory
    if( (hFile = _findfirst( mask, &c_file )) == -1L ){
		fprintf(F, "No files in current directory!\n" );
	}else{
		if ((c_file.attrib != _A_SUBDIR) && strcmp(c_file.name, "liste.txt")){
			fprintf(F, "%s\n", c_file.name);
		}
		// Find the rest of the files
		while( _findnext( hFile, &c_file ) == 0 ){
			if ((c_file.attrib != _A_SUBDIR) && strcmp(c_file.name, "liste.txt")){
				fprintf(F, "%s\n", c_file.name);
			}
		}
		_findclose( hFile );
   }
   fclose(F);

   // On rouvre le fichier, puis on renomme un à 1 tous les fichiers en 127
   // caractères si le nom dépasse 127, sinon on le garde
   F = fopen(ficout, "r");
   char tampon[501], tampon2[501];
   int ln;
   while (fgets(tampon, 500, F)){
	   ln = strlen(tampon);
	   if (tampon[ln-1] == '\n'){
		   tampon[ln-1] = '\0';
	   }
	   ln = strlen(tampon);
	   if (ln >=127){
		   strcpy(tampon2, tampon);
		   tampon2[127] = '\0';
		   rename( tampon, tampon2);
	   }
   }
   fclose(F);
   return;
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
short CSourisDoc :: TEST_INTERS()
{

	/*************
	// debut TESTS intersection de 2 segs en 3D
	// avec informations de retour complètes
	TVect	a1(3), a2(3), b1(3), b2(3);
	unsigned long	retour;
	TVect	i1(3), i2(3);
	double	c1,c2;

	// Test n° 1: une intersection unique.
	a1.data[0][AXX]	=	100;
	a1.data[0][AXY]	=	100;
	a1.data[0][AXZ]	=	0;

	a2.data[0][AXX]	=	0;
	a2.data[0][AXY]	=	100;
	a2.data[0][AXZ]	=	100;

	b1.data[0][AXX]	=	100;
	b1.data[0][AXY]	=	100;
	b1.data[0][AXZ]	=	100;

	b2.data[0][AXX]	=	0;
	b2.data[0][AXY]	=	100;
	b2.data[0][AXZ]	=	0;

//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;
	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);


	// Test n° 2: deux droite parallèle mais confondues:
	// donc 2 intersections:
	a1.data[0][AXX]	=	100;
	a1.data[0][AXY]	=	100;
	a1.data[0][AXZ]	=	50;

	a2.data[0][AXX]	=	30;
	a2.data[0][AXY]	=	100;
	a2.data[0][AXZ]	=	50;

	b1.data[0][AXX]	=	70;
	b1.data[0][AXY]	=	100;
	b1.data[0][AXZ]	=	50;

	b2.data[0][AXX]	=	0;
	b2.data[0][AXY]	=	100;
	b2.data[0][AXZ]	=	50;

//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;

	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);

	// Test n° 3: deux droite parallèle mais NON confondues:
	// donc aucune intersections:
	// Fin test
	b1.data[0][AXZ]	=	70;
	b2.data[0][AXZ]	=	70;
//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;

	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);

	// Test n° 4: deux POINTS confondus:
	// donc 2 intersection=point:
	a1.data[0][AXX]	=	50;
	a1.data[0][AXY]	=	100;
	a1.data[0][AXZ]	=	50;
	b2 = b1 = a2 = a1;
//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;

	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);

	// Test n° 5: deux POINTS non confondus:
	// donc aucune intersection:
	a1.data[0][AXX]	=	50;
	a1.data[0][AXY]	=	100;
	a1.data[0][AXZ]	=	50;
	a2 = a1;
	b1.data[0][AXX]	=	70;
	b1.data[0][AXY]	=	100;
	b1.data[0][AXZ]	=	50;
	b2 = b1; 

//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;

	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);

	// Test n° 6: B=deux POINTS confondus et a2=B
	// donc aucune intersection:
	a2.data[0][AXX]	=	0;
	a2.data[0][AXY]	=	0;
	a2.data[0][AXZ]	=	0;
	b2 = b1 = a2;
	a1.data[0][AXX]	=	100;
	a1.data[0][AXY]	=	100;
	a1.data[0][AXZ]	=	100;

//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;

	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);

	// Test n° 7: segments en diagonale d'un cube:
	// donc une et une seule intersection en milieu de
	// chq segment
	a1.data[0][AXX]	=	100;
	a1.data[0][AXY]	=	100;
	a1.data[0][AXZ]	=	100;
	a2.data[0][AXX]	=	0;
	a2.data[0][AXY]	=	0;
	a2.data[0][AXZ]	=	0;
	b1.data[0][AXX]	=	100;
	b1.data[0][AXY]	=	100;
	b1.data[0][AXZ]	=	0;
	b2.data[0][AXX]	=	0;
	b2.data[0][AXY]	=	0;
	b2.data[0][AXZ]	=	100;

//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;

	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);

	// Test n° 8: A=deux POINTS confondus et b2=A
	// donc aucune intersection:
	b2.data[0][AXX]	=	0;
	b2.data[0][AXY]	=	0;
	b2.data[0][AXZ]	=	0;
	a2 = a1 = b2;
	b1.data[0][AXX]	=	100;
	b1.data[0][AXY]	=	100;
	b1.data[0][AXZ]	=	100;

//	retour = InterSegAddr(a1, a2, b1, b2, &al1, &al2, &inter1, &inter2);
//	if (inter1) delete inter1;
//	if (inter2) delete inter2;
//	if (al1)    delete al1;
//	if (al2)    delete al2;
	// FIN TEST d'inter de segments

	// même chose avec les références et le code retour complet:
	retour = InterSeg(a1, a2, b1, b2, c1, c2, i1, i2);
*********/



	// Test de l'intersection d'un segment sur une polyligne:
	TPolyLine *pol = new TPolyLine
		(
		 new TVect(0+200,0,0),
		 new TVect(200+200,300,0),
		 new TVect(300+200,100,0),
		 new TVect(500+200,400,0),
		 new TVect(600+200,200,0), NULL
		);

	// Ajout pour visualisation
	GrObj->Append(new TAtom(pol));

	
//	TVect w1 = TVect(2,2,0);
//	TVect w2 = TVect(3,3,0);
	TVect w1 = TVect(1,2,0);
	TVect w2 = TVect(6,4,0);
	TVect ptinter;

	int		titi;
	long	ipos;
	titi =
	InterLstPtIndice(
	 w1,
	 w2,
	 *pol,
	 ipos,
	 ptinter );

	// Test de décalage
	TList *lsres = new TList();
	short toto = DecalePoly (
		pol->LstPoints,
		10.0,	// dist = 10.0 de décalage
		1,		// à droite = TRUE
		lsres,	// liste vide mais créée en entrée pour stocker polyline décalée
		0.0	// double corr=10.0
		);

	TPolyLine *pol2 = new TPolyLine(lsres);
	pol2->PolyColor	=	RGB(255,0,0);

	// Ajout pour visualisation et verif
	GrObj->Append(new TAtom(pol2));


	TPolyLine *pol3 = new TPolyLine
		(
		 new TVect(900+200,700,0),
		 new TVect(1000+200,500,0),
		 new TVect(900+200,400,0),
		 new TVect(900+200,500,0),
		 new TVect(800+200,600,0), 
		 new TVect(900+200,200,0), 
		 NULL
		);

	// Ajout pour visualisation
	GrObj->Append(new TAtom(pol3));

	TList *lsres2 = new TList();
	toto = DecalePoly (
		pol3->LstPoints,
		5.0,	// dist = 10.0 de décalage
		1,		// à droite = TRUE
		lsres2,	// liste vide mais créée en entrée pour stocker polyline décalée
		0.0	// double corr=10.0
		);

	TPolyLine *pol4 = new TPolyLine(lsres2);
	pol4->PolyColor	=	RGB(255,0,0);
	GrObj->Append(new TAtom(pol4));


	pol3->Epaissir(5.0);
	pol3->PolyColor	=	RGB(0,255,0);
	pol3->Contour	=	1;

	TList *lsres3 = new TList();
	toto = DecalePoly (
		pol3->LstPoints,
		5.0,	// dist = 10.0 de décalage
		0,		// à droite = FALSE (GAUCHE=TRUE)
		lsres3,	// liste vide mais créée en entrée pour stocker polyline décalée
		0.0	// double corr=10.0
		);

	TPolyLine *pol5 = new TPolyLine(lsres3);
	pol5->PolyColor	=	RGB(255,0,0);
	GrObj->Append(new TAtom(pol5));
	
	
	return OK;
}


//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
UTI_TYPI	FmtINode[4]=
{
	{0, 0, ORA_INT,	10,	StdConvLong,		"|",			"NodeNo",	0},
	{0, 0, ORA_STR,	14,	StdConvChar,		"|",			"Nodename",	0},
	{0, 0, ORA_FLO,	13,	StdConvDouble,		"|",			"locX",		0},
	{0, 0, ORA_FLO,	13,	StdConvDouble,		NULL,			"locY",		0}
};
typedef struct ND{
	long	*NodeNo;
	char	*NodeName;
	double	*locX;
	double	*locY;
}NOD;

UTI_TYPI	FmtIArcs[4]=
{
	{0, 0, ORA_INT,	10,	StdConvLong,		"|",			"ArcNo",	0},
	{0, 0, ORA_STR,	14,	StdConvChar,		"|",			"Arcname",	0},
	{0, 0, ORA_INT,	13,	StdConvLong,		"|",			"FromNode",	0},
	{0, 0, ORA_INT,	13,	StdConvLong,		NULL,			"ToNode",	0}
};
typedef struct AR{
	long	*ArcNo;
	char	*ArcName;
	long	*FromNode;
	long	*ToNode;
}ARC;


#include "TabPage.h"
#include "ColPage.h"



//////////////////////////////////////////////////////////////////////////////
//																			//
// FONCTION test: on a ramené tabpage.cpp et .h et on lance cet objet dérivé//
// de CDialog.																//
//////////////////////////////////////////////////////////////////////////////
void CSourisDoc::FetchColumnInfo(LPCSTR lpszName)
{
	if (m_pColumnset)
	{
		if (m_pColumnset->IsOpen())
			m_pColumnset->Close();
		delete m_pColumnset;
		m_pColumnset = 0;
	}
	m_pColumnset = new CColumns(&m_Database);
	m_pColumnset->Open(NULL,NULL,lpszName,NULL,CRecordset::snapshot);
}
BOOL CSourisDoc::FetchTableInfo()
{
	m_pTableset = new CTables(&m_Database);

	// Must use char array for ODBC interface
	// (can simply hard code max size)
	char lpszType[64];

	strcpy(lpszType, "'TABLE'");
	if (m_bViews)
		strcat(lpszType, ",'VIEW'");
	if (m_bSystemTables)
		strcat(lpszType, ",'SYSTEM TABLE'");
	if (m_bSynonyms)
		strcat(lpszType, ",'ALIAS','SYNONYM'");

	if (!m_pTableset->Open(NULL,NULL,NULL,lpszType,CRecordset::snapshot))
	{
		delete m_pTableset;
		m_pTableset = NULL;
		m_Database.Close();
		return FALSE;
	}
	return TRUE;
}
void CSourisDoc::SetLevel(Level nLevel)
{
	m_nLevel = nLevel;
	UpdateAllViews(NULL);
}
void CSourisDoc::LaunchTabPage()
{
	return;	//    Mise en inactif car plante pour l'instant

	CPropertySheet  sheet(_T("Settings"));
	CTablePage      pageTable;
	CColumnPage     pageColumn;

	// initialize and add table settings page
	sheet.AddPage(&pageTable);
	pageTable.m_bSystemTables = m_bSystemTables;
	pageTable.m_bViews = m_bViews;
	pageTable.m_bSynonyms = m_bSynonyms;

	// initialize and add column info settings page
	sheet.AddPage(&pageColumn);
	pageColumn.m_bLength = m_bLength;
	pageColumn.m_bPrecision = m_bPrecision;
	pageColumn.m_bNullability = m_bNullability;

	// execte property sheet and update settings
	if (sheet.DoModal() == IDOK) {
		BOOL    bTableModified = FALSE;
		BOOL    bColumnModified = FALSE;

		if (m_bSystemTables != pageTable.m_bSystemTables)
		{
			m_bSystemTables = pageTable.m_bSystemTables;
			AfxGetApp()->WriteProfileInt(_T("TableSettings"),
				_T("SystemTables"),m_bSystemTables);
			bTableModified = TRUE;
		}
		if (m_bViews != pageTable.m_bViews)
		{
			m_bViews = pageTable.m_bViews;
			AfxGetApp()->WriteProfileInt(_T("TableSettings"),
				_T("Views"),m_bViews);
			bTableModified = TRUE;
		}
		if (m_bSynonyms != pageTable.m_bSynonyms)
		{
			m_bSynonyms = pageTable.m_bSynonyms;
			AfxGetApp()->WriteProfileInt(_T("TableSettings"),
				_T("Synonyms"),m_bSynonyms);
			bTableModified = TRUE;
		}
		if (m_bLength != pageColumn.m_bLength)
		{
			m_bLength = pageColumn.m_bLength;
			AfxGetApp()->WriteProfileInt(_T("ColumnInfoSettings"),
				_T("Length"),m_bLength);
			bColumnModified = TRUE;
		}
		if (m_bPrecision != pageColumn.m_bPrecision)
		{
			m_bPrecision = pageColumn.m_bPrecision;
			AfxGetApp()->WriteProfileInt(_T("ColumnInfoSettings"),
				_T("Precision"),m_bPrecision);
			bColumnModified = TRUE;
		}
		if (m_bNullability != pageColumn.m_bNullability)
		{
			m_bNullability = pageColumn.m_bNullability;
			AfxGetApp()->WriteProfileInt(_T("ColumnInfoSettings"),
				_T("Nullability"),m_bNullability);
			bColumnModified = TRUE;
		}

		// check for table modification first
		if (bTableModified)
		{
			// close and delete any open recordsets
			if (m_pTableset)
			{
				if (m_pTableset->IsOpen())
					m_pTableset->Close();
				delete m_pTableset;
				m_pTableset = 0;
			}
			if (m_pColumnset)
			{
				if (m_pColumnset->IsOpen())
					m_pColumnset->Close();
				delete m_pColumnset;
				m_pColumnset = 0;
			}

			// refresh table data
			FetchTableInfo();
			SetLevel(levelTable);
			UpdateAllViews(NULL);
		}

		// if table settings not modified, check column info
		else if (bColumnModified)
			UpdateAllViews(NULL);
	}
}

//////////////////////////////////////////////////////////////////////////////
// Fonction test de chargement d'un Graphe à partir d'un fichier			//
//////////////////////////////////////////////////////////////////////////////
TGraphe *LOADGRAPH(TObjRDBMS* pGen, char *ficN, char *ficA)
{
	TGraphe *gr = new TGraphe("Graphe Test");
	NOD *nd;
	ARC *ar;
	TGraphGeoNode	*ndi, *nd1, *nd2;
	TContenu	*props = NULL;
	TVect		*posi;



	TLectF	*lficN, *lficA;
	
	lficN = new TLectF(
		ficN,
		pGen,								// Infos Gen
		4,									// Nb Chp In
		4,									// Nb Chps
		FmtINode,							// Tableau Format
		1,									// Nb lignes Head
		"F1",								// Nom Source
		"r",
		DELSPACBEG|	// Options:	ignore ' '	AVANT
		DELSPACEND|	//			ignore ' '	APRES
		IGNORECASE	//			ignore		CASSE
	);
	while (lficN->FetchOrRead() == OK){
		nd = 		(NOD *)lficN->Data;;
		posi	=	new TVect(*nd->locX, *nd->locY);
		ndi =	new TGraphGeoNode(
			nd->NodeName, *posi, gr->DicoNodesI, gr->DicoNodesN, nd->NodeNo, props);
		gr->Nodes->Append(ndi, NULL);
		delete posi;
	}

	
	lficA = new TLectF(
		ficA,
		pGen,								// Infos Gen
		4,									// Nb Chp In
		4,									// Nb Chps
		FmtIArcs,							// Tableau Format
		1,									// Nb lignes Head
		"F2",								// Nom Source
		"r",
		DELSPACBEG|	// Options:	ignore ' '	AVANT
		DELSPACEND|	//			ignore ' '	APRES
		IGNORECASE	//			ignore		CASSE
	);
	// Lecture des Nodes et création
	// puis Lecture des Arcs et création ainsi que lien entre Nodes
	TKeyObj		*k1, *k2;
	TLong		l1, l2;
	TList		*lst, *lsa;
	TGraphArc	*ai;

	while (lficA->FetchOrRead() == OK){
		ar = 		(ARC *)lficA->Data;
		// Récupérer les Nodes de départ et d'arrivé par leur Id 
		l1.data	=	*ar->FromNode;
		l2.data	=	*ar->ToNode;
		k1		=	gr->DicoNodesI->GetWhere(&l1);
		k2		=	gr->DicoNodesI->GetWhere(&l2);

		// Normalement les 2 nodes  doivent être trouvés:
		if (k1 && k2){
			// Liste de lignes (listes)
			lst	=	(TList *)k1->LstData;
			// 1er élément (et unique) liste
			lsa	=	(TList *)(((TAtom *)lst->fils)->fils);
			// 1ère colonne de la liste d'attributs=Node
			nd1	=	(TGraphGeoNode *)(((TAtom *)lsa->fils)->fils);

			// Liste de lignes (listes)
			lst	=	(TList *)k2->LstData;
			// 1er élément (et unique) liste
			lsa	=	(TList *)(((TAtom *)lst->fils)->fils);
			// 1ère colonne de la liste d'attributs=Node
			nd2	=	(TGraphGeoNode *)(((TAtom *)lsa->fils)->fils);
			
			gr->Arcs->Append((ai = gr->AddArc(nd1, nd2, ar->ArcName)), NULL);

			// Mise à jour de la longueur (coût "naturel")
			ai->longueur	=	TVect(  (*(nd1->position) - *(nd2->position))  ).GetNorme();
		}
	}

	// destruction structures de lectures
	// retourner Graphe constitué

	return gr;
}
/////////////////////////////////////////////////////////////////////////////
// Fonction TEST de création de multiples Objets graphiques, qui seront
// Ajoutés à la liste globale des objets du document GrObj.
/////////////////////////////////////////////////////////////////////////////
int CSourisDoc :: NewGraphics ( )
{
	TObjApp *pOa;


	CSourisApp	*TheApp =	(CSourisApp *)AfxGetApp();
	TObjRDBMS	*RdbmsO	=	TheApp->RDBMSLink;


	TList *lst = new TList();
	long i,j;
	TLong *l;

	for (i = 0; i < 10; i++){
		l =  new TLong(i);
		for (j= 0; j<2; j++){
			lst->Append(new TAtom(l));
		}
	}
	TList l2, &cy=*lst;
	l2 = cy;
	delete lst;
	

	/* Essai d'appel à propertypage:	*/
	LaunchTabPage();


	// Extraction des noms de fichiers d'un répertoire donné et met les noms
	// de ces fichiers dans un autre fichhier (pour PAPA)
//	TestFindFile();
//	return OK;

	TList *lll = new TList();
	TReel *xxr1, *xxr2;
	xxr1 = new TReel(2.2);
	xxr2 = new TReel(3.3);
	lll->Append(xxr1, xxr2, NULL);
	TList *ll2 = new TList();
	ll2->Append(xxr1, NULL);
	delete lll;
	delete ll2;

	// début d'analyse syntaxique (début essai) A poursuivre:
	// Servira de compilateur mais non terminé !!!
//	AnalyzeString("C:\\MSDEV\\Projects\\Souris3DBMS\\syntax.dat");


	TGraphe *Gra = LOADGRAPH(
		RdbmsO,
		"C:\\MSDEV\\Projects\\OCIdvpt\\graphN.dat",	// fichier Nodes
		"C:\\MSDEV\\Projects\\OCIdvpt\\graphA.dat"	// fichier Arcs
	);
	Gra->Pcc();


	TEST_INTERS();


	TestIV ();

	TMatrice *tstm = new TMatrice((long)3,(long)3);
	tstm->data[0][0] = 2;
	tstm->data[1][1] = 3;
	tstm->data[2][2] = 4;

	TVect xvct(3);
	xvct = (*tstm)[1];


	TVect *tstv = new TVect(3);
	tstv->data[0][0] = 1;
	tstv->data[0][1] = 2;
	tstv->data[0][2] = 3;

	TVect *tstx = new TVect(3);
	tstx->data[0][0] = 0;
	tstx->data[0][1] = 1;
	tstx->data[0][2] = 1;

	
	TVect& rv = *tstv;
	TVect& rx = *tstx;
	double dist	=	rv ^ rx;

	TReel xr;
//	TContenu *tt = &(*tstv)[1];
	xr = (*tstv)[1];
	double dd;
	dd = (double)xr;
	xr = 3.3;
//	dd = 	(*tstv)[1];
	delete tstv;

	TReel  ra1 = 3.3;
	TReel  ra2 = TReel(2.2);
	TReel  ra3 = TReel(3);
	TReel *ra4 = new TReel(3.3);
	TReel *ra5 = new TReel(3);
	TReel  ra6 = TReel(TReel(5));
	TReel  ra7 = 33;
	delete ra4; delete ra5;

	ra1 = ra2 = TLong(22);

//	toto_main(RdbmsO);
//return OK;

	//STEINER();
	//TESTSTEIN( );

	TArrO	*Arr	=	new TArrO();
	TReel	*r1, *r2, *r3, *r4, *r5, *r6;

	r1 = new TReel(1.1);
	r2 = new TReel(2.2);
	r3 = new TReel(3.3);
	r4 = new TReel(4.4);
	r5 = new TReel(5.5);
	r6 = new TReel(6.6);
	Arr->Append(r1, r2, r3, r4, r5, r6, NULL);

//	delete Arr;
/***
	// TEST pour serializer un TArrO
	char* pFileName = "C:\\MSDEV\\PROJECTS\\SOURIS2DBMS\\toto.dat";
	CFile cf;
	char buf[512];
	if( !cf.Open( pFileName, CFile::modeCreate | CFile::modeWrite ) ) {
		int pb = 1;
	}
	CArchive ar( &cf, CArchive::store, 512, buf );
	//Arr->Serialize(ar);
	ar << Arr;
	ar.Flush();
	cf.Close();
	ar.Close();
	delete Arr;

	if( !cf.Open( pFileName, CFile::modeRead ) ) {
		int pb = 1;
	}
	CArchive ar2( &cf, CArchive::load, 512, buf );
	ar2 >> Arr;
	//Arr->Serialize(ar2);
	ar2.Close();

***/

	TPolyGon*	f1	=	new TPolyGon(RGB(255, 0, 0));
	TVect	*a	=	new	TVect(-50.0, 250.0, 400.0);
	TVect	*b	=	new TVect(-50.0, 150.0, 400.0);
	TVect	*c	=	new TVect(50.0, 150.0, 400.0);
	TVect	*d	=	new TVect(50.0, 250.0, 400.0);
	f1->AddPoint(a, b, c, d, NULL);
	//f1->AddPoint(a);

	TPolyGon*	f2	=	new TPolyGon(RGB(128, 128, 0));
	TVect	*e	=	new TVect(50.0, 150.0, 500.0);
	TVect	*f	=	new TVect(50.0, 250.0, 500.0);
	TVect	*g	=	new TVect(-50.0, 250.0, 500.0);
	TVect	*h	=	new TVect(-50.0, 150.0, 500.0);
	f2->AddPoint(e, f, g, h, NULL);
	//f2->AddPoint(e);

	TPolyGon*	f3	=	new TPolyGon(RGB(0, 228, 128));
	// a, d, f, g seront référencés plusieurs fois
	// mais ne prendront qu'un espace en mémoire
	f3->AddPoint(a, d, f, g, NULL);
	//f3->AddPoint(a);

	TPolyGon*	f4	=	new TPolyGon(RGB(255, 0, 60));
	// e, c, b, h seront référencés plusieurs fois
	// mais ne prendront qu'un espace en mémoire
	f4->AddPoint(e, c, b, h, NULL);
	//f4->AddPoint(e);

	TPolyGon*	f5	=	new TPolyGon(RGB(100, 90, 228));
	// e, c, b, h seront référencés plusieurs fois
	// mais ne prendront qu'un espace en mémoire
	f5->AddPoint(a, b, h, g, NULL);
	//f5->AddPoint(a);


	TPolyGon*	f6	=	new TPolyGon(RGB(255, 0, 0));
	f6->AddPoint(c, d, f, e, NULL);
	//f6->AddPoint(c);

	f1->CentreGrav();
	f2->CentreGrav();
	f3->CentreGrav();
	f4->CentreGrav();
	f5->CentreGrav();
	f6->CentreGrav();
	
	TPolyEdre	*Cube = new TPolyEdre();
	Cube->AddFace(f1);
	Cube->AddFace(f2);
	Cube->AddFace(f3);
	Cube->AddFace(f4);
	Cube->AddFace(f5);
	Cube->AddFace(f6);

	// Calcul du centre de gravité du cube avant toute opération
	// de transformation:
	Cube->CentreGrav();

	TVect	position(100.0, 0.0, 0.0);
	// Essai de changement d'échelle du cube: on le grandit d'un facteur 4
//	Cube->MvSObj(1.0, position);//Marche pas
	Cube->EchObj(4.5);

	// Rem: La fonction suivante marche, mais le problème est que si on
	// économise des points en les mettant en commun sur plusieurs faces
	// et qu'on les bouge, on bouge plusieurs fois de suite les mêmes
	// points !!!
	//Cube->MovObj(position);

	GrObj->Append(new TAtom(Cube));

	// !!!!!!!!!!!!!! A TESTER !!!!!!!!!!!!!!
	pOa = new TObjApp("Cube titi", Cube, DicoNames, DicoIdent);


//		virtual	short	SizObj( double scale) = 0;

	// Essai de copie de l'objet facef4
	TPolyGon*	fcopie	=	new TPolyGon(RGB(255, 90, 60));
	*fcopie = *f4;
	delete fcopie;

	// Copie du cube avec rotation de 0.1

	TPolyEdre	*ccopie;
	ccopie	= new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,0.6);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));

	// !!!!!!!!!!!!!! A TESTER !!!!!!!!!!!!!!
	pOa = new TObjApp("Cube copie titi", ccopie, DicoNames, DicoIdent);


	// Anneau en (0,0,0) de 30 de rayon, de 25 de rayon interne rempli de couleur
	// Mauve
	TCircle *UnPoint = new TCircle(
		new TVect(0,0,0),
		30, 25,
		TRUE,
		RGB(255, 255, 128), RGB(0, 0, 0), 2);

	GrObj->Append(new TAtom(UnPoint));

	// !!!!!!!!!!!!!! A TESTER !!!!!!!!!!!!!!
	pOa = new TObjApp("UnPoint", UnPoint, DicoNames, DicoIdent);

	// Vréation d'un cercle positionné sur l'AXE des x en x=300.
	// Son rayon interne est de 40, et son rayon externe est de 50:
	TCircle *DeuxPoint = new TCircle(
	  1, RGB(255, 0, 128), RGB(0, 0, 0), 2,
	  new TVect(300, 0, 0),	// Centre
	  new TVect(340, 0, 0), new TVect(300, 40,0), new TVect(260, 0, 0), new TVect(300,-40,0),
	  new TVect(350, 0, 0), new TVect(300, 50,0), new TVect(250, 0, 0), new TVect(300,-50,0),
	  NULL);
	// On effectue une rotation de ce cercle autour de l'AXE des x, de PI/2.3, ce qui
	// fait qu'oon aura l'apparence d'une ellipse lors de l'affichage de ce cercle
	DeuxPoint->RotCtrSCUObj( AXX, -PI/2.3);
	// Ajout de l'objet à la liste des objets graphiques du document:
	GrObj->Append(new TAtom(DeuxPoint));


	// !!!!!!!!!!!!!! A TESTER !!!!!!!!!!!!!!
	pOa = new TObjApp("Cercle Toto", DeuxPoint, DicoNames, DicoIdent);


	/*******************
	// Copie du cube avec rotation de 0.2
	ccopie = new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,1.0);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));
	
	// Copie du cube avec rotation de 0.3
	ccopie = new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,1.5);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));

	// Copie du cube avec rotation de 0.4
	ccopie = new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,2.1);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));
**********/
	/* Copie du cube avec rotation de 0.5*/
/*******************
	ccopie = new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,3.1);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));

	ccopie = new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,3.6);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));


	ccopie = new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,4.1);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));

	ccopie = new TPolyEdre();
	*ccopie = *Cube;
	ccopie->RotSCUObj( AXX,5.8);
	ccopie->CentreGrav();
	GrObj->Append(new TAtom(ccopie));
*************/


	// ****** Insertion d'un TABTree comme objet Grphique du document: ******** //
	TLong	*unl;

	// Créer un TABTree d'ordre 2,4
	TABTree* Tabt1	=	new TABTree(2,4);
	// Fixer la position d'affichage en X,Y en (100, 100)
	Tabt1->SetPosition(-1000,1000);

/*	TABTree* Tabt2	=	new TABTree(5,7);
	// Fixer la position d'affichage en X,Y en (100, 100)
	Tabt2->SetPosition(100,100);*/


	GrObj->Append(new TAtom(Tabt1));
//	GrObj->Append(new TAtom(Tabt2));

//	TArrO *test;
//	test	=	new TArrO(2000);
	// Tableau de TLong pour insertions/destruction en RANDOM
	for (i=0; i<20; i++){

		unl	=	new TLong(i);
		//test->SetAt(i, unl);
		
		// Création de la liste d'attributs de la clé (équivalent
		// d'une liste de lignes de table ORACLE).
		// Dans l'exemple, on se contente d'un seul champ de type
		// TString qui sera simplement le réel mais en chaîne de
		// caractères.
		TList	*Atts	=	new TList();
		CString	c1;
		c1.Format("Clé=%0.11d", unl->data);
		TString	*ts1	=	new TString(c1);
		Atts->Append(ts1, NULL);
		TKeyObj	*TkO	=	new TKeyObj(unl, Atts);

		Tabt1->InsKey(TkO);
//		Tabt1->InsKey2(unl);
	}


	TKeyObj	*Tko1	=	new TKeyObj(new TLong(1), NULL);
	TKeyObj	*Tko2	=	new TKeyObj(new TLong(2), NULL);
	TKeyObj	*Tko3	=	new TKeyObj(new TLong(3), NULL);
	TKeyObj	*Tko4	=	new TKeyObj(new TLong(4), NULL);
	Tabt1->Append(Tko1, Tko2, Tko3, Tko4, NULL);
	

/*	for (i=0; i<50; i++){

		unl	=	new TLong(i+100);
		test->SetAt(i+100, unl);
		Tabt2->InsKey(unl);
	}

	long	ll;
	ll	=	((TLong&)((*Tabt2)[40])).data;**/

	// Remarque: on libère seulement le TArrO* car les entiers sont référencés en temps
	// que clés des Arbres AB qui lui même est stocké dans un container et donc
	// auto-détruit en fin de programme
	// REMARQUE:
	// CE n'est plus VRAI car cette fois-ci la clé "unl" qui est un TLong n'est
	// qu'un membre du TKeyObj et donc pas considéré comme référencé par un container
	// (mais un simple objet). Donc si on fait un delet test, comme le long n'est référencé
	// que par le TArrO, le delete va détruire physiquement de TLong qui ne sera
	// plus accessible dans le TABTree.
	// Donc, à moins de faire en sorte que l'appartenance au TKeyObj, n'ajoute une référence
	// à la liste des pères de "unl", il ne faut pas faire de delete !!!
	// delete test;

	// !!!!!!!!!!!!!! A TESTER !!!!!!!!!!!!!!
	pOa = new TObjApp("Objet Arbre AB n°1", Tabt1, DicoNames, DicoIdent);
	

	// TEST de l'arbre binaire AVL simple:
	TGBTree	*AVL	=	new TGBTree();
	AVL->TBTreeRandom(4);
	GrObj->Append(AVL,NULL);

	// !!!!!!!!!!!!!! A TESTER !!!!!!!!!!!!!!
	pOa = new TObjApp("Objet Arbre AVL n°1", AVL, DicoNames, DicoIdent);

	// Essai de la virtuelle de Recherche de clé dans un arbre AB ou AVL
	// a: dans un AB:
	TGenTree	*pGenT;
	TKeyObj *pTk;
	pGenT	=	Tabt1;
	unl	=	new TLong(4);
	pTk = pGenT->GetWhere(unl);

	// a: dans un AVL:
	pGenT	=	AVL;
	TReel *unr	=	new TReel(4.0);
	pTk = pGenT->GetWhere(unr);

	delete unr;
	delete unl;

	TReel rr = TReel(3.3);

	TLong ll = TLong(3);
	TContenu	*tc = &ll;

	if (rr > *tc){
		int bidon = 0;
	}

	if (rr > ll){
		int bidon = 0;
	}

	TReel *ra = new TReel(7.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;
	ra = new TReel(6.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(5.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(1.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;


	ra = new TReel(3.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(2.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(4.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	// TEST DELETE RACINE !!!
	ra = new TReel(16.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;
	
	ra = new TReel(13.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(9.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;
	
	ra = new TReel(8.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;


	// Re-Delete de la Racine !!
	ra = new TReel(15.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(28.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(26.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;
	// Jusque là l'algo delkey fonctionne !!

	ra = new TReel(25.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	ra = new TReel(29.0);
	AVL->racine->DelKey(ra, &AVL->racine);
	delete ra;

	
	TList *ls1 = new TList();
	TList *ls2 = new TList();

	ls1->Append(new TReel(1.0), new TReel(2.0), new TReel(3.0), NULL);
	ls2->Append(new TReel(1.0), new TReel(2.0), new TReel(3.0), NULL);

	if (*ls1 == *ls2){
		int egal = TRUE;
	}else{
		int egal = FALSE;
	}

	if (*ls1 > *ls2){
		int supe = TRUE;
	}else{
		int supe = FALSE;
	}


	if (*ls1 < *ls2){
		int infe = TRUE;
	}else{
		int infe = FALSE;
	}

	delete ls1;
	delete ls2;

	///////////////////////////////////
	
	//Stein->Optimize( CView *pw, long i, long j)
	/*	int EnumFontFamilies(
  

    HDC  hdc,	// handle to device control 
    LPCTSTR  lpszFamily,	// pointer to family-name string 
    FONTENUMPROC  lpEnumFontFamProc,	// pointer to callback function 
    LPARAM  lParam 	// address of application-supplied data  
   );**/

	return 0;
}

////////////////////////////////////////////////////////////////////////////
// Fonction permettant, à l'aide du nom de l'objet à rechercher, de		//
// retrouver le pointeur d'objet applicatif corespondant au nom passé en	//
// paramètre.																//
// La recherche s'effectue dans l'arbre AVL, DICTIONNAIRE des objets		//
// applicatifs (indexé par nom) qui est un membre de la classe CSourisDoc.//
// L'objet AVL permet d'effectuer une recherche "ULTRA-RAPIDE".			//
//																		//
// La recherche s'effectue avec un paramètre de classe CSTRING MFC.		//
// Si l'obet est trouvé la fonction retourne son adresse, sinon elle		//
// retourne NULL.															//
////////////////////////////////////////////////////////////////////////////
TObjApp *CSourisDoc :: GetObjApp(CString tosearch)
{
	TString	ts(tosearch);
	TKeyObj	*tko	=	DicoNames->GetWhere(&ts);
	if (!tko) return NULL;
	TObjApp *poba	= (TObjApp *)(&(*tko->LstData)[0][0]);
	return	poba;
}
////////////////////////////////////////////////////////////////////////////
// IDEM fonction précédentes MAIS le paramètre en entrée est un TString	//
// et non un CString MFC.													//
////////////////////////////////////////////////////////////////////////////
TObjApp *CSourisDoc :: GetObjApp(TString tosearch)
{
	TObjApp *poba;
	TKeyObj	*tko	=	DicoNames->GetWhere(&tosearch);
	if (!tko) return NULL;
	poba	= (TObjApp *)(&(*tko->LstData)[0][0]);
	return	poba;
}
////////////////////////////////////////////////////////////////////////////
// Fonction permettant, à l'aide de l'ID numérique unique de l'objet à	//
// rechercher, et à l'aide du pointeur de document, de retrouver le		//
// pointeur d'objet applicatif corespondant à l'ID passé en paramètre.	//
// La recherche s'effectue dans l'arbre AVL, DICTIONNAIRE des objets		//
// applicatifs "DicoIdent" (indexé par ID") qui est un membre de la		//
// classe CSourisDoc.														//
//																		//
// Si l'obet est trouvé la fonction retourne son adresse, sinon elle		//
// retourne NULL.															//
////////////////////////////////////////////////////////////////////////////
TObjApp *CSourisDoc :: GetObjApp(TLong tosearch)
{
	TObjApp *poba;
	TKeyObj	*tko	=	DicoIdent->GetWhere(&tosearch);
	if (!tko) return NULL;
	poba	= (TObjApp *)(&(*tko->LstData)[0][0]);
	return	poba;
}
////////////////////////////////////////////////////////////////////////////
// Fonction IDEM fonction précédente, mais renvoie simplement un pointeur
// de type TObjApp
////////////////////////////////////////////////////////////////////////////
TObjApp *CSourisDoc :: GetObjApp(long tosearch)
{
	TLong		tl	=	TLong(tosearch);
	TObjApp *poba;
	TKeyObj	*tko	=	DicoIdent->GetWhere(&tl);
	if (!tko) return NULL;
	poba	= (TObjApp *)(&(*tko->LstData)[0][0]);
	return	poba;
}

/////////////////////////////////////////////////////////////////////////////
// TEST de la création d'un objet de type GRPAHE.
// On crée juste un TGraphe* qui sera ajouté à la liste des objets GrObj.
// Rem: comme la méthode virtuelle Draw() de la classe TGraph ne fait rien pour
// l'instant il n'apparaîtra pas sur le dessin.
/////////////////////////////////////////////////////////////////////////////
TGraphe	*TestNewGraphe()
{
	// Test de création d'un GRAPHE:
	TGraphe* Graph		=	new TGraphe();

	TGraphNode *nd1	=	new TGraphNode("Node1", Graph->DicoNodesI, Graph->DicoNodesN);
	TGraphNode *nd2	=	new TGraphNode("Node2", Graph->DicoNodesI, Graph->DicoNodesN);
	TGraphNode *nd3	=	new TGraphNode("Node3", Graph->DicoNodesI, Graph->DicoNodesN);
	TGraphNode *nd4	=	new TGraphNode("Node4", Graph->DicoNodesI, Graph->DicoNodesN);
	TGraphNode *nd5	=	new TGraphNode("Node5", Graph->DicoNodesI, Graph->DicoNodesN);

	Graph->Oriented = 1;
	Graph->AddArc(nd1, nd2, "(nd1->nd2)");
	Graph->AddArc(nd2, nd1, "(nd1->nd2)");
	Graph->AddArc(nd1, nd2, "(nd1->nd4)");
	Graph->AddArc(nd1, nd2, "(nd3->nd2)");
	Graph->AddArc(nd1, nd2, "(nd5->nd4)");
	Graph->AddArc(nd1, nd2, "(nd1->nd3)");
	Graph->AddArc(nd1, nd2, "(nd1->nd5)");

/*	TGraphArc *ar1	=	new TGraphArc(nd1, nd2, Graph->DicoArcsI, Graph->DicoArcsN, "(nd1->nd2)", 1);
	TGraphArc *ar2	=	new TGraphArc(nd2, nd1, Graph->DicoArcsI, Graph->DicoArcsN, "(nd2->nd1)", 1);
	TGraphArc *ar3	=	new TGraphArc(nd1, nd4, Graph->DicoArcsI, Graph->DicoArcsN, "(nd1->nd4)", 1);
	TGraphArc *ar4	=	new TGraphArc(nd3, nd2, Graph->DicoArcsI, Graph->DicoArcsN, "(nd3->nd2)", 1);
	TGraphArc *ar5	=	new TGraphArc(nd5, nd4, Graph->DicoArcsI, Graph->DicoArcsN, "(nd5->nd4)", 1);
	TGraphArc *ar6	=	new TGraphArc(nd1, nd3, Graph->DicoArcsI, Graph->DicoArcsN, "(nd1->nd3)", 1);
	TGraphArc *ar7	=	new TGraphArc(nd1, nd5, Graph->DicoArcsI, Graph->DicoArcsN, "(nd1->nd5)", 1);*/

	// A FAIRE: faire que TCTN::Append(TRecip) soit virtuelle pour pouvoir
	// faire un list->Append(new TAtom(..))) même si list est déclaré en TCtn et non en TList
	// Dans ArcOut, par exemple on a été obligé de remplacer ArcOut en TList au lieu de TCtn
	// (qui permet les tableaux)

	// Possibilité d'insérer plusieurs ARC IN ou OUT d'un seul coup
//	nd1->AddArcs(AROUT, ar1, ar6, ar7, ar3);
/*	nd1->ArcOut->Append(new TAtom(ar1));
	nd1->ArcOut->Append(new TAtom(ar6));
	nd1->ArcOut->Append(new TAtom(ar7));
	nd1->ArcOut->Append(new TAtom(ar3));

	nd1->ArcIn->Append(new TAtom(ar2));**/
	// Les 2 instructions précédente pourraient être codées avec la suivante:
	//nd1->AddArcs(ar1, AROUT, ar6, AROUT, ar7, AROUT, ar3, AROUT, ar2, ARIN);


/*	nd2->ArcOut->Append(new TAtom(ar2));
	nd2->ArcIn->Append(new TAtom(ar1));**/

	// Permet l'insertion de plusieurs ARCS entrants et sortants en une seule
	// instruction: on passe un liste de couples (TGraphArc *a1, s1, ..., *an, sn);
/*	nd3->ArcOut->Append(new TAtom(ar4));
	nd3->ArcIn->Append(new TAtom(ar6));***/
//	nd3->AddArcs(ar4, AROUT, ar6, ARIN);

//	nd4->AddArcs(ARIN, ar3, ar5);
/**	nd4->ArcIn->Append(new TAtom(ar3));
	nd4->ArcIn->Append(new TAtom(ar5));

	nd5->ArcOut->Append(new TAtom(ar5));
	nd5->ArcIn->Append(new TAtom(ar7));**/
//	nd5->AddArcs(ar5, AROUT, ar7, ARIN);


	// REMARQUE IMPORTANTE:
	// L'erreur suivante, corrigée par la mise en commentaire des new TAtom(..),
	// consiste dans le fait de vouloir mettre des "TAtom dérivés" sous forme de liste
	// en les transformant une 2nde fois en TAtom. En effet, hormis l'exception des listes
	// de "pères" des TContenus et dérivés, qui possède des TAtom dont le fils lui-même est
	// aussi de la classe TAtom, (mais qui sont gérés de façon particulière à la suppression
	// des éléments de containers!!), le fait d'emboîter des TAtom dans des TAtom n'a d'une
	// part aucun intérêt fonctionnel, mais en plus, bien que fonctionnant, génère une erreur
	// de libération de mémoire à la fin de l'exécution (blocs de mémoire non libérés,
	// sans plantage mais LEAKS of MEMORY, ce qui est très ennnuyeux!!!)
	// l'erreur consistait en l'instruction Graph->Nodes->Append(new TAtom(nd1));


/*	Graph->Nodes->Append(nd1);
	Graph->Nodes->Append(nd2);
	Graph->Nodes->Append(nd3);
	Graph->Nodes->Append(nd4);
	Graph->Nodes->Append(nd5);**/
    // Nouvelle méthode permettant de faire de multiples Append(Atome1, Atome2, ...Atomen)) en une seule
	// instruction. Il n'y a pas de new TAtom(..), car ce sont déjà des TAtom.
//Graph->Nodes->Append(nd1, nd2, nd3, nd4, nd5);

/*	Graph->Arcs->Append(new TAtom(ar1));
	Graph->Arcs->Append(new TAtom(ar2));
	Graph->Arcs->Append(new TAtom(ar3));
	Graph->Arcs->Append(new TAtom(ar4));
	Graph->Arcs->Append(new TAtom(ar5));
	Graph->Arcs->Append(new TAtom(ar6));
	Graph->Arcs->Append(new TAtom(ar7));**/
    // Nouvelle méthode permettant de faire de multiples Append(TContenu1, ...TContenun) en une seule
	// instruction. Les new TAtom(objet).. sont fait automatiquement à l'intérieur
//Graph->Arcs->Append(ar1, ar2, ar3, ar4, ar5, ar6, ar7);

	delete Graph;
	////////////////////////////////
	return NULL;
}

/////////////////////////////////////////////////////////////////////////////
// Initialisation du DOCUMENT.
/////////////////////////////////////////////////////////////////////////////
void CSourisDoc::InitDocument( )
{
	// Création de la liste générale des objets graphiques
	GrObj = new TList;

	// Crée des objets graphiques dans le container document prévu à cet effet
	// càd dans la liste GrObj
	NewGraphics();
	// Crée les commandes de visualisation, de dessin ...associées aux barres d'outils
	NewCommands();


	TGraphe	*newgr	=	TestNewGraphe();
	if (newgr) GrObj->Append(new TAtom(newgr));

	int sz;

	sz	=	sizeof(TObj);
	sz	=	sizeof(TContenu);
	sz	=	sizeof(TContenant);
	sz	=	sizeof(TRecip);
	sz	=	sizeof(TAtom);
	sz	=	sizeof(TNode);
	sz	=	sizeof(TQuadNode);
	sz	=	sizeof(TBTree);
	sz	=	sizeof(TGBTree);


	return;
}
/////////////////////////////////////////////////////////////////////////////
BOOL CSourisDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

/* $$$	// On crée un nouveau système de coordonnées document
	DocSysCo	=	new TDocCoo(MM_LOMETRIC);	$$$ */
	InitDocument();

	// Test de modification de l'echelle du systeme de coordonnées document:
//	double oldscale = Scale(2.0);

	return TRUE;
}
/////////////////////////////////////////////////////////////////////////////
// CSourisDoc serialization

void CSourisDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring()){
		// TODO: add storing code here
	}else{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CSourisDoc diagnostics

#ifdef _DEBUG
void CSourisDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CSourisDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSourisDoc commands
