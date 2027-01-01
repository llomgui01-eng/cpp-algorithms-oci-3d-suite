
// REMARQUE: On inclus le précompiled HEADER stdafx.h car sinon,
// le compilateur considère que igraph.h est un header précompilé
// ce qui n'est pas le cas.
// DU COUP CA PLANTE
#include "stdafx.h"

// Inclusion de classb.h et des fonctions graphiques
#ifndef IGRAPH
	#include "igraph.h"
#endif
#define IGRAPH

#ifndef SOURIS
	#include "souris.h"
#endif
#define SOURIS

#ifndef CComplexView
	#include "CComplexView.h"
#endif
#define CComplexView

#include <math.h>
#include <stdarg.h>
#include <stdio.h>

CString dbgtxt;



  ////////////////////////////////////////////////////////////////////////////
  // Par défaut, si on ne précise pas nD, on obtiendra une caméra 3D.
  ////////////////////////////////////////////////////////////////////////////
  TCameraG :: TCameraG( short nD) : TSysCoo(nD)
  {
	  Tube	=	NULL;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TCameraG :: ~TCameraG( )
  {
	  if (Tube) delete(Tube);
	  Tube = NULL;
	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Par défaut, si on ne précise pas nD, on obtiendra une caméra 3D.
  ////////////////////////////////////////////////////////////////////////////
  TCameraO :: TCameraO( short nD, double Zp) : TCameraG(nD)
  {
	  Proj	=	NULL;
	  // On initialise la matrice de projection à une matrice d'annulation
	  // de la 3ième coordonnée.
	  // Cette matrice est une (3,2) ainsi
	  // V3D    * Matrice = V2D
	  // (1,3)	* (3,2)   = (1,2)
	  // Ou les éléments sont 1  0
	  //                      0  1
	  //                      0  0
	  Proj	=	new TMatrice(3, 2, 0.0);
	  Proj->data[0][0]	=	1.0;
	  Proj->data[1][1]	=	1.0;
	  Zplan				=	Zp;
	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  TCameraO :: ~TCameraO( )
  {
	  if (Proj){
		  delete Proj;
		  Proj	=	NULL;
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Projection d'un point 3D sur le plan de visualisation:
  ////////////////////////////////////////////////////////////////////////////
  short TCameraO :: Project(TVect& pt3D, TVect&	pt2D)
  {
	  // On applique la matrice de projection au vecteur source
	  pt2D	=	pt3D*(*Proj);

	  return MATOK;	// ok
  }
  ////////////////////////////////////////////////////////////////////////////
  // Anti-Projection d'un point document dans l'espace:
  // Il est en effet nécessaire, après une saisie, de faire correspondre les
  // points document à des points 3D dont l'apparence c'est à dire la re-projection
  // sera identique:
  ////////////////////////////////////////////////////////////////////////////
  TVect* TCameraO :: ProjInv(CPoint ptdoc, TDocCoo *Rp)
  {
	  // On applique la projection inverse au point source ptdoc
	  TVect*	pt3D	=	new TVect(3);
	  pt3D->data[0][0]	=	ptdoc.x;
	  pt3D->data[0][1]	=	ptdoc.y;
	  pt3D->data[0][2]	=	Zplan;
	  return pt3D;	// ok
  }

  ////////////////////////////////////////////////////////////////////////////
  // Par défaut, si on ne précise pas nD, on obtiendra une caméra 3D.
  ////////////////////////////////////////////////////////////////////////////
  TCamFish :: TCamFish( double R)
  {
	  Ray	=	R;
	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  TCamFish :: ~TCamFish( )
  {
	  if (Proj){
		  delete Proj;
		  Proj	=	NULL;
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TCamFish :: Project(TVect& pt3D, TVect&	pt2D)
  {
	  // D'abord, on norme le vecteur d'origine pt3D
	  double	N		=	pt3D.GetNorme( );
	  double	alpha;
	  // Le coef est alors le Rayon divisé par la norme (sauf pour le centre de
	  // la sphère).
	  if (fabs(N) > 0)	alpha	=	Ray	/	N; else alpha	=	0;

	  // On multiplie le vecteur 3D par alpha:
	  pt3D	*=	alpha;

	  // On applique la matrice de projection Hortogonale au vecteur source
	  pt2D	=	pt3D*(*Proj);

	  return MATOK;	// ok
  }
  ////////////////////////////////////////////////////////////////////////////
  // Anti-Projection d'un point document dans l'espace:
  // Il est en effet nécessaire, après une saisie, de faire correspondre les
  // points document à des points 3D dont l'apparence c'est à dire la re-projection
  // sera identique:
  ////////////////////////////////////////////////////////////////////////////
  TVect* TCamFish :: ProjInv(CPoint ptdoc, TDocCoo *Rp)
  {
	  // Ici c'est plus compliqué !!
	  // En effet, lorsque l'on fait des saisies, si l'on veut que
	  // ce soit possible, les segments de droites saisis ne seront
	  // même pas droits mais arcs-elliptiques c'est donc dans les
	  // commandes de saisie graphique que résidera la difficulté.
	  // Donc pour l'instant cette caméra ne fait rien ici que de
	  // renvoyer un point "valide"
	  TVect*	pt3D	=	new TVect(3);
	  pt3D->data[0][0]	=	ptdoc.x;
	  pt3D->data[0][1]	=	ptdoc.y;
	  pt3D->data[0][2]	=	0;
	  return pt3D;	// ok
  }

  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TCameraP :: TCameraP( short nD) : TCameraG(nD)
  {
	  // Initialisation des paramètres par défaut:
	  // distance focale, taille du rectangle de projection ...
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TCameraP :: TCameraP( double dfoc, double l, double h, short nD) : TCameraG(nD)
  {
	  // Initialisation des paramètres par défaut:
	  // distance focale, taille du rectangle de projection ...
	  largeur	=	l;
	  hauteur	=	h;
	  focale	=	dfoc;
	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  TCameraP :: ~TCameraP( )
  {
	  return;
  }
#define PRJBACK	1	// Le point est derrière le champ de vision
#define PRJEXT	2	// Le point déborde du champ de vision
#define PRJNULL	3	// Le point n'est pas projetable
#define PRJOK	0	// Le point est dans le champ de vision


  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TCameraP :: ReSize(double nfoc, double nl, double nh)
  {
	  // Nouvelles valeurs
	  focale = nfoc; largeur = nl; hauteur = nh;
	  return 0; // OK
  }
  
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TCameraP :: Project(TVect& pt3D, TVect&	pt2D)
  {
	  // On trouve le coefficient alpha tel que en multipliant
	  // le vecteur 3D par ce coef, la profondeur z du point
	  // modifié soit égale à la distance focale
	  double	alpha;

	  if (pt3D.data[0][2] != 0.0){
			alpha	=	focale	/	pt3D.data[0][2];
			pt2D.data[0][0]	=	alpha * pt3D.data[0][0];
			pt2D.data[0][1]	=	alpha * pt3D.data[0][1];

			// Contrôler si le point projeté est dans le champ de vision
			if (alpha > 1.0){
				return	PRJBACK;
			}else if
				((fabs(pt2D.data[0][0]) > largeur) ||
				 (fabs(pt2D.data[0][1]) > hauteur)){
				return PRJEXT;
			}else{
				return PRJOK;
			}
	  }else{
		  return PRJNULL;
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Anti-Projection d'un point document dans l'espace:
  // Il est en effet nécessaire, après une saisie, de faire correspondre les
  // points document à des points 3D dont l'apparence c'est à dire la re-projection
  // sera identique:
  ////////////////////////////////////////////////////////////////////////////
  TVect* TCameraP :: ProjInv(CPoint ptdoc, TDocCoo *Rp)
  {
	  // On applique la projection inverse au point source ptdoc
	  TVect		Cam3D(3), Cam2D(2), Doc2D(2);
	  TVect*	pt3D	=	new TVect(3);

	  Doc2D.data[0][0]	=	ptdoc.x;
	  Doc2D.data[0][1]	=	ptdoc.y;
	  
	  // Passage du point "document" en coordonnées caméra en 2D par inversion
	  // du repaire document 2D. Le système de coordonnées SysTo (3ième argument)
	  // est absent (NULL) car on passe vers le repaire identité 2D
	  Rp->ToCoor(Cam2D, Doc2D);
	  // "AntiProjection", càd plaquage sur la distance focale pour passer en 3D
	  Cam3D.data[0][0]	=	Cam2D.data[0][0];
	  Cam3D.data[0][1]	=	Cam2D.data[0][1];
	  Cam3D.data[0][2]	=	Rp->GetCamera()->focale;
	  // La dernière étape est le passage du repaire caméra 3D au SCU 3D
	  // Le système de coordonnées SysTo (3ième argument)
	  // est absent (NULL) car on passe vers le repaire identité 3D (SCU)
	  Rp->CamDoc->ToCoor(*pt3D, Cam3D);
	  // Ainsi, l'apparence de l'objet tel que on l'a saisi devrait deumeurer
	  // qq soit le facteur de zoom courant et le système de coordonnées, au lieu
	  // de changer "bizarrement" après validation.
	  return pt3D;	// ok
  }


  ////////////////////////////////////////////////////////////////////////////
  // Objet graphique générique 3D
  // 
  ////////////////////////////////////////////////////////////////////////////
  TObjGraph :: TObjGraph( )
  {
	  CGrav	=	new TVect(3);
	  // Extnd: 2 vecteurs lignes de 3 colonnes
	  // NULL au départ
	  Extnd	=	NULL;
	  LstPoints	=	new TList;	// Liste vide
  }
  ////////////////////////////////////////////////////////////////////////////
  TObjGraph :: ~TObjGraph ( )
  {
	  if (CGrav){
		  delete CGrav;
		  CGrav	=	NULL;
	  }
	  if (Extnd){
		  delete Extnd;
		  Extnd	=	NULL;
	  }
	  if (LstPoints) delete LstPoints;
	  LstPoints	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Détermine si il est possible qu'un point soit dans le cube de			//
  // définition d'un objet. Renvoie 1 si c'est possible et 0 sinon.			//
  // Cela permet de gagner du temps si l'on veut calculer des des			//
  // intersections car si les points sont tous en dehors du cube, il ne peut//
  // y avoir d'intersections.												//
  //																		//
  // Attention: en fait, même si on ne le spécifie pas, on a 3 coordonnnées	//
  // (3D) et pt doit avoir le même nombre de colonnes que Extnd.			//
  ////////////////////////////////////////////////////////////////////////////
  short TObjGraph :: PointInExtnd( TVect &pt)
  {
	  long	c;

	  if (!Extnd) return 1;	// pas de cube=> toujours possible
	  for (c = 0; c < pt.nc; c++){
		  // Pour chacune des 3 coordonnées du point pt
		  // X,Y,Z
		  if (
			  (pt[c] < (*Extnd)[0][c]) ||	// la coordonnée est < au minimum du cube
			  (pt[c] > (*Extnd)[1][c])		// ou bien > au maxi
			  ){
			  // quelque soient les autres coordonnées, le point est exterieur
			  return 0;	// externe
		  }
	  }
	  return 1;	// interne
  }
  ////////////////////////////////////////////////////////////////////////////
  // Détermine si il est possible qu'un segment soit dans le cube de		//
  // définition d'un objet. Renvoie 1 si c'est possible et 0 sinon.			//
  // Cela permet de gagner du temps si l'on veut calculer des des			//
  // intersections à partir d'un segment.									//
  //																		//
  // Contrairement à un point, on peut très bien avoir les 2 points du		//
  // segment qui sont en dehors du cube et pourtant une intersection		//
  // possible avec l'interieur du Cube et donc de l'objet contenu par ce	//
  // cube. C'est pourquoi, l'algorithme diffère légèrement et teste les		//
  // MINI et MAXI par couple de données.									//
  ////////////////////////////////////////////////////////////////////////////
  short TObjGraph :: PointInExtnd( TVect &pt1, TVect &pt2)
  {
	  long	c;

	  if (!Extnd) return 1;	// pas de cube=> toujours possible
	  for (c = 0; c < pt1.nc; c++){
		  // Pour chacune des 3 coordonnées du point pt
		  // X,Y,Z
		  if (
			  // Ici, on teste par couple:
			  // les 2 coordonnées de pt1 et pt2 (en X ou Y ou Z) sont < au mini
			  // du cube, ou bien les 2 coordonnées de pt1 pt2 (en X ou Y ou Z)
			  // sont > au maxi.
			  ((pt1[c] < (*Extnd)[0][c]) && (pt2[c] < (*Extnd)[0][c])) ||
			  ((pt1[c] > (*Extnd)[1][c]) && (pt2[c] > (*Extnd)[1][c]))
			  ){
			  // quelque soient les autres coordonnées, le point est exterieur
			  return 0;	// externe
		  }
	  }
	  return 1;	// interne
  }
  ////////////////////////////////////////////////////////////////////////////
  // Mise à jour du cube 3D englobant en fonction de la liste des points.	//
  // Le vecteur ligne n°0 est le MINI, le n°1 est le MAXI.					//
  ////////////////////////////////////////////////////////////////////////////
  short TObjGraph :: CalcCube( )
  {
	  long	c, i, nb = LstPoints->Cardinal() ;
	  TVect	*vi;

	  // Extnd: 2 vecteurs lignes de 3 colonnes
	  if (!Extnd) Extnd	=	new TMatrice((long)2, (long)3);

	  for (i = 0; i < nb; i++){
		  vi	=	(TVect *)LstPoints->GotObj(i);
		  for (c = 0; c < Extnd->nc; c++){
			  if ((*vi)[c] < (*Extnd)[0][c]){
				  // < MINI => màj du mini
				  Extnd->data[0][c]	=	vi->data[0][c];
			  }
			  if ((*vi)[c] > (*Extnd)[1][c]){
				  // > MAXI => màj du max
				  Extnd->data[1][c]	=	vi->data[0][c];
			  }
		  }
	  }
	  return MATOK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Les rotations sont maintenant génériques au niveau de TObjGraph
  ////////////////////////////////////////////////////////////////////////////

  ////////////////////////////////////////////////////////////////////////////
  // Rotation non centrée de l'objet par rapport au SCU AXE axe
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: RotSCUObj( short axe, double alpha)
  {
	  // 1: on définit la matrice de rotation d'angle alpha autour
	  //    de l'axe des X
	  TMatrice	rota(3);		// matrice ID
	  rota.MakRota(axe, alpha);	// devient matrice de rotation adéquate

	  // 2: On multiplie tous les vecteurs de l'objet face par cette matrice:
	  // Nombre d'elts de points du polygone:
	  long	npt = LstPoints->Cardinal();
	  long	i;
	  TVect	*vtxi;
	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  // REM: l'objet est modifié définitivement !!!
		  (*vtxi)	=	(*vtxi) * rota;
	  }
	  // 3: On recalcule le centre de gravité de l'objet qui a changé
	  //CentreGrav( );
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Rotation centrée de l'objet par rapport au SCU AXE axe
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: RotCtrSCUObj( short axe, double alpha)
  {
	  // 1: On copie le centre de gravité initial
	  TVect	OldCtr	=	*CGrav;

	  // 2: On centre l'objet sur son centre de gravité
	  MovObj(-OldCtr);
	  // On fait effectuer une rotation à l'objet ainsi modifié
	  // Pour cela on appelle la rotation non centrée car l'objet
	  // est maintenant centré
	  RotSCUObj(axe, alpha);
	  // Remettre l'objet en place:
	  MovObj(OldCtr);

	  // FAIRE Pareil avec le CUBE 3D englobant l'objet
	  Extnd	=	Extnd;

	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Rotation non centrée de l'objet par rapport à l'AXE axe
  // et dans le système de coordonnées sys (en général on prendra le système
  // de vision c'est à dire la caméra)
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: RotCAMObj( short axe,  TSysCoo*	sys,	double alpha)
  {
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Rotation centrée de l'objet par rapport à l'AXE axe
  // et dans le système de coordonnées sys (en général on prendra le système
  // de vision c'est à dire la caméra)
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: RotCtrCAMObj( short axe, TSysCoo*	sys,	double alpha)
  {
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Calcul du centre de gravité de l'objet générique.
  // Le centre de gravité est la moyenne de tous les vecteurs
  // On stockera le centre de gravité sous la forme d'une somme de points
  // qu'il faudra diviser par le nombre de points
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: CentreGrav( )
  {
	  // Nombre d'elts de points du polygone:
	  long	npt = LstPoints->Cardinal();
	  long	i;
	  TVect	*vtxi;
	  for (i = 0; i < 3; i++) CGrav->data[0][i]	=	0.0;
	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  CGrav->data[0][0]	+=	vtxi->data[0][0];
		  CGrav->data[0][1]	+=	vtxi->data[0][1];
		  CGrav->data[0][2]	+=	vtxi->data[0][2];

		  // CUBE englobant l'objet: en profiter pour le mettre à jour
		  // en même temps que le centre de gravité: A FAIRE
		  Extnd	=	Extnd;
	  }
	  (*CGrav)	/= (double)npt;
	  return MATOK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Facteur d'échelle par rapport au centre de gravité
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: EchObj( double scale)
  {
	  // En profiter pour màj le CUBE englobant l'objet
	  Extnd	=	Extnd;
	  return MvSObj(scale, *CGrav);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Facteur d'échelle par rapport à un point quelconque
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: MvSObj( double scale, TVect& pt)
  {
	  // Nombre d'elts de points du polygone:
	  long	i, npt = LstPoints->Cardinal();
	  TVect	*vtxi;
	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  // Retirer le centre de gravité:
		  (*vtxi) -= *CGrav;
		  // Aggrandir ou rétrécir l'objet:
		  (*vtxi) *= scale;
		  // Repositionner l'objet:
		  (*vtxi) += pt;
	  }
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Déplacement d'un objet par rapport à un vecteur delta
  // Chaque point est déplacé de delta
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: MovObj( const TVect& delta )
  {
	  // Nombre d'elts de points du polygone:
	  long	i, npt = LstPoints->Cardinal();
	  TVect	*vtxi;
	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  // Déplacer le point de delta par l'appel à l'opérateur
		  // de préincrémentation de vecteur.
		  (*vtxi) += delta;
	  }
	  CentreGrav( );
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Grossissement de chaque point de la face.
  // Chaque point est aggrandi d'un facteur scale.
  ////////////////////////////////////////////////////////////////////////////
  short	TObjGraph :: SizObj( double scale )
  {
	  // Nombre d'elts de points du polygone:
	  long	i, npt = LstPoints->Cardinal();
	  TVect	*vtxi;
	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  // Grandir le point de scale par l'appel à l'opérateur
		  // de prémultiplication de Matrice/vecteur.
		  (*vtxi) *= scale;
	  }
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Contrairement au volumes, pour l'instant, avec Tpolygon, si on passe plusieurs
  // fois le même point, il ne sera pas créé de référence mais plusieurs points
  // physiques identiques.
  ////////////////////////////////////////////////////////////////////////////
  int TObjGraph :: AddPoint(TVect*	v1, ...)
  {
	  va_list	Marker;
	  TVect		*vi = v1;
	  // Pour la mise à jour du centre de gravité, on multiplie d'abord
	  // CGrav par le nombre INITIAL de points avant de modifier ce nombre
	  // en ajoutant de nouveaux éléments:
	  long	npt	=	LstPoints->Cardinal();
	  (*CGrav) *= (double)npt;

	  va_start(Marker, v1);
	  while (vi){
		  // Ajouter le TVect avec la méthode permettant d'ajouter
		  // directement un TContenu sans avoir a faire un new TAtom()
		  LstPoints->Append(vi, NULL);
		  // Mise à jour du centre de GRAVITE, sasn avoir à tout recalculer:
		  (*CGrav) += (*vi);
		  // On lit le paramêtre suivant
		  vi	=	va_arg(Marker,	TVect*);
	  }
	  va_end(Marker);
	  // Remise à jour du Centre de gravité en re-divisant par le nombre
	  // total d'éléments:
	  (*CGrav) /=((double)(LstPoints->Cardinal()));
	  return 0;	// ok
  }
  ////////////////////////////////////////////////////////////////////////////
  // Version de AddPoint en partant d'un CPoint au lieu d'un TVect.
  // Les X et Y sont des entiers qui seront convertis en réels.
  // La coordonnée Z qui est la profondeur correspondra à la surface de projection
  // soit le "plan de la caméra", qui est défini par le repaire 3D de l'oeil moins
  // la distance focale.
  // On doit de plus effectuer le changement de repaire, pour passer en coordonnées
  // "Universelles" ou SCU, car on a d'une part l'effet d'échelle du système de
  // coordonnées "Document" qui altère le rapport entre l'aspect et la taille réelle
  // de l'objet. D'autre part, le système de vision n'est pas forcément situé à
  // l'origine SCU.
  // On doit donc effectuer les transformations suivantes:
  // 1: Passage du système de coordonnées TDocCoo au système de coordonnées
  //    Caméra (camdoc) en 3D, la profondeur étant fixée à la distance focale,
  //    puisque l'on considère que l'on dessine sur la surface de l'objectif.
  // 2: On doit ensuite transformer ce point 3D depuis le système "camdoc" vers
  //    le SCU.
  ////////////////////////////////////////////////////////////////////////////
  int TObjGraph :: AddPoint(TDocCoo *Rp, CPoint	*p1, ...)
  {
	  va_list	Marker;
	  CPoint	*pti = p1;
	  if (!LstPoints) return 1;	// ERREUR
	  TVect	*DeProji;
	  va_start(Marker, p1);
	  while (pti){
		  DeProji	=	Rp->CamDoc->ProjInv(*pti, Rp);
		  // On stocke pti, de façon dé-projetté et transformé en TVect 3D.
		  // En effet, la fonction ProjInv, renvoie un TVect dé-projetté
		  AddPoint(DeProji, NULL);
		  // On lit le paramêtre suivant
		  pti	=	va_arg(Marker,	CPoint*);
	  }
	  va_end(Marker);
	  return 0;	// ok
  }


  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  //							CLASSE TPOLYGON
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  
  ////////////////////////////////////////////////////////////////////////////
  // Recupérer l'origine du système du document sous forme de CPoint.
  ////////////////////////////////////////////////////////////////////////////
  TPolyGon :: TPolyGon( )
  {
	  Opac	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  TPolyGon :: TPolyGon(COLORREF coul)
  {
	  PolyColor	=	coul;
	  Opac	=	new CBrush(coul);
  }
  ////////////////////////////////////////////////////////////////////////////
  TPolyGon :: TPolyGon(TList	*lspt)
  {
	LstPoints	=	lspt;
	Opac	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // constructeur avec liste variable de points
  ////////////////////////////////////////////////////////////////////////////
  TPolyGon :: TPolyGon(TVect	*pt1, ...)
  {
	va_list	Marker;
	TVect	*pti = pt1;

	if (LstPoints) delete LstPoints;
	LstPoints	=	new TList();
	va_start(Marker, pt1);
	while (pti){
		// On stocke pti
		AddPoint(pti, NULL);
		// On lit le paramêtre suivant
		pti	=	va_arg(Marker,	TVect*);
	}
	va_end(Marker);
  }

  ////////////////////////////////////////////////////////////////////////////
  TPolyGon :: ~TPolyGon( )
  {
	if (Opac) delete Opac;
	Opac = NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de copie d'un polygone vers this.
  ////////////////////////////////////////////////////////////////////////////
  TPolyGon&	TPolyGon :: operator =	(const TPolyGon& Osrc)
  {
	  // Si la liste de points existe déjà, la détruire:
	  if (LstPoints) delete LstPoints;
	  LstPoints	=	new TList();
	  *LstPoints	=	*(Osrc.LstPoints);	// Copie de la liste
	  *CGrav	=	*Osrc.CGrav;
	  if (Extnd && Osrc.Extnd) *Extnd	=	*Osrc.Extnd;

	  //Opac	=	new CBrush(Osrc.Opac);
	  if (Opac) delete Opac;
	  Opac	=	new CBrush(Osrc.PolyColor);
	  PolyColor	=	Osrc.PolyColor;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TPolyGon :: MakObj ( ) const
  {
	TPolyGon *newl = new TPolyGon();

	*newl->LstPoints	=	*LstPoints;
	*newl->CGrav	=	*CGrav;
	if (Extnd && newl->Extnd) *newl->Extnd	=	*Extnd;
    return newl;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Méthode virtuelle de dessin
  ////////////////////////////////////////////////////////////////////////////
  short	TPolyGon :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  // Dessiner dans le contexte, l'ensemble des points/vertex
	  // de l'objet
	  long	i, npt;
	  short	codret = 1;
	  TVect	*vtxi, Cam3D(3), Cam2D(2), Doc2D(2);
	  CBrush	*oldbrush = pDC->SelectObject(Opac);

	  // Nombre d'elts de points du polygone:
	  npt = LstPoints->Cardinal();
	  // Création du tableau de point entiers nécessaire
	  // à la fonction de tracé de polygones remplis
	  // Rem: cela bouffe de la place mais est plus rapide
	  // que de faire des moveto, lineto. De plus, comme nos
	  // objets sont stockés sous forme de points réels et non
	  // d'entiers on ne peut pas directement stocker des tableaux
	  // de points dans les objets graphiques (a moins de mettre
	  // des entiers)
	  CPoint	*poly	=	new CPoint[npt];

	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  // Passage en coordonnées caméra 3D des points du SCU
		  Rp->CamDoc->FromCoor(Cam3D, *vtxi);
		  // Projection en points 2D caméra
		  Rp->CamDoc->Project(Cam3D, Cam2D);
		  // Passage en coordonnées document:
		  Rp->FromCoor(Doc2D, Cam2D);
		  // Stockage du point sous forme d'entiers:
		  poly[i]	=	Rp->GetPoint(Doc2D);
	  }
	  // Rem: le polygone est fermé automatiquement et paint
	  // avec la brosse courrante
	  //if (pDC->Polyline( poly, npt)) codret	=	MATOK;
	  if (pDC->Polygon( poly, npt)) codret	=	MATOK;
	  delete[] poly;
	  pDC->SelectObject(oldbrush);
	  return	codret;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Recupérer l'origine du système du document sous forme de CPoint.
  ////////////////////////////////////////////////////////////////////////////
  TPolyLine :: TPolyLine( )
  {
	  PolyColor		=	RGB(0,0,0);
	  ContourColor	=	RGB(0, 0, 0);	// Contour Noir par défaut
	  Contour		=	0;				// Par défaut polyligne simple et pas de contour
	  Epaisseur =	1;
	  IsClosed =	0;
	  LstAffich	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  TPolyLine :: TPolyLine(COLORREF coul, short epais, short closed, short contour, COLORREF contourcolor)
  {
	  PolyColor	=	coul;
	  Epaisseur = epais;
	  IsClosed = closed;
	  LstAffich	=	NULL;
	  ContourColor	=	contourcolor;	// Contour Noir par défaut
	  Contour		=	contour;		// Par défaut polyligne simple et pas de contour
  }
  ////////////////////////////////////////////////////////////////////////////
  TPolyLine :: TPolyLine(TList	*lspt)
  {
	  PolyColor	=	RGB(0,0,0);
	  Epaisseur =	1;
	  IsClosed =	0;
	  LstPoints	=	lspt;
  	  LstAffich	=	NULL;
	  ContourColor	=	RGB(0, 0, 0);	// Contour Noir par défaut
	  Contour		=	0;				// Par défaut polyligne simple et pas de contour
}
  ////////////////////////////////////////////////////////////////////////////
  // constructeur avec liste variable de points
  ////////////////////////////////////////////////////////////////////////////
  TPolyLine :: TPolyLine(TVect	*pt1, ...)
  {
	  PolyColor	=	RGB(0,0,0);
	  Epaisseur =	1;
	  IsClosed =	0;
	  ContourColor	=	RGB(0, 0, 0);	// Contour Noir par défaut
	  Contour		=	0;				// Par défaut polyligne simple et pas de contour
	  
	  va_list	Marker;
	  TVect	*pti = pt1;
	  if (LstPoints) delete LstPoints;
	  LstPoints	=	new TList();
	  va_start(Marker, pt1);
	  while (pti){
		  // On stocke pti
		  AddPoint(pti, NULL);
		  // On lit le paramêtre suivant
		  pti	=	va_arg(Marker,	TVect*);
	  }
	  va_end(Marker);
	  // Calcul initial du cube englobant
	  CalcCube( );

	  LstAffich	=	NULL;
  }

  ////////////////////////////////////////////////////////////////////////////
  TPolyLine :: ~TPolyLine( )
  {
	  if (LstAffich)	delete LstAffich;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de copie d'un polygone vers this.
  ////////////////////////////////////////////////////////////////////////////
  TPolyLine&	TPolyLine :: operator =	(const TPolyLine& Osrc)
  {
	  // Si la liste de points existe déjà, la détruire:
	  if (LstPoints) delete LstPoints;
	  LstPoints	=	new TList();
	  *LstPoints	=	*(Osrc.LstPoints);	// Copie de la liste
	  *CGrav	=	*Osrc.CGrav;
	  *Extnd	=	*Osrc.Extnd;

	  Epaisseur =	Osrc.Epaisseur;
	  IsClosed	=	Osrc.IsClosed;
	  PolyColor	=	Osrc.PolyColor;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TPolyLine :: MakObj ( ) const
  {
	TPolyLine *newl = new TPolyLine();

	*newl->LstPoints	=	*LstPoints;
	*newl->CGrav	=	*CGrav;
	*newl->Extnd	=	*Extnd;
	newl->Epaisseur =	Epaisseur;
	newl->IsClosed	=	IsClosed;
	newl->PolyColor	=	PolyColor;

    return newl;
  }
  ////////////////////////////////////////////////////////////////////////////
  // ReConstitue la liste double des points d'une polyligne avec la demi	//
  // epaisseur souhaitée.													//
  ////////////////////////////////////////////////////////////////////////////
  short	TPolyLine :: Epaissir(double demi)
  {
	if (LstAffich) delete LstAffich;
	// Recalcule la polyligne "droite":
	TList	*lsd = new TList();
	short	res;
	res = DecalePoly (
		LstPoints,
		demi,
		1,		// DROITE
		lsd,	// liste vide mais créée en entrée pour stocker polyline décalée
		0.0		// double corr=10.0
	);
	// Recalcule la polyligne "gauche":
	TList	*lsg = new TList();
	res = DecalePoly (
		LstPoints,
		demi,
		0,		// GAUCHE
		lsg,	// liste vide mais créée en entrée pour stocker polyline décalée
		0.0		// double corr=10.0
	);
	// La liste gauche vient se mettre en fin de liste droite et à
	// l'envers:
	lsg->Reverse();
	lsd->FusList(lsg);
	delete lsg;
	LstAffich	=	lsd;
	return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Méthode virtuelle de dessin
  ////////////////////////////////////////////////////////////////////////////
  short	TPolyLine :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  // Dessiner dans le contexte, l'ensemble des points/vertex
	  // de l'objet
	  long	i, npt;
	  short	codret = 1, style = 0;
	  TVect	*vtxi, Cam3D(3), Cam2D(2), Doc2D(2);
	  TList	*lsdraw;

	  if (LstAffich){
		  // la liste des points est définie comme un polygone de
		  // double polyligne, utiliser cette liste:
		  lsdraw	=	LstAffich;
		  style		=	1;
	  }else{
		  lsdraw	=	LstPoints;
	  }
	  // Selection du crayon et de la couleur
	  COLORREF cr = PolyColor;
	  CPen		CrayonR(PS_SOLID, Epaisseur, cr);
   	  CPen*		oldcrayon	=	pDC->SelectObject(&CrayonR);
	  CBrush	Br(PolyColor);
	  CBrush	*oldbrush	=	pDC->SelectObject(&Br);


	  // Nombre d'elts de points du polygone:
	  npt = lsdraw->Cardinal();
	  // Création du tableau de point entiers nécessaire
	  // à la fonction de tracé de polygones remplis
	  // Rem: cela bouffe de la place mais est plus rapide
	  // que de faire des moveto, lineto. De plus, comme nos
	  // objets sont stockés sous forme de points réels et non
	  // d'entiers on ne peut pas directement stocker des tableaux
	  // de points dans les objets graphiques (a moins de mettre
	  // des entiers)
	  CPoint	*poly	=	new CPoint[npt+1];

	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)lsdraw->GotObj(i);
		  // Passage en coordonnées caméra 3D des points du SCU
		  Rp->CamDoc->FromCoor(Cam3D, *vtxi);
		  // Projection en points 2D caméra
		  Rp->CamDoc->Project(Cam3D, Cam2D);
		  // Passage en coordonnées document:
		  Rp->FromCoor(Doc2D, Cam2D);
		  // Stockage du point sous forme d'entiers:
		  poly[i]	=	Rp->GetPoint(Doc2D);
	  }
	  // Rem: le polygone est fermé automatiquement et paint
	  // avec la brosse courrante
	  if (!style){
		  if (IsClosed){
			  poly[i]	=	poly[0];
			  npt++;
		  }
		  if (pDC->Polyline( poly, npt)) codret	=	MATOK;
	  }else{
		  if (pDC->Polygon(  poly, npt)) codret	=	MATOK;

		  CPen		PCont(PS_SOLID, 0, ContourColor);
   		  pDC->SelectObject(&PCont);
		  if (Contour){
			  poly[i]	=	poly[0];
			  npt++;
			  if (pDC->Polyline( poly, npt)) codret	=	MATOK;
		  }
	  }
   	  pDC->SelectObject(oldcrayon);
	  pDC->SelectObject(oldbrush);
	  delete[] poly;
	  return	codret;
  }
  

  //// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! ????????????????????????????????
  //// *******************************************
  //// Penser à faire dans la classe des systèmes de coordonnées TSysCoo
  //// Les fonctions de rotations équivalentes de la forme
  //// short TSysCoo :: RotZCtrCAMObj(TObjGraph*,	double alpha) où on n'a pas besoin
  //// de préciser le système de coordonnées sys puisque c'est l'objet courrant
  //// Mais par contre on précisera l'objet graphique à transformer qui est un objet
  //// TObjGraph dérivé.
  //// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! ????????????????????????????????
  //// *******************************************
  //// Penser aussi a faire une copie de container qui ne copierait pas physiquement
  //// plusieurs fois un de ses éléments qui serait référencé à plusieurs endroits
  //// de la même liste.
  //// Faire aussi une copie de container où les objets sont tous une nouvelle référence
  //// à l'élément copié !!!
  

  
  
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  //							CLASSE TPOLYEDRE
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TPolyEdre :: MakObj ( ) const
  {
	TPolyEdre *newl = new TPolyEdre();
	*newl->LstFaces	=	*LstFaces;
	*newl->CGrav	=	*CGrav;
	// CUBE englobant l'objet
	if (Extnd) *(newl->Extnd)	=	*Extnd;
    return newl;
  }
  
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de copie d'un polygone vers this.
  // Il ne faut pas copier chaque face, car sinon, les points qui sont multi-référencés
  // deviendraient dupliqués physiquement (voir a créer des copies spéciales de listes)
  // Donc, en fait, il faut copier les points sans dupliquer les point qui sont référencés
  // dans plusieure faces.
  // Pour cela, on crée les faces une à une, puis on insère à chaque fois les points
  // dedans. Lorsque le point à insérer est déjà fils d'une autre des faces de l'objet
  // d'origine, et que le numéro de face ou il est est inférieur à la position ou on doit
  // créer le point, on crée juste une référence sur le point déjà créé dans l'objet copie
  // avec la fonction SetFils() et non en faisant un AddPoint.
  // Pour cela on gère une liste de correspondance entre l'addresse du point d'origine et
  // du point correspondant dans l'objet destination.
  ////////////////////////////////////////////////////////////////////////////
  TPolyEdre&	TPolyEdre :: operator =	(const TPolyEdre& Osrc)
  {
	  TList	Corresp;
	  typedef struct {
		  TVect	*Orig;
		  TVect	*Dest;
	  }TRef;

	  // Si la liste de points existe déjà, la détruire:
	  if (LstFaces) delete LstFaces;
	  LstFaces	=	new TList();

	  // Liste de faces de l'objet source
	  TList	*lsf	=	Osrc.LstFaces;
	  if (lsf){
		  long	f, nf	=	lsf->Cardinal();
		  for (f = 0; f < nf; f++){
			  // Face source
			  TPolyGon*	fi	=	(TPolyGon *)lsf->GotObj(f);
			  TList	*lsp	=	fi->LstPoints;
			  long	p, np	=	lsp->Cardinal();
			  // Créer une face destination sans points
			  TPolyGon *newf	=	new TPolyGon;
			  *(newf->CGrav)	=	*(fi->CGrav);
			  if (newf->Extnd && fi->Extnd) *(newf->Extnd)	=	*(fi->Extnd);
			  newf->Opac		=	new CBrush(fi->PolyColor);
			  newf->PolyColor	=	fi->PolyColor;

			  
			  // Ajouter la nouvelle face à la liste de faces de la copie
			  LstFaces->Append(new TAtom(newf));
			  if (lsp){
				  for (p = 0; p < np; p++){
					  // Point de la face source
					  TVect*	vtxp	=	(TVect *)lsp->GotObj(p);
					  // Rechercher si vtxp a déjà une correspondance
					  // dans la liste des correspsondances
					  long	c,	nc	=	Corresp.Cardinal();
					  TRef*	Cor	=	NULL;
					  BOOL	found	=	FALSE;
					  for (c = 0; c < nc; c++){
						  TContGen*	Ctg	=	(TContGen *)Corresp.GotObj(c);
						  Cor	=	(TRef *)Ctg->data;
						  if (Cor->Orig	==	vtxp){
							  found	=	TRUE;
							  break;	// trouvé
						  }
					  }
					  if (found){
						  // Si il existe déjà une correspondance
						  // On ne crée pas d'entree dans LstPoints destination
						  // On cree une référence du point dans la cellule de la face desti
						  newf->LstPoints->Append(new TAtom(Cor->Dest));
					  }else{
						  // On crée le point dans LstPoints
						  TVect	*newp	=	new TVect(vtxp->nc);
						  *newp	=	*vtxp;
						  LstPoints->Append(new TAtom(newp));
						  // On crée une cellule qui pointe desus pour la face desti
						  newf->LstPoints->Append(new TAtom(newp));
						  // On crée une nouvelle référence entre vtxp et newp
						  TRef	*nr	=	new TRef;
						  nr->Orig	=	vtxp;	nr->Dest	=	newp;
						  TContGen	*newref	=	new TContGen(nr);
						  Corresp.Append(new TAtom(newref));
					  }
				  }
			  }else{
				  // Pas de liste de points pour cette face
			  }
		  }
	  }else{
		  // L'objet source n'a pas de faces (NULL)
		  // Donc on a rien à copier
	  }
	  //Mise à jour du CUBE englobant l'objet: A FAIRE!!
	  if (Extnd && Osrc.Extnd) *Extnd	=	*Osrc.Extnd;
	  // Inutile de détruire Corresp qui est locale
	  return *this;
  }

  ////////////////////////////////////////////////////////////////////////////
  // La c'est une peu plus compliqué:
  // On ajoute la face à la liste de faces du volume.
  // Ensuite, pour chaque point de cette face, on regarde si il n'y a pas déjà une
  // référence à ce point dans la liste des points du volume.
  // Si ce n'est pas le cas, on ajoute ce point à la liste, sinon, on ne fait rien.
  // Une variante pourrait consister à ne pas ajouter non plus les point qui sont déjà
  // présents non pas en référence, mais de par leur coordonnées. Mais cela nous
  // interdirait de construire des volumes où le même point figurerait plisuers fois,
  // ce qui ne semble pas bon. En effet, si on veut créer deux fois le même sommet en
  // prévision d'une déformation d'une des faces, il faut pouvoir créer un volume où
  // figurent deux points initialement de mêmes coordonnées.
  ////////////////////////////////////////////////////////////////////////////
  int TPolyEdre :: AddFace(TPolyGon*	newf)
  {
	if (LstFaces){
		LstFaces->Append(new TAtom(newf));

		// Ajout éventuel des points à LstPoints
		TVect	*vtx;
		// Nombre d'elts de points de la face
		TList	*lspt	=	newf->LstPoints;
		long	i, npt	=	lspt->Cardinal();
		
		for (i = 0; i < npt; i++){
			// Point de la face
			vtx	=	(TVect *)lspt->GotObj(i);
			// Est-ce que ce point a son adresse dans la liste des points
			// du volmue ?
			// Pour cela, soit on scanne la liste de u volmue, soit il faut retrouver
			// la liste des points du volume comme étant un des pères du point
			// ce qui est à priori plus rapide car un point a moins de pères potentiels
			// que le volume n'a de points potentiels
			if (!vtx->EstFilsDe(LstPoints)){
				// Le point n'est pas déja fils de la liste, on l'ajoute
				AddPoint(vtx, NULL);
			}
		}
		return 0;	// ok
	}else{
		return 1;	// Erreur
	}
  }
  ////////////////////////////////////////////////////////////////////////////
  // constructeur avec liste variable de faces
  ////////////////////////////////////////////////////////////////////////////
  TPolyEdre :: TPolyEdre(TPolyGon	*py1, ...)
  {
	va_list	Marker;
	TPolyGon	*pyi = py1;

	if (LstFaces) delete LstFaces;
	LstFaces	=	new TList();
	va_start(Marker, py1);
	while (pyi){
		// On stocke la face pyi
		AddFace(pyi);
		// On lit le paramêtre suivant
		pyi	=	va_arg(Marker,	TPolyGon*);
	}
	va_end(Marker);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Méthode virtuelle de dessin
  ////////////////////////////////////////////////////////////////////////////
  short	TPolyEdre :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  // Dessiner dans le contexte, l'ensemble des polygones/faces
	  // de l'objet
	  long	i;
	  TPolyGon	*face;
	  for (i = 0; i < LstFaces->Cardinal(); i++){
		  face	=	(TPolyGon *)LstFaces->GotObj(i);
		  face->Draw(pDC, Rp);
	  }
	  return	MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  TPolyEdre :: TPolyEdre( )
  {
	  LstFaces	=	new TList;	// Liste vide
  }
  ////////////////////////////////////////////////////////////////////////////
  TPolyEdre :: TPolyEdre(TList	*lsfa)
  {
	if (LstFaces) delete LstFaces;
	LstFaces	=	lsfa;
  }
  ////////////////////////////////////////////////////////////////////////////
  TPolyEdre :: ~TPolyEdre( )
  {
	if (LstFaces) delete LstFaces;
	LstFaces	=	NULL;
  }
  
  ////////////////////////////////////////////////////////////////////////////
  // Recupérer l'origine du système du document sous forme de CPoint.
  // 
  ////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo ::  GetDocOrig( )
  {
	  // Rem: Il serait peut être mieu de faire une fonction arrondi qui
	  // renvoie l'entier le + proche du flottant de l'origine
	  return m_OrigDoc;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Recupérer la taille du document sous forme de CSize.
  // 
  ////////////////////////////////////////////////////////////////////////////
  CSize TDocCoo ::  GetDocSize( )
  {
	  return m_SizeDoc;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fixation de l'origine du document.
  ////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo ::  SetDocOrig(int x, int y)
  {
	  CPoint OldO = m_OrigDoc;

	  // Pour l'instant, en affectation on ne sait pas encore faire Orig[0]=valeur
	  m_OrigDoc.x	=	x;
	  m_OrigDoc.y	=	y;
	  // On retourne l'ancienne origine:
	  return OldO;
  }
  ////////////////////////////////////////////////////////////////////////////
  CPoint	TDocCoo :: SetScroll(CPoint sc)
  {
	  CPoint OldSc = m_ScrolPos;
	  m_ScrolPos	=	sc;
	  // On retourne l'ancien Scroll:
	  return OldSc;
  
  }
  ////////////////////////////////////////////////////////////////////////////
  CPoint	TDocCoo :: GetScroll( )
  {
	  return m_ScrolPos;
  }



  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo ::  SetDocOrig(CPoint NewO)
  {
	  CPoint OldO = m_OrigDoc;

	  // Pour l'instant, en affectation on ne sait pas encore faire Orig[0]=valeur
	  m_OrigDoc	=	NewO;
	  // On retourne l'ancienne origine:
	  return OldO;
  }
  
  /////////////////////////////////////////////////////////////////////////////
  CSize TDocCoo::SetDocSize(int x, int y)
  {
	  CSize	OldS	=	m_SizeDoc;
	  m_SizeDoc.cx	=	x;
	  m_SizeDoc.cy	=	y;
	  return OldS;
  }
  /////////////////////////////////////////////////////////////////////////////
  CSize TDocCoo::SetDocSize(CSize NewS)
  {
	  CSize	OldS	=	m_SizeDoc;
	  m_SizeDoc		=	NewS;
	  return OldS;
  }
  /////////////////////////////////////////////////////////////////////////////
  // Fixation de l'echelle courrante de la vue document
  // Le système de coordonnées est mis à l'échelle afin que les points passés
  // par celui ci soient modifiés.
  // L'origine document et sa taille sont aussi mis à jour.
  /////////////////////////////////////////////////////////////////////////////
  double TDocCoo::Scale(double NewS)
  {
	  long	tmp_sizex	=	(long)(m_SizeDoc.cx*NewS);
	  long	tmp_sizey	=	(long)(m_SizeDoc.cy*NewS);

	  double	OldS	=	m_ScalDoc;
	  m_ScalDoc			=	OldS*NewS;

	  // Si on dépasse les capacité de taille du document, on le laisse
	  if ((tmp_sizex >= 32767) || (tmp_sizey >= 32767)){
		  return -1; // erreur
	  }

	  // Mettre à l'échelle la matrice et l'origine:
	  // Rem: A FAIRE un opérateur *= pour les matrices
	  Base->MultScal(1/NewS);	// Appel de la multiplication Matrice-Scalaire
	  Orig->MultScal(NewS);
 
	  // Comme c'est la matrice inverse qui sert au chgt de base c'est surtout elle
	  // qui doit être multipliée par le facteur.
	  Base->MatInv->MultScal(NewS);



	  m_OrigDoc.x	=	(int)(m_OrigDoc.x*NewS);
	  m_OrigDoc.y	=	(int)(m_OrigDoc.y*NewS);
 
	  m_SizeDoc.cx	=	(int)(m_SizeDoc.cx*NewS);
	  m_SizeDoc.cy	=	(int)(m_SizeDoc.cy*NewS);

	  return OldS;
  }
  /////////////////////////////////////////////////////////////////////////////
  // Récupération de l'echelle courrante de la vue document
  /////////////////////////////////////////////////////////////////////////////
  double TDocCoo::GetScalDoc( )
  {
	  return m_ScalDoc;
  }
  /////////////////////////////////////////////////////////////////////////////
  TDocCoo::~TDocCoo( )
  {
	  if (CamDoc) delete CamDoc;
	  CamDoc	=	NULL;
	  if (GrAtt)  delete GrAtt;
	  GrAtt		=	NULL;
  }
  
  /////////////////////////////////////////////////////////////////////////////
  /////////////////////////////////////////////////////////////////////////////
  TCameraG& TCameraP :: operator = ( const TCameraP& src ) 
  {
	  *((TSysCoo *)this)	=	src;
	  focale	=	src.focale;
	  largeur	=	src.largeur;
	  hauteur	=	src.hauteur;
	  return *this;
  }

  /////////////////////////////////////////////////////////////////////////////
  TDocCoo& TDocCoo :: operator = ( const TDocCoo& src ) 
  {
	// Forcer la copie de l'objet TSysCoo, père de TDocCoo
	// qui visiblement n'est pas appellé automatiquement
	// comme c'est le cas dans les constructeurs "simples"
	// TSysCoo 2D:
	*((TSysCoo *)this)	=	src;

	m_SizeDoc	=	src.m_SizeDoc;
	m_OrigDoc	=	src.m_OrigDoc;
	m_ScalDoc	=	src.m_ScalDoc;
	m_ModeDoc	=	src.m_ModeDoc;
	m_ScrolPos	=	src.m_ScrolPos;
	// Copie de l'objet Caméra 3D (de classe TSysCoo)
	// On est obligé de CASTER les pointeurs en TCameraP
	*((TCameraP*)CamDoc)	=	*((TCameraP *)src.CamDoc);

	// Copie de l'objet caractéristiques de saisie:
	// quoique ce serait peut être mieux de le sortir et
	// de le mettre ailleurs (dans la vue par exemple)
	// plutôt que dans la PILE des Zoom prec
// A FAIRE	*newdc->GrAtt	=	*GrAtt;

    return *this;
  }

  /////////////////////////////////////////////////////////////////////////////
  // Construction d'un repaire document avec matrice 2D identité et repaire
  // en 0 si le mode est MM_TEXTE et au milieu du document sinon.
  // Par défaut le mode est MM_TEXT.
  /////////////////////////////////////////////////////////////////////////////
  TDocCoo::TDocCoo( int mode) : TSysCoo(2)
  {
	  // Construction d'une matrice identité 2X2 grace à la construction
	  // d'un TSysCoo
	  m_ModeDoc	=	mode;
	  m_ScalDoc	=	1.0;
	  
	  // On R.a.Z la taille initiale car elle possède n'importe quoi
	  // a l'initialisation
	  CSize Srien	=	SetDocSize(0, 0);
	  // Pour l'instant cela ne sert à rien de modifier l'origine
	  // puisque l'on ne connait pas la taille du document
	  // Mais on la R.à.Z pour qu'elle soit propre.
	  CPoint Orien	=	SetDocOrig(0, 0);

	  // Création d'une camera 3D:
//	  CamDoc	=	new TCameraO();
	  // Création de la caméra avec:
	  // - distance focale
	  // - largueur
	  // - hauteur
	  CamDoc	=	new TCameraP(200.0, 300.0, 300.0);

	  // Construction d'un objet d'attributs graphiques par défaut:
	  // Epaisseur=4, couleur=RGB(255,0,0) soit ROUGE
	  GrAtt		=	new TGraAttr(
				1, 2, 4,
				RGB(255, 0, 0),		// contours
				RGB(128, 0, 255),	// remplissage
				RGB(0, 255, 0),		// polylignes
				RGB(0, 0, 0)		// textes
				);

	  return;
  }
  /////////////////////////////////////////////////////////////////////////////
  /////////////////////////////////////////////////////////////////////////////
  // Liste de FONCTIONS liées à la CLASSE de document 2D TDocCoo et qui permettent
  // d'écrire et de dessinner directement à l'aide des mêmes instructions que celle
  // fournies par la classe CDC.
  //
  // TDocCoo :: LineTo	<=>	CDC :: LineTo
  // TDocCoo :: MoveTo	<=>	CDC :: MoveTo
  // 
  // ... ETC
  // Ainsi cela évite de répéter sans arrêt les transformations:
  // SCU -> CAMERA (3D)  -> DOCUMENT 2D -> CPOINT MFC
  //
  /////////////////////////////////////////////////////////////////////////////
  /////////////////////////////////////////////////////////////////////////////
  // En entrée on passe un TVect& 2D
  /////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo::GetPoint( TVect& Vec)
  {
	  return CPoint((int)(Vec.data[0][0]), (int)(Vec.data[0][1]));
  }
  
  /////////////////////////////////////////////////////////////////////////////
  // En entrée on passe un TVect& 3D en coordonnées SCU.
  // En sortie on récupère un CPoint MFC en coordonnées Document
  /////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo::ToPoint( TVect& Vec)
  {
	  TVect	Cam3D(3), Cam2D(2), Doc2D(2);

	  // Passage en coordonnées caméra 3D des points du SCU
	  CamDoc->FromCoor(Cam3D, Vec);
	  // Projection en points 2D caméra
	  CamDoc->Project(Cam3D, Cam2D);
	  // Passage en coordonnées document:
	  FromCoor(Doc2D, Cam2D);
	  // Stockage du point sous forme d'entiers:
	  return GetPoint(Doc2D);
  }
  /////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo::ToPoint( double x, double y)
  {
	  TVect	Cam3D(3), Cam2D(2), Doc2D(2), Vec(3);

	  Vec.data[0][0] = x;
	  Vec.data[0][1] = y;
	  Vec.data[0][2] = 0;

	  // Passage en coordonnées caméra 3D des points du SCU
	  CamDoc->FromCoor(Cam3D, Vec);
	  // Projection en points 2D caméra
	  CamDoc->Project(Cam3D, Cam2D);
	  // Passage en coordonnées document:
	  FromCoor(Doc2D, Cam2D);
	  // Stockage du point sous forme d'entiers:
	  return GetPoint(Doc2D);
  }
  /////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo::MoveTo(CDC *pDC, TVect& Vec)
  {
	  return pDC->MoveTo(ToPoint(Vec));
  }
  /////////////////////////////////////////////////////////////////////////////
  CPoint TDocCoo::MoveTo(CDC *pDC, double x, double y, double z)
  {
	  TVect	vtx(3);
	  vtx.data[0][0]	=	x;
	  vtx.data[0][1]	=	y;
	  vtx.data[0][2]	=	z;
	  return pDC->MoveTo(ToPoint(vtx));
  }
  /////////////////////////////////////////////////////////////////////////////
  BOOL TDocCoo::LineTo(CDC *pDC, TVect& Vec)
  {
	  return pDC->LineTo(ToPoint(Vec));
  }
  /////////////////////////////////////////////////////////////////////////////
  BOOL TDocCoo::LineTo(CDC *pDC, double x, double y, double z)
  {
	  TVect	vtx(3);
	  vtx.data[0][0]	=	x;
	  vtx.data[0][1]	=	y;
	  vtx.data[0][2]	=	z;
	  return pDC->LineTo(ToPoint(vtx));
  }

  /////////////////////////////////////////////////////////////////////////////
  // Fonction de dessin d'un CERCLE rempli avec un TEXTE écrit dedans
  // En entrée il faut:
  // - La position px et py du centre de l'ELLIPSE (cercle).
  // - Les rayons de l'ellipse:tfx, tfy (génère un cercle si égaux
  // - La chaîne de texte à écrire dans l'ellipse
  // - Le contexte graphique pDC dûment initialisé avec les bons objets
  //   graphiques séléectionnés (brosse, crayons...)
  //
  // Retour: FALSE si erreur TRUE si OK
  //
  /////////////////////////////////////////////////////////////////////////////
  BOOL TDocCoo :: CircleText(double px, double py, double tfx, double tfy, CString txt, CDC *pDC)
  {
	  CPoint	p1 = ToPoint(px - 0.5*tfx,	py + 0.5*tfy);		// haut gauche
	  CPoint	p2 = ToPoint(px + 0.5*tfx,	py - 0.5*tfy);		// bas droite
	  CRect		Elli(p1, p2);
	  if (pDC->Ellipse(Elli) == 0){
		  // Erreur si la fonction Ellipse retourne 0
		  return FALSE;
	  }
	  CRect	cadre_texte;
	  CircleIn2(Elli, &cadre_texte);

	  // Appel de la méthode de dessin d'un TEXTE dans un CADRE avec mise à
	  // l'échelle de la FONTE:
	  return(TextInRect(cadre_texte , txt, pDC));
  }
  /////////////////////////////////////////////////////////////////////////////
  // Fonction d'écriture d'un TEXTE dans un RECTANGLE en mettant le texte à
  // l'échelle adéquate.
  /////////////////////////////////////////////////////////////////////////////
  BOOL TDocCoo :: TextInRect(CRect cadre_texte , CString txt, CDC *pDC)
  {
#ifdef USE_WX_GUI
	  return (pDC->DrawText(txt, &cadre_texte, DT_CENTER | DT_VCENTER) != 0);
#endif
	  // La police utilisée doit s'adapter au zoom en variant sa taille
	  // verticale et horizontale:
	  // Pour cela, on récupère la FONTE courante de notre VUE, et on en modifie
	  // les caractéristiques
	  CCComplexView *pSw = (CCComplexView *)pDC->GetWindow( );
	  LOGFONT LogFont;
	  if (pSw->GetFont()->GetLogFont(&LogFont )){
		  // retour !=0 <=> OK
		  // GetFont() retourne la FONTE courante: DefFont de la VUE
	  }
	  // Modifier la hauteur (puis largeur) de la police pour que le texte
	  // 'txt' tienne exactement dans le rectangle 'cadre_texte':
	  LogFont.lfHeight	=	abs(cadre_texte.Height());
	  if (!LogFont.lfHeight) LogFont.lfHeight = 1;
	  LogFont.lfWidth	=	abs((long)((2.0/3.0)*cadre_texte.Width()/strlen(txt)));
	  if (!LogFont.lfWidth) LogFont.lfWidth = 1;
	  // Police de "travail": on crée une nouvelle police "logique" identique
	  // à la police courante récupérée dans LogFont, mais retaillée:
	  CFont Font;
	  if (Font.CreateFontIndirect(&LogFont )){
		  // OK si différent de zéro
	  }
	  // Selection de cette nouvelle taille de police logique et sauvegrd
	  // de la précédente:
	  CFont *pOldFont = pDC->SelectObject(&Font);
	  // Dessin du texte une fois la FONTE sélectionnée:
	  if (pDC->DrawText(txt, &cadre_texte,  DT_CENTER | DT_VCENTER) == 0){
		  // La fonction DrawText retourne lahauteur du texte écrit si OK
		  // donc si 0 c'est une erreur.
		  return FALSE;
	  }
	  // Restitution de la FONTE d'avant (avec sa taille précédente...)
	  pDC->SelectObject(pOldFont);
	  // Affichage d'un Rectangle de contrôle (on l'enlèvera + tard)
	  pDC->MoveTo(cadre_texte.left, cadre_texte.top);
	  pDC->LineTo(cadre_texte.right, cadre_texte.top);
	  pDC->LineTo(cadre_texte.right, cadre_texte.bottom);
	  pDC->LineTo(cadre_texte.left, cadre_texte.bottom);
	  pDC->LineTo(cadre_texte.left, cadre_texte.top);

	  return TRUE;	// OK
  }
  
  /////////////////////////////////////////////////////////////////////////////
  // CLASSE TMOUSE
  /////////////////////////////////////////////////////////////////////////////
  TMouse :: TMouse( )
  {
	  SetMouse(CPoint(0,0));
	  BkS	=	BkT	=	FoT	=	RGB(0, 0, 0);
	  curseur	=	NULL;
	  depl	=	7;
	  Bck	=	NULL; // Bitmap de sauvegarde NULL au début
	  prev_state = PUT;
  }
  /////////////////////////////////////////////////////////////////////////////
  TMouse :: TMouse(COLORREF BkShape,	COLORREF BkText,	COLORREF	FoText)
  {
	  Spt	=	CPoint(0,0);
	  BkS	=	BkShape;
	  BkT	=	BkText;
	  FoT	=	FoText;
	  curseur	=	NULL;
	  depl	=	7;
	  Bck	=	NULL; // Bitmap de sauvegarde NULL au début
  }
  /////////////////////////////////////////////////////////////////////////////
  TMouse :: ~TMouse( )
  {
	  if (curseur) delete curseur;
	  if (Bck) delete Bck;
	  return;
  }
  /////////////////////////////////////////////////////////////////////////////
  CPoint TMouse :: SetMouse(CPoint	NewPt)
  {
	  Lpt	=	Spt;
	  Spt	=	NewPt;
	  return Lpt;
  }
  /////////////////////////////////////////////////////////////////////////////
  CPoint TMouse :: GetMouse( )
  {
	  return Spt;
  }
  /////////////////////////////////////////////////////////////////////////////
  CPoint TMouse :: GetLastPos( )
  {
	  return Lpt;
  }
  /////////////////////////////////////////////////////////////////////////////
  COLORREF TMouse :: SetBkS(COLORREF Bk)
  {
	  COLORREF	OldBk	=	BkS;
	  BkS		=	Bk;
	  return OldBk;
  }
  /////////////////////////////////////////////////////////////////////////////
  COLORREF TMouse :: GetBkS( )
  {
	  return BkS;
  }
  /////////////////////////////////////////////////////////////////////////////
  COLORREF TMouse :: SetBkT(COLORREF Bk)
  {
	  COLORREF	OldBk	=	BkT;
	  BkT		=	Bk;
	  return OldBk;
  }
  /////////////////////////////////////////////////////////////////////////////
  COLORREF TMouse :: GetBkT( )
  {
	  return BkT;
  }
  /////////////////////////////////////////////////////////////////////////////
  COLORREF TMouse :: SetFoT(COLORREF Fo)
  {
	  COLORREF	OldFo	=	FoT;
	  FoT		=	Fo;
	  return OldFo;
  }
  /////////////////////////////////////////////////////////////////////////////
  COLORREF TMouse :: GetFoT( )
  {
	  return FoT;
  }

  /////////////////////////////////////////////////////////////////////////////
  // Fonction d'affichage de la position de la souris sur la barre d'état
  // Ici seuelement la position de la souris
  /////////////////////////////////////////////////////////////////////////////
  short TMouse :: ReDraw( )
  {
	CString	cs;		// chaîne écrite dans la barre
	CString	fmouse;	// chaîne de format d'affichage de la partie souris
	CPoint	mikDoc;
	// Formattage de la chaîne Souris:
	fmouse	= "S(%d,%d)";

	cs.Format(fmouse,	mikDoc.x, mikDoc.y);
	// Récupération du pointeur d'application
	CSourisApp* appli	=	(CSourisApp*)AfxGetApp( );
	// Affichage dans la barre de status gràce au pointeur de FRAME
	((CMDIFrameWnd*)(appli-> m_pMainWnd))->SetMessageText(cs);
	return 0; // OK
  }  
  /////////////////////////////////////////////////////////////////////////////
  // Fonction d'affichage de la position de la souris sur la barre d'état
  // Ici, à la fois:
  // - La position de la souris
  // - l'origine du documdent
  // - la valeur du scrolling
  // - la taille du document
  /////////////////////////////////////////////////////////////////////////////
  short TMouse :: ReDraw(TDocCoo *pDoc)
  {
	CString	cs;		// chaîne écrite dans la barre
	CString	fmouse;	// chaîne de format d'affichage de la partie souris
	CString	forigD;	// chaîne de format d'affichage de la partie origine DOC
	CString	fscroD;	// chaîne de format d'affichagede la partie Scrolling Position
	CString	fsizeD;	// chaîne de format d'affichage de la partie taille DOC
	CPoint	mikDoc;
	CPoint	oriDoc;
	CPoint	scrDoc;
	CSize	sizDoc;
	
	// Formattage de la chaîne Souris:
	fmouse	= "S(%d,%d)    ";
	// Formattage de la chaîne Origine document:
	forigD	= "Ordoc(%d,%d)    ";
	// Formattage de la chaîne Origine Fenêtre document:
	fscroD	= "Scrdoc(%d,%d)    ";
	// Formattage de la chaîne Taille document:
	fsizeD	= "Szdoc(%d,%d)";

	mikDoc	=	GetMouse();
	oriDoc	=	pDoc->GetDocOrig();
	scrDoc	=	((CScrollView *)(GetView()))->GetScrollPosition();
	sizDoc	=	pDoc->GetDocSize();
	cs.Format(
		fmouse+forigD+fscroD+fsizeD,
		mikDoc.x, mikDoc.y,
		oriDoc.x, oriDoc.y,
		scrDoc.x, scrDoc.y,
		sizDoc.cx, sizDoc.cy
	);

	// Récupération du pointeur d'application
	CSourisApp* appli	=	(CSourisApp*)AfxGetApp( );
	// Affichage dans la barre de status gràce au pointeur de FRAME
	((CMDIFrameWnd*)(appli-> m_pMainWnd))->SetMessageText(cs);
	return 0; // OK
  }
  
  //////////////////////////////////////////////////////////////////////////////
// TRACE dans la BARRE d'ETAT
//////////////////////////////////////////////////////////////////////////////
short TMouse :: BarreOut(CString texte)
{
	// Récupération du pointeur d'application
	if (dbgtxt.GetLength()+texte.GetLength() < 120){
		dbgtxt = dbgtxt + texte;
	}else{
		dbgtxt = texte;
	}

	CSourisApp* appli	=	(CSourisApp*)AfxGetApp( );
	// Affichage dans la barre de status gràce au pointeur de FRAME
	((CMDIFrameWnd*)(appli-> m_pMainWnd))->SetMessageText(dbgtxt);
	return 0; // OK
}  

  /////////////////////////////////////////////////////////////////////////////
  // Fonction d'affichage de la position de la souris sous forme de pavé
  // qui suit le pointeur.
  /////////////////////////////////////////////////////////////////////////////
  short TMouse :: ReDraw(CDC	*pDC)
  {

	  if (prev_state != GET) return 0; // ok mais pas de REDRAW

	  prev_state	=	RED;

	  //BarreOut("MicRed(");
	  
	  COLORREF	last_front	=	pDC->SetTextColor(GetFoT());
	  COLORREF	last_back	=	pDC->SetBkColor(GetBkT());
	  // Formattage de la chaîne:
	  CString	cs;
	  cs.Format("xl=%d yl=%d", GetMouse().x, GetMouse().y);
	  // Calcul de la hauteur de la chaîne:
	  CSize	cz	=	pDC->GetTextExtent(cs);
	  // Calcul de la position en Y de la chaîne
	  long	posy	=	GetMouse().y + cz.cy /*+ depl*/;
	  
	  // Couleur de fond du pavé RoundRect de l'objet graphique
	  // TMouse:
	  CBrush	Brush(GetBkS());
	  CBrush	*OldBrush	=	pDC->SelectObject(&Brush);
	  CRect	Rgn	=	GetRgn(pDC);

	  //pDC->Rectangle(Rgn);
	  /*	return 0;
	  pDC->RoundRect(Rgn, CPoint((int)(cz.cy / 2),(int)(cz.cy / 2)));*/
	  // Affichage de la chaîne
	  pDC->TextOut(GetMouse().x /*+ depl+2*/, posy, cs);
	  // Restituer les valeurs précédente du CONTEXTE;
	  pDC->SetTextColor(last_front);
	  pDC->SetBkColor(last_back);
	  pDC->SelectObject(OldBrush);
	  //BarreOut(")");
	  return 0; // ok
  }
  ////////////////////////////////////////////////////////////////////////////
  // Sauvegarde de la zone graphique en dessous du dessin du curseur avant de
  // l'afficher. Ainsi, avant de réafficher la souris lorsque l'on déplace le
  // curseur, on réstitura l'image en dessous.
  ////////////////////////////////////////////////////////////////////////////
  BOOL TMouse :: Get(CDC	*pDC, TDocCoo* DocSysCo)
  {
	  if (!Bck){
		  // Rectangle à sauvegarder
		  CRect re	=	GetRgn(pDC);
		  // Libérer la bitmap précédent:
		  if (Bck) delete Bck;
		  // Créer le bitmap
		  Bck	=	new CBitmap();
		  memDC.CreateCompatibleDC(pDC);

//		  memDC.SetWindowOrg(DocSysCo->GetDocOrig());
//		  pDC->SetWindowOrg(DocSysCo->GetDocOrig());

		  //memDC.SetWindowOrg(pDC->GetWindowOrg( ));
		  //memDC.GetWindowOrg( );
		  int	l		=	abs(re.Width())+1+2;
		  int	h		=	abs(re.Height())+1+2;
		  int	dstx	=	0, dsty	=	0;
		  int	srcx	=	re.left, srcy	=	re.bottom /*re.top+1*/;

		  Bck->CreateCompatibleBitmap(pDC, l, h);
		  BITMAP	bmp;

//bmp.bmWidth, bmp.bmHeight
		  // Selectionner le Bitmap avant de copier
		  CBitmap* pOld = memDC.SelectObject(Bck);

Bck->GetObject(sizeof (BITMAP), &bmp);
		  
		  // Copier le bitmap de l'écran dans le contexte mémoire:
//		  memDC.BitBlt(dstx, dsty, l, h, pDC, srcx, srcy, SRCCOPY);
		  memDC.BitBlt(dstx, dsty, l, h, pDC, srcx, srcy, SRCCOPY);

		  Bck->GetObject(sizeof (BITMAP), &bmp);


		  memDC.SelectObject(pOld);
		  // Sauvegarder la zone rectangle précédente de la souris
		  rprec	=	re;
		  return TRUE;
	  }else{
		  return FALSE;
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  BOOL TMouse :: Put(CDC	*pDC)
  {
	  if (Bck){
		CBitmap* pOld = memDC.SelectObject(Bck);
		int	l		=	abs(rprec.Width())+1+2;
		int	h		=	abs(rprec.Height())+1+2;
		int	dstx	=	rprec.left-2;
		int	dsty	=	rprec.bottom+1;
		int	srcx	=0,	srcy	=	0;
		// Copier le bitmap du contexte mémoire sur l'écran:
		// INCROYABLE !! lorsque les Y croissent vers le bas, le Y du PUT doit être
		// la cordonnée du bas de la zone
//		pDC->BitBlt(dstx, dsty, l, h, &memDC, srcx, srcy, SRCCOPY);

BITMAP bmp;
Bck->GetObject(sizeof (BITMAP), &bmp);

		pDC->BitBlt(dstx, dsty, bmp.bmWidth, bmp.bmHeight, &memDC, srcx, srcy,
			SRCCOPY   /*PATINVERT SRCCOPY PATCOPY	SRCINVERT*/);

Bck->GetObject(sizeof (BITMAP), &bmp);

		memDC.SelectObject(pOld);
		//ReleaseDC(&memDC);
		memDC.DeleteDC();
		delete Bck;
		Bck = NULL;
	  }
	  return TRUE;
  }
  ////////////////////////////////////////////////////////////////////////////
  BOOL TMouse :: Get2(CDC*pDC, CWnd* cwnd)
  {
	  if ((!Bck)){ // ##&&(prev_state == PUT)){
		  // On ne fait le GET que si on ne l'a pas déjà fait
		  // Et il faut que l'on vienne d'effacer la zonne pour faire le get
		  //BarreOut("MicGet(");

		  CClientDC pwd(cwnd );
		  // Rectangle à sauvegarder
		  CRect re	=	GetRgn(pDC);
		  // Libérer la bitmap précédent:
		  if (Bck) delete Bck;
		  // Créer le bitmap
		  Bck	=	new CBitmap();
		  memDC.CreateCompatibleDC(&pwd);
		  pDC->LPtoDP(re);

		  int	l		=	abs(re.Width())+2;
		  int	h		=	abs(re.Height())+2;
		  int	dstx	=	0, dsty	=	0;
		  int	srcx	=	re.left, srcy	=	re.top;
		  Bck->CreateCompatibleBitmap(pDC, l, h);
		  // Selectionner le Bitmap avant de copier
		  CBitmap* pOld = memDC.SelectObject(Bck);
		  
		  BITMAP bmp;
		  Bck->GetObject(sizeof (BITMAP), &bmp);

		  // Copier le bitmap de l'écran dans le contexte mémoire:
		  memDC.BitBlt(dstx, dsty, l, h, &pwd, srcx, srcy, SRCCOPY);
		  memDC.SelectObject(pOld);
		  // Sauvegarder la zone rectangle précédente de la souris
		  rprec	=	re;
		  
		  //BarreOut(")");

		  prev_state	=	GET;
		  return TRUE;
	  }else{
		  return FALSE;
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  BOOL TMouse :: Put2(CWnd* cwnd)
  {
	  if ((Bck)){// ###&&(prev_state == RED)){
		  // On ne fait le PUT que si il y a une zone sauvée, mais aussi
		  // si on est déjà passé par l'affichage du pavé qui suit le Get.
		  // En effet on ne va pas annuler l'affichage du pavé qui n'aurait pas encore eu lieu
		  //BarreOut("MicPut(");
		  CBitmap* pOld = memDC.SelectObject(Bck);
		  int	l		=	abs(rprec.Width())+2;
		  int	h		=	abs(rprec.Height())+2;
		  int	dstx	=	rprec.left;
		  int	dsty	=	rprec.top;
		  int	srcx	=0,	srcy	=	0;
		  CClientDC pwd(cwnd );
		  pwd.BitBlt(dstx, dsty, l, h, &memDC, srcx,srcy, SRCCOPY);
		  
		  BITMAP bmp;
		  Bck->GetObject(sizeof (BITMAP), &bmp);

		  memDC.SelectObject(pOld);
		  //ReleaseDC(&memDC);
		  memDC.DeleteDC();
		  delete Bck;
		  Bck = NULL;
		  //BarreOut(")");

		  prev_state	=	PUT;

	  }
	  // Rem: on par du principe que si le pavé est affiché la zone du dessous est sauvegardé !!
	  return TRUE;
  }
  ////////////////////////////////////////////////////////////////////////////
  CRect	TMouse :: GetRgn(CDC	*pDC)
  {
  	// Formattage de la chaîne:
	CString	cs;
	cs.Format("xl=%d yl=%d", GetMouse().x, GetMouse().y);
	// Calcul de la hauteur de la chaîne:
	CSize	cz	=	pDC->GetTextExtent(cs);
	CRect Rgn(GetMouse().x, GetMouse().y + cz.cy, GetMouse().x + cz.cx, GetMouse().y);

	// Remarque: RoundRect ne dessine pas (n'inclus pas) les unités
	// en bas et à droite (right/bottom en MM_TEXT et right/top si
	// le mode a des Y croissants vers le haut)
	// DONC, il faut augmenter la Rgn de une unité à droite et de une
	// unité en bas (de plus qu'ailleurs) si l'on veut que toute la
	// region soit couverte
	// De plus, si on veut que l'arrondi du roundrect ne soit pas
	// coupé par le coin du rectangle du fond du texte, il faut
	// prendre suffisament de marge.
	// VOIR depl qui est assumé dans les autres fonctions!!
/*	Rgn.InflateRect(depl, depl, depl+1, depl+1);

	Rgn.left+=depl+2;	Rgn.right+=depl+2;
	Rgn.bottom+=depl; Rgn.top+=depl;*/
	return Rgn;
}

 
  
  ////////////////////////////////////////////////////////////////////////////
  // PROCEDURE DE TEST DE L'INVERSION DE MATRICE:							//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  void TestIV (void)
  {
	  TMatrice	Mi	=	TMatrice((long)2, (long)2);
	  TMatrice	M2	=	TMatrice((long)2, (long)3);
	  TMatrice	M3	=	TMatrice((long)3, (long)2);

	  // Initialisations:
	  M2.data[0][0]	=	1;
	  M2.data[0][1]	=	2;
	  M2.data[0][2]	=	3;

	  M2.data[1][0]	=	1;
	  M2.data[1][1]	=	-1;
	  M2.data[1][2]	=	4;

	  M3.data[0][0]	=	0;
	  M3.data[0][1]	=	1;

	  M3.data[1][0]	=	1;
	  M3.data[1][1]	=	0;

	  M3.data[2][0]	=	2;
	  M3.data[2][1]	=	1;

	  // Multiplication
//	  Mi = *(M2*M3);


	  // Essai de multiplication d'un vecteur ligne(1,3) par une matrice(3,2)
	  // pour voir si l'héritage permet de récupérer l'opérateur vecteur*matrice
	  // Ca compile, mais est-ce que ça marche ???
	  // Réponse:  OUI l'operateur fonctionne
	  TVect	v1(1.0, 2.0, 3.0);

//	  Mi = (v1*M3);

//	  Mi = M2 = M3;		// ok
//	  Mi = v1;			// ok mais pas de liberation de la mémoire !!!!!

	  // v1	=	Mi; CA NE MARCHE PAS DANS CE SENS Vecteur=Matrice
	  // ALors que Matrice=Vecteur Marche ???!!!
	  //*(v1.GetMat())	=	Mi;	// ET LA CA MARCHE !!!
	  //(TMatrice&)v1	=	Mi;		// ET LA CA MARCHE  AUSSI !!!

	  //v1 = Mi;	// Maintenant ca marche car on a mis en virtual l'operateur = aussi dans TVect

	  //Mi = v1*M3*M2; OK

	  //v1 = v1 + v1; OK

	  // Remarque: l'instruction suivante de même que les instructions de type
	  // M1 = Ma + Mb*Mc, avec les opérateur + et * renvoyant des reférences
	  // et non une matrice temporaire gérée par le programme, génère un WARNING:
	  //
	  // C:\MSDEV\Projects\newbase2\CLASSB.CPP(4609) : warning C4270:
	  //	nonstandard extension used:
	  //	'initializing': a non-const 'class TMatrice &' must be initialized
	  //	with an lvalue, not a function returning 'class TMatrice'
	  //
	  // D'après le livre: "BUILD ERRORS" section "Compilers Warnings", ce warning
	  // peut être évité si lopérateur = prend comme terme de droite un CONST TMatrice&
	  // et non un TMatrice&. En fait ce devrait être le cas pour toutes les fonctions
	  // où l'on ne doit pas modifier la variable.
	  //
	  // Pourtant, des variables temporaires sont bien créées et détruites automatiquement
	  // par le compilateur.
	  // Et cette instruction fonctionne parfaitement
	  M2	=	M2.OpePlus(M2).OpePlus(M2.OpePlus(M2));


	  TReel unreel(2);
	  // Le double est transformé en TReel=3.0, et pour cela, le constructeur
	  // TReel::TReel(double) est appelé par l'expression de CAST
	  // ALORS, une variable temporaire TReel est créée par le CAST.
	  // Dans un second temps celle ci est copiée dans la variable: unreel
	  // par l'opérateur =
	  // On CONSTATE que heureusement, la variable temporaire du CAST est bien
	  // libérée AUTOMATIQUEMENT par le COMPILATEUR.
	  unreel = (TReel)3.0;		// Demonstration du CAST double->TReel


	  
	  // Remarque: v1*(M3+3) càd la multiplication d'un vecteur par une
	  // matrice passe par l'heritage de l'opérateur * de TMatrice, car
	  // celui n'est pas défini dans TVect
	  Mi = v1*(M3+M3)*M2;



//	  unreel = M2[1][1];	  
	  // Test de l'acces indicé mat[i][j]
	  //unreel = M2[1][1]; MARCHE PAS !!!
	  // Ne marche pas car l'opérateur = de TReel est de la forme
	  // TReel :: TReel operator = (TReel& r) ou r est une reference et non
	  // une variable temporaire de type TContenu.
	  // Peut être cela marcherait il si l'operateur [] renvoyait un TReel&
	  // ou encore si l'operateur = prennait un cont TReel&


	  // De plus le compilateur refuse que l'on fasse un constructeur de copie de TReel
	  // ou le paramètre n'est pas une reference ex: TReel ::: TReel(TReel r)
	  // De plus on est obligé que l'operateur [] renvoie un TContenu et non un double
	  // par exemple, qui lui peut être transtypé en TReel
	  //

	  // Alors que l'instruction suivante elle marche
	  // La fonction appellée dans ce cas est:
	  // TVect TMatrice ::operator [] (const long i)
	  // puis TReel& TVect :: operator [] (const long i)
	  unreel	=	M2[1][1];	  // Renvoie un reel simple sans reference


	  // Pour l'instant on arrive pas à appeller la version:
	  //  TContenu& TMatrice :: operator [] ( const long i  ) const
	  // Pour une affectation effective
	  M2[1] = M2[0];


	  TContenu	*c1;
	  TReel	*r1	=	new TReel(5.5);
	  c1=r1;

	  TContenu	*c2;
	  TReel	*r2	=	new TReel(6.6);
	  c2 = r2;

	  *c1 = *c2;

	  unreel = *c1;
	  

	  delete c1;
	  delete c2;
	  

	  // Questions:
	  //
	  // Normalement, Mi, M2, M3 sont libérées
	  // Q'en est il de la variable référence temporaire  (M2*M3)& ?????
	  //
	  // Réponse: NON !! Il manque de la mémoire à l'issue du programme
	  // Il faut alors essayer avec un opérateur de multiplication
	  // qui ne renverrait pas une référence mais un pointeur ???




	  // Attention: pour la méthode Inverse suivante, on doit utiliser des
	  // pointeurs ou des références allouées sur le tas (opérateur new)
	  TMatrice&	Id	=	*new TMatrice(3);	// Matrice Identité
	  TMatrice&	Mr	=	*new TMatrice(3);	// Matrice pour contenir résultat

	  // Test: Inversion de la matrice identité(3,3) dans Mr
	  Id.Inverse(Mr);

	  TMatrice&	M	=	*new TMatrice(3);
	  // Modification de M
	  M.data[0][0]	=	1.0;
	  M.data[1][1]	=	9.0;
	  M.data[2][2]	=	3.0;

	  M.data[1][0]	=	M.data[0][1]	=	2.0;
	  M.data[2][0]	=	M.data[0][2]	=	6.0;
	  M.data[2][1]	=	M.data[1][2]	=	0.0;


	  TMatrice&	R	=	*new TMatrice(3);
	  // Modification de R
	  R.data[0][0]	=	2.0;
	  R.data[1][1]	=	1.0;
	  R.data[2][2]	=	3.0;

	  R.data[1][0]	=	R.data[0][1]	=	1.0;
	  R.data[2][0]	=	R.data[0][2]	=	2.0;
	  R.data[2][1]	=	R.data[1][2]	=	4.0;
	  

	  TMatrice	dis;
	  dis	=	M ^ R;
	  // Inverse M dans M->MatInv:
	  // attention, dans ce cas précis on doit absolument faire un delete(MatInv)
	  // avant de defaire le pointeur MatInv au cour d'un inversion suivante.
	  M.Inverse();

	  long t;
	  for (t=0; t < 1; t++){
		  // On inverse M dans Mr (inversible puisque symétrique)
		  M.Inverse(Mr);
		  // On regarde le resultat...

		  // On multiplie M par Mr dans Id
		  M.Multiply(Mr, Id);
		  // On teste si c'est bien l'Identite
		  if (Id.IsIdent()) break; // pas Identité sortie
	  }

	  // Puis on inverse Mr dans M pour voir si l'on obtient la matrice initiale
	  Mr.Inverse(M);
	  // Id est il identique a ce qu'iml était en (1) ???

	  delete &Id;
	  // Ici on ne doit effacer qu'un des 2 dernières matrices ayant participé à
	  // l'opération d'inversion car sinon ça plante !!!
	  // En effet le delete &M, détruit aussi &Mr
	  delete &M;
	  //delete &Mr;

	  return;

	  // Autres Tests: matrices non symétriques

	  // Test des systèmes de coordonnées:
	  // on crée une matrice de base B:
	  // et un de base B'
	  TMatrice *B = new TMatrice(2);
	  B->data[0][0] = B->data[0][1] = B->data[1][1] = 1.0;
	  B->data[1][0] = -1.0;

	  TMatrice *BP= new TMatrice(2);
	  BP->data[0][0] = BP->data[1][0] = BP->data[1][1] = 1.0;
	  BP->data[0][1] = -1.0;


	  TVect *OB = new TVect(2.0, 3.0);
	  TVect *OBP = new TVect(-5.0, 2.0);

	  TSysCoo SB(B, OB);
	  TSysCoo SBP(BP, OBP);

	  TVect Vto(0.0, 0.0);
	  TVect Vfrom1(1.0, 2.0);

	  SBP.FromCoor(Vto, Vfrom1, &SB);

	  // Normalement, le point (1.0, 2.0) doit donner en base BP
	  // (1.0, 5.0)	 OK.

	  TVect Vfrom(1.0, 1.0);
	  SBP.FromCoor(Vto, Vfrom, &SB);
	  // Normalement, le point (1.0, 1.0) doit donner en base BP
	  // (2.0, 5.0)	 OK.

  }

  ////////////////////////////////////////////////////////////////////////////
  TGraAttr :: TGraAttr(
	  short Polep, short ConEp, short TxtEp,
	  COLORREF cont, COLORREF fil, COLORREF poly, COLORREF txt)
  {
	  PolyEpais	=	Polep;
	  ContEpais	=	ConEp;
	  TextEpais	=	TxtEp;
	  Contours	=	cont;
	  PolyColor	=	poly;
	  Rempliss	=	fil;
	  Textes	=	txt;

  }


  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  // CLASSE Circle
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur d'anneau circulaire:
  // Un centre et 2 rayons.
  // Les deux rectangles seront deduits du reste.
  // pt1: centre de l'anneau
  // eray: rayon externe
  // iray: rayon interne
  // fill: VRAI si on doit remplir la forme, FAUX sinon
  // Ccoul: couleur de l'anneau (de remplissage)
  // Ecoul: couleur du contour de l'anneau
  ////////////////////////////////////////////////////////////////////////////
  TCircle :: TCircle(
	  TVect *pt1, int eray, int iray, short fill,
	  COLORREF Ccoul, COLORREF Ecoul, int ep)
  {
	  // Calculer les points caractéristiques:
	  // pour l'instant on ignore la coordonnee Z (=0)
	  // 1er point interne droit= centre + rayx
	  TVect	*p2	=	new TVect(*pt1);
	  p2->data[0][0]+=iray;
	  // 2nd point interne haut= centre + rayx
	  TVect	*p3	=	new TVect(*pt1);
	  p3->data[0][1]+=iray;
	  // 3nd point interne gauche= centre - rayx
	  TVect	*p4	=	new TVect(*pt1);
	  p4->data[0][0]-=iray;
	  // 4nd point interne bas= centre - rayx
	  TVect	*p5	=	new TVect(*pt1);
	  p5->data[0][1]-=iray;

	  // Pareil pour les point externes
	  TVect	*p6	=	new TVect(*pt1);
	  p6->data[0][0]+=eray;
	  // 2nd point interne haut= centre + rayx
	  TVect	*p7	=	new TVect(*pt1);
	  p7->data[0][1]+=eray;
	  // 3nd point interne gauche= centre - rayx
	  TVect	*p8	=	new TVect(*pt1);
	  p8->data[0][0]-=eray;
	  // 4nd point interne bas= centre - rayx
	  TVect	*p9	=	new TVect(*pt1);
	  p9->data[0][1]-=eray;

	  LstPoints->Append(pt1, p2, p3, p4, p5, p6, p7, p8, p9, NULL);
	  // Eventuellement, calculer des rectangles Boudings à stocker: A FAIRE:

	  // Mettre à jour le centre de GRAVITE:
	  CentreGrav();
	  // Sauvegarder les attributs:
	  ExtRay		=	eray;
	  IntRay		=	iray;
	  CColor		=	Ccoul;
	  EColor		=	Ecoul;
	  filled		=	fill;
	  Epaiss		=	ep;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur d'anneau elliptyque:
  // On aura deux rectangles, et le centre sera déduit  du reste.
  ////////////////////////////////////////////////////////////////////////////
  TCircle :: TCircle(short fill, COLORREF Ccoul, COLORREF Ecoul, int ep,  TVect* v1, ...)
  {
	  CColor		=	Ccoul;
	  EColor		=	Ecoul;
	  filled		=	fill;
	  Epaiss		=	ep;
	  va_list		Marker;
	  TVect*		vi	=	v1;
	  va_start (Marker, v1);
	  while (vi){
		  // La fonction TObjGraph::AddPoint effectue la
		  // mise à jour du centre de gravité
		  AddPoint(vi, NULL);
		  vi	=	va_arg(Marker, TVect*);
	  }
	  va_end   (Marker);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Default constructor:
  ////////////////////////////////////////////////////////////////////////////
  TCircle :: TCircle(short fill, COLORREF Ccoul, COLORREF Ecoul, int ep)
  {
	  CColor		=	Ccoul;
	  EColor		=	Ecoul;
	  filled		=	fill;
	  Epaiss		=	ep;
  }
  ////////////////////////////////////////////////////////////////////////////
  TCircle :: ~TCircle()
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin d'un Anneau Elliptique.
  ////////////////////////////////////////////////////////////////////////////
  short TCircle :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  TVect	*vtxi, Cam3D(3), Cam2D(2), Doc2D(2);
	  TList	*lst	=	(TList *)LstPoints;
	  CPoint	TbPt[9];
	  long	i;
	  CDC *pwd = pDC;
	  // Création du crayon pour le dessin des contours de l'anneau:
	  COLORREF cr = EColor;
	  CPen	Contour(PS_SOLID, Epaiss, cr);
	  CPen*	oldcrayon	=	pwd->SelectObject(&Contour);

	  long	npt	=	lst->Cardinal();
	  for (i = 0; i < npt; i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  // Passage en coordonnées caméra 3D des points du SCU
		  Rp->CamDoc->FromCoor(Cam3D, *vtxi);
		  // Projection en points 2D caméra
		  Rp->CamDoc->Project(Cam3D, Cam2D);
		  // Passage en coordonnées document:
		  Rp->FromCoor(Doc2D, Cam2D);
		  // Stockage du point sous forme d'entiers:
		  TbPt[i]	=	Rp->GetPoint(Doc2D);
	  }
	  // On trace l'anneau elliptique sous forme de 4 ARCS elliptiques
	  // pour chacune des 2 ellipses. C'est parceque la projection perspective
	  // de l'éllipse est défomée et n'est pas une ellipse "normale"
	  CRect	r1	=	CRect(TbPt[3].x, TbPt[2].y, TbPt[1].x, TbPt[4].y);
	  CRect r2;
	  if (npt > 5){ 
		  // Uniquement si on a bien un anneau et non un simple disque
		  r2	=	CRect(TbPt[7].x, TbPt[6].y, TbPt[5].x, TbPt[8].y);
	  }
	  // Si on a demandé de remplir la figure, on défini une brosse:
	  CBrush	*OldB		=	NULL;
	  CBrush	*Brsh		=	NULL;
	  if (filled){
		  Brsh		=	new CBrush(CColor);
		  OldB		=	pwd->SelectObject(Brsh);
		  // Rem: FLOODFILL ne marche pas bien donc on passe
		  // par des objets de la classe CRgn:
		  // Remarque: si on rempli la surface en passant par la différence des
		  // 2 régions elliptiques contenues dans les 2 rectangles, cela marche
		  // mais lorsque l'éllipse est en prespective, il n'y a pas coïncidence
		  // exacte (pour le même motif invoqué + haut).
		  // En fait il faudrait passer par 4 sous-régions par ellipse
		  CRgn	rgn1, rgn2;
		  BOOL bret1, bret2;
		  bret1 = rgn1.CreateEllipticRgn( r1.left, r1.top, r1.right, r1.bottom);
		  if (npt > 5){
			  bret2 = rgn2.CreateEllipticRgn( r2.left, r2.top, r2.right, r2.bottom);
			  
			  if (bret2 && bret1) rgn2.CombineRgn( &rgn2, &rgn1, RGN_DIFF);
			  if (bret2) pDC->FillRgn(&rgn2, Brsh);
			  rgn1.DeleteObject();
			  rgn2.DeleteObject();
		  }else{
			  // Uniquement une région simple
			  if (bret1) pDC->FillRgn(&rgn1, Brsh);
			  rgn1.DeleteObject();
		  }
	  }

	  // ARCS de l'éllipse INTERNE
	  pwd->Arc(&r1, TbPt[1], TbPt[2]);
	  pwd->Arc(&r1, TbPt[2], TbPt[3]);
	  pwd->Arc(&r1, TbPt[3], TbPt[4]);
	  pwd->Arc(&r1, TbPt[4], TbPt[1]);

	  if (npt > 5){
		  // ARCS de l'éllipse EXTERNE
		  pwd->Arc(r2, TbPt[5], TbPt[6]);
		  pwd->Arc(r2, TbPt[6], TbPt[7]);
		  pwd->Arc(r2, TbPt[7], TbPt[8]);
		  pwd->Arc(r2, TbPt[8], TbPt[5]);
	  }
	  // Effacement de la brosse et resélection de l'ancienne:
	  if (OldB){
		  Brsh->DeleteObject();
		  delete Brsh;
		  pwd->SelectObject(OldB);
	  }
	  return 0;
  }
/*  short TCircle :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  TVect	*vtxi, Cam3D(3), Cam2D(2), Doc2D(2);
	  TList	*lst	=	(TList *)LstPoints;
	  CPoint	TbPt[9];
	  long	i;
	  CDC *pwd = pDC;
	  // Création du crayon pour le dessin des contours de l'anneau:
	  COLORREF cr = EColor;
	  CPen	Contour(PS_SOLID, Epaiss, cr);
	  CPen*	oldcrayon	=	pwd->SelectObject(&Contour);

	  for (i = 0; i < lst->Cardinal(); i++){
		  vtxi	=	(TVect *)LstPoints->GotObj(i);
		  // Passage en coordonnées caméra 3D des points du SCU
		  Rp->CamDoc->FromCoor(Cam3D, *vtxi);
		  // Projection en points 2D caméra
		  Rp->CamDoc->Project(Cam3D, Cam2D);
		  // Passage en coordonnées document:
		  Rp->FromCoor(Doc2D, Cam2D);
		  // Stockage du point sous forme d'entiers:
		  TbPt[i]	=	Rp->GetPoint(Doc2D);
	  }
	  // On trace l'anneau elliptique sous forme de 4 ARCS elliptiques
	  // pour chacune des 2 ellipses. C'est parceque la projection perspective
	  // de l'éllipse est défomée et n'est pas une ellipse "normale"
	  CRect	r1	=	CRect(TbPt[3].x, TbPt[2].y, TbPt[1].x, TbPt[4].y);
	  CRect r2	=	CRect(TbPt[7].x, TbPt[6].y, TbPt[5].x, TbPt[8].y);


	  CRgn rgn1;
	  pwd->BeginPath( );
	  pwd->MoveTo(TbPt[1]);
	  // ARCS de l'éllipse INTERNE
	  pwd->ArcTo(r1, TbPt[1], TbPt[2]);
	  pwd->EndPath( );
	  rgn1.CreateFromPath(pwd);
	  pwd->Arc(r1, TbPt[2], TbPt[3]);
	  pwd->Arc(r1, TbPt[3], TbPt[4]);
	  pwd->Arc(r1, TbPt[4], TbPt[1]);


	  CRgn rgn2;
	  // ARCS de l'éllipse EXTERNE
	  pwd->BeginPath( );
	  pwd->Arc(r2, TbPt[5], TbPt[6]);
	  pwd->Arc(r2, TbPt[6], TbPt[7]);
	  pwd->Arc(r2, TbPt[7], TbPt[8]);
	  pwd->Arc(r2, TbPt[8], TbPt[5]);
	  pwd->EndPath( );
	  pwd->EndPath( );
	  pwd->WidenPath();
	  rgn2.CreateFromPath(pwd);
	  
	  // Si on a demandé de remplir la figure, on défini une brosse:
	  CBrush	*OldB		=	NULL;
	  CBrush	*Brsh		=	NULL;
	  if (filled){
		  Brsh		=	new CBrush(CColor);
		  OldB		=	pwd->SelectObject(Brsh);
		  // Rem: FLOODFILL ne marche pas bien donc on passe
		  // par des objets de la classe CRgn:
		  // Remarque: si on rempli la surface en passant par la différence des
		  // 2 régions elliptiques contenues dans les 2 rectangles, cela marche
		  // mais lorsque l'éllipse est en prespective, il n'y a pas coïncidence
		  // exacte (pour le même motif invoqué + haut).
		  // En fait il faudrait passer par 4 sous-régions par ellipse
		  rgn2.CombineRgn( &rgn2, &rgn1, RGN_DIFF);
		  pDC->FillRgn(&rgn2, Brsh);
	  }
	  rgn1.DeleteObject();
	  rgn2.DeleteObject();
	  // Effacement de la brosse et resélection de l'ancienne:
	  if (OldB){
		  Brsh->DeleteObject();
		  delete Brsh;
		  pwd->SelectObject(OldB);
	  }
	  return 0;
  }**/




//////////////////////////////////////////////////////////////////////////
// SCUTI_INTER_LSPT_INDICE                                              //
// renvoie l'indice du vertex sur lequel l'intersection entre le segment//
// pt1 pt2 et la polyligne lspt a lieu. l'intersection doit a la fois   //
// appartenir au segment pt1 pt2 et au segment ptim1 pti                //
// on retourne ipos et on sait alors qu'il y a une intersection sur le  //
// segment ipos,ipos+1                                                  //
// La polyligne lspt est consideree comme fermee, ce qui signifie que si//
// le ipos retourne est= au dernier numero de vertex, l'intersection a  //
// lieu entre le dernier et le premier vertex                           //
// REMARQUE on renvoie l'indice du segment dont l'intersection est la + //
// proche de pt1 dans le cas ou plusieurs intersection avec la polyligne//
// existent sur le segment pt1 pt2                                      //
// exti en entree est le cadre entourant la polyligne (optimisation)    //
// Sortie: 0 si pas d'inter different sinon                             //
//                                                                      //
//////////////////////////////////////////////////////////////////////////
int InterLstPtIndice(
	 TVect&		pt1,
	 TVect&		pt2,
	 TPolyLine&	pol,
	 long&		ipos,
	 TVect&		ptinter )
{
  TVect		*pti,	*ptim1,	ptx;
  TVect		i1, i2;

  unsigned	long	retour = 0;
  double	a1, a2;
  double	&al1 = a1,	&al2 = a2;
  double	di,	dimin;
  int		condi = 0,
			stop  = 0;
  int		ret   = 0,
			first = 1;
  long		i     = 0;

  // Teste si l'intersection est possible:
  if (!pol.PointInExtnd(pt1, pt2)){
	  return 0;	// Intersection impossible
  }else{
	  // Parcourir la polyligne (Container de points)
	  TAtom	*A	=	(TAtom *)pol.LstPoints->fils;
	  ptim1 =	((TVect *)A->fils);
	  A = A->os;
	  while (A){
		  pti = ((TVect *)A->fils);

		  retour = InterSeg(pt1, pt2, *ptim1, *pti, al1, al2, i1, i2);
		  // l'intersection doit etre sur pt1->pt2
		  // et sur pti->ptim1
		  // il existe bien une intersection unique sur les segments
		  if ((retour & (INTER_A | ONSEG_B | ONSEG_A)) == (INTER_A | ONSEG_B | ONSEG_A)){
			  // équivaut à:
			  //if ((retour & INTER_A) && (retour & ONSEG_A) && (retour & ONSEG_B))
			  // On doit avoir les 3 flags mis à VRAI
			  // l'intersection est bien sur les 2 segments
			  // distance² de l'inter a pt1:
			  di = i1 ^ pt1;
			  if (first){
				  first		=	0;
				  ret		=	1;
				  dimin		=	di;
				  ipos		=	i;
				  ptinter	=	i1;
			  }else{
				  if (di < dimin){
					  dimin		=	di;
					  ipos		=	i;
					  ptinter	=	i1;
				  }
			  }
		  }else{
			  // La typologie ne débouche pas sur une intersection réelle:
			  // il n'y a donc pas lieu de mettre à jour la distince minimum
			  // l'intersection su elle existe étant virtuelle et ne comptant
			  // donc pas dans le présent algorithme:
		  }
		  i++;
		  ptim1 = pti;
		  if (pol.IsClosed){
			  if (!A->os){
				  // Si la polyligne est fermee et qu'on vient
				  // d'examiner le dernier segment, on examine le
				  // segment allant du dernier point au 1er point
				  A = (TAtom *)pol.LstPoints->fils;
				  // on arme l'indicateur d'arret pour sortir au
				  // tour d'apres:
				  stop = 1;
			  }else{
				  if (stop){
					  A = NULL;
				  }else{
					  A = A->os;
				  }
			  }
		  }else{
			  A = A->os;
		  }
	  }
  }
  return ret;	// différent de zéro si on a trouvé
}
