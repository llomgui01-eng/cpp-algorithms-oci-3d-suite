///////////////////////////////////////////////////////////////////////////////
///			MODULE de DEFINITION des Saisies de COMMANDES					///
///			Le Samedi 18/11/2000.											///
///			Auteur:	SIMON Guillaume.										///
///////////////////////////////////////////////////////////////////////////////


#include "stdafx.h"
#include "math.h"


#ifndef COMMAND
	#include	"command.h"
#endif
#define		COMMAND

#ifndef SOURIS
	#include	"souris.h"
#endif
#define	SOURIS

#ifndef SOURISDOC
	#include	"sourisDoc.h"
#endif
#define	SOURISDOC

#ifndef SOURISVIEW
	#include	"sourisView.h"
#endif
#define	SOURISVIEW

#ifndef SHEETDLG
	#include "sheetdlg.h"
#endif
#define SHEETDLG


//#include "DlgGetAVLKey.h"


/* $$$ EXTPoint $$$ */



///////////////////////////////////////////////////////////////////////////////
// Constructeur des Objets de la classe des NODES de COMMANDES
///////////////////////////////////////////////////////////////////////////////
TCmdNode :: TCmdNode(CString lib) : TGraphNode()
{
	libel	=	lib;
}
///////////////////////////////////////////////////////////////////////////////
// Destructeur des Objets de la classe des NODES de COMMANDES
///////////////////////////////////////////////////////////////////////////////
TCmdNode :: ~TCmdNode()
{
	int i = 0;
}
///////////////////////////////////////////////////////////////////////////////
// Constructeur des Objets de la classe des ARCS de COMMANDES
///////////////////////////////////////////////////////////////////////////////
TCmdArc :: TCmdArc(
	unsigned long	declencheur,
	TCmdNode	*from,
	TCmdNode	*to,
	PFCT_VISU	visu,
	PFCT_DATA	cbkdata,
	CString		lib) : TGraphArc(from, to)
{
	libel	=	lib;
	mask	=	declencheur;
	cbkvue	=	visu;
	cbkdat	=	cbkdata;
}
///////////////////////////////////////////////////////////////////////////////
// Destructeur des Objets de la classe des ARCS de COMMANDES
///////////////////////////////////////////////////////////////////////////////
TCmdArc :: ~TCmdArc()
{
	mask	=	0;
}
///////////////////////////////////////////////////////////////////////////////
// Constructeur des objets de CLASSE TCmd.
///////////////////////////////////////////////////////////////////////////////
TCmd :: TCmd(
	TGraphe			*grcmd,
	TCmdNode		*racine,
	//CDC				*dcfrom,
	//CView			*vwfrom,
	//CSourisDoc		*docfrom,
	CString			nom,
	PFCT_POST_TRT	post,
	PFCT_REFRESH	cbkred)
{
	GrCmd	=	grcmd;
	Datas	=	new TList();
	status	=	NULL;					// racine;
	pDC		=	NULL;					// dcfrom;
	pView	=	NULL;					// vwfrom;
	pDoc	=	NULL;					// docfrom;
	name	=	nom;					// Nom de la commande
	posttrt	=	post;					// CallBack de post-traitement
	last		= 0;					// la commande n'était pas démarrée
	Bounding	=	CRect(0,0,0,0);		// Bounding Rect
	cbkredraw	=	cbkred;
	pCapt		=	NULL;
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
TCmd :: ~TCmd()
{
	if (GrCmd) delete GrCmd;
	if (Datas) delete Datas;
}
///////////////////////////////////////////////////////////////////////////////
// Fonction virtuelle générique TObj dérivée permettant de redessiner
// automatiquement les infos graphiques d'un objet en cours de saisie lorsque
// il y a une zone du document qui est invalidée pour une raison quelconque.
///////////////////////////////////////////////////////////////////////////////
short TCmd :: Draw(CDC* pDC, TDocCoo	*Rp)
{
	if (cbkredraw) (*cbkredraw)(this, pDC, Rp);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Rend la commande active car normalement après la construction elle n'est pas
// encore active;
///////////////////////////////////////////////////////////////////////////////
short TCmd :: ActiveCmd(CView *vwfrom)
{
	pView	=	vwfrom;
	// Test de capture de la souris lors des commandes car on a des
	// comportements bizarres lorsqu'il y a de multiples fenêtres sur
	// le même document.
	if (pView->GetCapture( )){
		ReleaseCapture( );
	}
	pCapt	=	pView;
	pView->SetCapture( );

	pDoc	=	((CSourisView *)pView)->GetDocument();
	CClientDC uDC(pView);
	pDC = &uDC;
	
	// Node Racine du graphe de commande:
	status	=	(TCmdNode *)(GrCmd->Nodes->GotObj(0));
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short TCmd :: Execute(void	*params)
{
	unsigned long WEvnt	=	*((unsigned long *)params);
	// On part du noeud courrant, puis on check l'état des indicateurs
	// Si on trouve une correspondance, on appelle la fonction de
	// stockage/destockage de la donnée, puis on appele ensuite la
	// fonction de redessin

	// 0: Si l'état courrant est à NULL, c'est qu'on a fini la commande,
	//    qu'on est passé par l'état FIN (ou annuler..). Donc on a rien à
	//    faire et on rend la main immédiatement.
	if (!status){
		if (pView && pCapt){
			ReleaseCapture();
			pCapt	=	NULL;
		}
		return 1;
	}

	// 1: initialisation du contexte graphique:
	// TDocCoo* Rp = pDoc->DocSysCo; $$$
	TDocCoo* Rp = ((CSourisView *)pView)->DocSysCo;

	CClientDC uDC(pView);
	CClientDC *pDC = &uDC;
	pView->OnPrepareDC(pDC);
	// pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig()); $$$
	pDC->SetWindowOrg(Rp->GetDocOrig());

	// 2: Recherche des évènements:
	TList	*ArcOut	=	status->ArcOut;
	long	i, n	=	ArcOut->Cardinal();
	for (i = 0; i < n; i++){
		// Pour chaque ARC:
		TCmdArc	*ai	=	(TCmdArc *)ArcOut->GotObj(i);
		// Si l'évènement se produit ?
		if (CheckStatus(ai->mask, WEvnt)){
			// On passe à l'état destination: on le fait avant
			// l'appel des callbacks, car les clallback lorsque
			// la commande se termine doivent remettre status à NULL
			// pour la marquer comme finie.
			// sinon une autre solution consiste à mettre des ARCS sortants
			// pointant sur NULL pour les évènements de fin de commande.
			status	=	(TCmdNode *)ai->ToNode;
			// Evnt arrive=> déclencher le callback de visu
			if (ai->cbkvue) (*ai->cbkvue)(this, ai, pDC, Rp);
			// Déclencher le callback d'empilage/dépilage des données
			if (ai->cbkdat) (*ai->cbkdat)(this, ai, pDC, Rp);
			// Affichage dans la barre d'état, de l'action en cours:
			((CSourisView *)pView)->Mickey.BarreOut(ai->libel);
		}
	}
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Fonction commune aux diverses commandes.
// Sert à invalider la zone de l'objet saisi ou en cours de saisie.
// La fonction se sert pour cela du "Bounding Rectangle" maintenu par la commande
///////////////////////////////////////////////////////////////////////////////
short TCmd :: CmdInvalide(TDocCoo *Rp, CDC *pDC, short ep)
{
	// Déclencher le rafraichissement de tout le rectangle englobant la polyligne:
	CRect	Rinv	=	Bounding;
	pDC->LPtoDP(&Rinv);
	// Remettre dans le bon sens le rectangle:
	Rinv.NormalizeRect( );
	Rinv.InflateRect((short)(ep/2), (short)(ep/2));
	// Invalider la zone pour provoquer le re-dessin:
	pView->InvalidateRect( &Rinv);

	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Fonction qui permet de tester si le status WINDOWS, donc l'état des boutons
// de la souris, du clavier..., correspond au masque déclencheur d'un évènement.
// En entrée, on passe les 2 informations, à savoir le status WINDOWS, ainsi
// que le masque des évènments de Node courant.
// La fonction retourne FAUX (0) si l'évènement n'est pas atteint et une valeur
// non nulle (VRAI) si ce dernier est atteint.
///////////////////////////////////////////////////////////////////////////////
unsigned long TCmd :: CheckStatus(unsigned long condition, unsigned long WEvnt)
{
	// Comparer le status courrant WIN NT, mis à jour régulièrement
	// avec le masque
	// Regarder si le bit de la condition est positionné dans le
	// status courrant de WINDOWS NT:
	// Retourne 0 si non positionné et différent sinon.
	// L'action sera déclenchée is le BIT est positionné
	return ((condition & WEvnt) == condition);
}
///////////////////////////////////////////////////////////////////////////////
// Calcul complet du "bounding rectangle".
// Obligatoire initialement, ou encore lorsque l'on supprime un point de l'objet.
// En effet, contrairement à l'ajout de point ou l'on peut se contenter de comparer
// le point ajouté au rectangle, si l'on supprime un point, il faut reparcourir
// la liste.
///////////////////////////////////////////////////////////////////////////////
short TCmd :: CalBound( )
{
	TList	*datas	=	Datas;
	long npt, i;

	if (!(npt = datas->Cardinal())) return 1;
	XPoint	pi;
	if (npt == 1){
		// 1er point=> rectangle=point
		pi	=	(*datas)[0];
		Bounding	=	CRect(pi, pi);
		return 0;
	}
	// On doit reclaculer le + petit + grand X, + petit + grand Y
	// en re-parcourrant la liste:
	for (i = 0; i < npt; i++){
		pi	=	(*datas)[i];
		if (pi.x <= Bounding.left){
			Bounding.left	=	pi.x;
		}else if (pi.x >= Bounding.right){
			Bounding.right	=	pi.x;
		}
		if (pi.y <= Bounding.bottom){
			Bounding.bottom	=	pi.y;
		}else if (pi.y >= Bounding.top){
			Bounding.top	=	pi.y;
		}
	}
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Mettre à jour le rectangle "englobant" l'objet (en coordonnées logiques),
// gràce au dernier point saisi.
// En entrée, le point pt est le nouveau point ajouté à l'ensemble dont on veut
// mettre à jour le "bounding rectangle".
///////////////////////////////////////////////////////////////////////////////
short TCmd :: UpdBound( CPoint pt )
{
	// Déterminer si le point enlevé ou ajouté est une des contraintes
	// du rectangle:
	// Pour cela, il faut que son X soit >= au X maximum du rectangle ou
	// bien qu'il soit <= au + petit X
	// idem pour les Y

	TList	*datas	=	Datas;
	long npt;
	if (!(npt = datas->Cardinal())) return 1;
	if (npt == 1){
		// 1er point=> rectangle=point
		Bounding	=	CRect(pt, pt);
		return 0;
	}
	// Mise à jour pour les X
	if (Bounding.left <= Bounding.right){
		// Le rectangle est dans le bon sens:
		// Rem: on le vérifie à tout hasard, car on est en  coordonnées
		// logiques et dans un MAPPING MODE peut être pas bien déterminé
		// ceci-dit, si le rectangle est inversé on mettra un point d'arrêt
		// car il me semble qu'il devrait toujours y avoir left<rigth ?!!
		if (pt.x <= Bounding.left){
			Bounding.left	=	pt.x;
		}else if (pt.x >= Bounding.right){
			Bounding.right	=	pt.x;
		}
	}else{
		// Le rectangle est inversé !!
		if (pt.x <= Bounding.right){
			Bounding.right	=	pt.x;
		}else if (pt.x >= Bounding.left){
			Bounding.left	=	pt.x;
		}
	}
	// IDEM pour les Y
	if (Bounding.top >= Bounding.bottom){
		if (pt.y <= Bounding.bottom){
			Bounding.bottom	=	pt.y;
		}else if (pt.y >= Bounding.top){
			Bounding.top	=	pt.y;
		}
	}else{
		// Le rectangle est inversé !!
		if (pt.y <= Bounding.top){
			Bounding.top	=	pt.y;
		}else if (pt.y >= Bounding.bottom){
			Bounding.bottom	=	pt.y;
		}
	}
	return	0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Redessine ou Efface un segment elastique.
// Fonction factorisant la première partie de la visualisation du mouvement
// de segment, càd, l'effacement ou le redessin de l'élastique/précédent.
// Les points p1 et pt sont les coordonnées du segment.
// Le contexte pDC est un contexte physique mis à jour.
// Remarque: l'effacement et le redessin sont en fait une seule et même
// fonction. Selon que l'élastique est déjà présente ou non, il s'agit
// respectivement d'un effacement ou d'un redessin.
///////////////////////////////////////////////////////////////////////////////
short RedSegElast(CPoint p1, CPoint pt, CDC *pDC, CClientDC *pwd)
{
	COLORREF cr = RGB(255, 0, 0);
	CPen	CrayonR(PS_SOLID, 1, cr);
    CPen*	oldcrayon	=	pwd->SelectObject(&CrayonR);
	int lastmode =  pwd->SetROP2( R2_XORPEN );
	// Convertion en coordonnées physiques:
	pDC->LPtoDP(&p1);
	pwd->MoveTo(p1);
	// Position courante de la souris en coordonnées physiques:
	pDC->LPtoDP(&pt);
	// Le lineTo suivant a pour effet d'effacer l'élastique précédant (SetRop2()):
	pwd->LineTo(pt);
	// Restitution du mode de dessin des polylignes:
	pwd->SetROP2( lastmode );
	// Restitution du crayon initial
	pwd->SelectObject(oldcrayon);
	return 0;
}



///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//				COMMANDE de CREATION de POLYLINES
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
// Rafraichir la polyline en cours de construction:
// La fonction est appelée par la méthode virtuelle "Draw" de la classe TCmd,
// ce qui a pour effet de redessiner la commande en cours de saisie.
///////////////////////////////////////////////////////////////////////////////
short poly_refresh(TCmd *saisie, CDC *pDC, TDocCoo	*Rp)
{
	TList	*datas	=	saisie->Datas;
	long npt, i;

	if (!(npt = datas->Cardinal())) return 1;
	XPoint	pi;
	// Définition de la couleur et du crayon:
	CPen	CrayonR(PS_SOLID, Rp->GrAtt->PolyEpais, Rp->GrAtt->PolyColor);
    CPen*	oldcrayon	=	pDC->SelectObject(&CrayonR);
	// REMARQUE: a faire !!!
	// tester éventuellement pour les desins de commandes complexes
	// si les vertex sont visibles avant redessin (pDC->RectVisible())

	// 1er point=> rectangle=point
	pi	=	(*datas)[0];
	// Dessin du vertex
	pDC->MoveTo(pi);
	if (npt == 1) pDC->LineTo(pi);
	// On doit reclaculer le + petit + grand X, + petit + grand Y
	// en re-parcourrant la liste:
	for (i = 1; i < npt; i++){
		pi	=	(*datas)[i];
		pDC->LineTo(pi);
		//pDC->MoveTo(pi);
	}
	// Tracé de l'élastique:
	CPoint	cpt	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	CClientDC pwd(saisie->pView);

	CRect	rc(pi, cpt);
	if (pDC->RectVisible(&rc)){
		RedSegElast(pi, cpt, pDC, &pwd);
	}
	saisie->last	=	1;
	pDC->SelectObject(oldcrayon);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Post-traitement des données de la commande PolyLine.
// Cette fonction CallBack est appelée automatiquement lorsque l'objet saisi
// est validé, et après tout le reste.
// Elle permet le cas échéant d'effectuer des post-traitements.
// Dans la plupart des cas, on est pas obligé de créer du code pour cette
// fonction, ni même de la définir (son pointeur peut être NULL.
// Dans le cas présent c'est d'ailleurs le cas et si l'on a mis un corps de
// fonction VIDE, c'est juste pour illustrer le format d'appel de ce type de
// fonction.
//
// De plus il faudra changer la forme d'appel à la fonction car si
// post-traitement il y a, il devrait en principe agir sur l'objet graphique
// validé et stocké dans la liste GrObj, et non sur les éléments de saisie
// temporaires qui n'ont pas le même format (des CPoint au lieu de TVect).
// De plus la fonction commande_data_valid qui termine en validant les données
// effectue déjà le stockage des infos dans GrObj.
// L'utilité de la présente fonction est donc discutable qq soit la commande.
// ENFIN, il faudrait trouver un moyen en sortie de commande validée, de savoir
// quel est l'objet graphique qui a été ajouté dans GrObj ???
// A priori, c'est le dernier objet de la liste GrObj, mais dans certains cas
// cela pourrait ne pas être le cas ?!.
// Et il faudrait aussi une fois la commande terminer pouvoir dire si l'on est
// sorti par une validation, un ESCAPE, ...
// => A VOIR !!!!! ?????
///////////////////////////////////////////////////////////////////////////////
short polyline_post(TCmd *saisie, CDC *pDC, TDocCoo	*Rp)
{
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Lorsque la position de la souris bouge lors de la commande polyligne
// on fait réagir l'élastique:
///////////////////////////////////////////////////////////////////////////////
short polyline_visu_mov(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// 1: Effacer la ligne élastique précédente si elle existe:
	// Récupération du point courrant de la souris
	CPoint	cpt	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	// Récupération du point précédant de la souris (dès fois que les
	// évènement windows aient sauté une étape).
	// En effet, de la sorte, on est sûrs de bien effacer le dernier segment
	// élastique créé. Le nouveau segment est alors celui qui part du dernier
	// point validé et allant jusqu'à la nouvelle position de la souris
	CPoint	lpt	=	((CSourisView *)(saisie->pView))->Mickey.GetLastPos();
	// Récupérer le dernier point saisi et validé
	TList	*datas	=	saisie->Datas;
	// Si l'on a pas encore saisi le premier point, ce n'est pas la peine de
	// tracer quoi que ce soit.
	long npt;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	// On essaye en DEVICE DC, puisque en LOGIC DC cela ne marche pas
	// comme pour les BITMAPS (voir PB du rectangle de la souris).
	// Alors qu'en coordonnées physiques, cela fonctionne très bien!
	// (ne pas tenir compte de la DOC à ce sujet)
	// Contexte Physique associé à la fenêtre d'affichage:
	CClientDC pwd(saisie->pView);
	// Effacer le dernier segment élastique qui va du dernier point valide
	// saisi de la polyligne, jusqu'à la position PRECEDENTE de la souris.
	if (saisie->last) RedSegElast(fpt, lpt, pDC, &pwd); else saisie->last = 1;
	// Remettre l'élastique allant du dernier point validé à la position
	// COURRANTE de la souris.
	RedSegElast(fpt, cpt, pDC, &pwd);

	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Visualisation lorsque l'utilisateur veut utiliser la fonctionnalité "EXTremité"
// de saisie de la polyligne.
// Lorsque l'utilisateur déplacera sa souris sur le dessin, si il passe au dessus
// d'un point qui correspond aux critères nécessaires, la forme du curseur est
// alors changée (voir la fonction SetCursor() de MFC je crois), afin qu'il se
// rende compte qu'il peut selectionner l'extrémité correspondante.
// Cette fonctionalité n'est pour l'instant pas mise en oeuvre, car elle est assez
// complexe, necéssite de scruter l'ensemble des bojets graphiques de la liste
// GrObj du document en filtrant sur les Boundings Rect afin de ne pas trop
// pénaliser les temps de traitement.
// De plus cela nécessite également, de modifier le graphe de la commande pour
// rajouter des états permettant de passer de ce mode EXT au mode NORMAL et
// vice-versa.
// Dans un premier temps on écrira juste la fonction qui scrute les objets de
// GrObj et qui renverra un pointeur sur l'extremité trouvée si elle existe.
// De plus cela nécessitera la création de la notion de proximité, ainsi que le
// paramètrage/maintient du facteur correspondant.
///////////////////////////////////////////////////////////////////////////////
short polyline_visu_ext(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// On annule le dernier point saisi (s'il y en a un).
// Il y a un choix à faire selon que l'on decide ou non que faire UNDO au premier
// point fait sortir de la commande.
///////////////////////////////////////////////////////////////////////////////
short polyline_data_undo(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// 1: On efface le dernier segment elastique:
	CPoint	cpt	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	TList	*datas	=	saisie->Datas;
	// Si l'on a pas encore saisi le premier point, on sort
	long npt;
	if ((npt = datas->Cardinal()) < 2) return 1;
	XPoint	fpt;
	fpt		=	(*datas)[npt-1];
	CClientDC pwd(saisie->pView);
	RedSegElast(fpt, cpt, pDC, &pwd);
	// 2: On retire le dernier point: mais avant on le sauve car sa position
	//    servira à calculer la zone à invalider:
	XPoint	lp1	=	fpt;
	datas->Delete(npt-1, 1);
	// 3: On invalide le rectangle du segment allant du nouveau dernier point
	//    à celui effacé.
	fpt	=	(*datas)[npt-2];
	// Afin d'éviter le problème du au décalage dans le temps entre le "postage"
	// de la demande d'invalidate et le redessin, et du à "l'évènementiel":
	// Pour éviter ce problème on a retenu la solution de "trapper" l'évènement
	// par le calback de dessin des commandes (fonction virtuelle TObj::Draw),
	// qui a pour effet de redessiner le nouvel elastique.
	// Celui-ci n'est pas redéssiné dans la présente fonction mais dans le callback
	// de redraw pour la commande polyline et situé dans la fonction OnDraw() de la
	// classe CSourisView, qui appelle la méthode GrObj->Draw(), qui déclenche la
	// méthode TCmd::Draw() de toutes les commandes et déclenche par conséquence
	// la fonction "Refresh" de la polyligne, ayant pour effet de redessiner
	// la polyligne en cours de validation (ainsi que les autres commandes).
	CRect	Rinv(lp1, fpt);
	pDC->LPtoDP(&Rinv);
	// Remettre dans le bon sens le rectangle:
	Rinv.NormalizeRect( );

// !!!
// Remplacer l'InvalidateRect quelques lignes + loin
// il faudra ensuite calculer le vrai rectangle "oblique" du vertex à invalider
/*	CPoint lpP[4] = {CPoint(Rinv.left, Rinv.top), CPoint(Rinv.right, Rinv.top), CPoint(Rinv.right, Rinv.bottom), CPoint(Rinv.left, Rinv.bottom)};
	CRgn rgn;
	if (rgn.CreatePolygonRgn( lpP, 4, ALTERNATE )){
		int bidon = 1; // ok
	}
	saisie->pView->InvalidateRgn( &rgn);
	rgn.DeleteObject();*/
// !!!

	// Remarque: le rectangle d'invalidation devra être augmenté de la moitié
	// de l'épaisseur du + gros côté du VERTEX de  chaque côté.
	// Ensuite, on devra se servir du membre "epaisseur" de la classe TPoint
	// en prenant la + grande des 2 point constituant le vertext éffacé.
//	Rinv.InflateRect((short)(Rp->GrAtt->PolyEpais/2), (short)(Rp->GrAtt->PolyEpais/2));
	// On spécifie qu'il n'y a pas d'élastique présent au moment de l'invalidation
	saisie->last = 0;
	saisie->pView->InvalidateRect( &Rinv);

//	RedSegElast(fpt, cpt, pDC, &pwd);

	// Recalculer entièrement le bounding rectangle car le point a été supprimé
	saisie->CalBound( );
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// On valide la saisie en recopiant la définition de la polyligne dans un objet
// graphique adéquat du document.
// Ensuite on libère éventuellement ce qu'il faut libérer, puis on remet la
// commande à l'état inactif.
// Cette fonction est déclenchée lorsque l'on a saisi des points et que l'on
// frappe la touche "CR" (retour chariot).
///////////////////////////////////////////////////////////////////////////////
short polyline_data_valid(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// Recopier les points/attributs de polyligne dans l'objet du document:
	// On spécifie que la commande est finie. Rem: comme on l'a dit + haut
	// on aurait aussi pu mettre un ARC sortant, qui pointerait sur NULL à la
	// validation.
	saisie->status	=	NULL;
	CSourisView	*SvW	=	(CSourisView *)(saisie->pView);
	CSourisDoc	*pDoc	=	SvW->GetDocument();
	// Le point courant de la souris permet d'effacer l'élastique avant de
	// rafraichir la partie validée de la polyline:
	CPoint	cpt	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	// Créer un Objet de type PolyLine, qui lui est un "vrai" objet graphique
	// de classe TObjGraph dérivé.
	TPolyLine	*newpol =	new TPolyLine(
			Rp->GrAtt->PolyColor,		// Couleur
			Rp->GrAtt->PolyEpais,		// Epaisseur
			0);							// Ouverte

	TList	*Datas	=	saisie->Datas;
	// Si l'on a pas saisi de premier point, on sort:
	long npt;
	if (!(npt = Datas->Cardinal())) return 1;
	// Scanner la liste des points CPoint et la transformer en liste de TVect:
	XPoint	pi;
	long	i;
	for (i = 0; i < npt; i++){
		pi	=	(*Datas)[i];
		// Ajouter le Cpoint pi à la polyligne:
		// Remarque: la méthode AddPoint effectue une projection inverse
		// d'un CPoint "document" vers un TVect 3D avant de l'enregistrer
		// dans la Polyligne.
		newpol->AddPoint(Rp, &pi, NULL);
	}
	// Mettre à jour le centre de GRAVITE de l'objet:
	newpol->CentreGrav();
	// Ajouter l'objet polyline créé à la liste des objets graphiques GrObj
	pDoc->GrObj->Append(new TAtom(newpol));
	XPoint	fpt;
	fpt	=	(*Datas)[npt-1];

	// sauver le point dont le pointeur va disparaitre car on en a besoin
	// pour déclencher le RedSegElast.
	XPoint	ppt		=	fpt;
	// Vider la liste:
	Datas->Delete(0, Datas->Cardinal());
	// Effacer le dernier élastique:
	CClientDC pwd(saisie->pView);
	RedSegElast(ppt, cpt, pDC, &pwd);
	// Déclencher le rafraichissement de tout le rectangle englobant la polyligne:
	saisie->CmdInvalide(Rp, pDC, Rp->GrAtt->PolyEpais);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// La saisie de la poliligne a été abandonnée, parceque la touche "ESC" a été
// frappée, ou bien que l'on a fait un UNDO (touche "U"), alors que l'on en était
// à l'étape de la saisie du 1er point de la polyligne.
///////////////////////////////////////////////////////////////////////////////
short polyline_data_cancel(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// 1: Effacer la polyligne:
	//    pour cela on se servira du rectangle englobant l'objet
	//    (bounding rectangle englobant l'ensemble des objets graphiques).
	//    Ainsi on invalidera ce rectangle après avoir détruit la liste des
	//    saisis de la commande.
	CPoint	cpt	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();

	// 2: Détruire la liste des points déjà saisis:
	TList	*Datas	=	saisie->Datas;
	// Si l'on a pas encore saisi le premier point, on sort
	long npt;
	if (!(npt = Datas->Cardinal())) return 1;
	XPoint	ppt;
	ppt	=	(*Datas)[npt-1];
	// Vider la liste:
	Datas->Delete(0, Datas->Cardinal());
	// Mettre la commande à l'état inactif:
	saisie->status	=	NULL;
	// Effacement du dernier segment élastique:
	CClientDC pwd(saisie->pView);
	RedSegElast(ppt, cpt, pDC, &pwd);
	// Invalidation du rectangle entourant l'objet:
	saisie->CmdInvalide(Rp, pDC, Rp->GrAtt->PolyEpais);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Validation du point en cours de saisie dans la commande polyligne.
// La position courrante de la souris est stockée comme dernier point de la
// polyligne.
///////////////////////////////////////////////////////////////////////////////
short polyline_data_valpt(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// 1: récupération du dernier point validé précédement:
	TList	*datas	=	saisie->Datas;
	// Si l'on a pas encore saisi le premier point, ce n'est pas la peine de
	// tracer quoi que ce soit. De plus, dans ce cas il n'y aura pas non plus
	// de vextex et de LineTo à effectuer
	XPoint p1;
	long	npt;
	short	unique;
	if (!(npt = datas->Cardinal())){
		// Nous sommes en train de valider le 1er pt
		unique = 1;
	}else{
		// Récupérer le dernier point validé précédement
		p1	=	(*datas)[npt-1];
		unique	=	0;
	}
	// 2: Ajout du nouveau point en fin de liste des Datas
	CPoint	point	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	XPoint	*pt = new XPoint;
	*pt = point;
	datas->Append(pt, NULL);
	// Mise à jour du "Bounding" Rectangle:
	saisie->UpdBound(point);
	// 3: Redessin du segment en couleur définitive:
	// Remarques: le document stocke la couleur courante ainsi que l'épaisseur
	// du segment à venir.
	// En outre, la commande elle-même, pourra à terme, gràce à de nouveaux
	// évènements, par exemple, changer en cours de saisie la couleur ou bien
	// l'épaisseur des vertex (ou encore combiner des segments de droite et des
	// courbes...)
	CPen		CrayonR(PS_SOLID, Rp->GrAtt->PolyEpais, Rp->GrAtt->PolyColor);
    CPen		*oldcrayon	=	pDC->SelectObject(&CrayonR);
	// Dessin du vertex
	if (unique){
		// Pas de point précédent=> la ligne sera le 1er point
		pDC->MoveTo(point);
	}else{
		// Ligne allant du point précédent au nouveau point
		pDC->MoveTo(p1);
	}
	// Ligne jusqu'au nouveau point:
	pDC->LineTo(point);
	// Restitution du crayon initial
	pDC->SelectObject(oldcrayon);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Fonction de création d'une commande de type PolyLine.
// Ce type de fonction sert à définir et créer l'objet de type TSaisie
// correspondant à la commande désirée.
// Pour toutes les commandes de saisie, ou de visualisation, la méthode est la
// même et se décompose dans les étapes suivantes:
//
// 1: On crée un GRAPHE de commande, puisque l'algorithme de gestion des commandes
//    repose sur un graphe où les Nodes sont des ETATS, et où les ARCS sont des
//    évènements. On passe d'un état à un autre lorsqu'un évènement se produit.
//    On peut bien entendu, boucler autour d'un Node (ou état) lorsque la commande
//    est répétitive. C'est par exemple le cas de la présente commande polyline
//    pour laquelle, on saisi un nombre indéterminé à l'avance de VERTEX.
//    Un Node spécial dont le pointeur est NULL, déclenche la fin de la commande.
//    Chaque évènement est produit par la souris, le clavier, ... ou tout autre
//    dispositif d'entrée.
// 2: On crée autant de Nodes qu'il y a d'états dans la commande: il faut noter
//    qu'il peut y avoir plusieur façons d'écrire la même commande avec des graphes
//    similaires mais différents et avec plus ou moins de Nodes et d'arcs.
//    Les ARCS étant les évènements.
// 3: Pour chaque Node, on crée la liste des ARCS sortants, ou évènements amenant
//    au Node suivant (qui peut le même que Node courant).
//    Afin de ne pas trop se perdre dans la définition de graphes complexes, on
//    adoptera la notation suivante (qui d'ailleurs n'était pas déjà mise en place
//    pour la commande ci-après).
//    Chaque évènement (ou condition déclenchante) possible au sein du Node n°i
//    est codé (nommé) de la façon suivante:
//    Cond(i)(j ou E ou V)(k=a,b,c,d...z). Par exemple, si un état (ou node)
//    n° 1 doit surveiller 4 évènements différents, les ARCS seront numéroté a,b,c,d
//    pour l'indice k.
//    i est l'indice du node de départ (node courrant) donc 1.
//    j est le n° du node vers lequel l'évènement amène sauf dans les cas ou l'état
//    destination est ESCAPE (E), VALIDATION (V). Cette notation est simplement pour
//    mieux se repérer au sein de tous les ARCS.
//    Par exemple: Cond12b est le second ARC du node 1, qui va vers le node 2.
//    Cond1Ec, est le 3ième ARC qui part du node 1 et qui va vers le node E (node
//    de l'état ESCAPE)
//    Cond1Vd est le 4ième ARC qui part du node 1 et qui va ver l'état de VALIDATION
//
// 4: Un fois les conditions du Node Crées, on crée un ARC par condition allant
//    du Node source vers le Node destination. On precise à chaque fois 2 pointeurs
//    de fonctions:
//    - Pointeur de callBack de visualisation
//    - Pointeur de callBack de validation de donnée intermédiaire (ou global..)
//    On précise aussi un libéllé d'évènement qui correspond à l'action qui fait
//    transiter d'un état à un autre.
//
// 5: On ajoute au Graphe, la liste des NODES et des ARCS ainsi définis pour compléter
//    la définition du comportement de la commande.
//
// 6: Enfin, on crée un objet de classe TCmd dont le libéllé est le descriptif (ou nom)
//    de la commande.
//
// Remarque: les libéllés de NODES, d'ARCS, et de COMMANDE serviront à être affichés
// dans la barre d'état en bas de la fenêtre principale de l'application, afin de
// guider l'utilisateur dans la succession d'action qu'il aura à faire pourt mener
// à bien sa saisie.
//
// La commande est alors prète à être utilisée, et TOUTES les commandes fonctionnment
// exactement de la même façon, sans que le programme principal ne sache quelle commande
// il est en train d'exécuter. Le code est ainsi souple, générique et très compact.
// De plus, un certain nombre de composant (de fonctions et méthodes) de bas niveau
// (par exemple, dessin d'un segment elastique, d'un rectangle elastique...) pourront
// être factorisés, ce qui permettra à terme ne ne plus avoir à définir QUE le GRAPHE
// de la commande, pour faire fonctionner des commandes de saisie (ou autre) de façon
// très simple !!!
///////////////////////////////////////////////////////////////////////////////
TCmd* PolyLigneCmd()
{
	// 1: Initialisation du contexte graphique:
	// n'est nécessaire que si l'on veut effectuer une action graphique
	// à l'initialisation de la commande. Ce qui n'est pas le cas
	// pour l'instant. Car en effet, sinon, le contexte graphique
	// est ré-initialisé à chaque fois que l'on passe par la fonction
	// TCmd::ExecCmd( ). En effet, comme les appels d'éxécution de la
	// commande sont parsemés et envoyés depuis la vue, il est nécéssaire
	// à chaque appel de s'assurer que le contexte est correct.
/*	CSourisView	*vw		=	(CSourisView *)pView;
	CSourisDoc	*pDoc	=	vw->GetDocument();
	CClientDC uDC(vw);
	CClientDC *pDC = &uDC;
	vw->OnPrepareDC(pDC);
	pDC->SetWindowOrg(pDoc->DocSysCo->GetDocOrig());**/

	TGraphe* Graph	=	new TGraphe();
	TCmdNode *e0	=	new TCmdNode("Entrer le premier point:");
	TCmdNode *e1	=	new TCmdNode("Entrer une extremité:");
	TCmdNode *e2	=	new TCmdNode("Polyligne abandonnée.");

	// UNDO: dépile des points si il y en a et retourne à l'état 0:
	TCmdArc *evt0	=	new TCmdArc(
							UND,
							e0,
							e0,
							NULL, polyline_data_undo,
							"Undoing..."
							);
	// CAR: valide les points saisis si il y en a et sort de la commande:
	TCmdArc *evt1	=	new TCmdArc(
							CAR,
							e0,
							NULL,
							NULL, polyline_data_valid,
							"Validating..."
							);
	// ESC: abandonne la commande quelque soit l'état où elle en est:
	TCmdArc *evt2	=	new TCmdArc(
							ESC,
							e0,
							e2,
							NULL, polyline_data_cancel,
							"Canceling..."
							);
	// CLIC gauche: stocke un point supplémentaire et reprend à la saisie
	TCmdArc *evt3	=	new TCmdArc(
							SMPCLICG,
							e0,
							e0,
							NULL, polyline_data_valpt,
							"Vers Choose next point..."
							);
	// EXT: change la cible de forme et demande la saisie d'une extrémité
	TCmdArc *evt4	=	new TCmdArc(
							EXT,
							e0,
							e1,
							polyline_visu_ext, NULL,
							"Passage en mde ext..."
							);
	// MVT: déplacement du segment représentant le point suivant:
	TCmdArc *evt5	=	new TCmdArc(
							MVTMOUSE,
							e0,
							e0,
							polyline_visu_mov, NULL,
							"Déplacement pt desti..."
							);
	// Ajout des ARCS sortants du Node 0
	e0->AddArcs(AROUT, evt0, evt1, evt2, evt3, evt4, evt5, NULL);
	// Ajout des NODES du graphe:
	Graph->Nodes->Append(e0, e1, e2, NULL);
	// Ajout de la liste des ARCS du graphe:
	Graph->Arcs->Append(evt0, evt1, evt2, evt3, evt4, evt5, NULL);
	// Création de la commande proprement dite:
	TCmd *polycmd = new TCmd(Graph, e0, "Polyline:", polyline_post, poly_refresh);

	// Affichage dans la barre d'état, de l'état initial de la commande:
	//(vw)->Mickey.BarreOut(e0->libel);
	
	// Retourner le pointeur sur l'objet TCmd
	return polycmd;	// OK
}



///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//				COMMANDE de ZOOM GENERIQUE 2 FENETRES
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
// La commande ZOOM a été abandonnée par la touche "ESC" ou des "UNDO"
// successifs (touche "U").
///////////////////////////////////////////////////////////////////////////////
short zoom_data_cancel(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// Cancel provoque l'effacement de la liste des points, puis l'invalidation
	// des 2 rectangles Vider la liste:
	TList	*datas	=	saisie->Datas;
	long npt	=	datas->Cardinal();
	if (!npt) return	1;
	XPoint	p1;
	p1	=	(*datas)[0];
	CPoint	cp	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	// Des points ont été saisis (forcément<4 car sinon déjà fini)
	if (npt > 1){
		// 2 points ou plus=> le 1ère fenêtre est déjà saisie:
		// Invalidation de la 1ère fenêtre
		XPoint	p2;
		p2	=	(*datas)[1];
		CRect	Rinv(p1, p2);
		pDC->LPtoDP(&Rinv);
		// Remettre dans le bon sens le rectangle:
		Rinv.NormalizeRect( );
		Rinv.InflateRect((short)1, (short)1);
		saisie->pView->InvalidateRect( &Rinv);
	}else{
		// 1 point=> invalider la 1ère fenêtre en cours de construction
		CRect	Rinv(p1, cp);
		pDC->LPtoDP(&Rinv);
		// Remettre dans le bon sens le rectangle:
		Rinv.NormalizeRect( );
		Rinv.InflateRect((short)1, (short)1);
		saisie->pView->InvalidateRect( &Rinv);
	}
	if (npt > 2){
		// 3 points=> Invalider la seconde fenêtre en cours de construction
		XPoint	p3;
		p3	=	(*datas)[2];
		CRect	Rinv(p3, cp);
		pDC->LPtoDP(&Rinv);
		// Remettre dans le bon sens le rectangle:
		Rinv.NormalizeRect( );
		Rinv.InflateRect((short)1, (short)1);
		saisie->pView->InvalidateRect( &Rinv);
	}
	// Effacer les données saisies:
	datas->Delete(0, datas->Cardinal());
	return 0;	// OK
}

///////////////////////////////////////////////////////////////////////////////
// Dessin d'un rectangle quelconque dans le contexte passé en paramètre.
///////////////////////////////////////////////////////////////////////////////
short DrawRect(CRect Rec, CDC *pwd)
{
	pwd->MoveTo(Rec.left,  Rec.top);
	pwd->LineTo(Rec.right, Rec.top);
	pwd->LineTo(Rec.right, Rec.bottom);
	pwd->LineTo(Rec.left,  Rec.bottom);
	pwd->LineTo(Rec.left,  Rec.top);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Dessin ou effacement du rectangle "élastique".
///////////////////////////////////////////////////////////////////////////////
short RedRectElast(CPoint p1, CPoint pt, CDC *pDC, CClientDC *pwd)
{
	COLORREF cr = RGB(255, 0, 0);
	CPen	CrayonR(PS_SOLID, 1, cr);
    CPen*	oldcrayon	=	pwd->SelectObject(&CrayonR);
	int lastmode =  pwd->SetROP2( R2_XORPEN );
	CRect	Rec(p1, pt);
	// Convertion en coordonnées physiques:
	pDC->LPtoDP(&Rec);
	Rec.NormalizeRect( );
	DrawRect(Rec, pwd);
	// Restitution du mode de dessin des polylignes:
	pwd->SetROP2( lastmode );
	// Restitution du crayon initial
	pwd->SelectObject(oldcrayon);
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
// Validation du 1er point de la zone courrante:
// On stocke le point saisi puis on trace le rctangle de selection
///////////////////////////////////////////////////////////////////////////////
short zoom_data_val_pt(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	TList	*datas	=	saisie->Datas;
	// Ajout du nouveau point en fin de liste des Datas
	CPoint	point	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	XPoint	*pt	=	new XPoint(point);
	saisie->Datas->Append(pt, NULL);
	CClientDC pwd(saisie->pView);
	// Dessin du rectangle:
	RedRectElast(point, point, pDC, &pwd);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Réaction déclenchée lorsque la souris bouge lors de la commande ZOOM GEN
///////////////////////////////////////////////////////////////////////////////
short zoom_visu_move(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// On efface le rectangle precedant:
	CPoint	lp	=	((CSourisView *)(saisie->pView))->Mickey.GetLastPos();
	CClientDC pwd(saisie->pView);
	long npt;
	TList	*datas	=	saisie->Datas;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	// Dessin du rectangle précédant(effacement):
	RedRectElast(fpt, lp, pDC, &pwd);
	CPoint	cp	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	// Dessin du rectangle courant(redessin):
	RedRectElast(fpt, cp, pDC, &pwd);
	return 0;	// OK
}

///////////////////////////////////////////////////////////////////////////////
// Fonction retraçant/effaçant directement une ou 2 fenêtres.
// numfen: n° de la fenêtre à dessiner/effacer (0 ou 1)
// isfini: VRAI si la fenêtre n° numfen est finie (pas en cours de saisie)
// lastmo: VRAI si l'on doit prendre la position précédente et non courrante
//         de la souris pour dessiner une fenêtre incomplète (en cours de saisie)
//
// On a les cas de figure suivants:
// 1: numfen = 0 => on ne retrace que la première fenêtre AVEC
//    - Si isfini==FALSE, on prend GetMouse/GetLastPos selon que lastmo=FALSE/TRUE
//    - Si isfini==TRUE , on prend les point n°0 et n°1
// 2: numfen = 1 => on redessine/efface les 2 fenêtres AVEC
//    - La première fenêtre est redessinée/effacée avec les points n°0 et 1
//    - Si isfini==FALSE, on trace la 2nde fenêtre avec le point n°3 et
//      avec le point GetMouse/GetLastPos selon que lastmo=FALSE/TRUE
//
// A VOIR JE NE SUIS PAS SUR QUE CETTE FONCTION SERVE A QQ CHOSE
///////////////////////////////////////////////////////////////////////////////
short TCmd :: ReDrawZomWin(CDC *pDC, short numfen, short isfini, short lastmo)
{
	long npt;
	if (!(npt = Datas->Cardinal())) return 1;	// Rien a redessiner/effacer
	XPoint	p1,	p2,	p3,	p4, mpt;

	// Récupérer le point de la souris:
	if (!isfini){
		CPoint	mpt;
		if (lastmo){
			mpt	=	((CSourisView *)pView)->Mickey.GetLastPos();
		}else{
			mpt	=	((CSourisView *)pView)->Mickey.GetMouse();
		}
	}
	// Fenêtre n° 0:
	if (numfen>=0){
		// Récupérer les points 0 et 1:
		p1		=	(*Datas)[0];
		p2		=	(*Datas)[1];
	}
	if ((!numfen) && (!isfini)) p2 = mpt;

	// Fenêtre n° 1:
	if (numfen>= 1){
		// Récupérer le points 2
		// et le point 3 si isfini (normalement jamais le point n°3):
		p3		=	(*Datas)[2];

		if (isfini){
			// Rem: normalement on appelera pas cette fonction avec les 2
			// fenêtres terminées:
			p4		=	(*Datas)[3];
		}else{
			p4		=	mpt;
		}
	}
	CClientDC pwd(pView);
	CRect	rc;
	rc		=	CRect(p1, p2);
	if (pDC->RectVisible(&rc)){
		RedRectElast(p1, p2, pDC, &pwd);
	}
	rc		=	CRect(p3, p4);
	if (pDC->RectVisible(&rc)){
		RedRectElast(p3, p4, pDC, &pwd);
	}
	return	0;		// OK
}
///////////////////////////////////////////////////////////////////////////////
// Réaction lorsque l'on frappe la touche "U" pour UNDO.
///////////////////////////////////////////////////////////////////////////////
short zoom_visu_undo(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// On dépile 1 point de la liste.
	// Cependant, on ne fera pas la même chose selon qu'on a déjà saisi
	// un rectangle entier ou qu'on est en cour de saisie du rectangle.
	// - En cours de saisie: le rectangle élastique doit être effacé puis
	//   on revient à la selection du 1er point
	// - Déjà saisi: on revient à la selection du 2nd point de la fenêtre precédente
	long npt;
	TList	*datas	=	saisie->Datas;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	// Sauver le dernier point
	XPoint	lpt;
	lpt		=	fpt;
	CPoint	cp	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	CClientDC pwd(saisie->pView);
	// Dépiler le dernier point:
	datas->Delete(npt-1, 1);

	if ((npt == 3)||(npt == 1)){
		// On est en train de saisir le dernier point d'une des fenêtres
		// =>effacer le rectangle élastique allant du dernier point valide
		// au point de la souris.
		RedRectElast(lpt, cp, pDC, &pwd);
	}else{
		// On a forcément 2 points de saisis (car si c'était 4 on aurait
		// fini la commande et on ne pourrait pas faire UNDO.
		// Rem: ne pas confondre UNDO dans la commande et la commande UNDO
		// qui elle permet de défaire une polyligne dejà saisie.
		// => On reprend la saisie du second point de la 1ère fenêtre
		// à l'élastique courrant:
		// 1: on efface le rectangle qui était déjà saisi:
		XPoint	zpt;
		zpt		=	(*datas)[datas->Cardinal()-1];
		RedRectElast(zpt, lpt, pDC, &pwd);
		// On retrace le nouvel élastique courant:
		RedRectElast(zpt, cp, pDC, &pwd);
	}
	// Remarque: le passage au nouvel "état" de la commande se fait automatiquement
	// selon le contexte, car c'est le graphe qui gère les transitions
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// En cas de validation une fois tous les points saisis, on appelle la commande
// de zoom correspondante.
// Cette fonction est déclenchée par la frappe de la touche "CR" (retour chariot)
///////////////////////////////////////////////////////////////////////////////
short zoom_data_valid(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// On commence par valider le dernier point saisi
	zoom_data_val_pt(saisie, a, pDC, Rp);
	TList	*datas	=	saisie->Datas;
	long	npt;
	if ((npt = datas->Cardinal()) < 4) return 1;// Erreur:normal impossible
	XPoint	p1;
	p1	=	(*datas)[0];
	XPoint	p2;
	p2	=	(*datas)[1];
	XPoint	p3;
	p3	=	(*datas)[2];
	XPoint	p4;
	p4	=	(*datas)[3];
	CSourisView	*pView	=	(CSourisView *)(saisie->pView);


	// Créer un nouvel état de visualisation:
	TDocCoo *DocSysCo2	=	new TDocCoo(MM_LOMETRIC);
	// L'ajouter à la liste des états:
	pView->VisuLst->Append(DocSysCo2, NULL);
	// Copier les infos de l'état précédant dans l'état nouvellement
	// créé avant de modifier le nouveau
	*DocSysCo2	=	*pView->DocSysCo;
	// Faire pointer l'état courant sur le nouveau
	pView->DocSysCo	=	DocSysCo2;

	// Appeller la fonction de zoom (qui modifiera l'état de visu)
	pView->OnZoomDoc(p1, p2, p3, p4);
	// Effacer les données qui sont devenues inutiles
	datas->Delete(0, datas->Cardinal());
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Fonction de rafraichissement en cours de saisie de la commande.
///////////////////////////////////////////////////////////////////////////////
short ZoomGen_refresh(TCmd *saisie, CDC *pDC, TDocCoo	*Rp)
{
	// On redessine le ou les rectangles:
	long npt;
	TList	*datas	=	saisie->Datas;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	CPoint	cp		=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	CClientDC pwd(saisie->pView);
	CRect	rc;
	if (npt >= 2){
		// Redessiner le 1er rectangle validé
		XPoint	p1;
		p1	=	(*datas)[0];
		XPoint	p2;
		p2	=	(*datas)[1];
		rc			=	CRect(p1, p2);
		if (pDC->RectVisible(&rc)){
			RedRectElast(p1, p2, pDC, &pwd);
		}
	}
	// Redessiner aussi l'élastique courrant: mais ne le redessiner que si il
	// fait partie de la zone invalidée, car il est dessiné en XOR, ce qui
	// fait que si on fait un scroll en cours de construction, le redessin provoque
	// l'effacement au lieu du dessin
	rc = CRect(fpt, cp);
	if (pDC->RectVisible(&rc)){
		RedRectElast(fpt, cp, pDC, &pwd);
	}
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Définition de la commande ZOOM en 2 fenêtres:
// - Une fenêtre "SOURCE"
// - Une fenêtre "DESTINATION"
// Remarque:
// On a créé la commande en 2 niveaux différents, alors que l'on aurait pu la
// simplifier. En effet, on répète 2 fois la saisie d'une fenêtre, comme on
// répète n fois la saisie des VERTEX dans le cas de la commande POLYLINE.
// Cependant, si l'on veut individualiser les messages associés à un état
// particulier de la commande ZOOM, pour distinguer l'étape de sélection de
// la 1ère fenêtre de celle de la seconde fenêtre, il est nécessaire de créer
// 2 niveaux, même si les fonctions de callback qui les gèrent sont identiques.
// On aurait pu également modifier le message "PROMPT", au sein d'une des
// fonctions de CALLBACKs, en fonction du niveau de la fenêtre. C'est une choix
// à faire. Celui pour lequel on a opté définit plus d'ARCS, mais ce n'est pas
// vraiment grave.
///////////////////////////////////////////////////////////////////////////////
TCmd* ZoomGenCmd( )
{
	// 1: Création du GRAPHE de commande:
	//    ------------------------------
	TGraphe* Graph	=	new TGraphe();
	// 2: Création des NODES (ETATS) de la commande:
	//    -----------------------------------------
	TCmdNode *e0	=	new TCmdNode("Entrer 1er point zone source:");
	TCmdNode *e1	=	new TCmdNode("Entrer 2nd point zone source:");
	TCmdNode *e2	=	new TCmdNode("Entrer 1er point zone destin:");
	TCmdNode *e3	=	new TCmdNode("Entrer 2nd point zone destin:");
	// 3: Création des ARCS allant d'un état (NODE) à un autre:
	//    ----------------------------------------------------
	// ARC allant du Node n°0 vers le Node Esc (E soit NULL)
	TCmdArc *evt0Ea	=	new TCmdArc(
							ESC,
							e0,
							NULL,
							NULL, zoom_data_cancel,
							"Zoom Canceled..."
							);
	// ARC allant du Node n°0 vers le Node n°1
	TCmdArc *evt01b	=	new TCmdArc(
							SMPCLICG,
							e0,
							e1,
							NULL, zoom_data_val_pt,
							"1st point of 1st win selected..."
							);
	// ARC allant du Node n°0 vers le Node UNDO (<=>ESC, U=NULL)
	TCmdArc *evt0Uc	=	new TCmdArc(
							UND,
							e0,
							NULL,
							NULL, zoom_data_cancel,
							"Zoom Canceled..."
							);
	// ARC allant du Node n°1 vers le Node n°1: MOVE (tourne autour du Node n°1)
	TCmdArc *evt11a	=	new TCmdArc(
							MVTMOUSE,
							e1,
							e1,
							zoom_visu_move, NULL,
							"Zoom .moving 2nd point 1st win.."
							);
	// ARC allant du Node n°1 vers le Node n°2 (CLIC gauche)
	TCmdArc *evt12b	=	new TCmdArc(
							SMPCLICG,
							e1,
							e2,
							NULL, zoom_data_val_pt,
							"1st zone validated.."
							);
	// ARC allant du Node n°1 vers le Node ESC (E=NULL)
	TCmdArc *evt1Ec	=	new TCmdArc(
							ESC,
							e1,
							NULL,
							NULL, zoom_data_cancel,
							"Zoom canceled..."
							);
	// ARC allant du Node n°1 vers le Node n°0 (UNDO=retour sur Node precédent)
	TCmdArc *evt10d	=	new TCmdArc(
							UND,
							e1,
							e0,
							zoom_visu_undo, NULL,
							"Zoom .undoing 1st win.."
							);
	// ARC allant du Node n°2 vers le Node ESC (E=NULL)
	TCmdArc *evt2Ea	=	new TCmdArc(
							ESC,
							e2,
							NULL,
							NULL, zoom_data_cancel,
							"Zoom canceled..."
							);
	// ARC allant du Node n°2 vers le Node n°3 (CLIC gaauche)
	TCmdArc *evt23b	=	new TCmdArc(
							SMPCLICG,
							e2,
							e3,
							NULL, zoom_data_val_pt,
							"1st point of 2nd win selected..."
							);
	// ARC allant du Node n°2 vers le Node n°1 (UNDO=retour sur Node precédent)
	TCmdArc *evt21c	=	new TCmdArc(
							UND,
							e2,
							e1,
							zoom_visu_undo, NULL,
							"reselect 1st point 2nd win.."
							);
	// ARC allant du Node n°3 vers le Node n°3 (MOVE tourne autour de 3)
	TCmdArc *evt33a	=	new TCmdArc(
							MVTMOUSE,
							e3,
							e3,
							zoom_visu_move, NULL,
							"Zoom .moving 2nd point 2nd win.."
							);
	// ARC allant du Node n°3 vers le Node n°V (CR=Validation=NULL)
	TCmdArc *evt3Vb	=	new TCmdArc(
							CAR,
							e3,
							NULL,
							NULL, zoom_data_valid,
							"Zoom 2nd win validated..."
							);
	// ARC allant du Node n°3 vers le Node n°V (CLIC gauche=Validation=NULL)
	TCmdArc *evt3Vc	=	new TCmdArc(
							SMPCLICG,
							e3,
							NULL,
							NULL, zoom_data_valid,
							"Zoom 2nd win validated..."
							);
	// ARC allant du Node n°3 vers le Node n°2 (UNDO)
	TCmdArc *evt32d	=	new TCmdArc(
							UND,
							e3,
							e2,
							zoom_visu_undo, NULL,
							"reselect 2nd point 2nd win.."
							);
	// ARC allant du Node n°3 vers le Node n°E (ESC=abandon=NULL)
	TCmdArc *evt3Ee	=	new TCmdArc(
							ESC,
							e3,
							NULL,
							NULL, zoom_data_cancel,
							"Zoom canceled..."
							);
	// 4: Ajout des ARCS sortants, pour chacun des Nodes:
	//    ----------------------------------------------
	e0->AddArcs(AROUT, evt0Ea, evt01b, evt0Uc, NULL);
	e1->AddArcs(AROUT, evt11a, evt12b, evt1Ec, evt10d, NULL);
	e2->AddArcs(AROUT, evt2Ea, evt23b, evt21c, NULL);
	e3->AddArcs(AROUT, evt33a, evt3Vb, evt3Vc, evt32d, evt3Ee, NULL);
	// 5: Ajout des NODES eux-mêmes:
	//    -------------------------
	Graph->Nodes->Append(e0, e1, e2, e3, NULL);
	// 6: Ajout des ARCS eux-mêmes:
	//    ------------------------
	Graph->Arcs->Append(
		evt0Ea, evt01b, evt0Uc,
		evt11a, evt12b, evt1Ec, evt10d,
		evt2Ea, evt23b, evt21c,
		evt33a, evt3Vb, evt3Vc, evt32d, evt3Ee, NULL
	);
	// 7: Création de la commande elle même:
	//    ---------------------------------
	TCmd *ZoomGen = new TCmd(Graph, e0, "Zoom Gen:", NULL, ZoomGen_refresh);
	// 8: Retourner le pointeur d'objet "TCmd"
	//    -----------------------------------
	return ZoomGen;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Transforme un RECTANGLE en CARRE de taille maximum par rapport aux dimensions
// intitiales du rectangle.
// Si ismax est à TRUE, on le maximise.
// Si ismax est à FALSE, on le minimise.
// On augmente/diminue la taille du rectangle uniquement en allant vers le point
// pt si celui-ci est spécifié en paramètre et non NULL.
// Si le point pt est NULL ou non passé, on augmente/diminue le rectangle
// en répartissant des 2 côtés: dans ce cas il faut que le côté maxi/mini soit
// PAIR, ou alors il y aura un arrondi dans l'InflateRect
//
// Remarque: en entrée le rectangle est normalisé. On a donc à priori toujours
// top>bottom et right>left.
///////////////////////////////////////////////////////////////////////////////
short RectToCarre(CRect *Rec, CPoint *pt=NULL, short ismax=TRUE)
{
	int	CoteX, CoteY;
	if ((CoteX = abs(Rec->right - Rec->left)) > (CoteY = abs(Rec->top - Rec->bottom))){
		// Le côté X est + grand que le côté Y
		if (ismax == TRUE){
			// Maximiser en bougeant les Y:
			if (pt){
				// par les Y et vers pt ce qui signifie qu'il faut maximiser la distance entre pt
				// et le nouveau Y
				if (Rec->top > pt->y){
					// On Inflate vers le bas:
					Rec->InflateRect(0, 0, 0, CoteX-CoteY);
				}else{
					// On Inflate vers le haut:
					Rec->InflateRect(0, CoteX-CoteY, 0, 0);
				}
			}else{
				// Réparti des 2 côtés en Hauteur
				Rec->InflateRect(0, (int)((CoteX-CoteY)/2), 0, (int)((CoteX-CoteY)/2));
			}
		}else{
			// On minimise en bougeant les X:
			if (pt){
				// par les X et vers pt ce qui signifie qu'il faut maximiser la distance entre pt
				// et le nouveau X
				if (Rec->right > pt->x){
					// On Deflate vers la gauche en réduisant right:
					Rec->InflateRect(0, 0, -CoteX+CoteY, 0);
				}else{
					// On Deflate vers la gauche en augmentant left:
					Rec->InflateRect(-CoteX+CoteY, 0, 0, 0);
				}
			}else{
				// Deflate réparti des 2 côtés en Largeur
				Rec->InflateRect((int)((-CoteX+CoteY)/2), 0, (int)((-CoteX+CoteY)/2), 0);
			}
		}
	}else{
		// Le côté X est + petit que le côté Y
		if (ismax == TRUE){
			// Maximiser en bougeant les X:
			if (pt){
				// par les Y et vers pt ce qui signifie qu'il faut maximiser la distance entre pt
				// et le nouveau Y
				if (Rec->right > pt->x){
					// On Inflate vers la droite:
					Rec->InflateRect(0, 0, CoteY-CoteX, 0);
				}else{
					// On Inflate vers la gauche:
					Rec->InflateRect(CoteY-CoteX, 0, 0, 0);
				}
			}else{
				// Réparti des 2 côtés en Largeur
				Rec->InflateRect((int)((CoteY-CoteX)/2), 0, (int)((CoteY-CoteX)/2), 0);
			}
		}else{
			// On minimise en bougeant les Y:
			if (pt){
				if (Rec->top > pt->y){
					// On Deflate vers le haut en réduisant bottom:
					Rec->InflateRect(0, 0, 0, -CoteY+CoteX);
				}else{
					// On Deflate vers le bas en réduisant top:
					Rec->InflateRect(0, -CoteY+CoteX, 0, 0);
				}
			}else{
				// Deflate réparti des 2 côtés en Hauteur
				Rec->InflateRect(0, (int)((-CoteY+CoteX)/2), 0, (int)((-CoteY+CoteX)/2));
			}
		}
	}
	return 0;
}


///////////////////////////////////////////////////////////////////////////////
// Fonction utilitaire parmettant de calculer le CARRE qui englobe le CERCLE
// dont le centre et un point du contour sont passés en paramètres.
// c:		Centre du cercle
// p:		Un point quelconque du cercle
// rect:	Une référence à un Rectangle renvoyé en retour.
//
// Retour: short 0 = OK KO sinon
///////////////////////////////////////////////////////////////////////////////
short CarreOfCircle(CPoint c, CPoint p, CRect& rect)
{
	// Il faut effectuer une Rotation du Point pt autour de centre d'angle
	// correspondant pour pouvoir calculer le vecteur horizontal permettant
	// d'identifier le carré englobant le cercle à tracer:
	// 1: calcul de l'angle alpha:
	double alf = 0;
	if (p.x != c.x) alf = atan2( p.y - c.y, p.x - c.x);
	// 2: Rotation: on défini un repaire 2D dont l'origine est le point c
	TSysCoo Rep2D(2, new TVect(c));
	// On effectue une rotation de alf autour de Z:
	TMatrice	rota(2);
	rota.MakRota(AXZ, alf);
	TVect	v2(p - c);
	v2	=	v2 * rota;
	// Recuperer le point bord du carré en CPoint
	CPoint	bord	=	(CPoint)v2;
	// Créer le carré correspondant:
	rect	=	CRect(c.x - bord.x, c.y - bord.x, c.x + bord.x, c.y + bord.x);
	return	0;	// OK
}



///////////////////////////////////////////////////////////////////////////////
// Comme NormalizeRect mais la différence est que la version MFC considère
// que 50 en Y est + grand que 60 (Y croissent vers le bas).
// Leur NormalizeRect est adapté uniquement au contexte DEVICE
///////////////////////////////////////////////////////////////////////////////
short LogNormalizeRect(CRect& rect)
{
	int	tmp;
	if (rect.top < rect.bottom){
		tmp			=	rect.top;
		rect.top	=	rect.bottom;
		rect.bottom	=	tmp;
	}
	if (rect.right < rect.left){
		tmp			=	rect.right;
		rect.right	=	rect.left;
		rect.left	=	tmp;
	}
	return	0;	// OK
}

///////////////////////////////////////////////////////////////////////////////
// Fonction qui à partir d'un Rectangle (ou carré), renvoie les 5 points en
// CROIX qui servent à définir l'ellipse interne ou externe (points de
// définition: centre, p1,p2,p3,p4).
// Où les point p1..p4 partent de la droite en tournant dans le sens
// trigonométrique. p1 est au milieu vetical et sur le bord droit du rectangle.
//
// Renvoie un tableau de 5 points
//
// Remarque: si le flag ShouldNorm=TRUE alors, il faut Normaliser le rectangle
// avant de faire le calcul.
// Dans le cas contraire, le NormalizeRect() est supposé avoir été fait.
//
// En entrée:
// - CRect& rect :	rectangle dont on veut extraire la CROIX médiane.
//   ce dernier est mis à jour le cas échéant si la fonction NormalizeRect
//   est appliquée.
// - CPoint	*tbpt:	tableau de CPoint de 5 éléments, alloué à l'éxterieur
//   de la fonction est contenant les élments suivants:
//
//   * tbpt[0]	Contient le centre de la CROIX.
//   * tbpt[1]	Côté droit de la CROIX (milieu du segment vertical et à droite).
//   * tbpt[2]	Côté haut de la CROIX (milieu du segment horizontal et en haut).
//   * tbpt[3]	Côté gauche de la CROIX (milieu du segment vertical et à gauche).
//   * tbpt[4]	Côté bas de la CROIX (milieu du segment horizontal et en bas).
//
// Retour: short OK = 0, KO sinon
///////////////////////////////////////////////////////////////////////////////
short RectToCroix(CRect& rect, CPoint *tbpt, BOOL ShouldNorm=FALSE)
{
	// 1: Si l'on a demandé à normaliser le rectangle, on le fait:
	if (ShouldNorm){
		LogNormalizeRect(rect);
	}
	// 2: Moitié de Largueur et moitié de Hauteur, utiles pour les
	//    calculs.
	int	ls2	=	(int)((rect.right  - rect.left)/2);
	int	hs2	=	(int)((rect.top    - rect.bottom)/2);
	// 3: Vérification à tout ZaHZar si le NormmalizeRect n'a pas
	//    été fait correctement:
	if (
		(rect.right < rect.left)   ||
		(rect.top   < rect.bottom) ||
		(ls2 < 0) || (hs2 < 0)
	){
		// Signaler problème et point d'arrêt:
		int bidon = 1;
		// En effet, la normalisation ne dépend pas à priori du système
		// de MAPPING MODE qui dit si les Y croissent vers HAUT ou au
		// contraire vers le BAS.
		// Si c'est bien le cas, NormalizeRect se contente de faire en
		// sorte que bottom soit inférieur ou égal à top et que right soit
		// supérieur ou égal à left.
		// Dans ce cas nous n'aurons aucun problèmes, du momment que l'on
		// pense à appeler NormalizeRect() avant d'exécuter la présente
		// fonction (ou de passer ShouldNorm==TRUE)
	}
	// 4: Calculer le point du centre du rectangle:
	tbpt[0].x	=	rect.left   + ls2;
	tbpt[0].y	=	rect.bottom + hs2;
	// 5: Calculer le point à droite:
	tbpt[1].x	=	rect.right;
	tbpt[1].y	=	tbpt[0].y;
	// 6: Calculer le point en haut:
	tbpt[2].x	=	tbpt[0].x;
	tbpt[2].y	=	rect.top;
	// 7: Calculer le point à gauche:
	tbpt[3].x	=	rect.left;
	tbpt[3].y	=	tbpt[0].y;
	// 8: Calculer le point en bas:
	tbpt[4].x	=	tbpt[0].x;
	tbpt[4].y	=	rect.bottom;
	return 0;	// OK
}

///////////////////////////////////////////////////////////////////////////////
// Cette fonction permet d'effacer et/ou de redessiner deux types de figures,
// selon le mode de saisie de la commande:
// 1: Mode de saisie d'une éllipse:
//    lors de la saisie d'une ellipse, l'ellipse est contenue dans le rectangle
//    défini entre le point d'origine (1er point cliqué) et le point correspondant
//    à la position courante de la souris. Dans ce cas on dessine en "élastique"
//    les éléments suivants:
//    - Le rectangle.
//    - L'ellipse elle-même
//    - Le segment de droite courant allant du 1er point à la position de la souris.
// 2: Mode de saisie d'un cercle:
//    Dans ce cas, les éléments "élastiques" suivants sont dessinés:
//    - Un cercle ayant pour rayon le segment allant du 1er point à la souris
//    - Un segment de droite représentant le rayon du cercle (provisoire) courant.
//
// Le passage d'un mode de saisie à l'autre se fait simplement par une touche
// "évènement" de la commande dont le symbole est "SWI" (pour switch). Cet évènement
// est déclenché par la touche physique "S".
///////////////////////////////////////////////////////////////////////////////
short RedCircleElast(CPoint p1, CPoint pt, CDC *pDC, CClientDC *pwd, short isellip=FALSE)
{
	int lastmode =  pwd->SetROP2( R2_XORPEN );
	CPen	*oldcrayon, *oldcrayon2;
	// 1: On fait passer les points p1 et pt représentant les coins
	//    du rectangle en coordonnées logiques vers des coordonnées
	//    physiques:
	pDC->LPtoDP(&pt);	// On met pt en Device Coordinates
	pDC->LPtoDP(&p1);	// On met aussi p1 en Device Coordinates

	// Création d'une couleur NOIRE
	COLORREF cr1 = RGB(0, 0, 0);
	// Création d'un STYLO noir et "Tiret-Point" pour le segment de droite
	CPen	CrayonR1(PS_DASHDOTDOT, 1, cr1);
	// Selection du crayon dans le contexte en sauvant le crayon
	// d'origine qu'il faudra restituer:
	oldcrayon	= pwd->SelectObject(&CrayonR1);
	// Dessin d'un segment représentant le rayon en + du cercle pour se
	// repérer visuellement et la diagonale de l'ellipse lorsqu'il s'agit
	// non pas d'un cercle mais d'une ellipse.
	pwd->MoveTo(p1);
	pwd->LineTo(pt);
	// Création d'une couleur moitié rouge moitié bleue (donc mauve):
	COLORREF cr2 = RGB(0, 255, 255);
	// Création d'un CRAYON "solide" pour le dessin du cercle ou de l'ellipse
	// par la commande CDC->Arc()
	CPen	CrayonR2(PS_SOLID, 1, cr2);
	// Selection de ce crayon dans le contexte:
    oldcrayon2	=	pwd->SelectObject(&CrayonR2);

	if (isellip == TRUE){
		// Nous sommes en train de tracer une ellipse:
		oldcrayon2->DeleteObject();

		// Rectangle englobant l'ellipse en Device Coordinates:
		CRect	Rec(p1, pt);
		// Normalisation du rectangle:
		Rec.NormalizeRect( );
		// On trace le rectangle

/*		DrawRect(Rec, pwd);
		// Création d'une troisième couleur ROUGE
		COLORREF cr3 = RGB(255, 0, 0);
		// Création d'un stylo rouge, solide
		CPen	CrayonR3(PS_SOLID, 1, cr3);
		// Et selection de ce dernier dans le contexte
		oldcrayon2	=	pwd->SelectObject(&CrayonR3); */
		

		// Dessin de l'ellipse:
		BOOL ret = pwd->Arc( &Rec, pt, pt);
	}else{
		// Si on est en train de tracer non pas une ellipse mais un cercle
		// on passe isellip = FALSE, et dans ce cas on force le rayon du cercle
		// à la distance entre le centre et le point courrant
		// En d'autres termes, en ce qui concerne l'affichage de l'elastique
		// circulaire, le rectangle est transformé en Carré.
		CRect rect;
		CarreOfCircle(p1,  pt, rect);
		rect.NormalizeRect( );

		BOOL ret = pwd->Arc( &rect, pt, pt);
	}
	// Restitution du mode de dessin des polylignes:
	pwd->SetROP2( lastmode );
	// Restitution du crayon initial
	pwd->SelectObject(oldcrayon);
	oldcrayon2->DeleteObject();
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short circle_data_cancel(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// On dépile tous les points de la liste.
	long npt;
	TList	*datas	=	saisie->Datas;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	// Sauver le dernier point
	XPoint	lpt		=	fpt;
	CPoint	cp	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	CClientDC pwd(saisie->pView);
	// Dépiler tous les points de la liste:
	datas->Delete(0, npt);
	RedCircleElast(lpt, cp, pDC, &pwd, saisie->Switch);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short circle_visu_move(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// On efface le cercle precedant:
	CPoint	lp	=	((CSourisView *)(saisie->pView))->Mickey.GetLastPos();
	CClientDC pwd(saisie->pView);
	long npt;
	TList	*datas	=	saisie->Datas;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	// Dessin du cercle précédant(effacement):
	if (saisie->last) RedCircleElast(fpt, lp, pDC, &pwd, saisie->Switch);
		else saisie->last = 1;
	CPoint	cp	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	// Dessin du rectangle courant(redessin):
	RedCircleElast(fpt, cp, pDC, &pwd, saisie->Switch);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short circle_data_val_pt(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	TList	*datas	=	saisie->Datas;
	// Ajout du nouveau point en fin de liste des Datas
	CPoint	point	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	XPoint	*pt	=	new XPoint(point);
	saisie->Datas->Append(pt, NULL);

	CClientDC pwd(saisie->pView);
	// Dessin de l'elastique:
	RedCircleElast(point, point, pDC, &pwd, saisie->Switch);
	// Mise à jour du "Bounding" Rectangle:
	saisie->UpdBound(point);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short circle_visu_undo(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// On dépile 1 point de la liste.
	long npt;
	TList	*datas	=	saisie->Datas;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	// Sauver le dernier point
	XPoint	lpt		=	fpt;
	CPoint	cp	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	CClientDC pwd(saisie->pView);
	// Dépiler le dernier point:
	datas->Delete(npt-1, 1);
	RedCircleElast(lpt, cp, pDC, &pwd, saisie->Switch);
	// Recalculer entièrement le bounding rectangle car le point a été supprimé !
	saisie->CalBound( );
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Passage du mode "Saisie d'un cercle", au mode "Saisie d'une Ellipse".
///////////////////////////////////////////////////////////////////////////////
short circle_visu_switch(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// On efface le cercle precedant:
	CClientDC pwd(saisie->pView);
	long npt;
	TList	*datas	=	saisie->Datas;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	fpt;
	fpt	=	(*datas)[npt-1];
	CPoint	cp	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	// Dessin du rectangle courant(redessin):
	RedCircleElast(fpt, cp, pDC, &pwd, saisie->Switch);
	
	// Dessin du rectangle courant(redessin):
	saisie->Switch = !saisie->Switch;

	// Dessin du rectangle courant(redessin):
	RedCircleElast(fpt, cp, pDC, &pwd, saisie->Switch);
	return 0;	// OK
}

///////////////////////////////////////////////////////////////////////////////
TList *GetElilipse(TCmd *saisie, short f1st)
{
	TList	*Datas	=	saisie->Datas;
	XPoint	p1, p2;
	if (f1st){
		// On récupère les points 0 et 1
		p1  =	(*Datas)[0];
		p2  =	(*Datas)[1];
	}else{
		// On récupère les points 1 et 2
		p1  =	(*Datas)[1];
		p2  =	(*Datas)[2];
	}
	// Si c'est une ellipse, les 2 points  sont un rectangle:
	if (saisie->Switch){
		// Calculer les 4 points en fonction du rectangle:
		CRect	Rec(p1, p2);
		// Normalisation du rectangle:
		Rec.NormalizeRect( );
		// Calculer le centre
		XPoint	*centre	=	new XPoint(CPoint(p1.x + (p2.x-p1.x)/2, p1.y + (p2.y-p1.y)/2));
		XPoint	*t1		=	new XPoint(CPoint(p2.x, p1.y + (p2.y-p1.y)/2));
		XPoint	*t2		=	new XPoint(CPoint(p1.x + (p2.x-p1.x)/2, p1.y));
		XPoint	*t3		=	new XPoint(CPoint(p1.x, p1.y + (p2.y-p1.y)/2));
		XPoint	*t4		=	new XPoint(CPoint(p1.x + (p2.x-p1.x)/2, p2.y));
	}else{
		// C'est un Cercle, calculer les 4 point d'une autre façon:
		// Appeller la fonction qui calcule le carré englobeant un cercle
	}

	TList	*Lst	=	new TList();
	return Lst;
}

///////////////////////////////////////////////////////////////////////////////
// Fonction de validation des données saisies pour la création d'une cercle,
// ellipse, anneau circulaire ou elliptique:
//
// Paramètres en entrée et sortie: standards des CALLBACK de commande.
//
// La fonction effectue les tâches suivantes:
// Créer un Objet CERCLE ensuite le stocker dans la liste des objets graphiques
// du document (GrObj), etfin détruire la liste des données provisoires
// de la commande de saisie.
// On invalidera enfin, la zone nécéssaire à provooquer la méthode
// circle_refresh (par le biais de la méthode virtual TCmd::Draw())
///////////////////////////////////////////////////////////////////////////////
short circle_data_valid(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	CSourisView	*SvW	=	(CSourisView *)(saisie->pView);
	CSourisDoc	*pDoc	=	SvW->GetDocument();
	// Le point courant de la souris permet d'effacer l'élastique
	CPoint	cpt	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();

	TList	*Datas	=	saisie->Datas;
	// Ajout du dernier point saisi (position souris)
	XPoint	*pt = new XPoint;
	*pt = cpt;
	Datas->Append(pt, NULL);
	// Mise à jour du "Bounding" Rectangle:
	saisie->UpdBound(cpt);
	long npt	= Datas->Cardinal();

	// Tableau de 5 points destinés à stocker la "CROIX" d'un des 2
	// sous-objets:
	CPoint	tbpt[10];
	XPoint	center, pointo;
	center	=	(*Datas)[0];	// Centre du cercle
	pointo	=	(*Datas)[1];	// un point du cercle

	// Rectangles nécessaires à placer les 2 sous-objets:
	CRect	RectInt(center, pointo);
	CRect	RectExt(center, pointo);

	if (npt >= 2){
		// Nous n'avons saisi que les données nécessaires à la construction
		// du cercle ou ellipse externe qui sera du coup en même temps
		// interne: en d'autres termes, cela signifie, qu'il n'y aura pas
		// de trou au milieu de l'objet.
		if (saisie->Switch){
			// C'est une ellipse, donc nous avons déjà le rectangle englobant
			// défini. Cependant, doit calculer la CROIX, et, pour cela,
			// on passe TRUE pour que le rectangle soit Normalisé avant le
			// calcul de la CROIX:
			RectToCroix(RectInt, tbpt, TRUE);
		}else{
			// C'est un cercle, du coup ont doit effectuer les tâches
			// suivantes:
			// 1: calculer le Carre englobant le CERCLE:
			CarreOfCircle(center, pointo, RectInt);
			LogNormalizeRect(RectInt);

			// 2: On calcule la CROIX du carré englobant le CERCLE
			RectToCroix(RectInt, tbpt);
		}
	}
	BOOL	simple	=	FALSE;
	// Si l'on a strictement + de 2 points, c'est que l'on a saisi à la fois
	// la partie interne, puis externe du cercle ou de l'ellipse.
	// Cependant, comme il n'y a pas d'ordre obligé pour commencer par
	// l'interne ou l'externe, il faudra comparer la taille des 2 rectangles
	// afin de pouvoir lequel des 2 sous-objets est l'interne/externe.
	if (npt > 2){
		center	=	(*Datas)[2];	// Centre du cercle
		pointo	=	(*Datas)[3];	// un point du cercle
		// Rectangles nécessaires à placer les 2 sous-objets:
		CRect	RectExt	=	CRect(center, pointo);

		if (saisie->Switch){
			// C'est une ellipse, donc nous avons déjà le rectangle englobant
			// défini. Cependant, doit calculer la CROIX, et, pour cela,
			// on passe TRUE pour que le rectangle soit Normalisé avant le
			// calcul de la CROIX:
			RectToCroix(RectExt, &tbpt[5], TRUE);
		}else{
			// C'est un cercle, du coup ont doit effectuer les tâches
			// suivantes:
			// 1: calculer le Carre englobant le CERCLE:
			center	=	(*Datas)[2];	// Centre du cercle
			pointo	=	(*Datas)[3];	// un point du cercle
			CarreOfCircle(center, pointo, RectExt);
			LogNormalizeRect(RectInt);
			// 2: On calcule la CROIX du carré englobant le CERCLE
			RectToCroix(RectExt, &tbpt[5]);
		}
	}else{
		// L'ellipse interne sera de longueur NULLE, donc toous les
		// points le CROIX seront sur le centre.
		// on ne crée alors pas d'ellipse externe et il n'y aura que 5 points
		simple	=	TRUE;
	}
	BOOL	inverted	=	FALSE;
	// Remettre en ordre Interne/Externe en comparant les tailles:
	if ((!simple) &&(RectInt.Height() > RectExt.Height())){
		inverted	=	TRUE;
	}

	// Créer un Objet de type TCircle, qui lui est un "vrai" objet graphique
	// de classe TObjGraph dérivé.
	short		fill	=	1;

	// Epaisseur contours:
	int	Epaiss	=	3; //Rp->GrAtt->epaisseur;
	TCircle *newcirc = new TCircle(fill, Rp->GrAtt->Rempliss, Rp->GrAtt->Contours, Epaiss );

	// Scanner le tableau des points CPoint et la transformer en liste de TVect.
	// En tbpt[0] et en tbpt[5] on a les centres (qui en principe sont identiques)
	// Ajout du centre:
	CPoint pi	=	tbpt[0];
	newcirc->AddPoint(Rp, &pi, NULL);
	// Ajout des 4 points de l'ellipse interne:
	// Si les 2 rectangles ne sont pas inversés, on stocke dans l'ordre les
	// point 1,2,3,4 pour l'interne, puis 6,7,8,9 pour l'externe.
	// Dans le cas contraire, on stocke d'abord les points 6,7,8,9 puis
	// ensuite les points 1,2,3,4.
	long	idep1, idep2, ifin1, ifin2;
	if (!inverted){
		idep1	=	1;	// on part du point n° 1 (le centre est déjà stocké)
		ifin1	=	5;
		idep2	=	6;	// on part du point n° 6 (le centre est déjà stocké)
		if (simple) idep2 = 11;	// pas de seconde boucle
		ifin2	=	10;
	}else{
		idep1	=	6;	// on part du point n° 6 (le centre est déjà stocké)
		ifin1	=	10;
		idep2	=	1;
		ifin2	=	5;
	}
	long	i;
	// 1ère boucle (objet interne)
	for (i = idep1; i < ifin1; i++){
		pi	=	tbpt[i];
		// AddPoint(), effectue en même temps que la transformation en TVect,
		// une anti-projection
		newcirc->AddPoint(Rp, &pi, NULL);
	}
	// 2nde boucle (objet externe)
	for (i = idep2; i < ifin2; i++){
		pi	=	tbpt[i];
		newcirc->AddPoint(Rp, &pi, NULL);
	}
	// Ajouter l'objet Circle créé à la liste des objets graphiques GrObj
	pDoc->GrObj->Append(new TAtom(newcirc));
	XPoint	fpt;
	fpt	=	(*Datas)[npt-1];
	// sauver le point dont le pointeur va disparaitre car on en a besoin
	// pour déclencher le RedSegElast.
	XPoint	ppt		=	fpt;
	// Vider la liste:
	Datas->Delete(0, Datas->Cardinal());
	// Effacer le dernier élastique:
	CClientDC pwd(saisie->pView);
	RedCircleElast(ppt, cpt, pDC, &pwd);
	// Déclencher le rafraichissement de tout le rectangle englobant cercle/ellipse:
	saisie->CmdInvalide(Rp, pDC, Rp->GrAtt->ContEpais);
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
short circle_post(TCmd *saisie, CDC *pDC, TDocCoo	*Rp)
{
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
short circle_refresh(TCmd *saisie, CDC *pDC, TDocCoo	*Rp)
{
	TList	*datas	=	saisie->Datas;
	long npt;
	if (!(npt = datas->Cardinal())) return 1;
	XPoint	pi;

	// 1er point=> rectangle=point
	pi	=	(*datas)[0];
	// Tracé de l'élastique:
	CPoint	cpt	=	((CSourisView *)(saisie->pView))->Mickey.GetMouse();
	CClientDC pwd(saisie->pView);
	CRect	rc(pi, cpt);
	if (pDC->RectVisible(&rc)){
		RedCircleElast(pi, cpt, pDC, &pwd, saisie->Switch);
	}
	saisie->last	=	1;
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Rafraichissement de l'ensemble de la fenêtre.
///////////////////////////////////////////////////////////////////////////////
short refreshall(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	CSourisView	*SvW	=	(CSourisView *)(saisie->pView);
	// On invalide toute la fnêtre courante:
	SvW->Invalidate( );
	return	0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Commande de CHOIX d'une FONTE par défaut pour la vue courante.
// Utilise le dialogue standard de choix d'une FONTE.
///////////////////////////////////////////////////////////////////////////////
short choosefont(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	LOGFONT	lf, lfi;
	LPLOGFONT lplfInitial = &lfi;
	DWORD dwFlags = CF_EFFECTS | CF_SCREENFONTS | CF_SCALABLEONLY ; /*| CF_WYSIWYG | CF_BOTH;*/
	CDC* pdcPrinter = NULL;
	CString FaceName, StyleName;
	int	Size, Weight;
	COLORREF Color;
	BOOL	StrikeOut, UnderLine, Bold, Italic;

	CSourisView	*SvW	=	(CSourisView *)(saisie->pView);
	int nbytes;
	if(nbytes = SvW->DefFont->GetObject( sizeof(LOGFONT), lplfInitial )){
		// OK: nb de bytes copiés
	}else{
		return 1;	// ERREUR
	}

	CFontDialog dlg(lplfInitial, dwFlags, pdcPrinter, SvW);
	int ret=	dlg.DoModal();
	//dlg.m_hWnd	=	this->m_hWnd;
	if (ret == IDOK){
		FaceName	=	dlg.GetFaceName( );
		StyleName	=	dlg.GetStyleName( );
		Size		=	dlg.GetSize( );
		Color		=	dlg.GetColor( );
		Weight		=	dlg.GetWeight( );
		StrikeOut	=	dlg.IsStrikeOut( );
		UnderLine	=	dlg.IsUnderline( );
		Bold		=	dlg.IsBold( );
		Italic		=	dlg.IsItalic( );

		lf = dlg.m_lf;
		//dlg.GetCurrentFont(&lf);
		pDC->SelectObject(&SvW->pOldFont);
		delete SvW->DefFont;
		SvW->DefFont	=	new CFont;
		if (SvW->DefFont->CreateFontIndirect(&lf)){
			// OK
			pDC->SelectObject(&SvW->DefFont);
		}else{
			return 1;	// ERREUR
		}
	}
	// Invalider
	SvW->Invalidate();
	return 0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Callback de Commande effectuant un "ZOOM PREVIOUS"
///////////////////////////////////////////////////////////////////////////////
short zoomprevious(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	CSourisView	*SvW	=	(CSourisView *)(saisie->pView);

	// On doit dépiler les paramêtres de visualisation courants
	// puis restituer l'état de visu précédent:
	// Créer un nouvel état de visualisation:
	TList	*VisuLst	=	SvW->VisuLst;
	long	nb	=	VisuLst->Cardinal();
	if (nb > 1){
		// Détruire le dernier élément
		VisuLst->Delete(VisuLst->Cardinal()-1, 1);
		// Récupérer l'état précédant dans l'état courant
		SvW->DocSysCo	=	(TDocCoo*)(VisuLst->GetLast()->GetFils());
		// Appeler les fonctions pour résituer la visualisation
		SvW->SetScrollSizes(SvW->DocSysCo->m_ModeDoc,	SvW->DocSysCo->GetDocSize());
		SvW->ScrollToPosition(SvW->DocSysCo->GetScroll());
		
		CClientDC uDC(SvW);
		CClientDC *pDC = &uDC;
		SvW->OnPrepareDC(pDC);
		pDC->SetWindowOrg(SvW->DocSysCo->GetDocOrig());

		// Invalider
		SvW->Invalidate();
	}
	// On invalide toute la fnêtre courante:
	return	0;	// OK
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short refreshsnap(TCmd *saisie, CDC *pDC, TDocCoo	*Rp)
{
/*	CSourisView	*SvW	=	(CSourisView *)(saisie->pView);
	// Invalider
	SvW->Invalidate();**/
	return	0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// COMMANDE SNAP MODE:
// Devra dessiner une grille magnétique active pour les diverse opérations
// graphiques.
// Pour l'instant on se contente de faire un UpdateAllViews pour redessiner
// et nettoyer les petites "tâches" qui peuvent subsister.
//
// REMARQUE: même si l'évènement déclencheur est ALLWAYS (=0) et qu'il est
// toujours vérifié, comme habituellement pour les autres commandes, et afin
// d'éviter de scanner toutes les commandes même si aucun évènement ne se produit,
// on appelle ScannActions() que si un évènement se produit (clic, move ...),
// la présente commande ne se déclencherait que si un évènement quelconque se
// produit. MAIS il faut attendre que ce "quelconque" arrive, pour que le
// rafraichissement arrive.
// Au lieu de cela, si on veut déclencher une commande inconditionellement, sans
// perdre l'avantage de ne pas tout scanner tout le temps même si il ne se passe
// rien, on appelle directement l'exécution de la commande dans la fonction de
// création. Cependant, ICI, ce n'est que la création de la commande et, elle
// n'est appelée qu'une fois pour toute l'application.
// Il faut donc réfléchir à une solution:
//
// Soit il faut "attrapper" un évènement qui se produit tout le temps, même
// lorsque la souris ne bouge pas ...(par exemple OnIdle)
//
// Soit une autre solution (mais laquelle ?). Une des solution peut être de
// lancer "en direct" la commande lorsque l'on clique sur le bouton correspondant
// dans la barre de boutons. Cependant, comme tous les boutons sont traités de
// façon transparente et unique, quelque soit la commande qui est lancée derrière
// cela veut dire qu'il faut faire une exception pour les commandes du type
// "cliquer/exécuter".
//
// Ou encore, on laisse tel quel et le rafraichissement n'a lieu que lors
// du prochain déplacement de souris.
///////////////////////////////////////////////////////////////////////////////
TCmd* SnapCmd( )
{
	TGraphe* Graph	=	new TGraphe();
	TCmdNode *e0	=	new TCmdNode("Grille magnet=redessin");
	// ARC allant du Node n°0 vers le Node Fin directement
	// gràce à l'évènement TRIVIAL
	TCmdArc *evt0Va	=	new TCmdArc(
							ALLWAYS,
							e0,
							NULL,
							NULL, refreshall,
							"...ok"
							);
	e0->AddArcs(AROUT, evt0Va, NULL);
	Graph->Nodes->Append(e0, NULL);
	Graph->Arcs->Append(evt0Va, NULL); 
	TCmd	*Snap	=	new TCmd(Graph, e0, "Snap Mode:", NULL, refreshsnap);
	return Snap;	// OK
}

///////////////////////////////////////////////////////////////////////////////
// ZOOM précédent:
// ICI aussi c'est une commande qui se déclenche simplement dès que l'on
// appuie sur le boutton
///////////////////////////////////////////////////////////////////////////////
TCmd* ZoomPrevCmd( )
{
	TGraphe* Graph	=	new TGraphe();
	TCmdNode *e0	=	new TCmdNode("Vue précédente");
	// ARC allant du Node n°0 vers le Node Fin directement
	// gràce à l'évènement TRIVIAL
	TCmdArc *evt0Va	=	new TCmdArc(
							ALLWAYS,
							e0,
							NULL,
							NULL, zoomprevious,
							"...ok"
							);
	e0->AddArcs(AROUT, evt0Va, NULL);
	Graph->Nodes->Append(e0, NULL);
	Graph->Arcs->Append(evt0Va, NULL); 
	TCmd	*Zprev	=	new TCmd(Graph, e0, "Zoom précédent:", NULL, /*refreshsnap*/NULL);
	return Zprev;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Choix d'un POLICE de caractères:
// ICI aussi c'est une commande qui se déclenche simplement dès que l'on
// appuie sur le boutton ad-hoc
///////////////////////////////////////////////////////////////////////////////
TCmd* ChooseFontCmd( )
{
	TGraphe* Graph	=	new TGraphe();
	TCmdNode *e0	=	new TCmdNode("Choix d'une FONTE");
	// ARC allant du Node n°0 vers le Node Fin directement
	// gràce à l'évènement TRIVIAL (ALWAYS)
	TCmdArc *evt0Va	=	new TCmdArc(
							ALLWAYS,
							e0,
							NULL,
							NULL, choosefont,
							"...ok"
							);
	e0->AddArcs(AROUT, evt0Va, NULL);
	Graph->Nodes->Append(e0, NULL);
	Graph->Arcs->Append(evt0Va, NULL); 
	TCmd	*FntCmd	=	new TCmd(Graph, e0, "Choisir FONTE", NULL, /*refreshsnap*/NULL);

	return FntCmd;
}

///////////////////////////////////////////////////////////////////////////////
short ChooseColor(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	// Déclencher le dialogue de choix de la couleur:
/*	CColorDialog ColDlg(0, 0, saisie->pView);
	int ret;
	ret = ColDlg.DoModal();
	if (ret == IDOK){
		// Couleur choisie:
		Rp->GrAtt->Rempliss = ColDlg.GetColor( );
	}else if (ret == IDCANCEL){
		int bidon = 2;
	}**/

//	CPsheets	*allsheet = new CPsheets(_T("Common Controls Sample"), saisie->pView, 0);
	CPsheets	*allsheet = new CPsheets("Common Controls Sample", saisie->pView, 0);
	if (!allsheet){
		return 1;	// Erreur
	}else{
		int ret;
		ret = allsheet->DoModal();
		delete allsheet;
	}

	return	0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short refreshcolor(TCmd *saisie, CDC *pDC, TDocCoo	*Rp)
{
	return	0;	// OK
}
///////////////////////////////////////////////////////////////////////////////
// Commande déclenchant la saisie de la couleur courrante.
// A terme il faudra 2 dialogues:
// - 1 pour la couleur de remplissage et
// - 1 pour la couleur de texte voire de contours
///////////////////////////////////////////////////////////////////////////////
TCmd* ChooseColorCmd( )
{
	TGraphe* Graph	=	new TGraphe();
	TCmdNode *e0	=	new TCmdNode("Choix d'une couleur");
	// ARC allant du Node n°0 vers le Node Fin directement
	// gràce à l'évènement TRIVIAL
	TCmdArc *evt0Va	=	new TCmdArc(
							ALLWAYS,
							e0,
							NULL,
							NULL, ChooseColor,
							"...ok"
							);
	e0->AddArcs(AROUT, evt0Va, NULL);
	Graph->Nodes->Append(e0, NULL);
	Graph->Arcs->Append(evt0Va, NULL); 
	TCmd	*Color	=	new TCmd(Graph, e0, "Snap Mode:", NULL, refreshcolor);
	return Color;	// OK
}

//////////////////////////////////////////////////////////////////////////////
// Déclenche la boîte de dialogue de saisie de la valeur d'une clé à effacer//
// de l'arbre AVL.															//
//////////////////////////////////////////////////////////////////////////////
short ChooseTreeKey(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp)
{
	CSourisView	*SvW	=	(CSourisView *)(saisie->pView);

	// Déclencher le dialogue de saisie de la valeur de clé:
	CDlgGetAVLKey *pDlg = new CDlgGetAVLKey(saisie->pView);
	if (pDlg){
		// Remarque: la boîte de dialogue ne sera détruite que lorsque
		// la commande le sera, puisque on la met dans la liste 'Datas'
		// de la commande
//		saisie->Datas->Append(pDlg, NULL);

		BOOL Ret = pDlg->Create( IDD_DIALOG_KEY_VALUE, saisie->pView);
		Ret = pDlg->ShowWindow(SW_SHOWNORMAL); // SW_SHOW);
	}else{
		return KO;
	}

	return	OK;
}
//////////////////////////////////////////////////////////////////////////////
// Commande pour saisir une clé à effacer dans l'arbre AVL.					//
//////////////////////////////////////////////////////////////////////////////
TCmd* AddDelTreeKeyCmd( )
{
	TGraphe* Graph	=	new TGraphe();
	TCmdNode *e0	=	new TCmdNode("Ajout/Effacement d'une clé dans un arbre AVL");
	// ARC allant du Node n°0 vers le Node Fin directement
	// gràce à l'évènement TRIVIAL
	TCmdArc *evt0Va	=	new TCmdArc(
							ALLWAYS,
							e0,
							NULL,
							NULL, ChooseTreeKey,
							"...ok"
							);
	e0->AddArcs(AROUT, evt0Va, NULL);
	Graph->Nodes->Append(e0, NULL);
	Graph->Arcs->Append(evt0Va, NULL); 
	TCmd	*AddDelAVL	=	new TCmd(Graph, e0, "Add/Del Key:", NULL, NULL);
	return AddDelAVL;	// OK
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TCmd* AddDelABKeyCmd( )
{
	TGraphe* Graph	=	new TGraphe();
	TCmdNode *e0	=	new TCmdNode("Ajout/Effacement d'une clé dans un Arbre AB");
	// ARC allant du Node n°0 vers le Node Fin directement
	// gràce à l'évènement TRIVIAL
	TCmdArc *evt0Va	=	new TCmdArc(
							ALLWAYS,
							e0,
							NULL,
							NULL, ChooseTreeKey,
							"...ok"
							);
	e0->AddArcs(AROUT, evt0Va, NULL);
	Graph->Nodes->Append(e0, NULL);
	Graph->Arcs->Append(evt0Va, NULL); 
	TCmd	*AddDelAB	=	new TCmd(Graph, e0, "Add/Del Key:", NULL, NULL);
	return AddDelAB;	// OK
}

///////////////////////////////////////////////////////////////////////////////
// COMMANDE de tracé des ELLIPSES et CERCLES.
///////////////////////////////////////////////////////////////////////////////
TCmd* CircleCmd( )
{
	// 1: Création du GRAPHE de COMMANDE:
	//    ------------------------------
	TGraphe* Graph	=	new TGraphe();
	// 2: Création des NODES:
	//    ------------------
	TCmdNode *e0	=	new TCmdNode("Entrer 1er point du cercle:");
	TCmdNode *e1	=	new TCmdNode("Entrer 2nd point du cercle:");
	// 3: Création des ARCS:
	//    -----------------
	// ARC allant du Node n°0 vers le Node Esc (E soit NULL)
	TCmdArc *evt0Ea	=	new TCmdArc(
							ESC,
							e0,
							NULL,
							NULL, circle_data_cancel,
							"Circle Canceled..."
							);
	// ARC allant du Node n°0 vers le Node 1 (CLIC gauche)
	TCmdArc *evt01b	=	new TCmdArc(
							SMPCLICG,
							e0,
							e1,
							NULL, circle_data_val_pt,
							"1st point of circle selected..."
							);
	// ARC allant du Node n°0 vers le Node Esc (par UNDO soit NULL)
	TCmdArc *evt0Ec	=	new TCmdArc(
							UND,
							e0,
							NULL,
							NULL, circle_data_cancel,
							"Circle Canceled..."
							);
	// ARC tournant autour du Node 1 (Déplacement)
	TCmdArc *evt11a	=	new TCmdArc(
							MVTMOUSE,
							e1,
							e1,
							circle_visu_move, NULL,
							"Moving 2nd point of circle.."
							);
	// ARC allant du Node n°1 vers le Node VALIDATION (CLIC gauche=NULL)
	TCmdArc *evt1Vb	=	new TCmdArc(
							SMPCLICG,
							e1,
							NULL,
							NULL, circle_data_valid,
							"Circle validated.."
							);
	// ARC allant du Node n°1 vers le Node 0 (UNDO soit retour au node 0)
	TCmdArc *evt10c	=	new TCmdArc(
							UND,
							e1,
							e0,
							circle_visu_undo, NULL,
							"Undoing 2nd point..."
							);
	// ARC allant du Node n°1 vers le Node ESC (ESC soit NULL)
	TCmdArc *evt1Ed	=	new TCmdArc(
							ESC,
							e1,
							NULL,
							NULL, circle_data_cancel,
							"Circle Canceled.."
							);
	// ARC allant du Node n°1 vers le Node 1 (S=SWITCH CERCLE/ELLIPSE)
	TCmdArc *evt1Ee	=	new TCmdArc(
							SWI,
							e1,
							e1,
							circle_visu_switch, NULL,
							"switched to ellipse.."
							);
	// 4: Ajout des ARCS sortants:
	//    -----------------------
	e0->AddArcs(AROUT, evt0Ea, evt01b, evt0Ec, NULL);
	e1->AddArcs(AROUT, evt11a, evt1Vb, evt10c, evt1Ed, evt1Ee, NULL);
	// 5: Ajout des NODES:
	//    ---------------
	Graph->Nodes->Append(e0, e1, NULL);
	// 6: Ajout des ARCS au GRAPHE:
	//    ------------------------
	Graph->Arcs->Append(evt0Ea, evt01b, evt0Ec, evt11a, evt1Vb, evt10c, evt1Ed, NULL); 
	// 7: Création de la COMMANDE:
	//    -----------------------
	TCmd	*CircleCmd	=	new TCmd(Graph, e0, "Circle:", circle_post, circle_refresh);
	CircleCmd->Switch = TRUE;
	// 8: Retourner le pointeur de l'objet TCmd:
	//    -------------------------------------
	return CircleCmd;	// OK
}

///////////////////////////////////////////////////////////////////////////////
// Fonction de TEST: transforme les bit indicateurs de status en chaîne
// compréhensible.
///////////////////////////////////////////////////////////////////////////////
int StatusToString(unsigned long status, char *stst)
{
	strcpy(stst, "[");
	// Déplacement de souris:
	if (status & MVTMOUSE){
		strcat(stst, "(MVTMOUSE)");
	}
	// Simple clic droit:
	if (status & SMPCLICD){
		strcat(stst, "(SMPCLICD)");
	}
	// Simple clic gauche:
	if (status & SMPCLICG){
		strcat(stst, "(SMPCLICG)");
	}
	// Relâchement du bouton droit
	if (status & RELCLICD){
		strcat(stst, "(RELCLICD)");
	}
	// Relâchement du bouton gauche
	if (status & RELCLICG){
		strcat(stst, "(RELCLICG)");
	}
	// Frappe de CARRIAGE RETURN (CR)
	if (status & CAR){
		strcat(stst, "(CAR)");
	}
	// Frappe de ESCAPE (ESC)
	if (status & ESC){
		strcat(stst, "(ESC)");
	}
	// Frappe de UNDO 'U'
	if (status & UND){
		strcat(stst, "(UND)");
	}
	// Frappe de SWITCH 'S'
	if (status & SWI){
		strcat(stst, "(SWI)");
	}
	// Frappe de EXTREMITE 'E'
	if (status & EXT){
		strcat(stst, "(EXT)");
	}
	// Frappe de CEN 'C'
	if (status & CEN){
		strcat(stst, "(CEN)");
	}
	// Frappe de MIL 'M'
	if (status & MIL){
		strcat(stst, "(MIL)");
	}
	// Frappe de TAN 'T'
	if (status & TAN){
		strcat(stst, "(TAN)");
	}
	// Frappe de PER 'P'
	if (status & PER){
		strcat(stst, "(PER)");
	}

	
	// Status enfoncé bouton droit
	if (status & STACLICD){
		strcat(stst, "(STACLICD)");
	}
	// Status enfoncé bouton gauche
	if (status & STACLICG){
		strcat(stst, "(STACLICG)");
	}
	// Double clic droit
	if (status & DBLCLICD){
		strcat(stst, "(DBLCLICD)");
	}
	// Double clic gauche
	if (status & DBLCLICG){
		strcat(stst, "(DBLCLICG)");
	}
	strcat(stst, "]");
	return 0;
}

///////////////////////////////////////////////////////////////////////////////
// Fonction de mise à jour du statut des bouttons... WINDOWS.
// On passe en entrée le statut précédent. Le status mis à jour est renvoyé.
///////////////////////////////////////////////////////////////////////////////
unsigned long MajWinEvnt(unsigned long laststatut, unsigned long evnt, unsigned short key)
{
	unsigned long newstatut=laststatut;
	// On annule les indicateurs ponctuels:
	newstatut &=(~MVTMOUSE);
	newstatut &=(~RELCLICG);
	newstatut &=(~RELCLICD);
	newstatut &=(~SMPCLICG);
	newstatut &=(~SMPCLICD);
	newstatut &=(~DBLCLICG);
	newstatut &=(~DBLCLICD);
	newstatut &=(~UND);
	newstatut &=(~CAR);
	newstatut &=(~ESC);
	newstatut &=(~SWI);
	newstatut &=(~EXT);
	newstatut &=(~CEN);
	newstatut &=(~MIL);
	newstatut &=(~TAN);
	newstatut &=(~PER);
	// Mise à jour des indicateurs d'état en fonction des indicateurs
	// ponctuels déclencheant la modification des états:
	if (evnt & RELCLICG){
		// Si release =>inverse status enfoncé
		newstatut |=(RELCLICG);
		newstatut &= (~STACLICG);
	}
	if (evnt & RELCLICD){
		// Si release =>inverse status enfoncé
		newstatut |=(RELCLICD);;;
		newstatut &= (~STACLICD);
	}
	if (evnt & SMPCLICG){
		// simple clic bouton gauche=> status enfoncé gauche=VRAI, clic G=VRAI
		newstatut |= STACLICG;
		newstatut |= SMPCLICG;
	}
	if (evnt & SMPCLICD){
		// simple clic bouton gauche=> status enfoncé gauche=VRAI, clic G=VRAI
		newstatut |= STACLICD;
		newstatut |= SMPCLICD;
	}
	if (evnt & DBLCLICG){
		// Rem: comme lorsque l'on fait une séquence double clic on a toujours
		// la séquence boutonUP boutonDN DBLclic boutonUP
		// On a pas besoin de relacher le status bouton DN
		// Par contre choix arbitraire: dbl cli=>simple clic
		newstatut |= DBLCLICG;
		newstatut |= STACLICG;
	}
	if (evnt & DBLCLICD){
		newstatut |= DBLCLICD;
		newstatut |= STACLICD;
	}
	if (evnt & MVTMOUSE){
		newstatut |= (MVTMOUSE);
	}

	// CLAVIER:
	if (evnt & KEYBDOWN){
		switch (key){
			case (char)13:
				// Valider:
				newstatut |= CAR;
			break;
			case (char)27:
				// Abandonner
				newstatut |= ESC;
			break;
			case 'U':
				// defaire
				newstatut |= UND;
			break;
			case 'S':
				// SWITCH
				newstatut |= SWI;
			break;
			case 'E':
				// EXT
				newstatut |= EXT;
			break;
			case 'M':
				// MID
				newstatut |= MIL;
			break;
			case 'C':
				// CEN
				newstatut |= CEN;
			break;
			case 'T':
				// TAN
				newstatut |= TAN;
			break;
			case 'P':
				// PER
				newstatut |= PER;
			break;
			default:
			break;
		}
	}
	return newstatut;
}

