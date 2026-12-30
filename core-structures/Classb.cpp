#include <vector>
#include <map>
#include <algorithm>
#include "stdafx.h"

#ifndef CLASSB
	#include "classb.h"
#endif
#define CLASSB

#ifndef IGRAPH
	#include "igraph.h"
#endif
#define IGRAPH

#ifndef CMATHS
	#include	"cmaths.h"
#endif
#define	CMATHS


#ifndef APPLIRDBMS
	#include "applirdbms.h"
#endif
#define APPLIRDBMS



#include "malloc.h"
#include "math.h"
#include <stdarg.h>		// pour la gestion des paramêtres multiples


  ////////////////////////////////////////////////////////////////////////////
  /// ----------------------FONCTIONS DE LA CLASSE TOBJ -------------------///
  ////////////////////////////////////////////////////////////////////////////
  TObj :: TObj ( )
  {
	  return;
  }                   
  ////////////////////////////////////////////////////////////////////////////
  TObj :: ~TObj ( )
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  short TContenu :: Write(TFichier *f)
  {
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TContenu :: Read(TFichier *f)
  {
	  CString	ClassName	=	ReadClassName(f);
	  if (ClassName == "TList"){
			return TList::Read(f);
	  }else
	  if (ClassName == "TReel"){
			return TReel::Read(f);
	  }else{
		  ;
	  }
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  CString TContenu :: GetClassName()
  {
	  return "TContenu";
  }
  ////////////////////////////////////////////////////////////////////////////
  CString TContenu :: ReadClassName(TFichier *f)
  {
	  char tampon[500];
	  return CString(fscanf(f->hFichier, "%s\n", tampon));
  }
  ////////////////////////////////////////////////////////////////////////////
  CString TList :: GetClassName()
  {
	  return "TList";
  }
  ////////////////////////////////////////////////////////////////////////////
  CString TReel :: GetClassName()
  {
	  return "TReel";
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: Write(TFichier *f)
  {
	  fprintf(f->hFichier, "%s\n%6.4lf\n", "TReel", data);
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TReel :: Read(TFichier *f)
  {
	  double	r;
	  fscanf(f->hFichier, "%6.4lf\n", &r);
	  return(new TReel(r));
  }
  ////////////////////////////////////////////////////////////////////////////
  short TList :: Write(TFichier *f)
  {
	  long	i, n = Cardinal();
	  fprintf(f->hFichier, "%s\n%0.6ld\n", "TList", n);

	  for (i = 0; i < n; i++){
		  (*this)[i].Write(f);
	  }
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TList :: Read(TFichier *f)
  {
	  long	i, n;
	  fscanf(f->hFichier, "%0.6ld\n", &n);
	  TList	*newl	=	new TList();
	  for (i = 0; i < n; i++){
		  newl->Append(new TAtom(TContenu::Read(f)));
	  }
	  return newl;
  }


  ////////////////////////////////////////////////////////////////////////////
  /// ---------------------FONCTIONS DE LA CLASSE TCONTENANT --------------///
  ////////////////////////////////////////////////////////////////////////////
  TContenant :: TContenant ( )
  {
	  fils	=	NULL;
  }                   
  ////////////////////////////////////////////////////////////////////////////
  TContenant :: ~TContenant ( )
  {
	  if (fils){
		// Rem: à ce niveau on a plus le droit d'appeller
		// fils->PlusFilsDe(this) car cette fonction appelle la fonction
		// PlusFilsDe(ATOM) sur this qui n'est dejà plus un TRecip mais plus
		// qu'un contenant et n'a donc plus accès aux fonctions
		// virtuelles de TRecip (car on essaye d'effacer l'elt de liste des
		// peres)
		//if (!fils->PlusFilsDe(this)){
		if (fils->Orphelin()){
			  delete fils;
		}
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  void	TContenant :: SetFils( TContenu *contenu)
  {
	  fils	=	contenu;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// -------------------FONCTIONS DE LA CLASSE TCONTENU ------------------///
  ////////////////////////////////////////////////////////////////////////////
  TContenu :: TContenu ( )
  {
	  pere	=	NULL;
  }                   
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TContenu*		/* ùùù *//*TContenant*/ TContenant::GetFils( )		// INLINE
  {
	  return fils;
  }
  /*TContenu*	TContenu::GetFils( )
  {
	  return NULL;
  }*/
  ////////////////////////////////////////////////////////////////////////////
  // Renvoie TRUE, si le TContenu this ne possède aucune référence à un qq
  // TContenant et FALSE dans le cas contraire.
  // Cette fonction est developpée pour "l'élégance" du code car au leu de
  // faire un:
  //	if (contenu->nbpere() == 0) ...cela permet de faire:
  //	if (Orphelin()) ...
  ////////////////////////////////////////////////////////////////////////////
  BOOL	TContenu :: Orphelin( void )
  {
	  TCtn*	peres	=	(TCtn	*)GetPere( );
	  if (peres){
		  return (peres->Cardinal() == 0);	// FALSE
	  }else{
		  return TRUE;	// Orphelin = VRAI
	  }
  }	  
  ////////////////////////////////////////////////////////////////////////////
  // Rajoute à la liste des reférences le père p. Le père p est virtuellement
  // une cellule (un TRecip dérivé).
  ////////////////////////////////////////////////////////////////////////////
  void	TContenu :: AddPere( TContenant *p)
  {
	  TList	*peres;
	  // A verifier:
	  // Normalement, lorsque l'on a NbPere()==0, on a forcement
	  // contenu->pere=NULL, car lorsque l'on crée la première référecne au
	  // TContenu, pere est NULL. Et lorsque l'on a plus de références pour
	  // un objet donné, l'objet est détruit automatiquement par la destruction
	  // de la dernière cellule qui possède ce contenu.
	  // Verifier tout de même que l'on ne peut pas être dans un cas ou un
	  // TContenu existe et n'a pas de pères mais possède quand même un TCtn
	  // père mais à zéro éléments !!!
	  if (Orphelin()){
		  peres	=	new TList();
	  }else{
		  peres	=	(TList *)GetPere( );
	  }
	  // à la limite, on pourrait vérifier avant d'enregistrer le père,
	  // qu'il n'est pas déjà père de this. (à voir mais à priori inutile)
	  // car on ne peut gérer qu'un TRecip->dual à la fois
	  // D'ailleurs, si p->dual n'est pas NULL à l'entrée dans cette fonction,
	  // c'est une erreur, car cela voudrait dire que l'on essaie d'ajouter
	  // un père à un contenu, lequel père a déja un contenu, sans avoir au
	  // préalable déréférencé l'ancien contenu dela cellule. Si on veut
	  // privilégier un temps soit peu les performances, il faut laisser au
	  // programmeur une certaine responsabilité

	  // Rem: l'instruction suivante ne fonctionne PAS:
	  // elle appelle TList::Append(nb) au lieu de TList::Append(TAtom *)
	  // alors que appellée à l'interieur d'une fonction de TList
	  // ce qui est le cas par exemple pour TList::Append(), cela fonctionne
	  // POURQUOI ?????
	  //pere->Append(new TAtom(p));
	  TContenant	*a	=	peres->Append( );
	  a->SetFils((TRecip *)p);
	  // la cellule contenant obj pointe aussi sur sa representation dans
	  // le container des peres d'obj:
	  ((TRecip *)p)->dual	=	(TRecip *)a;
	  pere	=	peres;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  void	TContenu :: SetPere( TContenant *p)		// INLINE
  {
	  pere	=	p;
  }

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
// CLASSE XPOINT
// Constructeur de copie pour la classe XPoint
// Cette CLASSE Remplace complètement l'ancienne classe TPoint et est
// bien mieux gràce à l'héritage multiple de CPoint et de TContenu.
// Cela permet d'avoir des XPoints Utilisables dans toutes les fonctions
// graphiques MFC tout en étant stockables dans nos containers.
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
TContenu& XPoint :: operator = ( const TContenu& src )
{
	XPoint	*psrc	=	(XPoint *)(&src);
	x	=	psrc->x;
	y	=	psrc->y;
	return (*this);
}
////////////////////////////////////////////////////////////////////////////
XPoint& XPoint :: operator = (const XPoint& src)
{
	x	=	src.x;
	y	=	src.y;
	return (*this);
}
////////////////////////////////////////////////////////////////////////////
XPoint& XPoint :: operator = (const CPoint& src)
{
	x	=	src.x;
	y	=	src.y;
	return (*this);
}
////////////////////////////////////////////////////////////////////////////
XPoint& XPoint :: operator = (const TVect& src)
{
	x	=	(long)src.data[0][0];
	y	=	(long)src.data[0][1];
	return (*this);
}


//////////////////////////////////////////////////////////////////////////////
// Opérateur de comparaison de supériorité entre 2 XPoint.					//
// La classe XPoint dérive de la classe CPoint MFC qui stocke un couple de	//
// coordonnées de type 'long'.												//
// Retourne VRAI si les 2 coordonnées (à la fois X et Y) du point 'this'	//
// sont strictement supérieures à celles du point 'src'.					//
// Cela signifie en fait que 'this' est en haut à droite de 'src' dans le	//
// plan CARTESIEN.															//
//////////////////////////////////////////////////////////////////////////////
short XPoint :: operator > ( XPoint& src )
{
	if ((x < src.x) && (y < src.y)) return 1;else return 0;
}
//////////////////////////////////////////////////////////////////////////////
// Opérateur de comparaison d'infériorité entre 2 XPoint.					//
// La classe XPoint dérive de la classe CPoint MFC qui stocke un couple de	//
// coordonnées de type 'long'.												//
// Retourne VRAI si les 2 coordonnées (à la fois X et Y) du point 'this'	//
// sont strictement inférieures à celles du point 'src'.					//
// Cela signifie en fait que 'this' est en bas à gauche de 'src' dans le	//
// plan CARTESIEN.															//
//////////////////////////////////////////////////////////////////////////////
short XPoint :: operator < ( XPoint& src )
{
	if ((x < src.x) && (y < src.y)) return 1;else return 0;
}
//////////////////////////////////////////////////////////////////////////////
// Opérateur de comparaison d'égalité entre 2 XPoint.						//
// La classe XPoint dérive de la classe CPoint MFC qui stocke un couple de	//
// coordonnées de type 'long'.												//
// Retourne VRAI si les 2 couples de coordonnées sont égaux 2 à 2 et		//
// exactement égaux.														//
//////////////////////////////////////////////////////////////////////////////
short XPoint :: operator == ( XPoint& src )
{
	return (CPoint)(*this) == (CPoint)(src);
}
//////////////////////////////////////////////////////////////////////////////
// Opérateur de comparaison de différence entre 2 XPoint.					//
// La classe XPoint dérive de la classe CPoint MFC qui stocke un couple de	//
// coordonnées de type 'long'.												//
// Retourne VRAI si les 2 couples de coordonnées présentent au moins une	//
// différence que ce soit les X ou bien les Y.								//
//////////////////////////////////////////////////////////////////////////////
short XPoint :: operator != ( XPoint& src )
{
	return (CPoint)(*this) != (CPoint)(src);
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur d'un XPoint à l'aide d'un CPoint MFC.						//
//////////////////////////////////////////////////////////////////////////////
XPoint :: XPoint (CPoint& pt)  : CPoint(pt)
{
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur d'un XPoint à l'aide d'un autre XPoint.						//
//////////////////////////////////////////////////////////////////////////////
XPoint :: XPoint ( XPoint& pt )
{
	x	=	pt.x;
	y	=	pt.y;
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur d'un XPoint à l'aide d'un TVect.							//
// Remarque: les coordonnées rééelles sont Castées en 'long'. De plus, on	//
// verifie pas que le TVect possède le bon nombre de dimensions.			//
// C'est donc au programmeur de faire attention à ce qu'il fait.			//
//////////////////////////////////////////////////////////////////////////////
XPoint :: XPoint ( TVect& pt )
{
	x	=	(long)pt.data[0][0];
	y	=	(long)pt.data[0][1];
	return;
}
//////////////////////////////////////////////////////////////////////////////
// !!!! maintenant que TString et XPoint ne dérivent plus de TContenu MAIS	//
// de TContSerial (pourtant dérivé en public de TContenu), les opérations	//
// de type TString ts; ts = TString("hello"); ne fonctionnaient plus car le	//
// compilateur ne comprend pas qu'il faut utiliser:							//
// TContenu& TString:: operator = (const TContenu& src) ou bien				//
// TContenu& XPoint:: operator = (const TContenu& src).						//
//////////////////////////////////////////////////////////////////////////////
TContSerial&	TContSerial :: operator =	(const TContSerial& src)
{
	TContenu&	refc	=	*this;
	refc	=	(TContenu&)src;
	return *this;
}

  ////////////////////////////////////////////////////////////////////////////
  // Le container this (liste des pères de l'ancien contenu) affecte à toutes
  // les cellules "filles" des cellules "duales" ( les peres de l'ancien
  // objet), l'objet c. Pour chaque cellule "duale",
  // duale->cellules->fils = nouvel objet (objet c).
  // Cette fonction sert lorsque un objet contenu est détruit (delete) pour être
  // remplacé par un autre (ex: dans GetCopy()), tout en gardant toutes les
  // références existantes à l'ancien objet (c'est en fait un remplacement).
  //
  // En fait, le container transmet ses références à un nouvel objet. Bien sûr,
  // cette fonction n'a de sens que pour un container de pères.
  ////////////////////////////////////////////////////////////////////////////
  void	TCtn :: TransMet( TContenu *c)
  {

	  TRecip*		r;
	  TContenant	*p;
	  long	i;
	  for (i = 0; i < Cardinal( ); i++){
		    // r est la cellule "duale"
			r		=	(TRecip *)GotAt(i);
			// p est la cellule possédant réellement l'ancien objet
			p		=	(TRecip *)r->GetFils( );
			// Comme p est un TRecip dérivé, et comme on va faire un SetFils()
			// l'ancien fils (qui est en train d'être remplacé par c) ne doit
			// pas être éffacé par TRecip::SetFils() car il l'est déja.
			// De plus, comme p est virtuellement un TRecip*, il ne faut pas
			// appeler p->SetFils(NULL) mais faire p->fils=NULL (important)


			//##p->fils	=	NULL;


			// Cette fois-ci la fonction TRecip::SetFils() est appelée et
			// comme fils = NULL, il n'y aura pas tetatiuve de destruction de
			// l'ancien objet. Sinon il aurait fallu faire:
			// ((TContenant *)p)->SetFils(NULL) pour forcer l'appel à la
			// version TContenant::SetFils()
			// La troisième solution consite à remplacer les 2 instructions
			// par p->fils = c; ce qui est plus concis. Or comme on appelle
			// de toute manière une allocation (p->fils = NULL) sans passer
			// par l'encapsulation d'une fonction membre, autant privilégier
			// l'efficacité.
			// Du coup, les 2 instructions entre commentaires et marquées ##
			// ont étées désactivées et remplacées par l'instruction marquée??


			//##p->SetFils(c);
			p->fils	=	c;	// ??
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Cette Fonction n'est pour l'instant jamais appelée et est juste le pendant
  // virtuel de TCtn::Transmet. On verra ultérieurement si il est nécessaire
  // ou non de la garder.
  ////////////////////////////////////////////////////////////////////////////
  void	TRecip :: TransMet( TContenu *c)
  {
		SetFils(c);
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TContenu :: GetPere( )		// INLINE
  {
	  return pere;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Recherche si OldPere est bien père de this et si oui, l'enlève de la
  // liste. Renvoie le nombre de reférences restantes.
  //
  // Cette fonction est utilisée pour spécifier qu'un contenu n'est plus le
  // fils d'un TRecip. C'est donc dans un contexte où l'on ne connait pas
  // à priori la cellule mère du contenu.
  // Et cette fonction est couteuse en temps (ordre=(n)) car on doit passer
  // par HasPere( ) qui recherche la cellule dans la liste des peres.
  ////////////////////////////////////////////////////////////////////////////
  long TContenu :: PlusFilsDe(TRecip *OldPere)
  {
	  if (OldPere->EstPereDe(this)){
		  // OldPere est bien père du contenu
		  // Recupérer la cellule "duale"
		  TRecip	*dual	=	OldPere->dual;

		  // ne pas tenter d'efacer l'objet qui est juste une référence
		  // à la cellule d'un autre TCtn, car delete dual peut essayer
		  // éventuellement d'effacer le contenu (qui ici est un autre
		  // TRecip*).
		  // On préférera utiliser dual->fils = NULL que dual->SetFils(NULL)
		  // car cette dernière fonction s'avère + complexe (mais on peut
		  // toujours essayer)
		  // @@dual->SetFils(NULL);
		  if (dual) {
			  dual->fils	=	NULL;
			  delete(dual);
		  }
	  }
	  return NbPere();		// Renvoyer la nouvelle taille=nb de reférences restantes
  }
  ////////////////////////////////////////////////////////////////////////////
  // Autre version de PlusFilsDe(): si on a affaire à une cellule, il faut
  // juste remettre pere à NULL
  //
  // A VOIR NORMALEMENT JAMAIS APPELE car à quoi peut bien servir cette
  // fonction. En effet, si la liste possède des cellules, on ne va pas
  // brutalement remettre à NULL la tête de liste sans avoir effacé les
  // éléments.
  //
  // Par contre, elle avait son utilité lorsque @@ était active, car comme la
  // présente fonction renvoie toujours vrai et qu'elle est appelée par
  // dual->SetFils(NULL), cela évitait la tentative de destruction de la
  // cellule pointée par dual.
  //
  ////////////////////////////////////////////////////////////////////////////
  long TRecip :: PlusFilsDe(TCtn *OldPere)
  {
	  // REM: à la limite mettre un test if (oldpere==pere)... avant de mettre  à NULL
	  if (GetPere() == OldPere) SetPere(NULL);
	  // On renvoie 1 dans le cas des cellules pour faire croire qu'il reste des
	  // peres et que l'appelent n'essaye pas d'effacer la reférence à la cellule
	  return 1;
  }
  
  
  ////////////////////////////////////////////////////////////////////////////
  TRecip :: ~TRecip ( )
  {
	  // Important: avant d'appeler TContenu::~ dont heritent les cellules
	  // (TAtom & TCase) et contrairement aux autres contenus "purs" qui sont
	  // l'unique contenu du contenant,
	  // on doit remettre pere à NULL, afin que TContenu::~ ne fasse pas
	  // pere->SetFils(NULL) ce qui aurait pour effet désastreux de supprimer
	  // la référence à la cellule de base du container, alors qu'il reste
	  // d'autres cellules dans celui-ci !!!
	  SetPere(NULL);

	  // Si la cellule possède un objet, la prévenir que celle-ci va être détruite
	  //if (GetFils()) GetFils()->PlusFilsDe(this);  //!!!!!
	  if (fils) fils->PlusFilsDe(this);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Enlève la référence au fils dans l'objet père:
  // N'est pas appelé à l'heure actuelle mais peut servir en temps constant.
  // Le test if (fils == oldfils) n'est pas vraiment utile car si on appelle
  // la présente fonction, on peut s'assurer qu'oldfils est bien le fils de
  // this.
  // Rem: Comme si oldfils est délété, il est remis à null, on ne risque oas
  // de l'effacer 2 fois même si on repasse à la fin par TContenant::delete
  //
  // Quel est l'avantage de posséder une fonction PlusPereDe alors que l'on a
  // aussi une fonction PlusFilDe ?
  // La réponse est contextuelle: Si l'on part à priori du TRecip auqel on
  // veut désallouer son objet pointé, on passera plutôt par ici, sinon on
  // passera plutôt par PlusFilsDe
  //
  ////////////////////////////////////////////////////////////////////////////
  long TRecip :: PlusPereDe(TContenu *OldFils)
  {
	  long	ret;
	  if (fils == OldFils){
		  ret	=	1;
		  // Regarder si fils n'a plus qu'une reférence
		  if (!OldFils->PlusFilsDe(this)){
			  // Il ne reste plus de reférences à l'objet OldFils
			  ret	=	0;
			  delete OldFils;
		  }
	  }else{
		  // Erreur: normalement lorsque l'on appelle cette fonction
		  // On est sûr que OldFils est fils this
	  }
	  fils = NULL;
	  return ret;
  }

  ////////////////////////////////////////////////////////////////////////////
  // renvoie la cellule de la liste des péres qui contient la reférence au
  // père searchP ou NULL si searchP n'est pas père de this
  // On passe en paramêtre un TContenu *, mais en fait c'est réellement une
  // Cellule (TRecip dérivé) ou un container (a vérifier). Mais en tout cas
  // on a le droit de passer un TContenu puisque les cellules sont aussi des
  // contenus. Mais comme au niveau du container les éléments sont avant tout
  // considérés comme contenus, on passe un contenu à la fonction GetWhere de
  // TCtn
  //
  // Rem: Mainrenant que l'on maintient la cellule: "duale", cette fonction ne
  // devrait plus être appellée. AVANT, en effet, elle était appelée par
  // TContenu::PlusFilsDe( ) qui maintenant se sert de dual qui fournit un 
  // accès direct (ordre (n))
  //
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TContenu :: HasPere( TContenant	*searchP)
  {
	  if (GetPere()){
		  // Atome de TCtn pere dont l'obj = SearchP ou NULL
		  TCtn	*ctn	=	(TCtn *)GetPere( );
		  TRecip	*r	=	(TRecip *)ctn->GetCelWhere((TRecip	*)searchP);
		  if (r) return r;
	  }
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Cette fonction renvoie vrai si le contenant(container) passé en paramètre 
  // possède une référence au contenu this.
  // Elle ressemble à la fonction précédente mais est plus utile.
  // Par exemple lorsque l'on veut savoir si un objet contenu connu est aussi
  // référencé par une autre liste dans laquelle il y a énormément d'éléments.
  // plutôt que de scanner toute la liste, on recherche dans la liste des pères
  // de l'objet qui elle a toute chance d'être plus petite, si une des cellules
  // a une cellule duale dont le père est le container en question.
  // Retourne l'addresse de la cellule dans la le container testé si l'objet y figure
  // et null sinon
  ////////////////////////////////////////////////////////////////////////////
  TRecip* TContenu :: EstFilsDe( TCtn	*SearchObj)
  {
	  // Si SearchObj est null ou encore si il ne possède aucun élément
	  // il ne peut pas être le père de this et c'est dans ce cas
	  // inutile d'examiner les pères de this qui peuvent être nombreux.
	  if ( (GetPere()) && (SearchObj) && (SearchObj->Cardinal() > 0) ){
		  // Atome de TCtn pere dont l'obj = SearchP ou NULL
		  TCtn	*ctn	=	(TCtn *)GetPere( );
		  TContenant	*r;
		  long	i;
		  long	np	=	ctn->Cardinal( );

		  for (i=0; i < np; i++){
			  r = ctn->GotAt(i);
			  if (r->GetFils()->GetPere() == SearchObj){
				  return((TRecip *)r->GetFils());
			  }
		  }
	  }
	  return NULL;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Recher si le Node dont la liste d'arcs sortant est Arout possède bien	//
  // le Node this. Si c'est le cas cela siognifie que ce Node est bien		//
  // l'origne d'un Arc allant vers this (père de this au sens Graphe)		//
  ////////////////////////////////////////////////////////////////////////////
  TRecip* TGraphNode :: EstFilsDe( TCtn	*Arout)
  {
	  // Parcours des arcs sortant du Node dont on veut savoir
	  // pour voir si il est père de this
	  long			i, n;
	  TGraphNode	*ndi;
	  TGraphArc		*ari;
	  TRecip		*ri;

	  n	=	Arout->Cardinal();
	  for (i = 0; i < n; i++){
		  ri	=	(TRecip *)Arout->GotAt(i);
		  // ari		=	(TGraphArc *)Arout->GotObj(i);
		  ari	=		(TGraphArc *)ri->fils;
		  ndi		=	ari->ToNode;
		  if (ndi == this){
			// this est bien fils du Node correspondant à Arout
			// retourner le contenant
			  return ri;
		  }
	  }
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Renvoie le nombre de références à l'objet this càd le nombre de pères ou
  // 0. Pour une cellule renverra toujours 0.
  ////////////////////////////////////////////////////////////////////////////
  long TContenu :: NbPere( )
  {
	  // Rem; pour une cellule Cardinal retournera 0
	  if (!pere){
		  return 0;
	  }else {
		  return pere->Cardinal();
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Pour qu'un objet contenu n'ait q'un contenant,
  //
  // - Il faut qu'il soit bien fils du contenant en question. Cela signifie
  //	qu'il faut que le contenant searchP, figure parmis la liste des
  //	cellules pères du contenu, liste caractérisée par TContenu->pere
  //	CEPENDANT, dans le cas présent, il suffit de faire le test
  //	searchP->GetFils()==this pour s'assurer de la 1ere condition.
  //
  //
  // - Il faut que la liste de pères de l'objet contenu ait pour cardinal: 1
  //    REM: Cela suppose que l'on ne considère pas le cas tordu qui ne sert
  //	à RIEN où plusieurs cellules duales pointeraient sur la même cellule
  //	physique de contenant!!
  //
  // Une fonction TContenu->EstFilsDe(TContenant) peut sembler s'avérer utile,
  // même si elle nécéssite de rechercher dans la liste des pères de Tcontenu
  // l'occurence TContenant. Car même avec le lien DUAL, si l'on part d'un
  // objet de la classe TContenu, on a pas de lien direct entre le contenu et
  // un contenant "particulier" de ce contenu. Mais c'est un LEURRE car
  // TContenu->EstFilsDe(TContenant) nous donne une indication sur le contenant
  // et il suffit alors de tester Contenant->GetFils().
  // TContenu->HasPere(TContenant) sera remplacé par:
  // TContenu->EstFilsDe(TContenant) qui est + parlant.
  //
  // Inversement, on fera une toute petite fonction qui se nommera:
  // TContenant->EstPereDe(TContenu) qui se contentera de renvoyer:
  // - NULL si TContenant->GetFils() != TContenu
  // - TContenant lui même (this), dans le cas ou TContenant->GetFils()==TContenu
  //   (c'est mieux que de renvoyer le TContenu lui-même) car l'info permet alors
  //   d'avoir à la fois accès au contenu, et à la cellule duale du contenant
  //
  //
  // SerachP est un objet d'une des cellules de la liste des peres et est lui-même
  // une cellule (duale).
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TContenu :: NaQunPere(TContenant	*searchP)
  {
	  TList	*lsperes;

	  if ( (lsperes = (TList *)GetPere( )) && (lsperes->Cardinal() == 1)) {
		// Le contenu est référencé et par une seule cellule
		if (searchP->EstPereDe(this)){
			// La fonction précédente appelle TRecip::EstPereDe(Contenu)
			// Qui est d'ordre (1)
			// et non TCtn::EstPereDe(Contenu) d'ordre (n)
			// Le contenu est en plus fils de searchP
			return this;
		}else{
			// Le contenu n'est pas le fils de l'unique cellule
			return NULL;
		}
	  }else{
		  // Le contenu est multi-référencé
		  return NULL;
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Même genre de fonction que la précédente, mais au lieu de renvoyer le contenu
  // lui même si le paramêtre contenant est père unique du contenu, la fonction
  // effectue la tâche suivante:
  //
  // La fonction renvoie la cellule possédant le contenu this si elle est l'unique
  // père de this.
  // Celle ci est utilisé lorsque à priori on est pas sûr de connaître la cellule
  // contenant this, alors que la fonction précédente elle est appellée lorsque
  // connaissant la cellule père on veut savoir si le contenu n'a que celle ci
  // pour père.
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TContenu :: NaQunPere(void)
  {
	  TList	*lsperes;

	  if ( (lsperes = (TList *)GetPere( )) && (lsperes->Cardinal() == 1)) {
		  //	On retourne la cellule qui possède this.
		  TContenant	*p	=	(TRecip *)lsperes->GetFils( );
		  return p;
	  }else{
		  return NULL;	// La cellule possède plusieurs pères ou aucun
	  }
  }



  ////////////////////////////////////////////////////////////////////////////
  // La version de base TContenant::SetFils(f) sera appellée pour les containers,
  // qui en dérivent. Alors que la présente version sera appellée pour les cellules.
  ////////////////////////////////////////////////////////////////////////////
  void	TRecip :: SetFils( TContenu *NewFils)
  {
	  TContenu	*OldFils	=	GetFils( );
	  if (OldFils){
		  // Prévenir OldFils qu'il n'est plus fils de this:
		  // Mais verifier au passage qu'on ne supprime pas la seule
		  // référence de OldFils.
		  if (!OldFils->PlusFilsDe(this)){
			  // Il ne reste plus de reférences à l'objet OldFils
			  delete OldFils;
		  }
	  }
	  fils	=	NewFils;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Destruction d'un Objet contenu:
  // Si l'objet possède une ou des reférences (des pères), il faut prévenir
  // tous ceux-ci qu'ils ne vont plus avoir de fils. Il faut aussi les enlever de
  // La liste. Par contre on ne détruit pas les cellules pères (risque de bouclage)
  ////////////////////////////////////////////////////////////////////////////
  TContenu :: ~TContenu ( )
  {
	  TCtn	*lsp	=	(TCtn *)GetPere();

	  if (lsp){
		  TContenant	*r;

		  // Le 18/04/98: ####
		  // On a transforme p en TRecip car il faut qu'on puisse faire un
		  // p->dual = NULL pour prevenir le contenant qu'il n'a plus de
		  // celule duale puisqu'il n'a plus de fils.
		  // OR dual est membre de TRecip et no de TContenant
		  // REM: etudier la possibilité que GotAt et les autres fonctions
		  // renvoient plustot des TRecip* plutot que des TContenant* ce qui
		  // eviterait bien des transtypages
		  //TContenant	*p;
		  TRecip	*p;
		  long	i;
		  for (i = 0; i < lsp->Cardinal( ); i++){
			  r	=	lsp->GotAt(i);
			  p	= (TRecip *)r->GetFils( );// cellule possédant réellement this
			  //p->SetFils(NULL); pas de SetFils() car bouclage ???
			  p->fils = NULL;

			  // 18/04/98 ###
			  p->dual = NULL;

			  // ne pas tenter d'effacer l'objet en effacant la cellule de la liste
			  // des pères
			  r->fils	=	NULL;
			  //r->SetFils(NULL);
		  }
		  // Effacer complètement la liste des pères
		  delete lsp;
	  }

  }
  ////////////////////////////////////////////////////////////////////////////
  // Copie générique d'un objet sans que l'on sace de quelle classe il s'agit.
  // La spécificité de cette méthode est d'une part qu'elle est virtuelle et
  // d'autre part, qu'elle détruit l'objet this dans lequel on va faire
  // la copie. Cela signifie que la classe de l'objet dans lequel on va faire
  // la copie peut effectivement CHANGER, par la copie.
  // Par exemple si on a un pointeur de TCtn (tc) qui possède  actuellement une
  // Liste *TList, et que l'on fait tc = *(TArrO *), le pointeur qui était
  // virtuellement une TList au départ, sera à l'issue de la fonction effectivement
  // un TArrO.
  // Pour ce faire, la méthode, outre la destruction de this, appelle la fonction
  // virtuelle MakObj, qui à l'aide de l'objet source, créé une copie de la source
  // donc avec la classe effective de l'objet source.
  // Remarque: cela ne peut fonctionner qu'avec des objets qui sont des pointeurs.
  // Effet, un objet n'étant pas un pointeur ne peut pas changer de classe.
  //
  // C'est pour cela, que dans le code, on ne permet la destruction de this
  // que si l'objet courant à remplacer possède un père, c'est à dire que c'est
  // un pointeur qui est possédé par un autre objet.
  // En effet, dans le cas contraire, cela pourrait marcher si this est bien
  // effectivement un pointeur, mais si par malheur, c'était un objet de type de
  // stockage AUTOMATIQUE ou STATIC.., cela poserait problème. OR on est pas
  // capable dans le code de faire la distinction entre les 2.
  // Donc soit il faut interdire de détruire this comme c'est le cas actuellement,
  // soit il faut que le programmeur sache que cela plantera si il passe l'adresse
  // d'une "VRAIE" variable.
  // Dans le dernier cas, on détrurait this, mais on n'éxécuterait pas les instructions
  // reci->Transmet et no->SetPere .. qui n'auraient aucune signification.
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TContenu :: GetCopy ( const TContenu& src )
  {	// on ne met plus de GetPere() lorsqu'on est à l'intérieur
	TContenant	*reci = pere;
	TContenu	*no;
	if (NbPere())
	{
		// Il ne faut pas que l'objet previenne sa liste de peres
		// qu'il a disparu parcequ'on va juste remplacer l'élément:
		SetPere(NULL);
		delete this;
		no	=	src.MakObj();
		//no->AddPere(reci); pas de peres initialement
		reci->TransMet(no);
		//reci->SetFils(no);
		no->SetPere(reci);
  		return *no;
	}else{
		// Transtypage à définir
		return (*this);
	}
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TRecip :: operator = ( const TContenu& src )
  {
	  TContenu *no	=	src.MakObj();
	  SetFils(no);
	  no->AddPere(this);
	  return *no;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TContenu :: operator = ( const TContenu& src )
  {
	  return GetCopy(src);
  }
  ////////////////////////////////////////////////////////////////////////////
  TList& TList :: operator = ( const TList& src )
  {
	  return *((TList*)(&GetCopy(src)));
  }
  ////////////////////////////////////////////////////////////////////////////
  TArrO& TArrO :: operator = ( const TArrO& src )
  {
	  return *((TArrO*)(&GetCopy(src)));
  }
  ////////////////////////////////////////////////////////////////////////////
  TArrO& TArrO :: operator = ( const TList& src )
  {
	  return *((TArrO*)(&GetCopy(src)));
  }
  ////////////////////////////////////////////////////////////////////////////
  /// ---------------------FONCTIONS DE LA CLASSE TRECIP-------------------///
  ////////////////////////////////////////////////////////////////////////////
  TRecip :: TRecip ( )
  {
	  dual	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // La fonction renvoie VRAI (ou plutôt le pointeur de contenu fils) si le
  // TContenant this a bien pour fils le TContenu passé en paramêtre
  // Dans le cas contraire elle renvoie NULL.
  // Remarque: Si le TContenu passé en paramêtre est NULL, il ne faut pas
  // que la fonction renvoie VRAI. Cela se fait automatiquement car dans ce cas
  // c'est f=NULL qui est renvoyé.
  ////////////////////////////////////////////////////////////////////////////
  TContenu*		TRecip::EstPereDe( TContenu *f )		// INLINE
  {
	  TContenu*	rf	=	GetFils();
	  if (rf == f) return rf; else return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// ---------------------FONCTIONS DE LA CLASSE TATOM--------------------///
  ////////////////////////////////////////////////////////////////////////////
  TAtom :: TAtom ( )
  {
	  os	=	op	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  TAtom :: TAtom ( TContenu *ptobj)
  {
	  SetFils(ptobj);
	  if (ptobj) ptobj->AddPere(this);
	  os	=	op	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  TAtom*	TAtom :: GetDetach ( )
  {
	TList*	lst	=	(TList *)GetPere( );
	short	flmaj	=	1;

	Detach( );
	if (lst){
	  if (lst->GetFils( ) == this){	// mise à jour de la base de la liste
		  lst->SetFils(os);			// os devient la base
		  lst->DecICur( );			// si cobj>0 cobj--
		  flmaj	=	0;				// Pas besoin de modifier cobj
	  }
	  if (lst->GetLast( ) == this){	// mise à jour de l'objet de fin de liste
		  lst->SetLast(op);
		  flmaj	=	0;				// Pas besoin de modifier cobj
	  }
	  if (lst->GetCour( ) == this){	// mise à jour objet courrant de liste
		  if (os){
			  lst->SetCour(os);
		  }else{
			  lst->SetCour(op);
			  if (lst->cobj) lst->cobj--;
		  }
		  flmaj	=	0;				// Pas besoin de modifier cobj
	  }
	  if (flmaj){
		  // Remettre atome courrant à position 0 car on ne sait pas si
		  // cobj doit être -- ou pas
		  lst->SetCour((TAtom *)lst->GetFils());	// Vérifier transtypage
		  lst->SetICur(0);
	  }
	  lst->DecSize();					// un objet en moins
	}
	return this;
  }
  ////////////////////////////////////////////////////////////////////////////
  void	TAtom :: Detach ( )
  {
	  if (op) op->os	=	os;
	  if (os) os->op	=	op;
  }
  ////////////////////////////////////////////////////////////////////////////
  TAtom :: ~TAtom ( )
  {
	TList*	lst	=	(TList *)GetPere( );
	short	flmaj	=	1;

	Detach( );
	if (lst){
	  if (lst->GetFils( ) == this){	// mise à jour de la base de la liste
		  lst->SetFils(os);			// os devient la base
		  lst->DecICur( );			// si cobj>0 cobj--
		  flmaj	=	0;				// Pas besoin de modifier cobj
	  }
	  if (lst->GetLast( ) == this){	// mise à jour de l'objet de fin de liste
		  lst->SetLast(op);
		  flmaj	=	0;				// Pas besoin de modifier cobj
	  }
	  if (lst->GetCour( ) == this){	// mise à jour objet courrant de liste
		  if (os){
			  lst->SetCour(os);
		  }else{
			  lst->SetCour(op);
			  if (lst->cobj) lst->cobj--;
		  }
		  flmaj	=	0;				// Pas besoin de modifier cobj
	  }
	  if (flmaj){
		  // Remettre atome courrant à position 0 car on ne sait pas si
		  // cobj doit être -- ou pas
		  lst->SetCour((TAtom *)lst->GetFils());	// Vérifier transtypage
		  lst->SetICur(0);
	  }
	  lst->DecSize();					// un objet en moins
	}
  }  

  ////////////////////////////////////////////////////////////////////////////
  // NOUVEAU: les opérateur [] sont des fonction const. C'est à dire que les
  // références qu'elles renvoient peuvent être modifiées ex: tab[i] = new_val
  // mais que l'objet n'est pas modifié au sein de l'accès indicé
  ////////////////////////////////////////////////////////////////////////////
  TContenu&	TAtom :: operator [] (const	long	i ) const
  {
	    // NOUVEAU: Comme on a mis des const partout pour supprimer le warning
	    // n° C4270
	    // Le compilateur est telement restrictif, qu'il nous oblige à transtyper
	    // this qu'il considère comme un CONST TATOM* en TATOM* (non const), pour
	    // pouvoir l'affecter à ai.
	    // Poutrant, l'instruction ai = this ne modifie en aucun cas l'objet this.*
	    // MAIS un const TAtom* n'est pas compatible en un TAtom* ???!!!
	    TAtom	*ai = (TAtom *)this;
		long	count = 0;
		while ((count++ < i) && (ai)) {ai	=	ai->os;};
		return *ai;
  }
  ////////////////////////////////////////////////////////////////////////////
  TObj& TAtom :: crochet( const long i)
  {	  	TAtom	*ai = this;
		long	count = 0;
		while ((count++ < i) && (ai)) {ai	=	ai->os;};
		return *ai;
  }
  ////////////////////////////////////////////////////////////////////////////
  TRecip* TAtom:: GetNext ( )
  {
	  return os;
  }
  ////////////////////////////////////////////////////////////////////////////
  TRecip* TAtom:: GetPrev ( )
  {
	  return op;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// ---------------------FONCTIONS DE LA CLASSE TLEAF--------------------///
  ////////////////////////////////////////////////////////////////////////////
  TNode :: TNode()
  {
	  return;
  }
  TNode :: ~TNode()
  {
	  int bidon = 0;
	  return;
  }
  TNode :: TNode(TContenu *key) : TAtom(key)
  {
	  return;
  }
  TLeaf :: TLeaf(TContenu *key) : TQuadNode(key)
  {
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  /// ---------------------FONCTIONS DE LA CLASSE TBINNODE-----------------///
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  // La fonction de construction va commencer par construire un TAtom
  ////////////////////////////////////////////////////////////////////////////
  TBinNode :: TBinNode ( )
  {
	  NdG	=	NdD	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TBinNode :: TBinNode ( TContenu *ptobj)
  {
	  SetFils(ptobj);
	  if (ptobj) ptobj->AddPere(this);
	  NdG	=	NdD	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // La destruction du TBinNode
  ////////////////////////////////////////////////////////////////////////////
  TBinNode :: ~TBinNode ( )
  {
	  int bidon = 0;
  }

  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  /// ---------------------FONCTIONS DE LA CLASSE TQUADNODE----------------///
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  // La fonction de construction va commencer par construire un TAtom
  ////////////////////////////////////////////////////////////////////////////
  TQuadNode :: TQuadNode ( )
  {
	  int bidon = 0;
	  // NdG	=	NdD	=	NULL; fait par TBinNode
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TQuadNode :: TQuadNode ( TContenu *ptobj) : TBinNode(ptobj)
  {
	  //SetFils(ptobj);
	  //if (ptobj) ptobj->AddPere(this);
	  int bidon = 0;
	  // NdG	=	NdD	=	NULL; fait par TBinNode
  }
  TABNode :: TABNode ( ) : TQuadNode()
  {
	  p	=	NULL;
  }
  TABNode :: TABNode ( TList *lsbal) : TQuadNode()
  {
	  p	=	NULL;
	  SetFils(lsbal);
	  if (lsbal) lsbal->AddPere(this);
  }
  TABNode :: TABNode ( TBalise *bal) : TQuadNode( )
  {
	  p	=	NULL;
	  TList	*lstbal	=	new TList();
	  lstbal->Append(bal);
	  SetFils(lstbal);
	  if (lstbal) lstbal->AddPere(this);
  }
  TBalise :: TBalise ( TContenu *ptobj) : TQuadNode(ptobj)
  {
  }

  ////////////////////////////////////////////////////////////////////////////
  // A TESTER: nouvelle CLASSE TKEYOBJ !!!!!
  // A chaque fois que l'on créera une clé avec ses valeurs attributs associés
  // on créera un TKeyObj(valeur de clé) à laquelle on ajoutera
  // autant d'attributs que l'on veut dans la liste
  //
  // A FAIRE: l'opérateur de comparaison >, >=, < , <= devra comparer
  // uniquement TKeyObj->GetFils() (pas les attributs), pour pouvoir être
  // mis dans un arbre
  //
  ////////////////////////////////////////////////////////////////////////////
  short	TKeyObj :: operator < ( TContenu& obj)
  {
	  TKeyObj	*ToKo	=	(TKeyObj *)&obj;
	  return ( *GetFils() < *ToKo->GetFils() );
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TKeyObj :: operator > ( TContenu& obj)
  {
	  TKeyObj	*ToKo	=	(TKeyObj *)&obj;
	  return ( *GetFils() > *ToKo->GetFils() );
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TKeyObj :: operator == ( TContenu& obj)
  {
	  TKeyObj	*ToKo	=	(TKeyObj *)&obj;
	  return ( *GetFils() == *ToKo->GetFils() );
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu*	TKeyObj :: GetFils()
  {
	  return ValKey;
  }
  ////////////////////////////////////////////////////////////////////////////
  TKeyObj :: TKeyObj(TContenu *Valkey, TContenu *atts) //: TAtom(ValKey)
  {
	  ValKey	=	Valkey;
	  LstData	=	new TList();

	  if (atts){
		  LstData->Append(atts, NULL);
		  
		  int	bidon = 0;
		  // La création new Atom(Valkey) fait que Valkey est ajouté
		  // comme fils dans la liste "père". Valkey est alors référencé
		  // 1 fois.
		  // Mais si l'on veut que atts soit aussi référencé dans le
		  // TKeyObj, et comme atts n'est pas le membre ->fils (le fils
		  // "naturel"), on doit effectuer les 2 appels suivants pour
		  // qu'atts soit référencé 1 fois par le TKeyObj.
		  // Ainsi, lorsqu'une valeur de clé possède plusieurs groupes
		  // (soit listes) d'attributs, le fait d'ajouter sous une autre
		  // clé de même valeur l'objet atts à la liste d'attributs,
		  // ajoutera une seconde référence d'atts.
		  // Enfin, cela permettra d'effectuer simplement un delete
		  // du TKeyObj une fois atts rajouté sous l'autre clé de même
		  // valeur. Le delete effacera physiquement la seconde valeur
		  // de clé (dont on a pas besoin car elle existe déjà), car
		  // elle n'est référencée qu'une fois.
		  // Par contre atts étant référencé 2 fois (une fois dans TKeyObj
		  // de 2nde même valeur de clé, et une fois dans la clé de même
		  // valeur originelle sous laquelle on a rajouté atts).
		  // Le delete du nouveau TKeyObj permet ainsi de "nettoyer" ce
		  // qu'il faut (2nde valeur de clé + 2nd Objet TKeyObj lui-même),
		  // sans effacer physiquement l'attribut atts qui doit être ajouté
		  // sous l'ancienne clé de même valeur.
		  //SetFils(atts);
		  //atts->AddPere(this);
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TKeyObj :: ~TKeyObj()
  {
	  if (ValKey) delete(ValKey);
	  ValKey	=	NULL;

	  if (LstData) delete LstData;
	  LstData	=	NULL;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  void TKeyObj :: AddAttr(TContenu *Attrib)
  {
	  LstData->Append(Attrib);
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Méthode pratique pour accéder directement à la ligne n°i, dans la liste//
  // des lignes (au sens SGBD) contenues sous la clé.						//
  // Après, le programmeur peut décider, si chaque ligne indexée contient +	//
  // d'une colonne/champ, d'y accéder gràce aux fonctions standardes d'accès//
  // indexé des Containers [] ou GotObj, Crochet ...						//
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TKeyObj :: operator []	(const long i ) const
  {
	  return (*LstData)[i];
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TObj& TKeyObj :: crochet		(const long i )
  {
	  return LstData->crochet(i);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction permettant d'accéder directement à l'élément n°i,j des lignes	//
  // positionnées sous la clé courante.										//
  // Remarque: si tko est un pointeur de classe TKeyObj, on a:				//
  // TContenu& retour = tko[i][j];											//
  // Récupère une référence sur l'objet [i][j] (mais c'est une référence,	//
  // pas un pointeur).														//
  //																		//
  // ICI, cette version renvooie un pointeur sur un Objet de classe TContenu//
  // dérivé.																//
  // ATTENTION, aucune vérification des positions i j n'est effectuée!!		//
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TKeyObj :: GetAttrib (const long i, const long j ) const
  {
	  TList	*li	=	(TList *)LstData->GotObj(i);
	  return li->GotObj(j);
  }

  ////////////////////////////////////////////////////////////////////////////
  // Creation d'une nouvelle balise avec 2 feuilles
  ////////////////////////////////////////////////////////////////////////////
  TBalise :: TBalise ( TContenu *ptobj, TQuadNode	*fg, TQuadNode	*fd) : TQuadNode(ptobj)
  {
	  NdG	=	fg;	NdD	=	fd;
	  // Par defaut la feuille (ou noeud) gauche de la nouvelle balise
	  // a pour pere gauche NULL et pour per droit la balise et vice versa
	  // pour la feuille(ou noeud droit)
//	  fg->NdG	=	NULL;
	  fg->NdD	=	this;

//	  fd->NdD	=	NULL;
	  fd->NdG	=	this;
  }
  ////////////////////////////////////////////////////////////////////////////
  // La destruction du TQuadNode va faire pointer PereDroit->FilsGauche sur NULL
  // et PereGauche->filsDroit sur NULL.
  // Ensuite TAtom delete sera appellé comme d'habitude
  ////////////////////////////////////////////////////////////////////////////
  TQuadNode :: ~TQuadNode ( )
  {
	  if (NdG){
		  // Le Fils droit du père Gauche (Balise) est aNULLé
		  // ou encore le Pere droit du fils Gauche (Noeud) est aNULLé
		  NdG->NdD	=	NULL;
	  }
	  if (NdD){
		  // Le Fils Gauche du père Droit (Balise) est aNULLé
		  // ou encore le Pere Gauche du fils Droit (Noeud) est aNULLé
		  NdD->NdG	=	NULL;
	  }
  }


  ////////////////////////////////////////////////////////////////////////////
  /// -------------------FONCTIONS DE LA CLASSE BTREE AVL------------------///
  ////////////////////////////////////////////////////////////////////////////
  TBTree :: TBTree(TContenu *key) : TBinNode(key)
  {
	  // Le niveau du sous arbre
	  // Initialement, lorsque l'arbre est vide, le viveau sera mis à -1
	  LsA	=	0;
	  p	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  TBTree :: ~TBTree( )
  {
	  //DeepWalk();
	  //delete cle; le delete est automatique gràce au delete
	  // de TBinNode => TNode => TAtom => TRecip
	  if (p){
		  if (p->NdG == this){
			p->NdG = NULL;
		  }else if (p->NdD == this){
			p->NdD = NULL;
		  }
	  }
	  if (NdD){
		  ((TBTree *)(NdD))->p = NULL;
	  }
	  if (NdG){
		  ((TBTree *)(NdG))->p = NULL;
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGBTree :: TGBTree()
  {
	  racine	=	NULL;
	  LsNode	=	new TList();
	  
	  tf		=	200;
	  // Position en X du coin B/Gauche rectangle englobant graph TAS
	  deltaX	=	-1000;
	  // Position en Y du coin B/Gauche rectangle englobant graph TAS
	  deltaY	=	200;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGBTree :: ~TGBTree( )
  {
	  delete LsNode;
	  return;
  }
  
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  // CLASSE VIRTUELLE et GENERIQUE commune pour les arbres AB et AVL
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TGenTree :: TGenTree()
  {
	  int bidon = 1;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TGenTree :: ~TGenTree()
  {
	  int bidon = 1;
  }
    ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'accès direct dans l'arbre ordonné.							//
  // Renvoie une référence à un "TKeyObj".									//
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TGBTree :: operator []	(const long i ) const
  {
	  return (TContenu&)((*LsNode)[i]);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'accès direct dans l'arbre ordonné.							//
  // Renvoie un "TKeyObj *".												//
  ////////////////////////////////////////////////////////////////////////////
  TKeyObj *TGBTree :: KeyPos(const long i) const
  {
	  return ((TKeyObj *)(&((*LsNode)[i])));
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'accès direct dans l'arbre ordonné.							//
  // Renvoie un "TContenu *".												//
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TGBTree :: ValPos(const long i) const
  {
	  return (((TKeyObj *)(&((*LsNode)[i])))->ValKey);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction de recherche d'un élément ayant une valeur de clé donnée.		//
  ////////////////////////////////////////////////////////////////////////////
  TKeyObj *TGBTree :: GetWhere(TContenu *val) 
  {
	  // A implémenter: consistera simplement dans l'appel aux fonctions
	  // existantes de recherche d'une valeur de clé dans l'arbre.
	  // Cette fonctionnalité existe déjà dans le cadre de l'insertion
	  // de clé qu'il s'agisse d'arbres AB ou d'arbres AVL.
	  TBTree	*pBt;
	  if (racine){
		  pBt	=	racine->SearchKey(val, &racine);
		  if (pBt) return ((TKeyObj *)pBt->fils); else return NULL;
	  }else{
		  return NULL;
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction de recherche du contenant à la position i dans l'arbre de		//
  // recherche cette fonction est crée pour compatibilité avec la classe	//
  // TCtn afin de pouvoir classer les arbres de recherche dans la famille	//
  // des Containers.					@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TGenTree :: GetAt(long pos) 
  {
	  // Appelle soit TGBTree->GetAt, soit TABTree->GetAt(pos)
	  return (GetAt(pos));
  }
  ////////////////////////////////////////////////////////////////////////////
  //									@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  short TGenTree :: Append(TKeyObj *o1, ...)
  {
	va_list		Marker;
	TKeyObj*	oi	=	o1;
   
	va_start (Marker, o1);
	while (oi){
		InsKey(oi);
		oi	=	va_arg(Marker, TKeyObj*);
	}
	va_end   (Marker);
	return 0;	// OK
  }

  ////////////////////////////////////////////////////////////////////////////
  //									@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TGenTree :: GotAt(long pos) 
  {
	  // Appelle soit TGBTree->GotAt, soit TABTree->GotAt(pos)
	  return (GotAt(pos));
  }
  ////////////////////////////////////////////////////////////////////////////
  //									@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TGenTree :: GotObj(long pos) 
  {
	  // Appelle soit TGBTree->GotObj, soit TABTree->GotObj(pos)
	  return (GotObj(pos));
  }

  ////////////////////////////////////////////////////////////////////////////
  // Cardinalité d'un arbre AVL.											//
  ////////////////////////////////////////////////////////////////////////////
  long TGBTree :: Cardinal	( ) const
  {
	  return LsNode->Cardinal();
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction de recherche du contenant à la position i dans l'arbre de		//
  // recherche cette fonction est crée pour compatibilité avec la classe	//
  // TCtn afin de pouvoir classer les arbres de recherche dans la famille	//
  // des Containers.					@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TGBTree :: GetAt(long pos) 
  {
	  return (LsNode->GetAt(pos));
  }
  ////////////////////////////////////////////////////////////////////////////
  //									@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TGBTree :: GotAt ( long pos )
  {
	  if ((pos >= 0) && (pos < LsNode->nobj)) {
		  TContenant	*r = LsNode->GetAt(pos);
		  LsNode->objc	=	(TAtom *)r;
		  LsNode->cobj	=	pos;
		  return r;
	  }else return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  //									@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TGBTree :: GotObj(long pos) 
  {
	  // Appelle soit TGBTree->GotObj, soit TABTree->GotObj(pos)
	  //return (((TKeyObj *)(&((*LsNode)[pos])))->ValKey);
	  return ((TKeyObj *)KeyPos(pos));
  }
    
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TGenTree :: InsKey(TKeyObj *obj)
  {
	  return InsKey(obj);
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TGenTree :: DelKey(TContenu *obj)
  {
	  return DelKey(obj);
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TGenTree :: RepKey(TContenu *oldk, TContenu *newk)
  {
	  return RepKey(oldk, newk);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur d'un Arbre ce qui revient à trier la liste.				//
  // Reamraque: les éléments de la liste ne sont pas copiés physiquement,	//
  // donc ce sont les mêmes qui seront dans l'arbre et dans la liste.		//
  // Les éléments de la liste doivent être des TKeyObj*.					//
  ////////////////////////////////////////////////////////////////////////////
  TGenTree :: TGenTree(TCtn *ToTri)
  {
	  long i, n = ToTri->Cardinal();
	  for (i = 0; i < n; i++){
		  InsKey((TKeyObj *)(&ToTri[i]));
	  }
  }

  ////////////////////////////////////////////////////////////////////////////
  // Dessin du AVL Tree.
  ////////////////////////////////////////////////////////////////////////////
  long	TGBTree :: DrawAVL(CDC* pDC, TDocCoo	*Rp, TBTree *t, int px, int py, int niv)
  {
	  static long	nb	=	0;

	  if (t->LsA < 0){
		  return 0;		// OK mais arbre "vide" 0 éléments
	  }else{
		  // Appeller la récursivité GAUCHE
		  if (t->NdG){
			  nb = DrawAVL(
				  pDC, Rp, (TBTree *)t->NdG,
				  (int)(px - (szmaxleaf/pow(2, niv +1))),
				  py - (racine->LsA -niv+1)*tf, niv+1);
		  }
		  // Dessiner la racine du sous-arbre avant d'appeler la récursivité
		  // DROITE.
		  nb++;
		  // Dessin du trait reliant le Node courant au niveau supérieur,
		  // mais uniquement si le Node dessiné possède un père.
		  // Il faut noter que dans la formule calculant la hauteur (Y),
		  // on inclue un facteur multiplicatif qui fait que plus on est
		  // proche de la racine et plus la hauteur entre les 2 niveaux
		  // est importante.
		  // Ceci permet d'obtenir un effet visuel qui évite lorsque l'arbre
		  // possède beaucoup d'éléments (donc de niveaux) que les liaisons
		  // du haut de l'arbre ne soient trop "horizontales" et que l'aspect
		  // global se soit trop "écrasé".
		  if (t->p){
			  // Equivalent du CDC->MoveTo, mais incluant les trnasformations
			  // des divers systèmes de coordonnées:
			  Rp->MoveTo(pDC, px, py + 0.25*tf);
			  if (t->p->NdG == t){
				  // Equivalent CDC->LineTo, mais en tenant compte des
				  // transformations dues aux divers systèmes de coordonnées
				  // Le Node est fils Gauche du père=> la ligne doit aller
				  // vers la DROITE.
				  Rp->LineTo(
					  pDC,
					  px + (int)(szmaxleaf/pow(2, niv)),
					  py + (racine->LsA -niv + 2)*tf - 0.25*tf
				  );
			  }else{
				  // Equivalent CDC->LineTo, mais en tenant compte des
				  // transformations dues aux divers systèmes de coordonnées
				  // Le Node est fils Droite du père=> la ligne doit aller
				  // vers la GAUCHE.
				  Rp->LineTo(
					  pDC,
					  px - (int)(szmaxleaf/pow(2, niv)),
					  py + (racine->LsA -niv + 2)*tf - 0.25*tf
				  );
			  }
		  }

		  // Le code suivant a été "factorisé"
		  // En effet, on le retrouve à la fois dans le dessin
		  // des feuilles des arbres AB, ICI dans le dessin
		  // des feuilles des arbres AVL, mais aussi par exemple
		  // dans le dessin des Nodes des GRAPHES...
		  // et pourquoi ps ailleurs... ^^^
		  // Calcul de la position du cercle courrant en fonction de:
		  // - Position de départ
		  // - son niveau.
		  // - si il est gauche ou droite
		  // - de la taille du cercle
		  CString cs;
		  cs.Format("%d", (int)(((TReel *)t->GetFils())->data));
		  // Appel de la fonction de tracé d'un cercle rempli avec
		  // un texte.
		  BOOL bret =  Rp->CircleText(px, py, 0.5*tf*1.2, 0.5*tf*0.8, cs, pDC);

		  // Appeller la récursivité DROITE
		  if (t->NdD){
			  nb = DrawAVL(
				  pDC, Rp, (TBTree *)t->NdD,
				  (int)(px + (szmaxleaf/pow(2, niv + 1))),
				  py - (racine->LsA -niv+1)*tf, niv+1);
		  }
	  }
	  return nb;		// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin du AVL Tree.
  ////////////////////////////////////////////////////////////////////////////
  short	TGBTree :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  if (!racine) return OK;	// arbre vide
	  // Il y a 2 puissance LsA feuilles au dernier niveau, au +
	  nbmaxleaf	=	(int)pow(2, racine->LsA);
	  // La taille de la base est de:
	  szmaxleaf	=	nbmaxleaf * tf;

	  // Selection du crayon des cercles:
	  CrCi	=	new CPen(PS_SOLID, 2, RGB(0,0,0));
	  // Selection du crayon des traits:
	  CrTr	=	new CPen(PS_SOLID, 2, RGB(255,0,0));
	  // Selection Brosse pour pastille ronde
	  BrCi	=	new CBrush(RGB(68,200,68));
	  CPen*		CrOld	=	pDC->SelectObject(CrCi);
	  CBrush*	BrOld	=	pDC->SelectObject(BrCi);
	  COLORREF	last_front	=	pDC->SetTextColor(RGB(255,255,0));
	  COLORREF	last_back	=	pDC->SetBkColor(RGB(68,200,68));
	  // Appel fonction récursive de tracé

	  DrawAVL(pDC, Rp, racine, deltaX, deltaY, 1);
	  // Restauration des paramêtres de dessin
	  pDC->SelectObject(BrOld);
	  pDC->SelectObject(CrOld);
	  pDC->SetTextColor(last_front);
	  pDC->SetBkColor(last_back);

	  delete CrCi;
	  delete CrTr;
	  delete BrCi;

	  return 0;		// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  //
  // TEST RANDOM ou d'une suite linéaire (1,2,3,..n), d'insertion d'éléments
  // dans un ARBRE AVL équipé en plus d'une lliste linéaire d'objets ordonnés
  // maintenue en temps réel.
  // A tout instant, on a un ARBRE AVL (donc bien équilibré), avec un accès
  // "direct" aux éléments triés.
  // Pour l'instant l'objet de classe TGBTree, n'est pas "équipé" pour effectuer
  // du tri externe (gros volumes pour lesquels la mémoire vive n'est plus
  // suffisante).
  // Cependant, l'algorithme est très efficace, et en utilisant en plus des
  // monotonies, on devrait être à même de faire du tri externe.
  //
  // Par ailleurs, l'utilisation d'une nouvelle classe TKeyObj, pour la gestion
  // des éléments de clé, et composée de:
  // - La valeur de la clé (qui peut être composite avec plusieurs champs)
  // - La liste des attributs de cette valeur
  //
  // Permet d'avoir plusieurs valeurs identiques dans l'arbre. Dans ce cas,
  // l'objet de clé, comporte simplement une liste de valeurs identiques
  // (ou d'adresses d'objets). On est donc plus obligé de trier des valeurs
  // distinctes.
  // 
  //
  ////////////////////////////////////////////////////////////////////////////
  void TGBTree :: TBTreeRandom(short nblevel)
  {
	  TReel	 *value;
	  int	i = 1, n = 0, sens = 1;
	  short	Retour = 0;
	  int		r;
	  long		l, j = 0;
	  long		nb = 0;
	  

	  // Il y a 2 puissance(n+1) - 1 nodes dans un arbre de profondeur n:		
	  r = (int)pow(2, nblevel+1);
	  i	=	1;
	  srand( (unsigned)time( NULL ) );

	  while (i < r){
		  //l		=	sens*rand();
		  l = r-i;
		  // Création de la partie "Valeur" de l'objet de clé:
		  // Ici il s'agit d'un réel, MAIS, on pourrait très bien
		  // faire une clé avec un réel + un entier + une chaîne.
		  value		=	new TReel(l);
		  // Création de la liste d'attributs de la clé (équivalent
		  // d'une liste de lignes de table ORACLE).
		  // Dans l'exemple, on se contente d'un seul champ de type
		  // TString qui sera simplement le réel mais en chaîne de
		  // caractères.
		  TList	*Atts	=	new TList();
		  CString	c1;
		  c1.Format("Clé=%9.1lf", value->data);
		  TString	*ts1	=	new TString(c1);
		  Atts->Append(ts1, NULL);
		  TKeyObj	*TkO	=	new TKeyObj(value, Atts);
		  InsKey(TkO);

		  if (Retour == 0){
			// OK
			i++;
		  }else{
			  //doublon: on passe pour essayer d'attraper random différent:	
			  j++;
			  if (j >= 4*r){
				  if (sens == 1){
					  sens = -sens;
					  j = 0;
				  } else break;
			  }
		  }
	  }

	  // Rem: le parcour en profondeur suivant fonctionne très bien (récursif)
	  // de plus il ordonne les éléments de la liste "linéaire"
	  // Cpendant, bien que l'on puisse garder cette fonction pour diverses
	  // utilisations l'ordre de la liste linéaire est maintenant assurée au
	  // fur et à mesure des insertions (puis ultérieurement aussi des effacements
	  // donc si l'on réutilise cette fonction, il faudra en enlever le code devenu
	  // inutile sertvant à échanger les TAtom
	  // En effet un parcour "linéaire simple" de TList est + efficace qu'un parcour
	  // en profondeur d'un arbre.
	  // En +, pour peu qu'on utilise un TArrO (tableau), on a un accès direct à
	  // l'élement n°i (dans l'ordre de grandeur de la clé) de l'arbre.
	  nb	=	LsNode->Cardinal();
/****
	  TAtom	*ai	=	(TAtom *)LsNode->GetFils();
	  TReel	*ri;
	  while (ai){
		  ri	=	(TReel *)ai->GetFils();
		  ai	=	ai->os;
	  }
	  nb	=	racine->RecurDeepWalk();   // ^^^
	  ********/
//	  racine->DeepWalk( );
  }
  ////////////////////////////////////////////////////////////////////////////
  // Comme le fils des Nodes TBTree est maintenant un TKeyObj qui est un
  // Tcontenant dérivé, on doit faire 2 opérations pour accéder à la valeur de
  // la clé (Tcontenu dérivé).
  ////////////////////////////////////////////////////////////////////////////
  TContenu	*TBTree :: GetFils( )
  {
	  return ((TKeyObj *)fils)->GetFils();
  }
  ////////////////////////////////////////////////////////////////////////////
  // Insertion d'une clé dans un Arbre AVL.									//
  // Dans cette version, on passe un objet de Classe TKeyObj. Cet objet		//
  // doit posséder déjà ses attributs (ligne de table) dans la partie		//
  // TkO->LsAtt si l'on veut que l'insertion ajoute effectivement des		//
  // informations sous la clé.												//	
  // Cette fonction permet donc la gestion de clés possédant des attributs	//
  // multiples.																//
  //																		//
  // La fonction retourne une des valeurs suivantes:						//
  // - OK		:	ok, la clé a été insérée.								//
  // - KO:		:	Erreur.													//
  // - ADD_ATT	:	La "ligne" (attributs de TkO) a été ajoutée.			//
  ////////////////////////////////////////////////////////////////////////////
  short	TGBTree :: InsKey(TKeyObj *TkO)
  {
	  TBTree *newcle;
	  short		Retour = OK;
	  newcle	=	new TBTree();
	  
	  if (!racine){
		  // Si on ne fait l'Append dans LsNode de la nouvelle clé QUE
		  // lors de la première clé, cela évite d'avoir à détacher
		  // le TATom par "Detach() avant de refaire, un InsBef() ou
		  // InsAft() dans la fonction d'insertion InsKey() ou de
		  // suppression (DelKey()).
		  // pour maintenir l'ordre "naturel" de la liste de clés.
		  // on économise donc ainsi des instructions:
		  LsNode->Append(newcle, NULL);
		  // Insertion de la 1ère clé:
		  Retour = newcle->InsKey(newcle, TkO, &racine);
	  }else{
		  // Insertion des autres clés:
		  Retour = racine->InsKey(newcle, TkO, &racine);
	  }
	  return Retour;
  }
  static long zzz =0;

  ////////////////////////////////////////////////////////////////////////////
  short	TGBTree :: DelKey(TContenu *ValKey)
  {
	  short Ret;
	  Ret = racine->DelKey(ValKey, &racine);

	  //zzz++;
//	  if (racine->CheckTree() == KO){
//		  int bidon = 0;
//	  }

	  return Ret;
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TGBTree :: RepKey(TContenu *oldk, TContenu *newk)
  {
	  short Ret;
	  Ret = racine->RepKey(oldk, newk, &racine);
	  // a definir
	  return Ret;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Insertion d'une clé dans un Arbre AVL.									//
  // Dans cette version, on passe:											//
  // - Un objet de Classe TContenu (la valeur de la clé à insérer)			//
  // - Un objet de Classe TList (liste d'attributs ou "ligne")				//
  //																		//
  // La liste peut être éventuellement NULL, et cela marche. Mais, dans ce	//
  // cas cela ne présente pas beaucouo d'intérêt car "rien" n'est ajouté	//
  // sous la clé (qu'elle pré-existe ou non).								//
  // Cette fonction permet donc la gestion de clés possédant des attributs	//
  // multiples.																//
  //																		//
  // La fonction retourne une des valeurs suivantes:						//
  // - OK		:	ok, la clé a été insérée.								//
  // - KO:		:	Erreur.													//
  // - ADD_ATT	:	La "ligne" (attributs de TkO) a été ajoutée.			//
  ////////////////////////////////////////////////////////////////////////////
  short	TGBTree :: InsKey(TContenu *ValKey, TList *Atts)
  {
	  TBTree *newcle;
	  short		Retour = OK;
	  newcle	=	new TBTree();
	  TKeyObj	*TkO	=	new TKeyObj(ValKey, Atts);

	  
	  if (!racine){
		  // Si on ne fait l'Append dans LsNode de la nouvelle clé QUE
		  // lors de la première clé, cela évite d'avoir à détacher
		  // le TATom par "Detach() avant de refaire, un InsBef() ou
		  // InsAft() dans la fonction d'insertion InsKey() ou de
		  // suppression (DelKey()).
		  // pour maintenir l'ordre "naturel" de la liste de clés.
		  // on économise donc ainsi des instructions:
		  LsNode->Append(newcle, NULL);
		  // Insertion de la 1ère clé:
		  Retour = newcle->InsKey(newcle, TkO, &racine);
	  }else{
		  // Insertion des autres clés:
		  Retour = racine->InsKey(newcle, TkO, &racine);
	  }
	  
	  if (racine->CheckTree() == KO){
		  int bidon = 0;
	  }

	  return Retour;
  }
  ////////////////////////////////////////////////////////////////////////////
  // ROTATION SIMPLE DROITE dans le cadre des arbres AVL
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: SimpleRotateRight(TBTree *x, TBTree *u, TBTree **racine)
  {
	  TBTree	*X	=	NULL,
				*Y	=	NULL,
				*Z	=	NULL;

	  // On rétablit équillibre en effectuant simple Rotation
	  // Droite: Soit:
	  // - 'x' le Node 'clecur' présent.
	  // - 'u' le Fils Gauche de 'x'
	  // - 'X' le sous-arbre Gauche de 'u'
	  // - 'Y' le sous-arbre Droite de 'u'
	  // - 'Z' le sous-arbre Droite de 'x'
	  X	=	u->Fg();		// Sous Arbre Gauche de 'u'
	  Y	=	u->Fd();		// Sous Arbre Droite de 'u'
	  Z	=	x->Fd();		// Sous Arbre Droite de 'x'
					  
	  // Il faut mettre à jour relations entre u et son père
	  // qui ne sont plus valables: pour cela, à priori
	  // il suffit de faire pointer u->p sur x->p et
	  // symétriquement pour la relation père-fils.
	  u->p	=	x->p;
	  if (x->p){
		  if (x->p->NdG == x){
			  x->p->NdG	=	u;
		  }else{
			  x->p->NdD	=	u;
		  }
	  }else{
		  (*racine)	=	u;
	  }
	  // Effectuer la rotation droite revient à faire:
	  // u->NdD devient 'x', donc x->p devient 'u'.
	  // x->NdG devient 'Y', donc Y->p devient 'X'
	  u->NdD	=	x;		x->p	=	u;
	  x->NdG	=	Y;		if (Y) Y->p	=	x;
	  // Mise à jour des informations de niveau:
	  // -Les niveaux du sous-arbre X, ont étés incrémentés en
	  //  remontant et sont bons.
	  // -La rotation simple droite a fait remonter sommet 'u'
	  //  qui passe du niveau h-1 au niveau h.
	  //  Mais ce niveau a déjà été incrémenté en remontant
	  //  puisque 'u' est fils gauche de 'x'.
	  //  il n'y a donc pas besoin de le modifier.
	  // -La rotation a également fait descendre le sommet 'x'
	  //  qui doit passer du niveau h au niveau 'h-1'.
	  //  il faut donc le décrémenter de 1.
	  // -Le sous-arbre 'Y' anciennement fils droit de 'u' et
	  //  maintenant fils gauche de 'x' a une profondeur
	  //  inchangée.
	  // -Le sous-arbre 'Z', anciennement fils droit de 'x' et
	  //  toujours fils droit de 'x', a une profondeur qui
	  //  reste bonne du fait de la rotation.
	  // En conclusion, on ne modifie que la profondeur du
	  // sommet 'x'.
	  x->LsA --;
	  return OK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Rotation GAUCHE, puis DROITE. En fait équivaut à DoubleRotateRight.	//
  // On effectue:															//
  // - SimpleRotateLeft (u, v, racine);		PUIS:							//
  // - SimpleRotateRight(x, v, racine);										//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: RotateLeftAndRight(TBTree *x, TBTree *u, TBTree *v, TBTree **racine)
  {
		SimpleRotateLeft (u, v, racine);
		SimpleRotateRight(x, v, racine);
		return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Rotation DROITE, puis GAUCHE. En fait équivaut à DoubleRotateLeft.		//
  // On effectue:															//
  // - SimpleRotateRight(u, v, racine);		PUIS:							//
  // - SimpleRotateLeft (x, v, racine);										//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: RotateRightAndLeft(TBTree *x, TBTree *u, TBTree *v, TBTree **racine)
  {
		SimpleRotateRight(u, v, racine);
		SimpleRotateLeft (x, v, racine);
		return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // ROTATION DOUBLE DROITE dans le cadre des arbres AVL
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: DoubleRotateRight(TBTree *x, TBTree *u, TBTree *v, TBTree **racine)
  {
	  TBTree	*X	=	NULL,
				*V	=	NULL,
				*W	=	NULL,
				*Z	=	NULL;

	  X	=	u->Fg();		// Sous Arbre Gauche de 'u'
	  V	=	v->Fg();		// Sous Arbre Droite de 'u'
	  W	=	v->Fd();
	  Z	=	x->Fd();			// Sous Arbre Droite de 'x'
	  v->p	=	x->p;
	  if (x->p){
		  if (x->p->NdG == x){
			  x->p->NdG	=	v;
		  }else{
			  x->p->NdD	=	v;
		  }
	  }else{
		  (*racine)	=	v;
	  }
	  // Rotation double Droite:
	  v->NdG	=	u;		u->p	=	v;
	  v->NdD	=	x;		x->p	=	v;
	  u->NdD	=	V;		if (V) V->p	=	u;
	  x->NdG	=	W;		if (W) W->p	=	x;
	  // Mise à jour des niveaux:
	  // 'x' doit être décrémenté de 2:
	  x->LsA--;
	  // 'u' doit être décrémenté de 1:
	  u->LsA--;
	  // 'v' doit être incrémenté de 1:
	  v->LsA++;

	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // ROTATION SIMPLE DROITE dans le cadre des arbres AVL
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: SimpleRotateLeft(TBTree *x, TBTree *u, TBTree **racine)
  {
	  TBTree	*X	=	NULL,
				*Y	=	NULL,
				*Z	=	NULL;
	  
	  // On rétablit équillibre en effectuant simple Rotation Gauche: Soit:
	  X	=	x->Fg();
	  Y	=	u->Fg();
	  Z	=	u->Fd();
	  u->p	=	x->p;
	  if (x->p){
		  if (x->p->NdG == x){
			  x->p->NdG	=	u;
		  }else{
			  x->p->NdD	=	u;
		  }
	  }else{
		  (*racine)	=	u;
	  }
	  u->NdG	=	x;		x->p	=	u;
	  x->NdD	=	Y;		if (Y) Y->p	=	x;
	  // Mise à jour des niveaux:
	  x->LsA--;
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // ROTATION DOUBLE DROITE dans le cadre des arbres AVL
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: DoubleRotateLeft(TBTree *x, TBTree *u, TBTree *v, TBTree **racine)
  {
	  TBTree	*X	=	NULL,
				*V	=	NULL,
				*W	=	NULL,
				*Z	=	NULL;
	  
	  X	=	x->Fg();	V	=	v->Fg();
	  W	=	v->Fd();	Z	=	u->Fd();
	  v->p	=	x->p;
	  if (x->p){
		  if (x->p->NdG == x){
			  x->p->NdG	=	v;
		  }else{
			  x->p->NdD	=	v;
		  }
	  }else{
		  (*racine)	=	v;
	  }
	  // Rotation double à Gauche:
	  v->NdG	=	x;		x->p	=	v;
	  v->NdD	=	u;		u->p	=	v;
	  u->NdG	=	W;		if (W) W->p	=	u;
	  x->NdD	=	V;		if (V) V->p	=	x;
	  // Mise à jour des niveaux:
	  x->LsA--;
	  u->LsA--;
	  v->LsA++;

	  return OK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Renvoie le Niveau de l'objet TBTree Node.
  // Si celui-ci est NULL, renvoie -1
  ////////////////////////////////////////////////////////////////////////////
  short GetLevel(TBTree *Node){
	  return ((Node)? Node->LsA : -1);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Mise à jour du Niveau d'un Node en fonction de ses fils
  // Retourne VRAI si le niveau est inchangé et FAUX sinon
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: SetLevel( )
  {
	  short OldLevel	=	LsA;

	  if ((Fg()) && (Fd())){
		  LsA	=	__max(Fg()->LsA, Fd()->LsA) + 1;
	  }else if (Fg()){
		  LsA	=	Fg()->LsA+1;
	  }else if (Fd()){
		  LsA	=	Fd()->LsA+1;
	  }else{
		  int bidon = 0; // bizarre
	  }
	  return (OldLevel == LsA);
  }

  ////////////////////////////////////////////////////////////////////////////
  // Recherche du Node de l'arbre AVL dont la valeur est la même que celle	//
  // ValKey.																//
  ////////////////////////////////////////////////////////////////////////////
  TBTree *TBTree :: SearchKey(TContenu *ValKey, TBTree **racine)
  {
	  TBTree	*clecur	=	this;

	  while (clecur){
		  if (*ValKey > *(clecur->GetFils())){
			  // Supérieur => Aller à Droite
			  if (clecur->NdD){
				  clecur	=	clecur->Fd();
			  }else{
				  // On ne peut plus aller à Droite => la clé n'existe pas !
				  return NULL;
			  }
		  }else if (*ValKey < *(clecur->GetFils())){
			  // Inférieur => Aller à Gauche
			  if (clecur->NdG){
				  clecur	=	clecur->Fg();
			  }else{
				  // On ne peut plus aller à Gauche => la clé n'existe pas !
				  return NULL;
			  }
		  }else{
			  // On a trouvé la clé en clecur
			  break;
		  }
	  }
	  return clecur;
  }
  ////////////////////////////////////////////////////////////////////////////
  //																		//
  // Fonction de remplacement d'une clé existante dans un AVL par une autre	//
  // valeur. Cette fonction reste à valider !!!!!!!!!!!!!					//
  //																		//
  // ATTENTION à l'issue du remplacement de OldKey Par newKey, les attributs//
  // de NewKey suivent OldKey, ce qui signifie que le Node est reclassé mais//
  // conserve ses attributs dont le n° de Node "n°23" alors que la clé est	//
  // maintenant 15.0. A manier selon convenances.							//
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: RepKey(TContenu *OldKey, TContenu *NewKey, TBTree **racine)
  {
	  TBTree	*clecur	=	*racine, *clenew;
	  short		Retour;
	  TKeyObj	*SavObj;

	  // 1ère étape: On recherche la clé, ce qui est indispensable
	  // si l'on veut la rempplacer.
	  // Remarque: cette fonction ne fait pas d'insertion si la clé
	  // OldKey est inexistante.
	  if (!(clecur = SearchKey(OldKey, racine))){
		  // Pas de OldKey dans l'arbre => opération impossible
		  return KO;
	  }
	  SavObj	=	(TKeyObj *)clecur->fils;

	  // Si on arrive ICI c'est que OldKey Existe.
	  // On peut donc tenter le remplacement

	  // Recherche de NewKey, car si elle existe, on sera obligés
	  // d'effectuer un DelKey, suivi d'un InsKey. En effet, dans ce
	  // cas la structure de l'AVL risque de changer car on aura une
	  // ligne "double" sous le clé NewKey, par contre le Node OldKey
	  // va disparaître. On aura donc physiquement 1 élément de moins
	  if (clenew = SearchKey(NewKey, racine)){
		  TBTree	*newcle;
		  TKeyObj	*TkO;
		  TList		*atts = new TList();

		  newcle	=	new TBTree();
		  atts->Append(new TString("2nde ligne de même valeur"));

		  TkO		=	new TKeyObj(NewKey, atts);
		  // Effectuer un DelKey(OldKey), suivi d'un InsKey(NewKey)
		  DelKey(OldKey, racine);
		  Retour = (*racine)->InsKey(newcle, TkO, racine);
		  return OK;
	  }

	  // Selon que la nouvelle clé est in férieure ou supérieure à
	  // l'ancienne, on effectue la recherche vers la fin ou vers le
	  // début:

	  // On détruit juste la valeur de clé qui sera remplacée par NewKey
	  // laquelle ne sera pas détruite en sortie.
	  // Par contre, la liste d'attributs associés au Node ne change pas.
	  // La liste de lignes (de listes) est toujours intacte puisque ce sont
	  // les caractéristiques de Node et non la valeur de son Index

	  // Une autre solution est deconstruire une nouvelle liste de listes
	  // ou l'on met ce que l'on veut avant l'appel à la présente fonction
	  // et que l'on copiera dans le Node Remplacé!!!

	  TAtom	*ac	=	(TAtom *)clecur;
	  if (*NewKey < *OldKey){
		  TAtom	*ap	=	(TAtom *)clecur->op;

		  while ((ap) && (*  (   ((TKeyObj *)(ap->fils))->GetFils()   ) > (*NewKey))){
			  // Echanger le pointeur contenu dans ap pour le mettre dans
			  // ac, le pointeur contenu de clecur restant disponible pour
			  // la fin de l'algorithme.
			  ac->fils	=	ap->fils;
			  ac	=	ap;
			  ap	=	ap->op;
		  }
		  // Arrivé là, soit on a passé le début de liste et ap est NULL
		  // ce qui signifie alors que NewKey devient le 1er élément
		  // et c'est donc ac qui récupère le pointeur NewKey
		  // Soit ap n'est pas NULL, et cela signifie que la clé de ap est
		  // la 1ère à être < à NewKey, ce qui signifie alors que ap ne bouge
		  // pas et que ac prend le pointeur NewKey.
		  // Donc dans les 2 cas, c'est l'Atome 'ac' qui récupère le TContenu
		  // NewKey.
		  // Remarque: cela reste à vérifer, mais normalement, ni la structure
		  // de l'AVL, ni la TList ne changent. Même les 'Duals', VelKey et LsAtt
		  // restent inchangés. C'est juste un échange de fils dans la liste
		  // principale. Or comme le 'TBTree' est physiquement identique au
		  // TAtom, car dérivé de lui, tout reste Ok, car c'est juste les fils
		  // des TAtom qui ont été permutés (donc les TKeyObj).
		  ac->fils	=	SavObj;
		  // Autre remarque: même si ac et clecur sont identiques, cela signifie
		  // simplement que ac->op est toujours inférieur à NewKey bien que
		  // NewKey soit < OldKey, et dans ce cas la nouvelle clé reste au même
		  // endroit. Il faut simplement penser à deleter OldKey en fin d'algo
	  }else
	  if (*NewKey > *OldKey){
		  TAtom	*as	=	(TAtom *)clecur->os;

		  while ((as) && (*(as->fils) < (*NewKey))){
			  // Echanger le pointeur contenu dans ap pour le mettre dans
			  // ac, le pointeur contenu de clecur restant disponible pour
			  // la fin de l'algorithme.
			  ac->fils	=	as->fils;
			  ac	=	as;
			  as	=	as->os;
		  }
		  ac->fils	=	SavObj;
	  }else{
		  ac->fils	=	SavObj;
	  }
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Destruction d'une clé dans un Arbre AVL.								//
  // On passe un TContenu qui contient l'objet de Valeur de clé à rechercher//
  // pour destruction.														//
  ////////////////////////////////////////////////////////////////////////////
  short	TBTree :: DelKey(TContenu *DelKey, TBTree **racine)
  {
	  short	Retour	=	OK;
	  TBTree	*X	=	NULL,
				*Y	=	NULL,
				*Z	=	NULL,
				*V	=	NULL,
				*W	=	NULL,
				*u,	*x,	*v,
				*clecur	=	*racine,
				*DelLeaf;

	  // 1ère étape: On recherche la clé:
	  if (!(clecur = SearchKey(DelKey, racine))){
		  // Arbre Vide
		  return KO;
	  }
	  // Maintenant, on recherhe la feuille le + à droite du
	  // Sous-Arbre Gauche qui va venir en lieu et place du Node.
	  // Si on a pas de Sous-Arbre Gauche, on recherche la feuille
	  // la plus à Gauche du Sous-Arbre Droite
	  // trouvé. Si le Node trouvé est déjà une feuille, elle sera
	  // simplement supprimée.
	  DelLeaf	=	clecur;
	  // -- v			=	DelLeaf;

	  if (DelLeaf->Fg()){
		  DelLeaf = clecur->Fg();
		  while (DelLeaf->Fd()) DelLeaf = DelLeaf->Fd();
		  // -- if (DelLeaf->Fg()) v = DelLeaf->Fg(); else v = DelLeaf;
	  }else if (DelLeaf->Fd()){
		  DelLeaf = clecur->Fd();
		  while (DelLeaf->Fg()) DelLeaf = DelLeaf->Fg();
		  // -- if (DelLeaf->Fd()) v = DelLeaf->Fd(); else v = DelLeaf;
	  }
	  x			=	DelLeaf->p;	// -- x			=	v->p;

	  // Initialement, si DelLeaf est Fils Gauche de x, la feuille supprimée
	  // est dans le sous-arbre Gauche de x, u est alors positionné comme
	  // fils Droit de x.
	  // Par ailleurs:
	  // Initialement, v est fils de u, soit à Droite, si u est à gauche de
	  // x, soit à Gauche, si u est à droite de x
	  //
	  // Cela permet d'assurer que les Rotations Simples (x, u) auront
	  // une signification, ou bien (lorsque v est non null), que les
	  // rotations doubles (x, u, v) en auront une:
	  if (x){
		  // Factoriser le choix de u,v en fonction de x et de DelLeaf
		  if (x->Fg() == DelLeaf){
			  u = x->Fd();
			  // u est à Droite de x, donc v est à Gauche de u
			  if (u) v = u->Fg(); else v = NULL;
		  }else {
			  u = x->Fg();
			  // u est à Gauche de x, donc v est à Droite de u
			  if (u) v = u->Fd(); else v = NULL;
		  }
	  }

	  DelLeaf->LsA--;

	  // Ensuite on remonte à la recherche du déséquillibre ne partant
	  // de x
	  // Comme u est le père de la feuille déplacée/détruite, si il n'a plus
	  // de fils on met sa profondeur à 0, poour intialiser la remontée.
	  // Si la profondeur du père ne change pas l'arbre reste AVL
	  while (x){
		  if (
			  ((x->NdG) && (x->NdD) && (abs(x->Fg()->LsA - x->Fd()->LsA) > 1))
			 ){
			  // On a un déséquillibre:
			  if (x->NdG == u){	// -- (x->NdG != v)
				  // La suppression a été effectuée dans le sous-arbre Droit de 'x'
				  if (GetLevel(u->Fg()) == GetLevel(x) - 3){
					  // -- RotateLeftAndRight(x, u, u->Fd(), racine);
					  RotateLeftAndRight(x, u, v, racine);

					  // Mise à jour du niveau de x en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  x->SetLevel();
					  u->SetLevel();
					  v->SetLevel();
					  
					  // on continue
					  // ++ On sait que (u,v) restent sur l'opposé du chemin
					  // de suppression de la feuille, simplement, la double
					  // rotation inverse u et v, ET, comme on remonte d'un niveau
					  // il faut réévaluer les pointeurs x,u,v
					  x	=	v->p;
					  if (x){
						  // Factoriser le choix de u,v en fonction de x et de v
						  // car ce bout de code revient souvent
						  if (x->Fg() == v){
							  u	=	x->Fd();
							  if (u) v = u->Fg(); else v = NULL;
						  }else{
							  u =	x->Fg();
							  if (u) v = u->Fd(); else v = NULL;
						  }
					  }
					  continue;	// fin ++
				  }else{
					  // une rotation simple Droite rétablit l'équillibre:
					  SimpleRotateRight(x, u, racine);
					  u->LsA++;
					  // Mise à jour du niveau de x en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  if (x->SetLevel()) break;
					  // Mise à jour du niveau de u en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  //u->SetLevel();
					  //if (u->SetLevel()) break; // fini OK
				  }
			  }else{
				  // La suppression a été effectuée dans le sous-arbre Gauche de 'x'
				  if (GetLevel(u->Fd()) == GetLevel(x) - 3){
					  // -- RotateRightAndLeft(x, u, u->Fg(), racine);
					  RotateRightAndLeft(x, u, v, racine);

					  x->SetLevel();
					  u->SetLevel();
					  v->SetLevel();
					  // on continue
					  // ++ On sait que (u,v) restent sur l'opposé du chemin
					  // de suppression de la feuille, simplement, la double
					  // rotation inverse u et v, ET, comme on remonte d'un niveau
					  // il faut réévaluer les pointeurs x,u,v
					  x	=	v->p;
					  if (x){
						  if (x->Fg() == v){
							  u	=	x->Fd();
							  if (u) v = u->Fg(); else v = NULL;
						  }else{
							  u =	x->Fg();
							  if (u) v = u->Fd(); else v = NULL;
						  }
					  }
					  continue;	// fin ++
				  }else{
					  // une rotation simple Droite rétablit l'équillibre:
					  SimpleRotateLeft(x, u, racine);
				  	  u->LsA++;

					  // Mise à jour du niveau de x en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  if (x->SetLevel()) break;
					  // Mise à jour du niveau de u en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  //u->SetLevel();
					  //if (u->SetLevel()) break; // fini OK
					  // le break induit un bug ici car on peut être amené à propager la maj du LsA break; // fini OK
				  }
			  }
		  }else{
			  // MàJ du niveau du sous Arbre:
			  // Si la fonction retourne VRAI c'est qu'il n'y a pas eu
			  // besoin d'ajustement de hauteur, alors on arrête, ce qui
			  // fait qu'il n'y a qu'en cas de ROTATION double que l'on itère:
			  if (x->SetLevel()) break;
			  //x->SetLevel();
		  }
		  // On a pas de u. OR, u est sencé être le Node fils de x opposé au côté
		  // de la suppression.
		  // Si u est NULL c'est que le côté opposé est vide.
		  // on prend alors le fils de x différent de la valeur précédente de x
		  if (x->p){
			  if (x->p->Fg() == x){
				  u = x->p->Fd();
				  if (u) v = u->Fg();
			  }else{
				  u = x->p->Fg();
				  if (u) v = u->Fd();
			  }
		  }else{
			  u = v = NULL;
		  }
		  x	=	x->p;
	  }
	  // La feuille à effacer est DelLeaf
/*	  if (DelLeaf != clecur){
		  // On met DelLeaf à la place du Node clecur
		  if (clecur->Fg()){
			  // Si on a qq chose à gauche on est parti à gauche de la
			  // clé à remplacer extrème droite de la gauche
			  if ((DelLeaf->p) && (DelLeaf->p != clecur)){
				  DelLeaf->p->NdD	=	DelLeaf->Fg();
				  if (DelLeaf->NdG) DelLeaf->Fg()->p = DelLeaf->p;
			  }
			  if (clecur->p){
				if (clecur->p->NdD == clecur){
					clecur->p->NdD = DelLeaf;
				}else{
					clecur->p->NdG = DelLeaf;
				}
			  }
		  }else if (clecur->Fd()){
			  // Si on a qq chose à droite on est parti à droite de la
			  // clé à remplacer extrème droite de la gauche
			  if ((DelLeaf->p) && (DelLeaf->p != clecur)){
				  DelLeaf->p->NdG	=	DelLeaf->Fd();
				  if (DelLeaf->NdG) DelLeaf->Fg()->p = DelLeaf->p;
			  }
			  if (clecur->p){
				  if (clecur->p->NdG == clecur){
					  clecur->p->NdG = DelLeaf;
				  }else{
					  clecur->p->NdD = DelLeaf;
				  }
			  }
		  }

		  // Le fils Gauche de DelLeaf prend celui de clecur puisqu'il le remplace
		  if (clecur->NdG != DelLeaf){
			  DelLeaf->NdG	=	clecur->NdG;
			  if (DelLeaf->NdG) DelLeaf->Fg()->p = DelLeaf;
		  }//
		  // @@@@@ sinon DelLeaf->NdG reste identique à lui-même !!! else DelLeaf->NdG	=	NULL;

		  // Le fils Droite de DelLeaf prend celui de clecur puisqu'il le remplace
		  if (clecur->NdD != DelLeaf){
			  DelLeaf->NdD	=	clecur->NdD;
			  if (DelLeaf->NdD) DelLeaf->Fd()->p = DelLeaf;
		  }// else DelLeaf->NdD	=	NULL;
		  // @@@@@  sinon DelLeaf->NdD reste identique à lui-même !!! 

		  DelLeaf->p	=	clecur->p;
		  DelLeaf->LsA		=	clecur->LsA;
		  // Inutile de détacher clecur de la liste des clés:
		  // car DelLeaf est soit le précédent, soit le suivant
		  // dans la liste. Il suffit donc de supprimer clecur

		  // Le code suivant ne doit être mis que lorsque DelLeaf!=clecur
		  // Car dans ce cas on a modifié tous les pointeurs de référence
		  // alors que lorsque l'on fait le delete clecur simple
		  // c'est le destructeur qui se charge de ce code.
		  clecur->NdG	=	clecur->NdD		= clecur->p	=	NULL;

		  if (clecur == (*racine)) *racine = DelLeaf;
	  }else{
		  if (clecur == (*racine)) *racine = NULL;
	  }
	  // Maintenant, on peut détruire clecur
	  delete clecur;*******/

	  // Déplacer 'DelLeaf' et détruire 'clecur'
	  DelMovLeaf(clecur, DelLeaf, racine);

	  return OK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Cette fonction effectue les tâches suivantes:							//
  // A partir du Node à effacer: 'clecur':									//
  // Remplace clecur (Node à détruire) par DelLeaf, puis supprime clecur.	//
  //																		//
  // Deux cas de figure se posent:											//
  // 1: la clé à détruire 'clecur' est une feuille. Dans ce cas aucun		//
  //    traitement supplémentaire n'est requis en dehors de la destruction	//
  //    de la feuille elle même.											//
  //    SI 'clecur' est égal à 'DelLeaf', on a forcément affaire à une		//
  //    feuille.															//
  //																		//
  // 2: la clé à détruire 'clecur' n'est pas une feuille, ce qui est		//
  //    possible dans les arbres AVL qui contrairement aux arbres AB ont	//
  //    des clé en dehors du dernier niveau.								//
  //    Dans ce second cas, un certain nombre de tâches supplémentaires		//
  //    sont nécessaires.													//
  //																		//
  // - Rechercher le + grand élément du sous-arbre Gauche de 'clecur'		//
  //   (ordre dit "infixe"), donc le plus en bas et à droite du sous-arbre	//
  //   Gauche. OU, à défaut, c'est à dire si 'clecur' ne possède pas de		//
  //   sous-arbre Gauche, rechercher le + petit élément du sous-arbre Droit	//
  //   c'est à dire le + petit élément strictement suppérieur à 'clecur'.	//
  //   COMME 'clecur' est amenné à disparaître, c'est cette feuille qui va	//
  //   venir remplacer 'clecur', puis une fois remplacé, clecur sera détruit//
  //   Le Node ainsi trouvé sera nommé 'DelLeaf' passé en paramètre.		//
  //   SI 'DelLeaf' est égal à 'clecur', c'est que clecur est une feuille.	//
  //																		//
  // - Modification des liens concernant 'DelLeaf' et 'clecur'.				//
  //   'DelLeaf' doit remplacer 'clecur', puis les liens de 'clecur' doivent//
  //   être supprimés avant de détruire physiquement 'clecur'..				//
  //   Dans le cas où 'DelLeaf' est égal à 'clecur', on a rien à modifier	//
  //   car la sppression "standarde" du TNode se débrouille avec les		//
  //   pointeurs de référence.												//
  //																		//
  // Lorsque 'clecur' est différent de 'DelLeaf' on peut avoir plusieurs	//
  // cas de figure:															//
  // 1: 'DelLeaf' est un fils "direct" de 'clecur'. Cela signifie qu'il n'y	//
  //    a pas de sous-arbre droit (resp sous-arbre Gauche), à 'clecur->Fg'	//
  //    (resp 'clecur->Fd'), ou, encore que la recherche "infixe" se finit	//
  //    dès le fils de 'clecur'.											//
  //    Dans ce cas, 'clecur' ne peut pas être une feuille !				//
  //    Par contre, 'DelLeaf' peut être une feuille ou pas selon le cas.	//
  //    Plus précisemment, DelLeaf est une feuille si elle n'a pas de fils	//
  //    Gauche (resp Droit), puisque l'on sait qu'elle n'a pas de fils Droit//
  //    (resp Gauche).														//
  //																		//
  //																		//
  // 2: 'DelLeaf' est différent de 'clecur->Fg' (resp 'clecur->Fd'). Cela	//
  //    signifie, qu'il y a bien eu une recherche "infixe", plus ou moins	//
  //    "profonde".															//
  //    Dans ce cas, on est sûrs que 'celcur' n'est pas une feuille !!		//
  //    Quant à 'DelLeaf' cela peut ou non être une feuille, selon qu'elle	//
  //    possède un sous-arbre Gauche ou non (cet éventuel sous-arbre ayant	//
  //    une profondeur maximum de 1 soit Lsa==0). C'est une feuille si il	//
  //    n'y a pas de fils gauche, soit 'DelLeaf->Fg == NULL').				//
  //																		//
  // A: dans le cas 1, les modifications de références des pointeurs doivent//
  //    être les suivantes:													//
  //    1- Le père de 'DelLeaf' devient le père de 'clecur'.				//
  //    2- Symétriquement, le fils de 'clecur->pere' (Gauche ou droit selon)//
  //       doit devenir 'DelLeaf'.											//
  //    3- Dans le cas où 'clecur' possède un fils Gauche, cela signifie	//
  //       que 'DelLeaf' est forcément à gauche de 'clecur' car la recherche//
  //       "Infixe" commence toujours par la Gauche de 'clecur' si elle		//
  //       existe. Comme 'DelLeaf' est alors "fils direct Gauche" de		//
  //       'clecur', on laisse alors inchangé le sous-arbre Gauche de		//
  //       'DelLeaf' qui a juste remonté d'un niveau à la place de 'clecur'.//
  //    4- Par contre, le fils Droit de 'DelLeaf' (resp Gauche), lui doit	//
  //       être mis à jour pour pointer sur 'clecur->Fd' (resp clecur->Fg)	//
  //    5- Symétriquement, le père du fils droit de 'clecur',				//
  //       'clecur->Fd->p' doit alors pointer sur 'DelLeaf'.				//
  //    Rem: question niveau, comme on a pas été capable de trouver un sous	//
  //         arbre droit (resp Gauche) à 'DelLeaf', cela implique que son	//
  //         sous-arbre, si il existe, ne peut pas exéder 1 de profondeur	//
  //         'DelLeaf->Fg->Lsa <= 0', car si il en était autrement, commme	//
  //         'DelLeaf->Fd == NULL <=> DelLeaf->Fd->Lsa = -1, on aurait une	//
  //         différence de niveau entre 'DelLeaf->Fg->Lsa' et				//
  //         'DelLeaf->Fg->Lsa' de + de 2 et l'arbre ne serait pas AVL.		//
  //         OR, on part d'un arbre AVL!!. En conclusion, à Gauche de		//
  //         'DelLeaf', on a soit une feuille, soit rien ! mais pas + d'un	//
  //         étage. Le niveau de 'DelLeaf' peut être soit 0, soit 1.		//
  //																		//
  //    3b-Dans le cas où 'clecur' ne possède pas de fils Gauche, cela veut	//
  //       dire que l'on a recherché le + petit dans le sous-arbre droit de	//
  //       'clecur', et qu'on a pas trouvé de sous-arbre Gauche dans		//
  //       'clecur->Fd', càd que 'clecur->Fd->Fg == NULL' (on est dans le	//
  //       cas 1, où 'DelLeaf' est "fils direct" de 'clecur.').				//
  //       Dans ce cas, c'est le sous-arbre droit de 'DelLeaf' qui reste	//
  //       inchangé, alors que son sous-arbre Gauche devient celui de clecur//
  //       Pour le reste on a le même traitement que 1,2,3,4,5 ci dessus.	//
  //																		//
  // B: 'DelLeaf' n'est pas "fils direct" de 'clecur':						//
  //    Il peut néanmoins être ou non une feuille. Quoi qu'il en soit, les	//
  //    tâches suivantes sont nécessaires:									//
  //																		//
  //    1: Le fils Droit de 'DelLeaf->p', ou 'DelLeaf->p->Fd' devient		//
  //       'DelLeaf->Fg'. Dans le cas où la recherche s'est effectuée dans	//
  //       le sous-arbre Gauche de 'clecur' (+ grand élément du sous-arbre	//
  //       Gauche), DelLeaf ne possède plus de fils Droit (puisque la		//
  //       recherche s'est arrêtée), mais il peut posséder un fils Gauche	//
  //       (pas + d'un pour que l'arbre soit AVL). Or une fois que l'on va	//
  //       avoir remonté 'DelLeaf' à la place de 'clecur', il faut que cet	//
  //       ancien fils Gauche de 'DelLeaf' ne disparaisse pas. Il doit donc	//
  //       être mis sous 'DelLeaf->p->Fd' (resp, DelLeaf->p->Fg doit devenir//
  //       'DelLeaf->Fd' si l'on a exploré le + petit elt du sous arbre		//
  //       Droit).															//
  //    2: Symétriquement, 'DelLeaf->Fg->p = DelLeaf->p' (resp				//
  //       'DelLeaf->Fd->p = DelLeaf->p').									//
  //	ATTENTION, ce code doit être fait avant de "dénaturer" le pointeur	//
  //    'DelLeaf->p'.														//
  //    3: Le père de 'DelLeaf' doit pointer sur le père de 'clecur', soit	//
  //       'DelLeaf->p = clecur->p'.										//
  //    4: Symétriquement, le fils Droit (resp Gauche) de 'clecur->p', soit	//
  //       'clecur->p->Fd = DelLeaf' (resp 'clecur->p->Fg = DelLeaf').		//
  //    5: 'DelLeaf->Fg' (resp 'DelLeaf->Fd), doit pointer sur clecur->Fg,	//
  //         soit 'DelLeaf->fg=clecur->Fg' (resp 'DelLeaf->fd = clecur->Fd')//
  //       selon qu'on est partis à Gauche (resp à Droite) dans la			//
  //       recherche inffixe.												//
  //    6: Symétriquement, 'clecur->Fg->p = DelLeaf' (resp					//
  //       'clecur->Fd->p = DelLeaf').										//
  //    7: Enfin, 'DelLeaf->Fd' doit devenir 'celcur->Fd', soit:			//
  //       'DelLeaf->Fd = clecur->Fd' (resp DelLeaf->Fg = celcur->Fg')		//
  //    8: Symétriquement, 'clecur->Fd->p = DelLeaf' (resp					//
  //       'clecur->Fg->p = DelLeaf').										//
  //																		//
  //																		//
  // Remarque importante:													//
  // Comme 'DelLeaf' a forcément un niveau LsA à 0, ou bien à 1, si il y a	//
  // un Node "opposé" (puisque l'on part du principe que l'arbre est AVL).	//
  // La "remontée" de 'DelLeaf'												//
  // Alors, puisque l'on commence la remontée par 'x = DelLeaf->p', celui-ci//
  // peut avoir un niveau de LsA == 1, ou bien 2 ou encore 3 si x->Fd		//
  // possède un LsA à 2, ce qui est possible, car dans ce cas entre x->Fg	//
  // et x->Fd, on a une diffrérence de x->Fg->LsA == 1 x->Fd->LsA == 2 et	//
  // x->LsA == 3.															//
  // Le déplacement de 'DelLeaf' peut ou non "baisser" le niveau de x->LsA.	//
  // Par contre, il laisse intacts les niveau des éventuels sous-arbres en	//
  // dessous. Comme on commence la mise à jour des LsA à partir de x,		//
  // x = DelLeaf->p, cela ne doit pas poser de problèmes.					//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: DelMovLeaf(TBTree *clecur, TBTree *DelLeaf, TBTree **racine)
  {
	  // La feuille à "déplacer" est DelLeaf
	  if (DelLeaf != clecur){

		  if ((DelLeaf->p) && (DelLeaf->p != clecur)){
			  // Le sous-arbre Gauche/Droit était non-vide (cas B)
			  if (clecur->Fg()){
				  // Recherche "Infixe" Gauche.
				  DelLeaf->p->NdD	=	DelLeaf->Fg();				// mise à jour B1
				  if (DelLeaf->NdG) DelLeaf->Fg()->p = DelLeaf->p;	// mise à jour B2
			  }else if (clecur->Fd()){
				  // Recherche "Infixe" Droite.
				  DelLeaf->p->NdG	=	DelLeaf->Fd();				// mise à jour B1
				  if (DelLeaf->NdG) DelLeaf->Fg()->p = DelLeaf->p;	// mise à jour B2
			}
		  }
		  DelLeaf->p	=	clecur->p;								// mise à jour B3/A1
		  if (clecur->p){
			  if (clecur->p->NdG == clecur){
				  clecur->p->NdG = DelLeaf;							// mise à jour B4/A2
			  }else{
				  clecur->p->NdD = DelLeaf;							// mise à jour B4/A2
			  }
		  }
		  // Rem: dans le cas A où 'DelLeaf' est "fils direct" de 'clecur'
		  //      pn passera par un des 2 tests suivants mais pas par les 2
		  if (clecur->NdG != DelLeaf){
			  DelLeaf->NdG	=	clecur->NdG;						// mise à jour B5/A4
			  if (DelLeaf->NdG) DelLeaf->Fg()->p = DelLeaf;			// mise à jour B6/A5
		  }
		  if (clecur->NdD != DelLeaf){
			  DelLeaf->NdD	=	clecur->NdD;						// mise à jour B7/A4
			  if (DelLeaf->NdD) DelLeaf->Fd()->p = DelLeaf;			// mise à jour B8/A5
		  }
		  DelLeaf->LsA		=	clecur->LsA;
		  // Rem: ICI, il est inutile de détacher clecur de la liste des clés,
		  // car 'DelLeaf' est soit le précédent, ou le suivant dans la liste,
		  // par rapport à 'clecur' Il suffit donc de supprimer clecur.
		  // Par contre, on met les pointeurs G, D et pere à NULL, afin que le
		  // destructeur n'essaye pas de modifier les références que l'on vient
		  // de préparer.
		  clecur->NdG	=	clecur->NdD		= clecur->p	=	NULL;
		  // Dans le cas où la racine était 'clecur', elle devient 'DelLeaf'
		  if (clecur == (*racine)) *racine = DelLeaf;
	  }else{
		  // Dans le cas où la racine était 'clecur', elle devient NULL car il
		  // n'y a pas de Node qui vient remplacer 'clecur' qui était le
		  // dernier Node de l'arbre.
		  if (clecur == (*racine)) *racine = NULL;
	  }
	  // Maintenant, on peut détruire clecur:
	  delete clecur;
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Destruction d'une clé et de ses attributs (lignes de tables) associés	//
  // dans un Arbre AVL.														//
  // Cette fonction est une nouvelle méthode du 05/07/2002, qui apporte les	//
  // modifications suivantes par rapport à la méthode précédente (renommée	//
  // en DelKeyOld):															//
  // La destruction du Node 'clecur', avec éventuel déplacement du Node		//
  // "Infixe" en remplacement de 'clecur' (le Node infixe est le Node de +	//
  // grande clé inférieure à la clé contenue dans le Node 'clecur', ou à	//
  // défaut, le Node de + petite valeur et suppérieure à la valeur de la	//
  // clé de 'clecur'), est faite AVANT la remontée et les éventuelles		//
  // rotations de rééquillibrage.											//
  //																		//
  // Dans l'ancienne fonction, le fonctionnement général était le même, MAIS//
  // la destruction effective était faite en fin de fonction.				//
  //																		//
  // Ce qui a ammené à cette modification est le constat d'un BUG qui se	//
  // manifestait après "moulte" insertions/suppressions.					//
  // On ne sait pas pour l'instant à quoi est lié ce BUG, mais il semble	//
  // plus simple et/ou plus facile à comprendre l'algorithme, lorsque la	//
  // suppression est faite au début.										//
  // En effet, si l'on fait la suppression en fin d'algorithme, comme les	//
  // rotations ont déjà eu lieu, le déplacement du Node 'DelLeaf' et les	//
  // modifications des pointeurs de référence s'effectuent sur des			//
  // emplacements qui si il y a déjà eu BUG ne sont pas forcément celles que//
  // l'on attend. En effet, en début d'algorithme, on regarde si le node à	//
  // déplacer est dans le sous-arbre Gauche, si il possède ou non un		//
  // "chemin infixe" ... MAIS cela suppose qu'après ROTATION ces éléments	//
  // soient toujours VRAIS. Ce qui normalement devrait être le cas si il n'y//
  // avait aucun BUG. MAIS, dans le cas contraire, il devient très difficile//
  // de savoir d'où vient le problème.										//
  // ALORS qu'avec la nouvelle méthode, il y a 2 étapes bien distinctes:	//
  // - Le repérage, et le déplacement/suppression du Node,					//
  // - Puis enfin, la remontée avec les rotations.							//
  ////////////////////////////////////////////////////////////////////////////
  short	TBTree :: DelKeyOld(TContenu *DelKey, TBTree **racine)
  {
	  short	Retour	=	OK;
	  TBTree	*X	=	NULL,
				*Y	=	NULL,
				*Z	=	NULL,
				*V	=	NULL,
				*W	=	NULL,
				*u,	*x,	*v,
				*clecur	=	*racine,
				*DelLeaf;
	  short		flgG;		// Flag Gauche=VRAI si DelLeaf était à Gauche de son père

	  // 1ère étape: On recherche la clé a effacer = clecur
	  if (!(clecur = SearchKey(DelKey, racine))){
		  // Arbre Vide ou bien clé inexistante
		  return KO;
	  }
	  // Recherche de 'DelLeaf', Node "Infixe" pour remplacer 'clecur':
	  DelLeaf	=	clecur;
	  if (DelLeaf->Fg()){
		  flgG	=	1;
		  // Essai de l'ordre "infixe" Droit en patant du Node Gauche
		  DelLeaf = clecur->Fg();
		  while (DelLeaf->Fd()){
			  DelLeaf = DelLeaf->Fd();
			  if (flgG){
				flgG	=	0;
			  }
		  }
	  }else
	  if (DelLeaf->Fd()){
		  flgG	=	0;
		  // Essai de l'ordre "infixe" Gauche en patant du Node Droit
		  DelLeaf = clecur->Fd();
		  while (DelLeaf->Fg()){
			  DelLeaf = DelLeaf->Fg();
			  if (!flgG){
				flgG	=	1;
			  }
		  }
	  }
	  // Fixer le point de départ de la remontée comme père de DelLeaf
	  // (avant déplcement). Et si il arrive que DelLeaf soit fils de
	  // clecur, dans ce cas c'est lui-même qui servira de point départ
	  if (DelLeaf->p != clecur){
		  x			=	DelLeaf->p;
	  }else{
		  x			=	DelLeaf;
	  }
	  // Déplacer 'DelLeaf' et détruire 'clecur'
	  DelMovLeaf(clecur, DelLeaf, racine);

	  // Initialisation de U et V
	  if (x){
		  // Factoriser le choix de u,v en fonction de x et de DelLeaf
		  if (flgG){
			  u = x->Fd();
			  // u est à Droite de x, donc v est à Gauche de u
			  if (u) v = u->Fg(); else v = NULL;
		  }else {
			  u = x->Fg();
			  // u est à Gauche de x, donc v est à Droite de u
			  if (u) v = u->Fd(); else v = NULL;
		  }
	  }
	  // ------------------------
	  // Boucle de rééquillibrage:
	  // ------------------------
	  while (x){
		  if (((x->NdG) && (x->NdD) && (abs(x->Fg()->LsA - x->Fd()->LsA) > 1))){
			  // On a un déséquillibre:
			  if (x->NdG == u){
				  // La suppression a été effectuée dans le sous-arbre Droit de 'x'
				  if (GetLevel(u->Fg()) == GetLevel(x) - 3){
					  RotateLeftAndRight(x, u, v, racine);
					  // Mise à jour du niveau de x en fonction des niveaux de ses
					  // sous-arbres gauche et droite
					  x->SetLevel();
					  u->SetLevel();
					  v->SetLevel();
					  // on continue
					  // ++ On sait que (u,v) restent sur l'opposé du chemin
					  // de suppression de la feuille, simplement, la double
					  // rotation inverse u et v, ET, comme on remonte d'un niveau
					  // il faut réévaluer les pointeurs x,u,v
					  x	=	v->p;
					  if (x){
						  // Factoriser le choix de u,v en fonction de x et de v
						  // car ce bout de code revient souvent
						  if (x->Fg() == v){
							  u	=	x->Fd();
							  if (u) v = u->Fg(); else v = NULL;
						  }else{
							  u =	x->Fg();
							  if (u) v = u->Fd(); else v = NULL;
						  }
					  }
					  continue;	// fin ++
				  }else{
					  // une rotation simple Droite rétablit l'équillibre:
					  SimpleRotateRight(x, u, racine);
					  // Mise à jour du niveau de x en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  x->SetLevel();
					  // Mise à jour du niveau de u en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  u->SetLevel();
					  break; // fini OK
				  }
			  }else{
				  // La suppression a été effectuée dans le sous-arbre Gauche de 'x'
				  if (GetLevel(u->Fd()) == GetLevel(x) - 3){
					  // -- RotateRightAndLeft(x, u, u->Fg(), racine);
					  RotateRightAndLeft(x, u, v, racine);
					  x->SetLevel();
					  u->SetLevel();
					  v->SetLevel();
					  // on continue
					  // ++ On sait que (u,v) restent sur l'opposé du chemin
					  // de suppression de la feuille, simplement, la double
					  // rotation inverse u et v, ET, comme on remonte d'un niveau
					  // il faut réévaluer les pointeurs x,u,v
					  x	=	v->p;
					  if (x){
						  if (x->Fg() == v){
							  u	=	x->Fd();
							  if (u) v = u->Fg(); else v = NULL;
						  }else{
							  u =	x->Fg();
							  if (u) v = u->Fd(); else v = NULL;
						  }
					  }
					  continue;	// fin ++
				  }else{
					  // une rotation simple Droite rétablit l'équillibre:
					  SimpleRotateLeft(x, u, racine);
					  // Mise à jour du niveau de x en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  x->SetLevel();
					  // Mise à jour du niveau de u en fonction des niveaux de ses
					  // sous-arbres gauches et droite
					  u->SetLevel();
					  break; // fini OK
				  }
			  }
		  }else{
			  // MàJ du niveau du sous Arbre:
			  // Si la fonction retourne VRAI c'est qu'il n'y a pas eu
			  // besoin d'ajustement de hauteur, alors on arrête, ce qui
			  // fait qu'il n'y a qu'en cas de ROTATION double que l'on itère:
			  if (x->SetLevel()) break;
		  }
		  // On a pas de u. OR, u est sencé être le Node fils de x opposé au côté
		  // de la suppression.
		  // Si u est NULL c'est que le côté opposé est vide.
		  // on prend alors le fils de x différent de la valeur précédente de x
		  if (x->p){
			  if (x->p->Fg() == x){
				  u = x->p->Fd();
				  if (u) v = u->Fg();
			  }else{
				  u = x->p->Fg();
				  if (u) v = u->Fd();
			  }
		  }else{
			  u = v = NULL;
		  }
		  x	=	x->p;
	  }
	  return OK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Insertion d'une clé dans un Arbre AVL.									//
  // Les méthodes de rotation Communes à l'insertion et l'effacement de clé	//
  // ont été factorisées.													//
  // Lorsque la clé existe déjà, la "ligne" (liste d'attributs de TkO), est	//
  // ajoutée sous la clé existante, ce qui permet les valeurs multiples.	//
  //																		//
  // La fonction retourne une des valeurs suivantes:						//
  // - OK		: ok, la clé a été insérée									//
  // - KO		: erreur, l'insertion a planté								//
  // - ADD_ATT	: la clé existait déjà, on a donc simplement ajouté les		//
  //			  attributs de TkO (une ligne de table) sous la clé de		//
  //			  valeur TkO->ValKey.										//
  ////////////////////////////////////////////////////////////////////////////
  short	TBTree :: InsKey(TBTree *newcle, TKeyObj *TkO, TBTree **racine)
  {
	  short	Retour	=	OK;
	  TBTree	*X	=	NULL,
				*Y	=	NULL,
				*Z	=	NULL,
				*V	=	NULL,
				*W	=	NULL,
				*u,	*x,	*v,
				*clecur	=	this;

	  TList		*lsnds;

	  // La première partie consiste soit:
	  // - à insérer la seule est unique clé, car l'arbre est vide.
	  // - à rechercher en effectuant la descente la feuille en dessous de
	  //   laquelle on devrait logiquement placer la nouvelle.

	  // Insertion de le seule et unique clé car l'AVL est vide:
	  if (!(*racine)){
		  *racine	=	newcle;
		  // On postitionne le Node qui possède alors la clé et ses attributs
		  // L'avantage de la fonction SetFils() est qu'elle devrait être
		  // compatible avec l'ancienne gestion des clés où chaque valeur
		  // pouvait figurer plusieurs fois physiquement et où sous une clé on ne
		  // pouvait avoir qu'une valeur simple et pas une liste de valeurs
		  // attributs.
		  // Comme SetFils() est virtuelle, si on passe un TKeyObj comme clé
		  // (qui est un TRecip dérivé), le comportement ne sera pas le même
		  // qu'avec les TContenants dérivés.

		  // L'idéal est que la classe utilisée puisse aussi servir aux arbres AB
		  // où les clés des balises peuvent aussi figurer comme clés des feuilles
		  // Dans ce cas il faudrait que ce soit le même objet physique, mais
		  // référencé plusieurs fois (mais est-ce possible ???)

		  newcle->SetFils(TkO);
		  TkO->AddPere(newcle);
		  return OK;
	  }
	  // Rechercher en effectuant "descente" la feuille en dessous de laquelle
	  // on devrait logiquement placer la nouvelle:
	  // Puisque l'on a une nouvelle feuille, on crée un sous-arbre-feuille
	  // contenant la clé:
	  while (1){
		  // Comparer les valeurs des clés: comme on passe par la méthode
		  // virtuelle TContenu :: operator >, on est à même de gérer des
		  // arbres d'indexation "Composites". Il suffit pour cela que l'on
		  // définisse un TContenu dérivé possédant une méthode de comparaison
		  // qui compare chacun des ses colonnes les unes après les autres dans
		  // l'ordre ou sont définies les colonnes de l'index.
		  // Ou, encore, si l'objet de clé est une liste, on peut définir un
		  // opérateur de comparaison de Containers qui effectue une boucle
		  // de comparaison d'objets:
		  if (*(TkO->GetFils()) > *(clecur->GetFils())){
			  // La clé à insérer est supérieure à la clé courante:
			  if (clecur->NdD){
				  // Ou bien on progesse vers la Droite:
				  clecur	=	clecur->Fd();
			  }else{
				  // Ou bien on a trouvé la feuille terminale:
				  // Insérer alors la feuille au bon endroit:
				  clecur->NdD	=	newcle;
				  newcle->p	=	clecur;
				  // On en profite pour mettre le TAtom dérivé newcle
				  // à droite de clecur dans la liste globale
				  // (ou le tableau selon le choix effetué pour l'accès
				  // + ou - rapide aux clé par accès direct)
				  // Le container "linéaire global" reste ainsi ordonné.
				  lsnds	=	(TList *)clecur->GetPere();
				  lsnds->InsAft	(clecur, newcle);
				  break;
			  }
		  }else if(*(TkO->GetFils()) < *(clecur->GetFils())){
			  // La clé à placer est plus petite que la clé courante:
			  if (clecur->NdG){
				  // Ou bien on progesse vers la Gauche:
				  clecur	=	clecur->Fg();
			  }else{
				  // Ou bien on a trouvé la feuille terminale:
				  // Insérer alors la feuille au bon endroit:
				  clecur->NdG	=	newcle;
				  newcle->p	=	clecur;
				  // On en profite pour mettre le TAtom dérivé newcle
				  // à gauche de clecur dans la liste globale
				  // (ou le tableau selon le choix effetué pour l'accès
				  // + ou - rapide aux clé par accès direct)
				  // Le container "linéaire global" reste ainsi ordonné.
				  lsnds	=	(TList *)clecur->GetPere();
				  lsnds->InsBef(clecur, newcle);
				  break;
			  }
		  }else{
			  // La clé passé en entrée existe déjà: c'est pour l'instant une
			  // erreur. Par la suite, on gérera une liste  d'objets dont la
			  // clé est égale au lieu de ne permettre qu'un seul objet sous
			  // une clé donnée. Pour l'instant, on se contente de retourner
			  // KO sans insérer la clé. Elle est donc ignorée. Par la suite
			  // On gérera une LISTE d'objets clés par feuille.
			  Retour	=	ADD_ATT;	// OK=> ajout d'attributs (ligne)
			  // La clé passée existe déjà MAIS ce n'est plus une erreur:
			  // Dans ce cas, on doit ajouter les attributs de TkO à la liste
			  // Déjà existante d'objets dépendants de la clé.
			  // Par contre, la valeur de clé de TkO, elle, doit être libérée
			  // d'une façon ou d'une autre.
			  // Remarque: les données associées à la valeur de clé sont sous
			  // forme de "liste de liste".
			  // Chaque élément de la liste correspond à une liste de champs
			  // (équivalent à une structure ou une ligne de table).
			  // On ajoute donc TkO->LstData->GetLast(), qui est la dernière
			  // "ligne" (et la seule pour TkO qui est nouvellement créé) à
			  // clecur->fils->LstData qui possède déjà une ou plusieurs
			  // listes ou lignes
			  if (TkO->LstData->Cardinal()){
				  ((TKeyObj *)clecur->fils)->LstData->Append(TkO->LstData->GetLast()->fils, NULL);
			  }
			  // On détruit TkO, car la "ligne" a été ajoutée à clecur et donc
			  // est référencée 2 fois: sa destruction n'entraînera donc pas la
			  // destruction physique de la ligne qui reste donc dans clecur.
			  delete TkO;
			  // Destruction de newcle qui du coup n'est pas utilisée (ici la
			  // destruction est physique car newcle n'est référencée nulle
			  // part ailleurs.
			  delete newcle;
			  // Et on a fini: on a juste ajouté la nouvelle ligne sous la
			  // valeur de clé corespondante.
			  return Retour;
		  }
	  }
	  // La clé n'existe pas déjà: on va donc la placer.
	  // Cependant la première chose à faire est de mettre la valeur de clé
	  // ainsi que ses attributs (par exemple les colonnes de la ligne d'une
	  // Table SGBD) SOUS le Node newcle:
	  newcle->SetFils(TkO);
	  TkO->AddPere(newcle);
	  // clecur->LsA, c'est à dire la "profondeur d'équillibre" du sous-arbre
	  // clecur passe à 1 puisque on insère en dessous, alors que newcle->LsA
	  // vaut zéro de par l'opérateur new.
	  // Donc si clecur n'avait pas de fils, il en possèdera donc maintenant 1
	  // ce qui fait que le niveau maxi de profoncdeur devient 1.
	  // Et dans le cas où celcur possède déjà un fils, l'insertion établira
	  // un sous-arbre AVL équilibré avec 2 fils et de profoncdeur 1
	  clecur->LsA	=	1;
	  // Comme par définition de l'arbre AVL, tous les sous-arbres (après
	  // rééquillibrage sont AVL), il est possible que sur le chemin d'insertion
	  // il y ait un sous arbre droit ou gauche qui n'est plus AVL (mais pas
	  // obligatoirement).
	  // Soit "x" le Node à droite ou à gauche duquel le sous-arbre n'est plus
	  // AVL:
	  // La Seconde étape consiste à remonter au node 'x' tel que soit:
	  // - U : Sous-Arbre Gauche de x (AVL si l'insertion a eu lieu à droite)
	  // - Z : Sous-Arbre Droite de x (AVL si l'insertion a eu lieu à gauche)
	  // Alors ABS(U->LsA - Z->LsA) > 1, soit -2 ou 2:
	  // Si un tel node existe, on va effectuer 1 ou 2 rotations pour
	  // rééquillibrer l'arbre AVL, selon que l'insertion a eu lieu à Gauche
	  // ou bien à droite de 'x'
	  // On peut partir bien entendu de la dernière valeur de clecur.
	  // Remontée du chemin d'insertion:
	  // Remarque: l'arbre à l'endroit de l'insertion, formé par 'clecur', et
	  // 'newcle' est formcément AVL car il ne peut y avoir +2-2 de différence
	  // tout au bout du sous arbre (on a soit 1 ou -1):
	  x	=	clecur->p;
	  u	=	clecur;
	  v	=	newcle;
	  // Boucle de remontée à la recherche du 1er déséquillibre:
	  while (x){
		  if ((!x->NdG) || (!x->NdD) || (abs(x->Fg()->LsA - x->Fd()->LsA) > 1)){
			  // On a un décalage de 2 en hauteur des 2 sous arbres de x:
			  if (x->NdG == u){
				  // le sommet 'u' est à gauche de 'x':
				  if (u->NdG == v){
					  // L'insertion s'est faite à gauche de 'u': effectuer
					  // une rotation simple Droite:
					  SimpleRotateRight(x, u, racine);
				  }else{
					  // Insertion à droite de 'u': double rotation
					  // (Gauche puis Droite)
					  RotateLeftAndRight(x, u, v, racine);
					  // Au ongmente v->LsA, non pas dans la fonction mais
					  // à l'exterieur car cette augmentation dépend de si
					  // la double rotation est effectuée dans le cadre d'une
					  // insertion, ou bien d'une suppression de clé
					  v->LsA++;
					  //DoubleRotateRight(x, u, v, racine);
				  }
			  }else{
				  // le sommet 'u' est à droite de 'x':
				  if (u->NdD == v){
					  // L'insertion s'est faite à Droite de 'u': effectuer
					  // une rotation simple Gauche:
					  SimpleRotateLeft(x, u, racine);
				  }else{
					  // Insertion à droite de 'u': double rotation
					  // (Droite puis Gauche)
					  RotateRightAndLeft(x, u, v, racine);
					  v->LsA++;
					  //DoubleRotateLeft(x, u, v, racine);
				  }
			  }
			  return OK;
		}else{
			// Incrémentation du niveau du sous Arbre: chaque sommet parcouru
			// Fait augmenter le niveau de l'arbre père, ainsi que arbre fils.
			// Lorsque l'on rencontre un noeud pour lequel la mise à jour ne
			  // change rien, ce n'est pas la peine de continuer
			if (x->SetLevel()) break;
			//if (x->LsA < u->LsA+1) x->LsA	=	u->LsA+1;
		}
		// L'arbre est toujours AVL, remonter:
		x	=	x->p;
		u	=	u->p;
		v	=	v->p;
	}
	return OK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Parcour en profondeur SYMETRIQUE de l'abre et par récursivité.
  // Retourne KO si le parcour constate un ordre incorrect.
  // Remarque: comme le niveau de récursivité ne concerne que la profondeur de
  // l'arbre, on peut considérer que dans le cas présent l'EMPILAGE dù à la
  // récursivité n'est pas trop "pénalisant" en termes de performances,
  // ou trop "risqué" en terme de PILE.
  // En entrée on passe un SOUS-ARBRE, quio initialement est la racine globale
  // de l'arbre, et qui lors des étapes intermédiares est la racine des autres
  // sous-arbres (une racine est un node mais aussi un ARBRE ou sous-arbre).
  ////////////////////////////////////////////////////////////////////////////
  long TBTree :: RecurDeepWalk( )
  {
	  static long	nb	=	0;
	  // Le principe est simple:
	  // Si l'arbre est vide, on retourne une liste vide, ce qui signifie
	  // qu'on sort tout de suite:
	  // Sinon, on appelle successivement, la fonction pour le sous-arbre
	  // GAUCHE, puis on retourne la racine du sous-arbre, puis, enfin,
	  // on retourne la fonction du sous-arbre DROIT
	  if (LsA < 0){
		  return nb;		// OK mais arbre "vide" 0 éléments
	  }else{
		  // Appeller la récursivité GAUCHE
		  if (NdG){
			  nb	=	Fg()->RecurDeepWalk();
		  }
		  // Imprimer, écrire racine du sous-arbre
		  nb++;
		  //fprintf(stdout, "\nClé n°:%ld=%lf\n", nb, ((TReel *)cle)->data);
		  long tt = (long)((TReel *)GetFils())->data;

		  // On en profite que l'on a le NODE TBTree courrant à afficher,
		  // pour le mettre en bonne position dans la liste globale des
		  // clés qui initialement était dans le désordre.
		  // AINSI, on aura aussi une liste linéaire à parcourrir plutôt
		  // que d'être obligés à chaque fois de refaire un parcour récursif
		  // pour avoir les clé dans l'ordre, si par exemple on garde le tas
		  // en mémoire.
		  //
		  // Les instructions suivantes sont maintenant assurées par l'insertion
		  // de clé et la supression.
		  //GetDetach ();	 détache l'atome courrant:
		  //TList	*ls	=	(TList *)GetPere();
		  //ls->Insert(nb-1, this);

		  // Appeller la récursivité DROITE
		  if (NdD){
			  nb	=	Fd()->RecurDeepWalk();
		  }
	  }
	  return nb;		// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  // Verification que l'arbre AVL est Correct.								//
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: CheckTree( )
  {
	  short	test;

	  if (LsA < 0){
		  return KO;
	  }else{

		  if ((Fg()) && (Fd())){
			  test	=	__max(Fg()->LsA, Fd()->LsA) + 1;
		  }else if (Fg()){
			  test	=	Fg()->LsA+1;
		  }else if (Fd()){
			  test	=	Fd()->LsA+1;
		  }else{
			  test = 0;
		  }
		  if (test != LsA) return KO;
		  
		  // Appeller la récursivité GAUCHE
		  if (NdG){
			  if (Fg()->CheckTree() == KO) return KO;
		  }
		  // Appeller la récursivité DROITE
		  if (NdD){
			  if (Fd()->CheckTree() == KO) return KO;
		  }
	  }
	  return OK;		// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  // Parcour en profondeur de l'abre pour vérifier le tri
  // Retourne KO si le parcour constate un ordre incorrect.
  ////////////////////////////////////////////////////////////////////////////
  short TBTree :: DeepWalk( )
  {
	  TBTree	*n	=	this,	*oldn;
	  short	flfirst	=	1;
	  TContenu	*valprec;
	  
	  while (1){
		  if (n->NdG){
			  n	=	n->Fg();
		  }else{
			  // Traitement du Node:cela peut être d'écrire dans le fichier la
			  /* ligne de clé correspondante, ou bien encore simplement		*/
			  /* l'afficher à l'écran etc...									*/
			  if (flfirst){
				  flfirst = 0;
			  }else{
				  if (*(n->GetFils()) < *valprec){
					  fprintf(stdout, "\nERREUR!");
				  }
			  }
			  valprec = n->GetFils();
//			fprintf(stdout, "\r%0.6d                ", n->cle);
			  /* Marquer le Node comme "traité": pour cela, on coupe le lien	*/
			  /* allant du père vers n (ce qui n'empèchera pas la remontée).	*/
			  if ((n->p) && (n->p->NdG == n)){
				  /* n est un fils gauche: couper la liaison p->NdG:			*/
				  n->p->NdG	=	NULL;
			  }else if ((n->p) && (n->p->NdD == n)){
				  /* n est un fils droite: couper la liaison p->NdD:			*/
				  n->p->NdD	=	NULL;
			  }
			  /* Choix du Node suivant:										*/
			  if (n->NdD){
				  n	=	n->Fd();	/* On descend								*/
			  }else{
				  /* Ni fils gauche, ni fils droit=> remontée:				*/
				  /* On doit remonter jusqu'au 1er "ancètre" non marqué.		*/
				  if (n != this){
					  while (
						  ((n->p->NdG != n) && (!n->p->NdD)) ||
						  ((n->p->NdD != n) && (!n->p->NdG)) ){
						  /* Le test a la signification suivante:				*/
						  /* Si n n'est pas fils gauche du père et que père	*/
						  /* n'a pas de fils droit (n est fils droit mais		*/
						  /* déconnecté.										*/
						  /* OU, si n n'est pas fils droit du père et que père*/
						  /* n'a pas de fils gauche (n est fils gauche mais	*/
						  /* déconnecté.										*/
						  oldn	=	n;
						  /* Remonter au père:								*/
						  n		=	n->p;
						  /* Libérer la mémoire:								*/
						  delete oldn;
						  if (!n->p){
							  if ((n == this) && (!n->NdG) && (!n->NdD)){
								  /* Si on a fini la remontée de l'AXE droit	*/
								  /* et qu'on arrive à la racine déjà marquée	*/
								  /* on la libère et on sort:					*/
								  delete n;
								  return 0;		// OK
							  }
							  break;
						  }
					  }
				  }else{
					  /* L'arbre se résume à la racine: la libérer et sortir	*/
					  delete n;
					  return	0;	// OK FIN
				  }
				  /* Arrivé à ce point, n est alors le nouveau point de départ*/
				  /* Node non marqué/traité:									*/
			  }
		  }
	  }
	  return 0;		// OK
  }

  
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  /// -------------------FONCTIONS DE LA CLASSE TABTREE--------------------///
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////

  ////////////////////////////////////////////////////////////////////////////
  // Constructeur de l'arbre AB.											//
  ////////////////////////////////////////////////////////////////////////////
  TABTree :: TABTree(short sa, short sb)
  {
	  a = sa; b = sb;
	  Levels = new TList();

	  tf	=	40;	// 10 pixels
  }
  ////////////////////////////////////////////////////////////////////////////
  // Destructeur de l'arbre AB.												//
  ////////////////////////////////////////////////////////////////////////////
  TABTree :: ~TABTree( )
  {
	  delete Levels;
	  Levels = NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Calcul de la position en X d'une balise.								//
  ////////////////////////////////////////////////////////////////////////////
  long TABTree :: GetPosX(TBalise	*bea)
  {
	  // Calcul de la position graphique en X d'une balise en fonction des fils G et D
	  TABNode	*g, *d;

	  g	=	(TABNode	*)bea->NdG;
	  d	=	(TABNode	*)bea->NdD;

	  // La position en X de la balise est le milieu de la distance entre
	  // g->Y et d->X
	  long	x;
	  x	=	(long)(g->Y	+	(d->X	-	g->Y) / 2);
	  return x;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin d'une BALISE carrée à bords arrondis avec le texte de la clé de	//
  // balise à l'intérieur.													//
  // La taille de la police est mise en accord avec le facteur de ZOOM, afin//
  // que le texte remplisse parfaitement le cadre réservé à cet effet.		//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: DrawBea(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo *Rp)
  {
	  // Dessin du carré de la balise (le contour est en noir)
	  CPen	crayon(PS_SOLID, 1, RGB(0,0,0));
	  CPen*	oldcrayon	=	pDC->SelectObject(&crayon);
	  // Point haut gauche du CARRE:
	  // les coordonnées sont traduites automatiquement en coordonnées
	  // Applicatives puis logiques/document/vue
	  CPoint	p1 = Rp->ToPoint(posX - 0.25*tf,	posY + 0.25*tf);
	  // Point bas droite du CARRE:
	  CPoint	p2 = Rp->ToPoint(posX + 0.25*tf,	posY - 0.25*tf);
	  // REMARQUE: le point p3 définissant l'arondi du roundrect dépend en
	  // fait de l'échelle. De plus, il ne faut pas transformer ce point en
	  // coordonnées SCU puis DOC car il ne faut pas que l'origne décale le
	  // point, car les coordonnées de p3 servent juste de delta (donc elles
	  // doivent être proportionnelles à la taille du rectangle.
	  // Pour l'instant on fait comme si l'echelle était toujours 1.0 et que
	  // l'arrondi était toujours le 1/4 du rectangle (approximation)
	  CPoint	p3((int)(0.25*tf), (int)(0.25*tf));
	  CRect		RndRc(p1, p2);
	  // BROSSE pour le fond du CARRE
	  CBrush	Brush(RGB(128,128,255));		// bleu ciel
	  CBrush	*OldBrush	=	pDC->SelectObject(&Brush);
	  pDC->RoundRect(RndRc, p3);

	  CRect	cadre_texte;
	  CircleIn2(RndRc,	&cadre_texte);	//	Carre inscrit dans le cercle Elli

	  // Texte de la balise:
	  TLong	*l	=	(TLong *)(((TKeyObj *)bea->GetFils())->GetFils());
	  CString cs;
	  cs.Format("%ld", l->data);
	  // texte Orange:
	  COLORREF	last_front	=	pDC->SetTextColor(RGB(255,255,64));
	  // même couleur que le RoundRect:
	  COLORREF	last_back	=	pDC->SetBkColor(RGB(128,128,255));
	  // Appel de fonction de tracé de texte mis à l'échelle dans rectangle:
	  BOOL bRet = Rp->TextInRect(cadre_texte , cs, pDC);
	  // Restitutions:
	  pDC->SelectObject(oldcrayon);
	  pDC->SelectObject(OldBrush);
	  pDC->SetTextColor(last_front);
	  pDC->SetBkColor(last_back);
	  //if (OldFont) pDC->SelectObject(OldFont);
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin des VERTEX (segments de droite). Ils sont au nombre 5 en partant//
  // d'un petit bout de segment vertical sous la balise et se divisant		//
  // ensuite en 2 branches en L inversé pour joindre les Nodes fils gauche	//
  // et droite.																//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: DrawPoly(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo *Rp)
  {
	  // Dessin des 2 polylignes allant de la balise aux points
	  // caracteristiques des ABNodes fils en X
	  TVect	vtx1(3), vtx2(3), vtx3(3), vtx4(3), vtx5(3), vtx6(3),
			Cam3D1(3), Cam2D1(2), Doc2D1(2),
			Cam3D2(3), Cam2D2(2), Doc2D2(2),
			Cam3D3(3), Cam2D3(2), Doc2D3(2),
			Cam3D4(3), Cam2D4(2), Doc2D4(2),
			Cam3D5(3), Cam2D5(2), Doc2D5(2),
			Cam3D6(3), Cam2D6(2), Doc2D6(2);


	  vtx1.data[0][0]	=	posX;
	  vtx1.data[0][1]	=	(posY - 0.25*tf);
	  vtx1.data[0][2]	=	0.0;

	  vtx2.data[0][0]	=	posX;
	  vtx2.data[0][1]	=	(posY - 0.75*tf);
	  vtx2.data[0][2]	=	0.0;

	  // Passage en coordonnées caméra 3D des points du SCU
	  Rp->CamDoc->FromCoor(Cam3D1, vtx1);
	  Rp->CamDoc->FromCoor(Cam3D2, vtx2);
	  // Projection en points 2D caméra
	  Rp->CamDoc->Project(Cam3D1, Cam2D1);
	  Rp->CamDoc->Project(Cam3D2, Cam2D2);
	  // Passage en coordonnées document:
	  Rp->FromCoor(Doc2D1, Cam2D1);
	  Rp->FromCoor(Doc2D2, Cam2D2);

	  // Troisième point=second avec en X la valeur du point caractéristique
	  // du Node de gauche:
	  TABNode	*G	=	(TABNode *)bea->NdG;
	  TABNode	*D	=	(TABNode *)bea->NdD;

	  vtx3.data[0][0]	=	(G->X + (G->Y - G->X)/2);
	  vtx3.data[0][1]	=	vtx2.data[0][1];
	  vtx3.data[0][2]	=	0.0;

	  vtx4.data[0][0]	=	vtx3.data[0][0];
	  vtx4.data[0][1]	=	(vtx3.data[0][1] - 0.25*tf);
	  vtx4.data[0][2]	=	0.0;

	  // Passage en coordonnées caméra 3D des points du SCU
	  Rp->CamDoc->FromCoor(Cam3D3, vtx3);
	  Rp->CamDoc->FromCoor(Cam3D4, vtx4);
	  // Projection en points 2D caméra
	  Rp->CamDoc->Project(Cam3D3, Cam2D3);
	  Rp->CamDoc->Project(Cam3D4, Cam2D4);
	  // Passage en coordonnées document:
	  Rp->FromCoor(Doc2D3, Cam2D3);
	  Rp->FromCoor(Doc2D4, Cam2D4);

	  CPoint	PolyPoint[4]	=
		{Rp->GetPoint(Doc2D1), Rp->GetPoint(Doc2D2), Rp->GetPoint(Doc2D3), Rp->GetPoint(Doc2D4)};

	  CPen	crayon1(PS_DOT, 1, RGB(128,128,128));
	  CPen*	oldcrayon	=	pDC->SelectObject(&crayon1);
	  pDC->Polyline(PolyPoint, 4);

	  // Seconde polyligne
	  vtx5.data[0][0]	=	(D->X + (D->Y - D->X)/2);
	  vtx5.data[0][1]	=	vtx2.data[0][1];
	  vtx5.data[0][2]	=	0.0;

	  vtx6.data[0][0]	=	vtx5.data[0][0];
	  vtx6.data[0][1]	=	(vtx3.data[0][1] - 0.25*tf);
	  vtx6.data[0][2]	=	0.0;

	  // Passage en coordonnées caméra 3D des points du SCU
	  Rp->CamDoc->FromCoor(Cam3D5, vtx5);
	  Rp->CamDoc->FromCoor(Cam3D6, vtx6);
	  // Projection en points 2D caméra
	  Rp->CamDoc->Project(Cam3D5, Cam2D5);
	  Rp->CamDoc->Project(Cam3D6, Cam2D6);
	  // Passage en coordonnées document:
	  Rp->FromCoor(Doc2D5, Cam2D5);
	  Rp->FromCoor(Doc2D6, Cam2D6);

	  CPoint	PolyPoint2[4]	=
		{Rp->GetPoint(Doc2D1), Rp->GetPoint(Doc2D2), Rp->GetPoint(Doc2D5), Rp->GetPoint(Doc2D6)};
	  pDC->Polyline(PolyPoint2, 4);


	  pDC->SelectObject(oldcrayon);
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Calcule le rectangle inscrit dans l'éllipse.							//
  // * Entrée:																//
  // - un rectangle quelconque qui defini une ellipse incluse dans ce		//
  //   dernier.																//
  // * Sortie:																//
  // - Un nouveau rectangle plus petit de même centre et inclus dans		//
  //   l'ellipse dont la définition était l'ancien rectangle.				//
  ////////////////////////////////////////////////////////////////////////////
  void CircleIn2(CRect	cercle,	CRect	*pRect)
  {
	  // En entrée on a le coin HG BD de l'ellipse dont on veut le rectangle
	  // inscrit

	  // La première étape consiste à calculer l'angle alpha formé entre
	  // le vetcteur partant du centre et allant vers le point Milieu-Gauche,
	  // et le vecteur partant du centre et allant vers le point Haut-Gauche
	  // du rectangle initial.

	  // Par définition:
	  // - la hauteur de l'ellipse est le rayon vertical, soit la 1/2 hauteur
	  //   du rectangle (Rh)
	  // - la largeur de l'ellipse est le rayon horizontal, soit la 1/2 largeur
	  //   du rectangle (Rl)
	  double	Rh	=	fabs(cercle.top - cercle.bottom) / 2;
	  double	Rl	=	fabs(cercle.right - cercle.left) / 2;
	  // Comme on passe des valeurs absolues, ATAN renvoie un angle compris
	  // entre 0 et PI/2
	  double	Alf	=	atan(Rh/Rl);
	  // Maintenant, en ajoutant Rl*COS(Alf) et Rh*SIN(Alf) au centre
	  // on, obtient le coin HAUT-DROIT du nouveau rectangle inscrit
	  CSize delta((int)(Rl*cos(Alf)), (int)(-Rh*sin(Alf)));
	  CPoint	Cent((int)(cercle.right - Rl), (int)(cercle.bottom + Rh));
	  *pRect	=	CRect(Cent - delta, Cent + delta);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin de la FEUILLE terminale GAUCHE de l'arbre.						//
  // Remarque: en entrée PosY et PosX est la position de la dernière balise	//
  // qui va générer les feuilles et non le centre de la feuille				//
  // tf est le Rayon de la feuille.											//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: DrawGauche(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo *Rp)
  {
	  // Dessin de la feuille gauche de la balise avec son texte
	  // Cercle en vert et texte en noir
	  CPen	crayon1(PS_SOLID, 1, RGB(0,32,0));		// contour vert-noir
	  CPen*	oldcrayon	=	pDC->SelectObject(&crayon1);

	  // cercle fond vert clair
	  CBrush	Brush(RGB(68,200,68));
	  CBrush	*OldBrush	=	pDC->SelectObject(&Brush);	  

	  // Ecriture du texte:
	  TLeaf	*f	=	(TLeaf *)bea->NdG;
	  TLong	*l	=	(TLong *)(((TKeyObj *)f->GetFils())->GetFils());
	  CString cs;
	  cs.Format("%ld", l->data);
	  // Couleur du texte: texte jaune
	  COLORREF	last_front	=	pDC->SetTextColor(RGB(255,255,0));
	  // même couleur que le Cercle:
	  COLORREF	last_back	=	pDC->SetBkColor(RGB(68,200,68));

	  // Appel de la fonction de tracé d'un cercle rempli avec un texte.
	  BOOL bret =  Rp->CircleText(posX - 0.5*tf, posY - 1.5*tf, tf, tf, cs, pDC);
	  // Dessin des lignes obliques
	  // pointillés rouges
	  CPen	crayon3(PS_SOLID, 1, RGB(128,128,128));
	  pDC->SelectObject(&crayon3);
	  
	  Rp->MoveTo(pDC,	posX,			posY	-	0.5*tf);
	  Rp->LineTo(pDC,	posX - 0.5*tf, posY - tf);
	  // ligne droite:
	  Rp->MoveTo(pDC,	posX,			posY	-	0.5*tf);
	  Rp->LineTo(pDC,	posX + 0.5*tf, posY - tf);
	  // Restitution des caractéristiques graphiques:
	  pDC->SetTextColor(last_front);
	  pDC->SelectObject(OldBrush);
	  pDC->SetBkColor(last_back);
	  pDC->SelectObject(oldcrayon);
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin de la FEUILLE terminale DROITE de l'arbre.						//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: DrawDroite(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo *Rp)
  {
	  // Dessin de la feuille droite de la balise avec son texte
	  // Cercle en vert et texte en noir
	  CPen	crayon1(PS_SOLID, 1, RGB(0,32,0));		// contour vert-noir
	  CPen*	oldcrayon	=	pDC->SelectObject(&crayon1);
	  CBrush	Brush(RGB(68,200,68));		// cercle fond vert clair
	  CBrush	*OldBrush	=	pDC->SelectObject(&Brush);	  
	  // Ecriture du texte:
	  TLeaf	*f	=	(TLeaf *)bea->NdD;
	  TLong	*l	=	(TLong *)(((TKeyObj *)f->GetFils())->GetFils());
	  CString cs;
	  cs.Format("%ld", l->data);
	  // Selection des caractéristiques du texte (texte jaune et fond
	  // de même couleur que le Cercle)
	  COLORREF	last_front	=	pDC->SetTextColor(RGB(255,255,0));
	  COLORREF	last_back	=	pDC->SetBkColor(RGB(68,200,68));
	  // Appel de la fonction de tracé d'un cercle rempli avec un texte.
	  BOOL bret =  Rp->CircleText(posX + 0.5*tf, posY - 1.5*tf, tf, tf, cs, pDC);
	  // Restitution du contexte graphique:
	  pDC->SetTextColor(last_front);
	  pDC->SelectObject(OldBrush);
	  pDC->SetBkColor(last_back);
	  pDC->SelectObject(oldcrayon);
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin d'un RECTANGLE "cadre" englobant parfaitement l'ABTREE.			//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: DrawCadre( CDC* pDC, double ABTy, long nleaves, TDocCoo	*Rp )
  {
	  // Dessin du Rectangle encadrant l'ensemble du graphique
	  CPen	crayon(PS_SOLID, 5, RGB(255,0,0));
	  CPen*	oldcrayon	=	pDC->SelectObject(&crayon);

	  double x1, y1, x2, y2;
	  x1	=	deltaX;
	  y1	=	deltaY;
	  x2	=	(deltaX + tf*nleaves);
	  y2	=	(deltaY - ABTy - 2*tf);
	  
	  Rp->MoveTo(pDC, x1,y1);
	  Rp->LineTo(pDC, x2,y1);
	  Rp->LineTo(pDC, x2,y2);
	  Rp->LineTo(pDC, x1,y2);
	  Rp->LineTo(pDC, x1,y1);

	  pDC->SelectObject(oldcrayon);
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Dessin du cardre d'une des LISTE de BALISES.							//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: DrawNode(TABNode	*abn, double posY, CDC* pDC, TDocCoo *Rp)
  {
	  // Dessin du RoundRect encadrant les balises Rouge
	  CPen	crayon(PS_SOLID, 1, RGB(255,0,0));
	  CPen*	oldcrayon	=	pDC->SelectObject(&crayon);

	  double x1, y1, x2, y2, x3, y3;
	  x1	=	abn->X;
	  y1	=	(posY + 0.5*tf);
	  x2	=	abn->Y;
	  y2	=	(posY - 0.5*tf);
	  x3	=	0.5*tf;
	  y3	=	0.5*tf;							   

	  // caracteristiques des ABNodes fils en X
	  Rp->MoveTo(pDC, x1, y1);
	  Rp->LineTo(pDC, x1, y2);
	  Rp->LineTo(pDC, x2, y2);
	  Rp->LineTo(pDC, x2, y1);
	  Rp->LineTo(pDC, x1, y1);

	  pDC->SelectObject(oldcrayon);
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Méthode de dessin de l'ARBRE AB.										//
  // Comme toutes les feuilles d'un ARBRE AB sont par définition sur le même//
  // et dernier niveau, l'algorithme consiste à partir des feuilles pour	//
  // remonter jusqu'à la racine.											//
  //																		//
  // On calcule d'abord la taille verticale de l'arbre qui est déduite de	//
  // la hauteur de l'arbre c'est à dire le nombre de niveaux.				//
  // Pour chaque niveau, il faut pouvoir faire tenir la hauteur des feuilles//
  // ou des cadres de balises, ainsi qu'un intervalle pour les traits de	//
  // liaison inter-niveaux.													//
  // - Un petit trait vertical (pointillé) part de chaque balise (juste		//
  //   sous le milieu du carré arrondi représentant la balise) et se divise	//
  //   en 2 traits horizontaux de même largeur pour aller vers chaque		//
  //   "listes filles" de balises (une GAUCHE dont toutes les valeurs sont	//
  //   < à celle de la balise, et une DROITE, dont toutes les valeurs sont	//
  //   > à celle de la balise).												//
  // - L'interstice vertical entre 2 niveaux pour faire tenir les traits	//
  //   pointillés est de 1/2 tf.											//
  //   La liste fille Gauche de la balise mère doite est la même que la		//
  //   liste fille Droite de la balise voisine Gauche.						//
  // - Lorsque l'on est au niveau des feuilles, on a juste un trait oblique	//
  //   qui part de la feuille (filles) pour aller jusqu'au cardre de la		//
  //   liste de balises contenant la balise "mère". Le trait s'arrête au	//
  //   cadre, juste sous la balise mère. Seules les feuilles extrème Gauche	//
  //   et extrème droite d'une liiste de balises sont reliées avec un seul	//
  //   trait oblique.														//
  //   Pour les autres, la feuille posède un trait oblique allant vers la	//
  //   balise mère droite (de valeur suppérieure), et un trait oblique		//
  //   allant vers la balise précédente (balise mère gauche) de valeur		//
  //   inférieure.															//
  //																		//
  // A la différence des balises, qui sont des petit carré à bords arrondis	//
  // de la moitié de taille par rapport aux feuilles, les feuilles sont		//
  // "rondes" et du double de taille (donc de taille tf).					//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  short TABTree :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  TList *lst;
	  TAtom *A	=	(TAtom *)Levels->GetLast();
	  if (!A) return 1;

	  long	nleaves	=	((TList *)(A->GetFils()))->Cardinal();
	  double	hauteur	=	(double)Levels->Cardinal();
	  if (hauteur > 1){
		  // au - un niveau d'ABNodes
		  A	=	A->op;
		  short	first	=	TRUE;

		  // Taille verticale de l'arbre:
		  double	ABTy	=	(double)(hauteur*tf	+	(hauteur - 1)*tf/2);

		  // Dessin du cadre
		  DrawCadre(pDC, ABTy, nleaves, Rp);

		  // position de départ: on part le la position initiale de l'arbre
		  // à laquelle on retire la taille de l'arbre en Y, puisque on
		  // commence par déssiner les feuilles qui sont en BAS.
		  double	posY	=	deltaY	-	ABTy;
		  double	posX, debX;
		  short	f1stbea;

		  TABNode	*abn;
		  TBalise	*bea;
		  TList		*lstbea;
		  while (A){
			  lst	=	(TList *)A->GetFils();

			  // Position de départ en X
			  if (first){
				  // PosX commence à gauche du damier et sera
				  // incrémenté à chaque tour
				  posX	=	deltaX	+	tf;
			  }else{
				  // PosX dépendra des ABNodes fils gauche et fils droit
				  // de la balise:
			  }
			  // Pour chaque ABNode:
			  abn	=	(TABNode	*)lst->GetFils();
			  while (abn){
				  lstbea	=	(TList	*)abn->GetFils();
				  bea	=	(TBalise	*)lstbea->GetFils();

				  f1stbea	=	TRUE;
				  while (bea){
					  // Si on est plus au dernier niveau de ABNodes
					  // la position de chaque balise est acquise par fils gauche et droit
					  if (!first){
						  // position X = milieu de l'intervalle entre fils G et D
						  posX	=	GetPosX(bea);
					  }

					  if (f1stbea){
						  // Sauvegarde de la position X de la 1ere balise du noeud
						  debX	=	posX;
						  f1stbea	=	FALSE;
					  }

					  // Dessiner la balise en posY posX
					  DrawBea(bea, posX, posY, pDC, Rp);
					  if (first){
						// Dessin de la feuille "ronde" gauche
					    DrawGauche(bea, posX, posY, pDC, Rp);
						if (!bea->os){				  
						  // Fin de Node:
						  // Si first dessiner derniere feuille droite de bea
						  DrawDroite(bea, posX, posY, pDC, Rp);
						}else{
						  posX	+=	tf;
						}
					  }else{
						  // Dessiner juste les deux polylignes allant de la balise aux
						  // 2 fils gauche et droite ABNodes (grace à leurs points caractéristiques)
						  DrawPoly(bea, posX, posY, pDC, Rp);
					  }
					  bea	=	(TBalise *)bea->os;
				  }
				  // Sauver les infos X,Y du node
				  abn->X	=	(long)(debX - 0.5*tf);
				  abn->Y	=	(long)(posX	+ 0.5*tf);

				  // Tracer le RoundRect du node encadrant les balises
				  DrawNode(abn, posY, pDC, Rp);
				  // Si first, incrémenter posX de 2*tf
				  if (first){
					  posX	+=	2*tf;
				  }
				  abn	=	(TABNode *)abn->os;
			  }
			  A	=	A->op;
			  first	=	FALSE;
			  // incrémenter posY de 1.5*tf
			  posY	+= (long)(1.5*tf);
		  }
	  }else{
		  // que des feuilles
		  TList *lst	=	(TList *)A->GetFils();
	  }
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Virtuelles pure pour pouvoir mettre TABTree en contenu de containers.	//
  // Pour l'instant eles ne font rien mais servent juste à pouvoir compiler.//
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TABTree :: MakObj( ) const
  {
	return NULL;
  }
  short	TABTree :: operator > ( TContenu& obj)
  {
	return 0;
  }
  short	TABTree :: operator < ( TContenu& obj)
  {
	return 0;
  }
  short	TABTree :: operator == ( TContenu& obj)
  {
	return 0;
  }
  short	TABTree :: operator != ( TContenu& obj)
  {
	return 0;
  }
  TObj& TABTree :: crochet( const long i)
  {
	  return Levels[Levels->Cardinal()-1][i];
  }
  ////////////////////////////////////////////////////////////////////////////
  // Destruction d'une feuille. Cette destruction entraîne si nécéssaire	//
  // celle de la balise dont dépend la feuille.								//
  ////////////////////////////////////////////////////////////////////////////
  TLeaf :: ~TLeaf ( )
  {
	  if (NdG){
		  // La feuille possède un père gauche (balise)
		  // On supprime cette balise
		  delete NdG;
		  // Le père droit de la feuille précédente (qui existe car pere gauche)
		  // va pointer sur la balise suivante soit this->NdD
		  // On a 2 accès à la feuille précédente:
		  // soit feuille->op
		  // soit NdG->NdG (feuille gauche de pere gauche)
		  TLeaf	*fprec	=	(TLeaf *)op;
		  fprec->NdD		=	NdD;
		  // Le fils gauche de la balise suivante va pointer sur la feuille prec
		  if (NdD) NdD->NdG	=	fprec;
	  }else if (NdD){
		  // La feuille possède un père droit (balise)
		  // On supprime cette balise
		  delete NdD;
		  // Le père gauche de la feuille suivante (qui existe car pere droit)
		  // va pointer sur la balise précédante soit this->NdG
		  // On a 2 accès à la feuille suivante:
		  // soit feuille->os
		  // soit NdD->NdD (feuille droite de pere droite)
		  TLeaf	*fsuiv	=	(TLeaf *)os;
		  fsuiv->NdG		=	NdG;
		  // Le fils droit de la balise précédante va pointer sur la feuille suiv
		  if (NdG) NdG->NdD	=	fsuiv;
	  }
	  // ne pas tenter de modifier NdG->NdD lors de TQuadNode ~
	  NdG	=	NdD		=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction a rajouter à TList ds la mesure ou MovFrom ne laisse pas le	//
  // type de maillon initial.												//
  // pos doit apartenir à la liste source et il doit y avoir nb elt a		//
  // enlever.																//
  ////////////////////////////////////////////////////////////////////////////
  TList* TList :: SplitFrom(long pos, long nb)
  {
	  TList *dst = new TList();
	  TAtom *a	=	(TAtom *)GetAt(pos);		// 1er à enlever
	  TAtom *b  =	(TAtom *)GetAt(pos+nb-1);	// dernier a enlever

	  TAtom	*prec	=	a->op;
	  TAtom	*suiv	=	b->os;
	  if (prec){
		  prec->os	=	b->os;
	  }else{
		  SetFils(suiv);
	  }
	  if (suiv){
		  suiv->op	=	prec;
	  }else{
		  objn	=	prec;
	  }
	  objc	=	(TAtom *)fils;
	  cobj	=	0;
	  nobj-=nb;

	  dst->nobj=nb;
	  dst->SetFils(a);
	  dst->objc	=	a;
	  dst->cobj	=	0;
	  dst->objn	=	b;
	  a->op		=	NULL;
	  b->os		=	NULL;

	  return dst;
  }
  ////////////////////////////////////////////////////////////////////////////
  // SPLITTAGE d'un Node d'arbre AB en 2 nouveaux Nodes plus petits.		//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: SplitNode(TABNode	*NdP)
  {
	  // Le noeud NdP conteint b balises et donc
	  // b+1 fils
	  // Recherche de la balise telle qu'elle possède [(b+1)/2]-1 balises
	  // avant elle et [(b+1)/2] balises apres.
	  // Cette balise va remonter dans le Nodeud Pere si il existe entre
	  // les balises Gauche et Droite du Noeud NdP
	  // Il nous faut aussi spliter la liste des balises courrante en 2
	  // après avoir créé un nouveau TABNode
	  TList	*lstD;	// liste des balises de droite
	  TList	*lstG	=	(TList *)NdP->GetFils();
	  short	n1		=	(short)( ((b+1)/2) -1);
	  // Rem:
	  // Si b est impair, (b+1)/2 nous amène à l'arrondi supérieur
	  // mais comme a>=2 et b>=2*a -1 on a a>=2 et b>=3
	  // Ainsi on est sur que n1 est >=1
	  // La permière partie des balises de 1..n1 va dans le noeud de gauche
	  // qui reste à l'adresse de l'ancien noeud
	  // La balise qui va remonter est celle qui est en position (b+1)/2=n1+1
	  // et les balises de n1..b vont aller dans le noeud de droite

	  // [1..n1], [n1+1], [n1+2..b] <=> [0..n1-1], [n1], [n1+1..b-1]

	  lstD	=	lstG->SplitFrom(n1+1, b-(n1+1));
	  // REM: MOVFROM POSE PROBLEME CAR IL TRANSFORME LES BALISES EN ATOMES!!!
	  // car il opère un insert(nobj) qui crée des ATomes et non des TBalises
	  // Donc ECRIRE une FONCTION
	  // LstSrc->Split(pos, Tlist *dst);
	  // Au sein de TCtn ou de TList ou encore de TABTree si on ne peut
	  // factoriser sur TCtn

	  //MovFrom (TCtn& dst, long pos_src, long nmov, long pos_dst)
	  TABNode	*Fdroit	=	new TABNode(lstD);
	  // De plus comme pour la fusion, il faut quand on splitte un noeud
	  // faire que les fils de la seconde partie de la liste des balises
	  // aient leur père qui pointe sur le nouvel TABNode si toute fois
	  // ce sont des noeud et non des feuilles
	  TBalise	*bi	=	(TBalise *)lstD->GetFils();
	  TNode	*x	=	(TNode *)bi->NdG;
	  short flleaf	=	TRUE;
	  if (!x->IsLeaf()){
		  ((TABNode *)x)->p	=	Fdroit;
		  flleaf	=	FALSE;
	  }
	  while (bi){
		  // La balise appartient maintenant à la 1ere liste
		  bi->SetPere(lstD);
		  // Faire pointer le père des noeud sur Frere GAUCHE (uniquement
		  // les noeud)
		  x	=	bi->NdD;
		  if (!flleaf){
			((TABNode *)x)->p	=	Fdroit;
		  }
		  bi	=	(TBalise *)bi->os;
	  }
	  // Ajouter Le noeud Splité après le Noeud NdP dans la liste des TABNodes
	  // du niveau de NdP
	  TList	*lstABN	=	(TList *)NdP->GetPere();
	  lstABN->InsAft(NdP, Fdroit);
	  // Detacher la derniere balise de la liste gauche pour la remonter dans
	  // le noeud supérieur
	  TBalise	*Bup 	=	(TBalise *)lstG->objn;
	  Bup->GetDetach();
	  // Anciennes Balises pere Gauche et Droite de NdP
	  TBalise	*pG		=	(TBalise *)NdP->NdG;
	  TBalise	*pD		=	(TBalise *)NdP->NdD;
	  
	  // Operation commune de detachement de la balise (FACTORISABLE VIRTUEL)
	  // Avant tout, il ne faut pas oublier de mettre le père droit du fils
	  // gauche de Bup (son ancien fils gauche) à NULL (puisque Bup remonte)
	  // et de mettre le père gauche du fils droit (son ancien) de Bup à NULL
	  // et ceci que les fils de Bup soient des TABNodes ou des TLeaf.
	  // Normalement si tout est ok, on a pas besoin de tester si bup possède
	  // ou non un fils gauche ou droit car cela doit être le cas !!
	  Bup->NdG->NdD	=	Bup->NdD->NdG	=	NULL;
	  Bup->NdG	=	NdP;
	  Bup->NdD	=	Fdroit;
	  NdP->NdD	=	Bup;
	  Fdroit->NdG	=	Bup;
	  // TABNode pere du node splité
	  TABNode	*Pp	=	NdP->p;

	  if (Pp){
		  //TBalise	*NewBal	=	new TBalise(up, NdP, Fdroit);
		  TBalise	*NewBal	=	Bup;
		  // liste des balises du pere:
		  TList		*LstbP	=	(TList*)Pp->GetFils();
		  // Le noeud splité ppossède bien un père
		  // On insère la balise détachée après la balise père gauche du
		  // Noeud Splité (NdP->NdG) ou avant la balise pere droit de NdP
		  // si pere gauche NULL.
		  if (pG){
			LstbP->InsAft(pG, NewBal);
		  }else{
			LstbP->InsBef(pD, NewBal);
		  }
		  // Faire pointer Fdroit->NdD sur l'ancien pere de droite
		  Fdroit->NdD	=	pD;
		  if (pD) pD->NdG	=	Fdroit;
		  // Faire pointer TABNode pere de Fdroit sur Pp
		  Fdroit->p		=	Pp;
		  // Si le pere du noeud splité possède à son tours + de b-1 balises
		  // Donc plus de b fils, On entame la recursivité
		  if (LstbP->Cardinal() > b-1){
			  // Recursivité:
			  SplitNode(Pp);
		  }
	  }else{
		  // Le noeud splité n'avait pas de père=> en créer un avec une
		  // balise (Celle déplacée) et un nouveau niveau.
		  TList	*LstNode	=	new TList();
		  TABNode	*RacNode	=	new TABNode(Bup);
		  LstNode->Append(RacNode);
		  Levels->InsBef((TAtom *)Levels->GetFils(), new TAtom(LstNode));
		  // Mais il faut que tous les TABNodes (c'est à dire 2 lorsque
		  // l'arbre grandit) du niveau du dessous, c'est à dire ceux
		  // splités aient leur père qui pointe sur le nouveau TABNode racine
		  NdP->p	=	Fdroit->p	=	RacNode;
		  // Ici, l'algorithme prend forcément fin car on a créé un NIVEAU
		  // Et comme on a une simple balise qui a 2 fils comme racine,
		  // l'arbre est redevenu AB
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // INSERTION d'un nouvelle clé dans un arbre AB.							//
  // L'algorithme permet la gestion des clés multiples (indexs non uniques)	//
  // Dans ce cas, la nouvelle "lignes" (ou liste d'attributs), vient		//
  // s'ajouter sous la clé dont la valeur existe déjà.						//
  // Si la clé n'existe pas déjà elle est simplement créée dans l'arbre AVL	//
  // avec un algorithme de rééquillibrage.									//
  // La fonction retourne:													//
  // - OK		: l'insertion est ok (nouvelle clé).						//
  // - ADD_ATT	: l'insertion s'est faite sous une clé existante (ajout de	//
  //              la "ligne"/attributs sous la valeur de clé.				//
  // - KO		: Erreur d'insertion (n'arrive jamais).						//
  ////////////////////////////////////////////////////////////////////////////
  short TABTree :: InsKey(TKeyObj *obj)
  {
	  short		Retour	=	OK;
	  TABNode	*NdPere;
	  TLeaf *lf = SearchKey(obj->GetFils(), &NdPere);

	  if (!lf){
		  // Arbre vide => juste créer une liste avec une seule feuille avec
		  // la clé dans Levels[0]
		  TList *racine =	new TList();
		  TLeaf	*newf	=	new TLeaf(obj);
		  racine->Append(newf);
		  Levels->Append(new TAtom(racine));
	  }else{
		  // Retrouver le père de la feuille qui maintenant est renvoyé directement
		  // dans NdPere:

		  // Dans tous les cas, on insère la clé à la bonne position
		  // Insérer la clé avant lf si obj<lf et après sinon
		  TList	*lsf	=	(TList *)lf->GetPere();	// Liste pere de la feuille
		  TContenu	*MinKey;
		  TContenu	*MaxKey;
		  TLeaf	*RLeaf,	*LLeaf, *NewLeaf;
		  TBalise	*LBal,	*RBal;
		  LBal	=	(TBalise *)lf->NdG;
		  RBal	=	(TBalise *)lf->NdD;

		  if (*obj > *(lf->GetFils())){
			  // La nouvelle clé est supérieure à la position d'insertion
			  // On crée la feuille avec l'objet TKeyObj composé à la fois
			  // de la valeur de clé et de la liste des attributs:
			  NewLeaf = new TLeaf(obj);

			  MinKey	=	lf->GetFils();
			  MaxKey	=	obj;
   			  RLeaf	=	NewLeaf;
			  LLeaf	=	lf;
			  lsf->InsAft(lf, RLeaf);

		  }else if (*obj < *(lf->GetFils())){
			  // La nouvelle clé est inférieure à la position d'insertion
			  // On crée la feuille avec l'objet TKeyObj composé à la fois
			  // de la valeur de clé et de la liste des attributs:
			  NewLeaf = new TLeaf(obj);

			  MinKey	=	obj;
			  MaxKey	=	lf->GetFils();
   			  LLeaf	=	NewLeaf;
			  RLeaf	=	lf;
			  lsf->InsBef(lf, LLeaf);
		  }else{
			  // La clé est déjà présente=> on ne crée pas de nouvelle
			  // feuille, mais on se contente d'ajouter les attributs
			  // de l'objet TKeyObj dans la feuille courante.
			  // Ensuite, on doit effacer l'objet TKeyObj

			  // L'instruction suivante récupère le dernier (et unique)
			  // élément des attributs de TKeyObj (mais qui peut être
			  // une liste de colonnes), et l'ajoute en fin de liste
			  // des attributs de la feuille courante (qui elle peut
			  // posséder plus d'une liste de colonnes, soit plusieurs
			  // lignes).
			  // Ensuite, puisque l'élément ajouté est maintenant référencé
			  // par 2 listes (à la fois le TKeyObj: obj et par le TKeyObj
			  // de la feuille), on a le droit de faire un "delete" de obj
			  // qui n'aura pas pour conséquence la destruction physique de
			  // la ligne à ajouter sous la feuille.
			  if (obj->LstData->Cardinal()){
				  ((TKeyObj *)lf->fils)->LstData->Append(obj->LstData->GetLast()->fils, NULL);
			  }
			  delete obj;
			  // On sort OK sans avoir à réorganiser l'ARBRE, on a juste
			  // ajouté la "ligne" (liste d'attributs) sous la valeur de
			  // clé pré-existante:
			  return ADD_ATT;
		  }
		  if (NdPere){
			  // On a bien un Noeud (ou racine) au dessus
			  // Insertion de la nouvelle balise dans le noeud père:
			  // Si la feuille que l'on a trouvée n'avait pas de père droit,
			  // on insère une nouvelle balise APRES son père gauche,
			  // SINON on l'insère AVANT son père droit
			  // Le contenu de la balise doit être MIN(lf, obj)
			  TBalise *NewBal	=	new TBalise(MinKey);
			  TList *LstBal		=	(TList *)NdPere->GetFils();
			  if (RBal){
				  // La feuille possede un pere droit (balise)
				  LstBal->InsBef(RBal, NewBal);
				  // * Le pere droit de la + grd des 2 clés va pointer sur la
				  //   balise decalée vers la fin
				  RLeaf->NdD	=	RBal;
				  // * Le fils gauche de la balise decalee vers la fin va
				  //   pointer sur la + grde des 2 cles
				  RBal->NdG	=	RLeaf;
				  // * Le pere gauche de la + grde des 2 cles va pointer sur
				  //   nouvelle balise
				  RLeaf->NdG	=	NewBal;
				  // * Le fils droit de la nouvelle balise sur + grd des 2 cles
				  NewBal->NdD	=	RLeaf;
				  // * Le pere droit de la + petite des 2 cles va pointer sur
				  //   la nouvelle balise
				  LLeaf->NdD	=	NewBal;
				  // * Le fils gauche de la nouvelle balise va pointer sur la
				  //   + petite des 2 cles
				  NewBal->NdG	=	LLeaf;
				  // * Le fils droit de la balise precedante de la nouvealle
				  //   balise (SI existe) pointe sur + petite des 2 clés.
				  // * Le pere gauche de la + petite des 2 clés pointe sur la
				  //   bal prec de la nouvell (ou NULL)
				  TBalise	*BPrec =  (TBalise *)NewBal->op;
				  if (BPrec){
					  BPrec->NdD	=	LLeaf;
				  }
				  LLeaf->NdG	=	BPrec;
			  }else{
				  // La feuille n'a pas de pere droit
				  LstBal->InsAft(LBal, NewBal);
				  // * Le pere gauche de la + petite des 2 cles va pointer
				  //   sur la balise before
				  LLeaf->NdG	=	LBal;
				  // * Le fils droit de la balise before va pointer sur la
				  //   + petite de 2 clés
				  LBal->NdD	=	LLeaf;
				  // * Le pere droit de la + grd des 2 clés va pointer sur
				  //   NULL (a verifier mais normalement se fait
				  //   automatiquement)
				  RLeaf->NdD	=	NULL;
				  // * Le pere gauche de la + grd des 2 clés va pointer sur
				  //   la nouvelle balise
				  RLeaf->NdG	=	NewBal;
				  // * Le fils droit de la nouvelle balise va pointer sur la
				  //   + grde des 2 clés
				  NewBal->NdD	=	RLeaf;
				  // * Le pere droit de la + petite des 2 cles va pointer sur
				  //   la nouvelle balise
				  LLeaf->NdD	=	NewBal;
				  // * Le fils gauche de la nouvelle balise va pointer sur la
				  //   + petite des 2 cles
				  NewBal->NdG	=	LLeaf;
			  }
			  // 2nde étape: Contrôller si le Noeud pere NdPere ne possède
			  // du coup pas trop de balises, SINON ECLATEMENT (recursif)
			  if (LstBal->Cardinal() > b-1){
				  // Eclatement:
				  SplitNode(NdPere);
			  }
		  }else{
			  // On a juste une feuille, et on vient d'en ajouter une seconde,
			  // on va créer le premier niveau de TABNode qui sera la racine
			  // en vertu de la regle:
			  // qq soit (a,b) la racine a au - 2 fils et au + b
			  // donc des que l'on voit que l'on a 2 feuilles et pas de
			  // racine, on crée une racine avec une seule balise = MINKEY
			  // Creation d'un nouvel étage au dessus des feuilles et
			  // contenant un Seul TABNode (RACINE) possédant une seule
			  // balise pour porter les 2 feuilles.
			  TList	*RacNd	=	new TList;
			  // Remarque: Le constructeur de TABNode initialise une liste de
			  // balises vides.
			  TABNode	*Racine	=	new TABNode(new TBalise(MinKey, LLeaf, RLeaf));
			  RacNd->Append(Racine);
			  Levels->InsBef((TAtom *)Levels->GetFils(),new TAtom(RacNd));
		  }
	  }
	  return OK;	// Une clé a été insérée.
  }
  ////////////////////////////////////////////////////////////////////////////
  // Renverser l'ordre de la liste this.									//
  ////////////////////////////////////////////////////////////////////////////
  short	TList::Reverse()
  {
	  long		n	=	Cardinal();
	  TAtom		*p	=	GetLast();
	  while (--n){
		  InsAft(p, ((TAtom *)fils)->GetDetach());
	  }
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur  de post/pré décrémentation
  ////////////////////////////////////////////////////////////////////////////
  TAtom* TAtom:: operator -- ()
  {
	  return op;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur  de post/pré incrémentation
  ////////////////////////////////////////////////////////////////////////////
  TAtom* TAtom:: operator ++ ()
  {
	  return os;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Déplace les éléments de la liste LstFrom à la fin de la liste this.	//
  // Sans changer la classe des TAtom* dérivés qui restent des TABNodes*	//
  // par exemple (contrairement aux fonction CopyFrom, MoveFrom...			//
  ////////////////////////////////////////////////////////////////////////////
  TAtom*	TList::FusList(TList *LstFrom)
  {
	  TAtom	*last	=	GetLast();
	  TAtom	*f1st	=	(TAtom *)LstFrom->GetFils();

	  if (last){
		  if (f1st) last->os	=	f1st;
	  }else{
		  SetFils(f1st);
		  cobj	=	LstFrom->cobj;
		  objc	=	LstFrom->objc;
	  }
	  if (f1st){
  		  f1st->op	=	last;
		  objn		=	LstFrom->objn;
	  }
	  // On est obligé de parcourir la seconde partie de la liste
	  // pour remettre les pères des atomes à pointer sur this
	  while (f1st){
		  f1st->SetPere(this);
		  f1st	=	f1st->os;
	  }
	  nobj	+=	LstFrom->nobj;
	  // Anuller la liste source: Ainsi, normalement, on peut effacer
	  // La liste, elle est déja libérée.
	  LstFrom->nobj	=	LstFrom->cobj	=	0;
  	  LstFrom->objn	=	LstFrom->objc	=	NULL;
	  LstFrom->SetFils(NULL);
	  return f1st;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction de FUSION de 2 TABNodes:										//
  // La nécessité de fusionner les Noeuds est décidée en dehors de la		//
  // présente fonction.														//
  // REM: La fusion est récursive. En effet en fusionnant les 2 noeuds,		//
  // Le père commun des 2 noeuds peut, en perdant une balise (et un fils	//
  // bien sûr), alors ne posséder plus que a-1 fils.						//
  // Il est alors nécessaire de continuer l'algorithme pour que l'arbre		//
  // reste AB. Cependant, la récursivité n'est pas "directe" (la présente	//
  // fonction s'appelant elle-même). Elle est indirecte, c'est à dire		//
  // qu'elle appelle une autre fonction qui elle est susceptible d'appeler	//
  // la "présente".															//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: FusNode(TABNode *NdG, TABNode *NdD, TABNode	*Orp)
  {
	  TBalise	*BaP,			// Balise Père commune aux 2 noeuds
				*BaS,			// Balise frère GAUCHE
				*BaD,
				*Ba1;
	  TABNode	*NdPC;			// Noeud pere Commun

	  // Retrouver la balise père:
	  // Père droit du noeud GAUCHE (ne peut pas être NULL)
	  BaP	=	(TBalise *)NdG->NdD;
	  NdPC	=	NdG->p;
	  // Détacher la balise père commune. Pour cela on a 2 solution:
	  // - Soit en créer une nouvelle avec la même clé et effacer
	  //   la première.
	  // - Soit détacher la balise et la ratacher à la liste des balises
	  //   de NdG, ce qui evite la destruction de l'atome et de son
	  //   atome dual et est donc + performant.
	  BaP->GetDetach();
	  // On a le droit de référencer Bap->os après detach car detach ne
	  // supprime pas les lien op, os.
	  BaS	=	(TBalise *)BaP->os;
	  TList	*LsBalG	=	(TList *)NdG->GetFils();
	  BaD	=	(TBalise *)LsBalG->GetLast();
	  LsBalG->Append(BaP);
	  // Mise à jour des pointeurs de référencement:
	  // Le père droit du noeud frère de gauche NdG->NdD va pointer sur
	  // la balise suivante de BaP dans la liste initiale (BaS)
	  NdG->NdD	=	BaS;
	  // Le fils gauche de BaS doit pointer sur le frère GAUCHE:
	  if (BaS) BaS->NdG	=	NdG;
	  // Le fils gauche de la balises BaP devient le fils droit de la
	  // dernière balise de la liste des balises du frère gauche
	  // (dans la liste initiale).
	  // Remarque: cependant, il se peut que BaD soit NULL si le
	  // Node de gauche est vide du fait d'une fusion précédente
	  // dans la récursion (seul un des 2 frères G ou D peut être vide
	  // et temporairement). Dans ce cas Bap->NdG pointe alors sur le
	  // TABNode orphelin 'Orp'.
	  if (BaD){
		  BaP->NdG	=	BaD->NdD;
		  // Le père droit de ce même Node pointe alors sur Bap
		  // au lieu de NULL
		  if (BaD->NdD) BaD->NdD->NdD	=	BaP;
	  }else{
		  BaP->NdG	=	Orp;
		  Orp->NdD	=	BaP;
	  }
	  // Le fils droit de la balise BaP va pointer sur le fils GAUCHE
	  // de la 1ere balise de la liste des balises du frère droit.
	  // Balises frère GAUCHE:
	  TList	*LsBalD	=	(TList *)NdD->GetFils();
	  Ba1	=	(TBalise *)LsBalD->GetFils();
	  // Le fils droit de la nouvelle derniere balise pointe sur le
	  // fils gauche de la 1ere balise de la liste de droite.
	  // Remarque: cependant, il se peut que Ba1 soit NULL si le Node
	  // de gauche est vide du fait d'une fusion précédente dans la
	  // récursion (seul un des 2 frères G ou D peut être vide et
	  // temporairement). Dans ce cas Bap->NdD pointe alors sur le
	  // TABNode orphelin 'Orp'.
	  if (Ba1){	  
		  BaP->NdD	=	Ba1->NdG;	  
		  // Le père gauche de ce même Node pointe alors sur BaP	  
		  if (Ba1->NdG) Ba1->NdG->NdG	=	BaP;
	  }else{
		  BaP->NdD	=	Orp;
		  Orp->NdG	=	BaP;
	  }
	  // Concatenation des 2 listes de balises:
	  TBalise	*bi	= (TBalise *)LsBalG->FusList(LsBalD);
	  // Remarque: on pourait gagner en performances si on definissait une
	  // CLASSE particulière de listes dont les atomes ignoreraient à quelle
	  // liste ils appartiennent. DANS CE CAS, on ne pourrait pas avoir des
	  // Atomes qui savent s'auto-détruire au sein d'une liste, mais ce
	  // serait plus rapide. MAIS, comme le nombre d'éléments balises dans
	  // un ARBRE AB est limité, pour l'instant on dira que le coût est
	  // négligeable.
	  // Le père droit du fils gauche de la 1ere balise pointe sur le frère
	  // GAUCHE.
	  // Remarque: la balise a forcément un fils gauche ET un fils droit
	  // ("CERISES" sous les balises).
	  // Mais là encore bi peut être NULL si le noeud droit est vide
	  // CEDPENDANT, il faut quand même que le fils Node orphelin ait son père
	  // p qui pointe sur le Noeud de gauche.
	  if (bi){	  
		  TNode	*x	=	bi->NdG;	  
		  short flleaf	=	TRUE;	  
		  if (!x->IsLeaf()){		  
			  ((TABNode *)x)->p	=	NdG;		  
			  flleaf	=	FALSE;	  
		  }
	  	  while (bi){		  
			  // La balise appartient maintenant à la 1ere liste		  
			  bi->SetPere(LsBalG);		  
			  // Faire pointer le père des noeud sur Frere GAUCHE
			  // (uniquement pour les noeud, pas pour les feuilles)
			  x	=	bi->NdD;		  
			  if (!flleaf){			
				  ((TABNode *)x)->p	=	NdG;		  
			  }		  
			  bi	=	(TBalise *)bi->os;	  
		  }
	  }else{
		  Orp->p	=	NdG;
	  }
	  // Remarque: les fils de NdD peuvent être eux même des TABNodes
	  // et non des feuilles et dans ce cas on est obligé de mettre à
	  // jour les pères de ces Nodes qui doivent pointer sur le frère
	  // gauche qui a pris sa place.
	  // Cela veut dire qui faut rechercher tous les fils des balises de
	  // la seconde partie de la liste que l'on concatène en fin de la 1ere
	  // pour faire pointer leur père sur NdG.
	  // (VOIR si il y a moyen de faire autrement pour des raisons de "perf")
	  // Pour l'instant comme la fonction FusList parcoure la 2nde partie
	  // de la liste, on profite de cela pour Mettre à jour les pères des
	  // fils des balises.
	  // Effacement du Noeud AB de droite:
	  // Mais avant remettre à NULL NdG et NdD car on vient de mettre a jour
	  // les fils des pères, OR TQuadNode~ remet à NULL les fils des pères.
	  NdD->NdG	=	NdD->NdD	=	NULL;
	  delete NdD;
	  // A ce stade, les 2 noeuds sont fusionnés, la balise est descendue
	  // L'autre noeud est détruit.
	  // Comme la balise descendue a été suprimée de la liste des balises
	  // du noeud père, il est possible que celui-ci n'ait d'ors et déjà
	  // plus assez de noeuds fils pour que l'arbre reste AB.
	  TList	*LsBalP	=	(TList	*)NdPC->GetFils();
	  if (LsBalP->Cardinal() < a-1){
		  // La liste des balises du père commun possède au + a-2 éléments et
		  // donc a-1 fils et on doit donc alors recomencer une fusion:
		  if (!NdPC->p){
			  // Le noeud NdPC est la racine: si il possède moins de 2 fils
			  // (- de 1 balise=0) on doit supprimer la racine et donc le
			  // niveau 0.
			  // l'unique TABNode fils de la racine remonte alors en niveau 0
			  // en lieu et place de celle-ci.
			  if (LsBalP->Cardinal() == 0){
				  Levels->Delete(0, 1);
				  // L'unique TABNode de la racine: NdG doit alors ne
				  // plus avoir de noeud père.
				  NdG->p	=	NULL;
			  }else{
				  // il reste bien une balise et donc 2 fils à la racine
				  // =>ne rien faire: l'arbre est encore AB
			  }
		  }else{
			  // Il existe encore un noeud au dessus du noeud père et
			  // le noeud père possède moins de a-1 balises donc moins
			  // de a fils après que on lui ait enlevé une balise.
			  // Il faut donc faire à nouveau soit une fusion soit
			  // de préférence un partage.
			  GivFus(NdPC, NdG);
		  }
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction de PARTAGE de 2 TABNodes:										//
  // La nécessité de partager les Noeuds est décidée en dehors de la		//
  // présente fonction.														//
  // L'un des noeuds NdG, NdD possède au moins un noeud qu'il peut donner	//
  // à l'autre Node.														//
  // - NdG si FlFrom vaut TRUE												//
  // - NdD sinon															//
  //																		//
  // REM: Le partage met fin à l'algorithme et n'est pas récursif,			//
  // contrairement à la fusion qui peut se répercuter sur les niveaux		//
  // supérieurs.															//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: GivNode(TABNode *NdG, TABNode *NdD, short FlFrom, TABNode	*Orp)
  {
	  TBalise	*BaP, *BaD, *Ba1;		// Balise Père commune aux 2 noeuds
	  TABNode	*NdPC;					// Noeud pere Commun

	  // Retrouver la balise père
	  // Père droit du noeud GAUCHE (ne peut pas être NULL)
	  BaP	=	(TBalise *)NdG->NdD;
	  NdPC	=	NdG->p;

	  TList	*LsBalD	=	(TList	*)NdD->GetFils();
	  TList	*LsBalG	=	(TList	*)NdG->GetFils();

	  BaD	=	(TBalise	*)LsBalG->GetLast();
	  Ba1	=	(TBalise	*)LsBalD->GetFils();
	  if (FlFrom){
		  // Le noeud GAUCHE donne une balise/Feuille-TABNode au noeud
		  // frère droit donc c'est la dernière balise du frère GAUCHE
		  // qui va être déplacée avec sa feuille (ou son TABNode)
		  // vers le frère DROIT.
		  // La derniere balise du frère GAUCHE est détachée
		  BaD->GetDetach();
		  BaD->SetPere(LsBalD);
		  // Le père DROIT du fils gauche de BaD pointe alors sur NULL
		  // et il existe forcément
		  BaD->NdG->NdD	=	NULL;
		  // Le fils gauche et droite de BaD ont alors pour père le noeud
		  // frère DROIT si toutefois ce sont des noeuds et non des feuilles

		  // Seulement le fils DROIT de BaD est concerné !!!

//		  TNode	*x	=	BaD->NdG;
		  TNode	*x	=	BaD->NdD;		// Non pas BaD->NdG MAIS BaD->NdD !!!

		  if (!x->IsLeaf()){
			  ((TABNode *)x)->p	=	NdD;
//			  x	=		BaD->NdD;
//			  ((TABNode *)x)->p	=	NdD;
		  }
		  // Ratacher la balise BaD en debut de liste des balises de
		  // "frère DROIT":
		  LsBalD->Insert(0, BaD);
		  // Echanger les clés entre BaD et BaP (on échange aussi les
		  // références duales des atomes):
		  TContenu	*tmp	=	BaP->fils;
		  BaP->fils			=	BaD->fils;
		  BaD->fils			=	tmp;
		  TRecip	*tmd	=	BaP->dual;
		  BaP->dual			=	BaD->dual;
		  BaD->dual			=	tmd;
		  // Le clés ont été échangées.
		  // Le sous arbre droit de BaD devient son  sous-arbre gauche
		  BaD->NdG	=	BaD->NdD;	// echange des fils
		  // Ce qui implique en même temps, que le père droit du fils
		  // de Ba1 se met à pointer sur NULL tandis que son père gauche
		  // devient Ba1.
		  BaD->NdG->NdD	=	BaD;
		  BaD->NdG->NdG	=	NULL;
		  // Le fils DROIT de BaD pointe alors sur le même noeud que
		  // le fils gauche de la 1ere balise de frère DROIT.
		  // Cependant le Node droit pouvait être vide et avoir un Node
		  // orphelin: donc on contrôle que Ba1 est non NULL.
		  // Par contre on a pas besion de mettre Orp->p puisqu'il pointe
		  // dejà sur un Node vide.
		  if (Ba1){
		  	  BaD->NdD	=	Ba1->NdG;
			  Ba1->NdG->NdG	=	BaD;
		  }else{
			  BaD->NdD	=	Orp;
			  Orp->NdG	=	BaD;
		  }
	  }else{
		  // Le noeud DROITE donne une balise/Feuille-TABNode au noeud
		  // frère gauche.
		  // Donc c'est la première balise du frère DROIT qui va être
		  // déplacée avec sa feuille (ou son TABNode) vers le frère GAUCHE
		  // La balise n° 1 du frère DROIT est détachée:
		  Ba1->GetDetach();
		  Ba1->SetPere(LsBalG);
		  // Le père GAUCHE du fils droit de Ba1 pointe alors sur NULL
		  // et il existe forcément
		  Ba1->NdD->NdG	=	NULL;
		  // Le fils gauche et droite de Ba1 ont alors pour père le noeud
		  // frère GAUCHE si toutefois ce sont des noeuds et non des feuilles
		  // !! Uniquement le fils Gauche de Ba1. Le fils droit continue
		  // d'appartenir au même Node !!
		  TNode	*x	=	Ba1->NdG;
		  if (!x->IsLeaf()){
			  ((TABNode *)x)->p	=	NdG;
//			  x	=		Ba1->NdD;
//			  ((TABNode *)x)->p	=	NdG;
		  }
		  // Ratacher la balise Ba1 en fin de liste des balises de frère GAUCHE
		  LsBalG->Append(Ba1);
		  // Echanger les clés entre Ba1 et BaP (on échange aussi les
		  // références duales des atomes):
		  TContenu	*tmp	=	BaP->fils;
		  BaP->fils			=	Ba1->fils;
		  Ba1->fils			=	tmp;
		  TRecip	*tmd	=	BaP->dual;
		  BaP->dual			=	Ba1->dual;
		  Ba1->dual			=	tmd;
		  // Le clés ont été échangées.
		  // Le sous arbre gauche de Ba1 devient son  sous-arbre droit
		  Ba1->NdD	=	Ba1->NdG;
		  // Ce qui implique en même temps, que le père droit du fils de
		  // Ba1 se met à pointer sur NULL tandis que son père gauche
		  // devient Ba1.
		  Ba1->NdD->NdG	=	Ba1;
		  Ba1->NdD->NdD	=	NULL;
		  // Le fils GAUCHE de Ba1 pointe alors sur le même noeud que le
		  // fils droit de la dernière balise de frère GAUCHE.
		  // Cependant le Node gauche pouvait être vide et avoir un Node
		  // orphelin: donc on contrôle que Ba1 est non NULL.
		  // Par contre on a pas besion de mettre Orp->p puisqu'il pointe
		  // dejà sur un Node vide.
		  if (BaD){		  
			  Ba1->NdG	=	BaD->NdD;
			  BaD->NdD->NdD	=	Ba1;
		  }else{
			  Ba1->NdG	=	Orp;
			  Orp->NdD	=	Ba1;
		  }
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Cete fonction decide à partir du noeud NdP (qui possède toujours un	//
  // père puisque cela a été testé avant l'entrée dans la foncion) si il	//
  // faut procéder à une fusion ou à un partage.							//
  // Bien entendu, on préferera un partage si possible.						//
  ////////////////////////////////////////////////////////////////////////////
  void TABTree :: GivFus(TABNode *NdP,	TABNode	*Orp)
  {
	  TABNode	*NdFG,	*NdFD;

	  // Les lignes suivantes étaient en erreur:
	  // en effet, il se peut que NdP->os soit non null et qu'il ne
	  // soit pas frère droit de NdP. Pour en être sûr il faut passer par les
	  // balises
	  //NdFG	=	(TABNode *)NdP->op;		//	Frère GAUCHE
	  //NdFD	=	(TABNode *)NdP->os;		//	Frère DROIT
	  if (NdP->NdG)	NdFG	=	(TABNode *)NdP->NdG->NdG;else NdFG	=	NULL;
	  if (NdP->NdD)	NdFD	=	(TABNode *)NdP->NdD->NdD;else NdFD	=	NULL;

	  if ((NdFG) && (NdFG->GetFils()->Cardinal() >= a)){
		  // Le frère GAUCHE existe et possède a+1 fils, il peut donc en
		  // perdre un
		  // PARTAGE du Frere GAUCHE vers le frère NdP:
		  GivNode(NdFG, NdP, TRUE, Orp);	  
	  }else if ((NdFD) && (NdFD->GetFils()->Cardinal() >= a)){
		  // Le frère DROIT existe et possède a+1 fils, il peut donc en
		  // perdre un.
		  // PARTAGE du Frere DROIT vers le frère NdP:
		  GivNode(NdP, NdFD, FALSE, Orp);
	  }else if (NdFG){
		  // Aucun frère ne peut perdre de feuille mais il existe quand
		  // même un frère GAUCHE qui possède donc a fils (a-1 balises)
		  // et qui peut être fusionné avac NdP qui lui en possède a-1
		  // a TERME (une fois supprimée la feuille).
		  // FUSION du frère GAUCHE et du noeud NdP:
		  FusNode(NdFG, NdP, Orp);
	  }else if (NdFD){
		  // Aucun frère ne peut perdre de feuille mais il existe quand
		  // même un frère DROIT qui possède donc a fils (a-1 balises) et
		  // qui peut être fusionné avac NdP qui lui en possède a-1
		  // a TERME (une fois supprimée la feuille).
		  // FUSION du frère DROIT et du noeud NdP:
		  FusNode(NdP, NdFD, Orp);
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Remplacement d'une clé par une autre. Dasn de multiples cas, on peut	//
  // faire mieux et + rapide que de Faire d'abord un DelKey suivi d'InsKey	//
  ////////////////////////////////////////////////////////////////////////////
  short TABTree :: RepKey(TContenu *OldKey, TContenu *NewKey)
  {
	  return OK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Effacement d'une clé dans un arbre AB.									//
  // La clé recherchée et à effecer est passée sous forme d'un objet de		//
  // Classe TContenu dérivé, classe qui a la propriété de posséder des		//
  // opérateurs de comparaison, permettant d'établir une "relation d'ordre".//
  ////////////////////////////////////////////////////////////////////////////
  short TABTree :: DelKey(TContenu *obj)
  {
	  TABNode	*NdPere;
	  TLeaf *lf = SearchKey(obj, &NdPere);

	  if ((!lf)|| (*(((TKeyObj *)lf->GetFils())->GetFils())!=(*obj))){
		  return KO;		// Feuille inexistante: Aucune suppression
	  }else{
		  if (NdPere){
			  TList	*LstBal	=	(TList *)NdPere->GetFils();
			  if (!NdPere->p){
				  // Le Noeud pere est la racine
				  // Si elle possède 2 fils, elle ne peut pas en perdre
				  // Dans cas, on doit remonter les 2 feuilles au niveau 0
				  // avant que la feuille à supprimer le soit

				  if (LstBal->Cardinal() == 1){
					  // La racine ne possède qu'une balise et donc 2 fils
					  // dont la feuille a supprimer

					  // On supprime le niveau 0 et le niveau 1 prend sa place
					  Levels->Delete(0, 1);

					  // Toutes les feuilles (les 2) filles du noeud pere pointent
					  // sur NULL comme père gauche et droit. Ceci est automatiquement
					  // assuré par TQadNode::~ des balises (de la balise)

					  // A l'issue des dernières instructions, l'abre ne possède plus
					  // qu'1 niveau possédant 2 feuiiles dont une va être supprimée
				  }else{
					  // La racine possède + de 2 fils donc elle en aura encore
					  // au moins 2 après la suppression
					  // Rien a faire si ce n'est comme dans tous les autres cas
					  // d'appeller la routine de suppession de la feuille
				  }
			  }else{
				  // Le noeud père n'est pas la racine
				  // Il peut donc avoir des frères et on est obligé de procéder
				  // à une fusion ou à un partage si NdPere possède a-1 balises
				  // donc a fils (dont 1 est voué à disparaître.
				  if (LstBal->Cardinal() <= a-1){
					  // Appelle de la procedure récursive de Fusion/partage
					  GivFus(NdPere, NULL);
				  }
			  }
		  }else{
			  // Il n'y a pas de noeud père: Cela signifie que l'on va supprimer l'unique
			  // feuille de l'arbre. En effet, comme l'on crée une balis et une racine dès que
			  // l'arbre possède 2 feuilles, si on a pas de père pour la feuille à supprimer
			  // c'est que la feuille est seule. L'arbre est donc vide après la suppression

			  // On a donc rien a faire en dehors de la suppression de la feuille
		  }

		  // Suppression de la feuille
		  delete lf;
		  return OK;		// Feuille exitante: Suppression effectuée
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Cette Fonction retourne la feuille possédant la clé obj ou NULL si elle
  // n'est pas dans l'arbre.
  ////////////////////////////////////////////////////////////////////////////
  TLeaf* TABTree :: GetKey(TContenu *obj)
  {
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Cette Fonction retourne la feuille la + proche de la clé obj			//
  // et servant de base à l'insertion ou NULL si l'arbre est vide.			//
  // On en profite pour retourner le père de la feuille concernée dans le	//
  // pointeur np.															//
  ////////////////////////////////////////////////////////////////////////////
  TLeaf* TABTree :: SearchKey(TContenu *obj, TABNode** np)
  {
	  // Recuperer la racine
	  // Le 1er Atome de la liste Levels est un unique Node
	  // de niveau 0 (racine) mais contenu ds une liste à 1 seul elt
	  TAtom *A	=	(TAtom *)Levels->GetFils();
	  if (!A) return NULL;
	  TList *lst	=	(TList *)A->GetFils();

	  // 1er Node est soit une feuille soit un TABNode
	  // Mais si on a ce niveau il y a au - un Node
	  TNode *x  = (TNode *)lst->GetFils();
	  TBalise *bea;
	  *np	=	NULL; // par defaut feuille n'a pas de noeud pere

	  while (!x->IsLeaf()){
		  // x est alors un TABNode dont l'objet est une liste de balises
		  lst = (TList *)x->GetFils();
		  // On ne controle pas si la liste a des elts ou non car
		  // elle doit en avoir
		  bea = (TBalise *)lst->GetFils();
		  // on applique l'operateur virtuel de comparaison des Tcontenus
		  // on repère la dernière balise dont la clé est>à obj et qui correspond
		  // à la ième position dans les balises du noeud
		  TKeyObj	*tko = (TKeyObj *)bea->GetFils();
		  short flag_droit = 0;

		  while (*obj > *(tko->GetFils())){
			  if (bea->os){
				  bea = (TBalise *)bea->os;
				  tko = (TKeyObj *)bea->GetFils();
			  }else{
				  flag_droit = 1;
				  break;
			  }
		  }
		  // Dernier ABNode
		  *np	=	(TABNode *)x;
		  // La feuille ou ABNode suivant est le fils Gauche ou droit qui correspond
		  // au ième fils de x seolon qu'on est arrivé ou non jusqu'au bout des balises
		  // tout en étant>à la dernière balise
		  if (flag_droit){
			x = (TNode *)bea->NdD;
		  }else{
			x = (TNode *)bea->NdG;
		  }
	  }
	  return (TLeaf *)x;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'accès direct dans l'arbre ordonné.							//
  // Renvoie une référence à un "TKeyObj".									//
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TABTree :: operator []	(const long i ) const
  {
	  return (TContenu&)((*Levels)[Levels->Cardinal()-1][i]);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'accès direct dans l'arbre ordonné.							//
  // Renvoie un "TKeyObj *".												//
  ////////////////////////////////////////////////////////////////////////////
  TKeyObj *TABTree :: KeyPos(const long i) const
  {
	  return ((TKeyObj *)(&((*Levels)[Levels->Cardinal()-1][i])));
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction de recherche du contenant à la position i dans l'arbre de		//
  // recherche cette fonction est crée pour compatibilité avec la classe	//
  // TCtn afin de pouvoir classer les arbres de recherche dans la famille	//
  // des Containers.					@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TABTree :: GetAt(long pos) 
  {
	  TList	*LastLevel	=	(TList *)(&((*Levels)[Levels->Cardinal()-1]));
	  return (LastLevel->GetAt(pos));
  }
  ////////////////////////////////////////////////////////////////////////////
  //									@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TABTree :: GotAt ( long pos )
  {
	  TList	*LastLevel	=	(TList *)(&((*Levels)[Levels->Cardinal()-1]));
	  if ((pos >= 0) && (pos < LastLevel->nobj)) {
		  TContenant	*r = LastLevel->GetAt(pos);
		  LastLevel->objc	=	(TAtom *)r;
		  LastLevel->cobj	=	pos;
		  return r;
	  }else return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  //									@@@@@								//
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TABTree :: GotObj(long pos) 
  {
	  TList	*LastLevel	=	(TList *)(&((*Levels)[Levels->Cardinal()-1]));
	  return (LastLevel->GotObj(pos));
  }


  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'accès direct dans l'arbre ordonné.							//
  // Renvoie un "TContenu *".												//
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TABTree :: ValPos(const long i) const
  {
	  return (((TKeyObj *)(&((*Levels)[Levels->Cardinal()-1][i])))->ValKey);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction de recherche d'un élément ayant une valeur de clé donnée.		//
  ////////////////////////////////////////////////////////////////////////////
  TKeyObj *TABTree :: GetWhere(TContenu *val)
  {
	  // A implémenter: consistera simplement dans l'appel aux fonctions
	  // existantes de recherche d'une valeur de clé dans l'arbre.
	  // Cette fonctionnalité existe déjà dans le cadre de l'insertion
	  // de clé qu'il s'agisse d'arbres AB ou d'arbres AVL.
	  TABNode	*NdPere;
	  TLeaf *lf = SearchKey(val, &NdPere);
	  if ((!lf)|| (*(lf->GetFils())!=(*val))){
		  return NULL;		// Feuille inexistante
	  }else{
		  return ((TKeyObj *)lf->GetFils());
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Cardinalité d'un arbre AVL.											//
  ////////////////////////////////////////////////////////////////////////////
  long TABTree :: Cardinal	( ) const
  {
	  return ((*Levels)[Levels->Cardinal()-1]).Cardinal();
  }

  ////////////////////////////////////////////////////////////////////////////
  /// -------------------FONCTIONS DE LA CLASSE TMAILLON-------------------///
  //	élément pour listes simplement chaînées.							//
  ////////////////////////////////////////////////////////////////////////////
  TMaillon :: TMaillon ( )
  {
	  if (!boucle)	os	=	NULL; else os	=	this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TMaillon :: TMaillon ( TContenu *ptobj)
  {
	  SetFils(ptobj);
	  if (ptobj) ptobj->AddPere(this);
	  if (!boucle)	os	=	NULL; else os	=	this;
  }
  ////////////////////////////////////////////////////////////////////////////
  //	Dans une liste mono-chaînée, on ne supprime à priori que le 1er élément
  //	car on a pas de chaînage arrière. Par exemple, pour les piles, on entasse
  //	toujours sur le premier et on déplile toujours le premier.
  //	Seules les Files procèdent différement, puisque on enfile au niveau du
  //	premier et on défile le suivant du premier qui est aussi le dernier.
  ////////////////////////////////////////////////////////////////////////////
  TMaillon :: ~TMaillon ( )
  {
	TLstS*	lst	=	(TLstS *)GetPere( );
	if (lst){
		// Retrouver le maillon précédent
		TMaillon	*first	=	(TMaillon *)lst->GetFils();
		TMaillon	*prec;
		short	flmaj	=	1;

		if (first == this){
			// Pas la peine de chercher précédent:
			prec	=	lst->objn->os;
		}else{
			prec	=	first;
			while ((prec) && (prec->os != this)){
				prec = prec->os;
			}
		}

		if (prec)	prec->os	=	os;

		if (first == this){
			if (lst->nobj > 1) lst->SetFils(os); else lst->SetFils(NULL);
			if (lst->cobj)	lst->cobj--;
			flmaj	=	0;
		}

		if (lst->objc == this){
			if (os){
				lst->objc	=	os;
			}else{
				if (prec != this) lst->objc	=	prec; else lst->objc = NULL;	// si boucle et unique maillon
				if (lst->cobj)	lst->cobj--;
			}
			flmaj	=	0;
		}
		if (lst->objn == this){
			if (prec != this)	lst->objn	=	prec; else lst->objn = NULL;	// si bouclage et unique maillon
			flmaj	=	0;
		}
		if (flmaj){
			lst->objc	=	(TMaillon *)GetFils();
			lst->cobj	=	0;
		}
		lst->DecSize();					// un objet en moins
	}
  }  
  ////////////////////////////////////////////////////////////////////////////
  TContenu&	TMaillon :: operator [] (const	long	i ) const
  {
		long	count = 0;
		TMaillon	*mc	=	(TMaillon *)this;	// Voir warning C4270
		while ((count++ < i) && (mc = (TMaillon *)mc->GetNext()));
		return *mc;
  }
  ////////////////////////////////////////////////////////////////////////////
  TObj& TMaillon :: crochet( const long i)
  {
		long	count = 0;
		TMaillon	*mc	=	this;
		while ((count++<i) && (mc = (TMaillon *)mc->GetNext()));
		return *mc;
  }
  ////////////////////////////////////////////////////////////////////////////
  TRecip* TMaillon:: GetNext ( )
  {
	  return os;
  }
  ////////////////////////////////////////////////////////////////////////////
  TRecip* TMaillon:: GetPrev ( )
  {
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// --------------------FONCTIONS DE LA CLASSE TCASE---------------------///
  ////////////////////////////////////////////////////////////////////////////
  TCase :: TCase ( )
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  TCase :: TCase ( TContenu *ptobj)
  {
	  SetFils(ptobj);
	  // Maj méthode setpere pour Xiple reférences
	  if (ptobj) ptobj->AddPere(this);
  }
  ////////////////////////////////////////////////////////////////////////////
  TCase :: ~TCase ( )
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  TRecip	*TCase :: GetNext( )
  {
	return (this+1);
  }
  ////////////////////////////////////////////////////////////////////////////
  TRecip	*TCase :: GetPrev( )
  {
	return (this-1);
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu&	TCase :: operator [] (const	long	i ) const
  {
	TCase *t = (TCase *)this;		// voir problème de const et warning C4270
	return *(t+i);
  }
  ////////////////////////////////////////////////////////////////////////////
  TObj& TCase :: crochet( const long i)
  {
	return *((this+i));
  }
  

  ////////////////////////////////////////////////////////////////////////////
  /// ----------------------- FONCTIONS DE LA CLASSE TCTN : ----------------//
  ////////////////////////////////////////////////////////////////////////////
  TCtn :: TCtn( )
  {
	  nobj = 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Version TCtn de EstPereDe derivée de la virtuelle pure de TContenant
  // Le fait de faire une fonction a part par rapport à GetObjWhere est juste
  // pour la clareté du nom. A la limite, on pourrait très bien supprimer
  // GetObjWhere et garder EstPereDe( ): à voir.
  //
  // !!!! A TESTER: le fait que EstPereDe est dérivé d'une virtuelle "pure"
  // et appelle GetObjWhere qui n'est pas virtuelle ne pose-t-il pas de
  // PROBLEME ?????
  //
  //
  // La fonction retourne le contenu lui-même si le TCtn est son père et NULL
  // sinon on peut aussi, si on préfère récupérer la cellule qui contient le
  // contenu en question dans le TCtn gràce à la fonction
  // TCtn::GetCelWhere(Contenu)
  ////////////////////////////////////////////////////////////////////////////
  TContenu*		TCtn::EstPereDe( TContenu *f )		// INLINE
  {
	  return(GetObjWhere(f));
  }
  ////////////////////////////////////////////////////////////////////////////
/*  short			TCtn::Append(TContenu *o1, ...)
  {
	  return OK;
  }*/

  ////////////////////////////////////////////////////////////////////////////
  TContenu& TCtn :: GetCopy ( const TContenu& src )
  {
	TContenant	*reci = GetPere();
	TContenu	*no;
	if (! reci){
		TContenant	*r;
		long i;
		Libere( );
		Append(src.Cardinal());	// crée src.nobj contenants vides
		// copie physique des elements un a un:
		for (i = 0; i < src.Cardinal( ); i++) {
			no = src[i].MakObj();
			r  = GotAt(i);
			r->SetFils(no);
			no->AddPere(r);
		}
		return (*this);
	}else{
		delete this;
		no = src.MakObj();
		no->SetPere(reci);
		reci->SetFils(no);
  		return *(no);
	}
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TCtn :: operator = ( const TContenu& src )
  {
	  return GetCopy(src);
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TCtn :: operator []( const long i) const
  {
	  // Le transtypage suivant a été ajouté a cause du warnig C4270 et du problème
	  // de propagation des CONST
	  // ICI, on est obligés de passer par un pointeur temporaire transtypé de TCtn,
	  // car la fonction GotObj modifie le container, DONC on ne peut pas la déclarer
	  // en CONST fonction et du coup le compilateur ne veut pas qu'on appelle
	  // GotObj(i) <=> this->GotObj(i)
	  TCtn	*tmp	=	(TCtn *)this;
	  TContenu *ob = tmp->GotObj(i);
	  if (ob){
		return (*ob);
	  }else{
		// Quand on a une CASE ou un ATOM vide mais existant dans une liste
		// on retourne une référence au TRecip, qui est aussi un contenu
		// Ainsi lors des affectation Tableau[i] = variable, alors que
		// tableau[i] n'a pas encore été rempli, ce sera la méthode
		// TRecip operator = (TContenu&) qui sera appellée, laquelle
		// virtuelle copiera la donnée et fera pointer la cellule ou le
		// maillon sur la nouvelle donnée copiée
		return (TRecip&)(*tmp->GotAt(i)); //£££££££
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de comparaison de 2 containers. On effectue une comparaison,
  // élément par élément comme pour une chaîne de caractères
  ////////////////////////////////////////////////////////////////////////////
  short TCtn :: operator > ( TContenu& obj )
  {
	  TCtn		*CmpTo	=	(TCtn *)(&obj);
	  long		i, nb1 = Cardinal(), nb2 = CmpTo->Cardinal(), nb = __min(nb1, nb2);

	  for (i = 0; i < nb; i++){
		  if ((*this)[i] > (*CmpTo)[i]){
			  // Si l'élément courrant de this est > à l'élément de même
			  // indice dans la liste à comparer, this est définitivement
			  // > à l'autre container et on a pas besoin d'aller + loin
			  return TRUE;
		  }else if ((*this)[i] < (*CmpTo)[i]) {
			  // Si l'élément courrant de this est < à l'élément de même
			  // indice dans la liste à comparer, this est définitivement
			  // < à l'autre container et on a pas besoin d'aller + loin
			  return FALSE;
		  }
		  // Dans l'autre cas, cela signifie que l'on a pas encore pu
		  // départager les containers car les premiers éléments sont tous
		  // égaux et dans ce cas il faut continuer.
	  }
	  // Si on a parcourru tous les éléments (enfin le plus grand nombre
	  // d'éléments comparables étant donné que les containers peuvent ne pas
	  // avoir le même nombre d'éléments) sans trouver d'élément de this qui
	  // soit strictement supérieur au container CmpTo, c'est que this n'est pas
	  // strictement supérieur à CmpTo = obj
	  // Dans ce cas, cela veut même dire que les 2 containers sont égaux sur
	  // la plage comparable.

	  // Si l'on veut faire comme pour les chaînes de caractères et que this a +
	  // d'éléments que CmpTo, alors on renvoie VRAI (onc considère que
	  // "abcd" est > "abc")
	  if (nb1 > nb2) return TRUE; else return FALSE;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TCtn :: operator < ( TContenu& obj )
  {
	  TCtn		*CmpTo	=	(TCtn *)(&obj);
	  long		i, nb1 = Cardinal(), nb2 = CmpTo->Cardinal(), nb = __min(nb1, nb2);

	  for (i = 0; i < nb; i++){
		  if ((*this)[i] < (*CmpTo)[i]){
			  // Si l'élément courrant de this est < à l'élément de même
			  // indice dans la liste à comparer, this est définitivement
			  // < à l'autre container et on a pas besoin d'aller + loin
			  return TRUE;
		  }else if ((*this)[i] > (*CmpTo)[i]) {
			  // Si l'élément courrant de this est > à l'élément de même
			  // indice dans la liste à comparer, this est définitivement
			  // > à l'autre container et on a pas besoin d'aller + loin
			  return FALSE;
		  }
		  // Dans l'autre cas, cela signifie que l'on a pas encore pu
		  // départager les containers car les premiers éléments sont tous
		  // égaux et dans ce cas il faut continuer.
	  }
	  // Si on a parcourru tous les éléments (enfin le plus grand nombre
	  // d'éléments comparables étant donné que les containers peuvent ne pas
	  // avoir le même nombre d'éléments) sans trouver d'élément de this qui
	  // soit strictement inférieur au container CmpTo, c'est que this n'est pas
	  // strictement inférieur à CmpTo = obj
	  // Dans ce cas, cela veut même dire que les 2 containers sont égaux sur
	  // la plage comparable.

	  // Si l'on veut faire comme pour les chaînes de caractères et que this a +
	  // d'éléments que CmpTo, alors on renvoie VRAI (donc considère que
	  // "abc" est < "abcd")
	  if (nb1 < nb2) return TRUE; else return FALSE;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TCtn :: operator == ( TContenu& obj )
  {
	  TCtn		*CmpTo	=	(TCtn *)(&obj);
	  long		i, nb1 = Cardinal(), nb2 = CmpTo->Cardinal(), nb = __min(nb1, nb2);

	  for (i = 0; i < nb; i++){
		  if ((*this)[i] != (*CmpTo)[i]){
			  return FALSE;
		  }
	  }
	  if (nb1 == nb2) return TRUE; else return FALSE;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  short TCtn :: operator != ( TContenu& obj )
  {
	  TCtn		*CmpTo	=	(TCtn *)(&obj);
	  long		i, nb1 = Cardinal(), nb2 = CmpTo->Cardinal(), nb = __min(nb1, nb2);

	  for (i = 0; i < nb; i++){
		  if ((*this)[i] != (*CmpTo)[i]){
			  return TRUE;
		  }
	  }
	  if (nb1 == nb2) return FALSE; else return TRUE;
  }
  ////////////////////////////////////////////////////////////////////////////
  TObj& TCtn :: crochet( const long i)
  {
	  TObj *ob = GotObj(i);
	  return (*ob);
	  //return (*GotObj(i));
  }

  ////////////////////////////////////////////////////////////////////////////
  // Méthode virtuelle de dessin du container. On dessine tous les contenus.
  ////////////////////////////////////////////////////////////////////////////
  short	TCtn :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	TContenu*	Oi;
	long	i, nobj	=	Cardinal();
	for (i = 0; i < nobj; i++){
		  Oi	=	GotObj(i);
		  if (Oi) Oi->Draw(pDC, Rp);
	}
	return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Méthode virtuelle d'exécution d'un container. On Exécute tous les contenus.
  ////////////////////////////////////////////////////////////////////////////
  short	TCtn :: Execute(void *params)
  {
	TContenu*	Oi;
	short		reti;
	long	i, nobj	=	Cardinal();
	for (i = 0; i < nobj; i++){
		  Oi	=	GotObj(i);
		  if (Oi) reti	=	Oi->Execute(params);
	}
	return 0;	//	Ok
  }

  ////////////////////////////////////////////////////////////////////////////
  // Recherche de la 1ere cellule du container, celle dont l'objet poite sur//
  // SearchObj.																//
  ////////////////////////////////////////////////////////////////////////////
  TContenant*	TCtn :: GetCelWhere(TContenu	*SearchObj)
  {
	  long	i;
	  TContenant *r;
	  for (i=0; i < Cardinal( ); i++){
		  r = GotAt(i);
		  if (r->GetFils() == SearchObj){
			  return r;
		  }
	  }
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Recherche du 1er contenu dans le container, qui correspond au contenu	//
  // SearchObj.																//
  // La correspondance s'établit sur l'adresse: il s'agit alors bien du même//
  // objets physique en mémoire et non d'une comparaison par l'operator		//
  // surchargé == qui porterait sur le contenu (on aurait dans ce cas,		//
  // if (*r->GetFils() == *SearchObj)... ).									//
  ////////////////////////////////////////////////////////////////////////////
  TContenu*	TCtn :: GetObjWhere(TContenu	*SearchObj)
  {
	  long	i;
	  TContenant *r;
	  for (i=0; i < Cardinal( ); i++){
		  r = GotAt(i);
		  if (r->GetFils() == SearchObj){
			  return r->GetFils();
		  }
	  }
	  return NULL;
  }
		
  ////////////////////////////////////////////////////////////////////////////
  //	Rem: On pourrait se dire que cela serait mieux de faire un 
  //	TContenant->Append(NewObj) directement, plutôt que de faire un Append(), puis
  //	un SetFils et un AddPere, mais comme on l'a déjà vu (et reste à trouver pourquoi)
  //	la fonction Append(newobj) est confondue virtuellment
  //
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TCtn :: AddObj ( TContenu * NewObj )
  {
    TContenant	*NewR = Append( );

	NewR->SetFils(NewObj);
	NewObj->AddPere(NewR);
	return NewR;
  }
  ////////////////////////////////////////////////////////////////////////////
  long TCtn :: InsObj ( long pos, TContenu* obj )
  {
	TContenant	*newr = Insert( pos );
	if (!newr) return 0;
	newr->SetFils(obj);
	obj->AddPere(newr);
	return 1;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenant * TCtn :: SetAt( long pos, TContenu *NewO)
  {
	  TContenant	*rpos = GotAt( pos );
	  TContenu		*f;
	  if (rpos) {
		  // Si un objet existe, le contenant n'a pas le droit de l'effacer, sauf si
		  // cet objet n'a plus d'autre reférence auquel cas il se DOIT de le faire:
		  if (f = rpos->GetFils()){
			  // La cellule dont on veut remplacer le contenu possédait déjà un objet.
			  // Si ce dernier n'est représenté que dans cette cellule, il va devenir Orphelin
			  // et il faudra donc le détruire pour qu'il ne reste pas "Dundling Pointer"

			  // La fonction suivante renvoie NULL si l'objet contenu est référencé ailleurs
			  // et elle renvoie l'objet lui-même si il est en passe de devenir orphelin.
			  TContenu	*oldO	=	f->NaQunPere(rpos);
			  // rem normalement oldO est soit NULL soit==rpos->GetFils()
			  if (oldO)	delete oldO;
		  }
		  rpos->SetFils(NewO);
		  // On ajoute la cellule n° pos dans la liste des reférences de NewO
		  NewO->AddPere(rpos);
	  }
	  return rpos;
  }



  
  ////////////////////////////////////////////////////////////////////////////
  //			COPIES ET DEPLACEMENTS DE CONTAINERS:						//
  //			____________________________________						//
  //	Déplacement d'une partie d'un container générique source vers un	//
  //	container destination.												//
  //	Les containers peuvent être du type TList, TArrO ou tout autre.		//
  //	Les 2 containers n'ont pas besoin d'être du même type.				//
  //	Le container destination peut très bien être le même que le			//
  //	container source.													//
  //																		//
  //	L'algorithme procède en 2 étapes.									//
  //	-0 Création d'un container temporaire d'un type quelquonque:		//
  //																		//
  //	-1 Insertion de nmov éléments dans le container créé en première	//
  //	  étape.															//
  //	  Pour cela on peut créer soit un container de même type que le		//
  //      container source, soit créer un container d'un type fixé			//
  //      arbitrairement (dans ce cas prendre le + performant).				//
  //																		//
  //	-2 Déplacement des nmov objets du container source vers le container//
  //	  temporaire.														//
  //																		//
  //	-3 Supression des nmov éléments source (après avoir déplacé les		//
  //	  sources donc désaffectés).										//
  //																		//
  //	Les étapes 1,2,3 sont factorisables en une fonction qui sera répétée//
  //	dans l'autre sens pour copier depuis le container temporaire vers la//
  //	liste destination avec:												//
  //																		//
  //	-1 Insertion de nmov éléments dans le container destination.		//
  //																		//
  //	-2 Déplacement des nmov objets du container temporaire vers le		//
  //	   container destination.											//
  //																		//
  //	-3 Supression des nmov éléments du container temporaire.			//
  //																		//
  //	-4 Suppression du container temporaire.								//
  //																		//
  //																		//
  //	Remarques:															//
  //    1: L'étape 1 existe déjà et est la fonction virtuelle				//
  //	   Insert(pos, nb).													//
  //																		//
  //	2: L'étape n°2 n'existe pas en temps que fonction à l'heure			//
  //	   actuelle et sert à transférer des objets et à les déréférencer	//
  //	   du container source.												//
  //																		//
  //	3: L'étape n°3 existe déjà en virtuelle et est la fonction			//
  //	   Delete(pos, nb).													//
  //																		//
  //	4: Les étapes 1,2,3 vont être factorisée dans une fonction			//
  //	   commune qui se nommera: "Extrac".								//
  //	   Cette fonction PEUT être commune à tous les containers car		//
  //	   elle ne fait appel qu'à des fonction virtuelles pures:			//
  //	   - GotAt( ),														//
  //	   - Insert(pos, nb),												//
  //	   - Delete(pos, nb), ou encore virtuelles et déjà définies à la	//
  //	     base comme GetFils( ), SetFils( ).								//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  
  ////////////////////////////////////////////////////////////////////////////
  //																		//
  // EXTRACTION / TRANSFERT d'une partie de liste vers une autre:			//
  //																		//
  // "Extraction" des "nb" éléments à partir de la position "pos" depuis le	//
  // Container "source" this, puis insertion des ces éléments en position	//
  // "pos_dst" dans le Container destination "dst".							//
  // Remarque:																//
  // Le container "dst" est une référence à un container "générique", donc	//
  // un TList, TArrO ou autre. En temps que référence, il doit être déjà	//
  // créé à l'appel de la présente fonction.								//
  //																		//
  // ATTENTION:																//
  // Que se passe-t-il si la liste source et destination sont les mêmes ?	//
  // - Si la position pos_dst est supérieure pos+nb-1 soit "pos>=pos+nb",	//
  //   dans ce cas, il n'y a pas de problème !								//
  // - Par contre, si "pos_dst<pos", l'insertion des "nb" éléments dans le	//
  //   container destination (idem source soit "this"), va décaler d'autant	//
  //   les éléments "sources", dont l'indice sera augmenté de "nb" !!		//
  //   Cependant, le déplacement ne pose pas de problème car il suffit d'en	//
  //   tenir compte.														//
  // - Si en troisième possibilité, on a "(pos_dst>pos && pos<pos+nb)".		//
  //   Cela signifie que la position destination se situe quelque part dans	//
  //   l'intervalle des cellules sources à copier. Là, cela pose problème!!	//
  //   * Soit on ne déplace RIEN !!											//
  //   * Soit on considère que quoiqu'il en soit le résultat final doit être//
  //     que la cellule source "pos" doit au final se situer en pos_dst!!	//
  //     et dans ce cas, une partie des éléments se situant après le dernier//
  //     élément à déplacer se retrouve avant la liste déplacée.			//
  //     Dans ce dernier CAS, on est obligé de passer par une liste			//
  //     temporaire.														//
  // Pour l'instant on ne DOIT PAS passer une même liste source et			//
  // destination. Ensuite, dans un second temps, on peut facilement mettre	//
  // en place une copie pour les 2 1ers cas avec source=desti.				//
  //																		//
  // Comme pour l'instant les fonction "Extract" et "Duplic" ne sont		//
  // utilisées que par les fonction MoveInto et MoveFrom qui utilisent des	//
  // Containers temporaires, il n'y a pas de problème.						//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  long	TCtn::	Extrac	(long pos, long	nb,	long pos_dst, TCtn&	dst)
  {
	  long			i;
	  TContenu		*oi;
	  TContenant	*asi,	*adi;

	  // 1:	Insertion de "nb" éléments en position "pos_dst" dans le
	  //    container destination:
	  dst.Insert(pos_dst,	nb);
	  // 2:	Déplacement des "nb" contenus depuis le container source "this"
	  //    vers le container destination "dst":
	  for (i = 0; i < nb; i++){
		  // Cellule (Contenant générique TContenant soit un TAtom, TCase...)
		  // source:
		  asi	=	GotAt(pos + i);
		  // Contenu de cette cellule:
		  oi	=	asi->GetFils( );
		  // Contenant générique (TAtom, TCase ...) dans le container
		  // destination ("dst") vers lequel on transfère le Contenu "oi":
		  adi	=	dst.GotAt(pos_dst + i);
		  // Transfert de "oi" vers "adi": l'objet appartient maintenant
		  // à l'Atome/Cellule desti "adi"
		  adi->SetFils(oi);
		  // Prévenir "oi" qu'il a maintenant pour père (outre ses éventuelles
		  // autres références), la cellule "adi"
		  oi->AddPere(adi);
		  // Donc, à ce stade, l'objet "oi" possède au moins 2 références:
		  // - Une référence dans la liste source "this" (cellule "asi")
		  // - Une référence dans la liste destination "dst" (cellule "adi")
	  }
	  // 3:	Suppression des "nb" éléments de la liste source "this":
	  //    Cette suppression a pour effet de déréférencer tous les objets
	  //    "oi" de la liste source "this", sans pour autant détruire les
	  //    objets physiques "oi" qui restent référencés dans "dst"
	  Delete(pos,	nb);
	  // Retourner le nombre d'éléments extraits:
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  // DUPLICATION d'un morceau de liste.										//
  //																		//
  // Cette fonction effectue la copie des "nb" éléments du container		//
  // "générique" source "this", vers la position "pos_dst" du container		//
  // "générique destination "dst".											//
  // Le container destination étant une référence il doit déjà être créé à	//
  // l'entrée dans la fonction.												//
  //																		//
  // ATTENTION: les problèmes posés par la fonction "Extract" lorsque le	//
  // container "source" et le container "destination" sont identiques se	//
  // posent de lâ même façon dans la présente fonction!!!					//
  ////////////////////////////////////////////////////////////////////////////
  long	TCtn::	Duplic	(long pos, long	nb, long pos_dst, TCtn&	dst)
  {
	  long	i;
	  TContenu		*oi;
	  TContenant	*asi,	*adi;

	  // 1:	Insertion de "nb" éléments en position "pos_dst" dans le
	  //    container destination:
	  dst.Insert(pos_dst,	nb);
	  // 2:	Déplacement des "nb" contenus depuis le container source "this"
	  //    vers le container destination "dst":
	  for (i=0; i<nb; i++){
		  // Cellule (Contenant générique TContenant soit un TAtom, TCase...)
		  // source:
		  asi	=	GotAt(pos + i);
		  // Contenu de cette cellule:
		  oi	=	asi->GetFils( )->MakObj( );
		  // Contenant générique (TAtom, TCase ...) dans le container
		  // destination ("dst") vers lequel on transfère le Contenu "oi":
		  adi	=	dst.GotAt(pos_dst + i);
		  // Transfert de "oi" vers "adi": l'objet appartient maintenant
		  // à l'Atome/Cellule desti "adi"
		  adi->SetFils(oi);
		  // Prévenir "oi" qu'il a maintenant pour père (outre ses éventuelles
		  // autres références), la cellule "adi"
		  oi->AddPere(adi);
		  // Donc, à ce stade, l'objet "oi" possède au moins 2 références:
		  // - Une référence dans la liste source "this" (cellule "asi")
		  // - Une référence dans la liste destination "dst" (cellule "adi")
	  }
	  // Contrairement à la fonction "Extract" le container "Source" (this)
	  // n'est pas "dépossédé" de ses "nb" éléments.

	  // Retourner le nombre d'éléments extraits:
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Déplace les données du container "Générique" "src" en partant de la	//
  // position "pos_src" et sur "nmov" éléments pour les mettre dans l'objet	//
  // courrant, container générique "this".									//
  // L'utilisation d'un tableau, container de classe TArrO, assure la		//
  // possibilité que la source et la destination soient le même container.	//
  ////////////////////////////////////////////////////////////////////////////
  long	TCtn :: MovInto (TCtn& src, long pos_src, long nmov, long pos_dst)
  {
	  // On prend arbitrairement un TArrO comme container temporaire
	  TArrO	tmp;
	  // On extrait "nmov" éléments de this pour les mettre dans "tmp"
	  // et on les met au début de tmp (qui est vide au départ).
	  src.Extrac(pos_src, nmov, 0, tmp);
	  // On extrait "nmov" éléments de "tmp" pour les mettre dans "this"
	  // et on les met en position "pos_dst".
	  tmp.Extrac(0, nmov, pos_dst, *this);
	  // La destruction du container temporaire tmp se fait automatiquement
	  // car la portée de cet objet est locale

	  // Retourner le nombre d'éléments déplacés
	  return nmov;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Déplace les données du container "Générique" "this" en partant de la	//
  // position "pos_src" et sur "nmov" éléments pour les mettre dans l'objet	//
  // container générique "dst".												//
  // L'utilisation d'un tableau, container de classe TArrO, assure la		//
  // possibilité que la source et la destination soient le même container.	//
  ////////////////////////////////////////////////////////////////////////////
  long	TCtn :: MovFrom (TCtn& dst, long pos_src, long nmov, long pos_dst)
  {
	  //	Rem: on prend arbitrairement un TArrO comme container temporaire
	  TArrO	tmp;
	  Extrac(pos_src, nmov, 0, tmp);
	  tmp.Extrac(0,	nmov, pos_dst, dst);
	  return nmov;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Copie les données de src pour les mettre dans l'objet courrant.		//
  ////////////////////////////////////////////////////////////////////////////
  long	TCtn :: CpyInto (TCtn& src, long pos_src, long nmov, long pos_dst)
  {
	  //	Rem: on prend arbitrairement un TArrO comme container temporaire
	  TArrO	tmp;
	  src.Duplic(pos_src, nmov, 0, tmp);
	  tmp.Extrac(0,	nmov, pos_dst, *this);// là Extrac car il faut libérer tmp
	  return nmov;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Copie les données de this pour les mettre dans l'objet dst.			//
  ////////////////////////////////////////////////////////////////////////////
  long	TCtn :: CpyFrom (TCtn& dst, long pos_src, long nmov, long pos_dst)
  {
	  //	Rem: on prend arbitrairement un TArrO comme container temporaire
	  TArrO	tmp;
	  Duplic(pos_src, nmov, 0, tmp);
	  tmp.Extrac(0,	nmov, pos_dst, dst);
	  return nmov;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// ----------------------- FONCTIONS DE LA CLASSE TLIST: ----------------//
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  // Construction d'un liste TList sans aucun élément.						//
  ////////////////////////////////////////////////////////////////////////////
  TList ::  TList( )
  {
    objn = objc = NULL;
	cobj = 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Construction d'un liste TList contenant "n" éléments "Vides".			//
  ////////////////////////////////////////////////////////////////////////////
  TList ::  TList( const long n)
  {
    objn = objc = NULL;
	cobj = 0;
	Append(n);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Destruction de l'objet TList.											//
  // La destruction d'un container quelqu'il soit, entraîne la destruction	//
  // de toutes les cellules de ce container. Cependant, les TContenus des	//
  // Cellules qui seraient référencés dans d'autres containers ne seront pas//
  // détruits physiquement mais verront seulement leur liste de "pères"		//
  // révisée pour en retirer les cellules détruites.						//
  ////////////////////////////////////////////////////////////////////////////
  TList :: ~ TList( )
  {
	  Libere();
  }
  ////////////////////////////////////////////////////////////////////////////
  // Ajout d'un "Maillon" "Vide" en fin de Liste.							//
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TList :: Append ( )
  {
    TAtom	*NewAto = new TAtom;
	if (NewAto) Append(NewAto);        
	return NewAto;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Ajout du "Maillon" NewAto en fin de liste.								//
  ////////////////////////////////////////////////////////////////////////////
  TAtom*	TList :: Append ( TAtom * NewAto )
  {
    NewAto->os = NULL;
    NewAto->op = objn;
    NewAto->SetPere(this);
    if (nobj)
    {
      objn->os = NewAto;
      objn     = NewAto;
    }else
    {
	  SetFils(NewAto);
      objn = objc = NewAto;
      cobj = 0;
    }  
    nobj += 1;
	return NewAto;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Ajout de "nb" maillons "Vides" en fin de liste.						//
  ////////////////////////////////////////////////////////////////////////////
  long TList :: Append ( const long nb )
  {
	  long	i;
	  for (i = 0; i < nb; i++) { Append( );}
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Insertion de "nb" TAtom "vides" dans la liste, à la position "pos".	//
  // "pos" par de zéro poor aller jusqu'à n-1.								//
  // Si pos est égal au nombre d'objets du tableau, les "nb" cellules sont	//
  // simplement ajoutées en fin.											//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  long TList :: Insert ( long pos, long nb )
  {
	  long	i;
	  for (i = 0; i < nb; i++) Insert(pos);
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Insertion d'un nouveau maillon à la position "pos", le reste de liste	//
  // étant décalé vers la fin.												//
  // Les positions sont numérotées en partant de zéro.						//
  ////////////////////////////////////////////////////////////////////////////
  TContenant	*TList :: Insert ( long pos)	// insertion avant
  {
	TAtom	*newa = new TAtom( );
	if (!newa) return 0;
	Insert(pos, newa);
	return newa;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Insertion d'un nouveau Maillon "newa" dans la liste "this" et en		//
  // position "pos".														//
  // Remarque: la position du curseur ne change pas, le curseur est			//
  // éventuellement décalé à droite mais pointe toujours sur le même objet.	//
  //																		//
  // Si pos est égal au nombre d'éléments de la TList, GetAt renvoie NULL.	//
  // Dans ce cas le TAtom est ajouté en fin (équivanut à un Append).		//
  ////////////////////////////////////////////////////////////////////////////
  void TList :: Insert ( long pos, TAtom *newa )
  {
	  if (pos < 0) return; else{
		  // Recupérer la bonne position:
		  TAtom	*ati		=	(TAtom *)GetAt(pos);
		  TAtom *prv;
		  // TAtom précédent, NULL si pos=nobj
		  if (ati) prv		=	ati->op; else prv = objn;
		  newa->op			=	prv;
		  newa->os			=	ati;
		  if (ati) ati->op	=	newa;
		  if (prv){
			  prv->os	=	newa;
			  if (prv == objn){
				  objn = newa;
			  }else if (pos <= cobj){
				  cobj++;
			  }
		  }else{
			  // soit position 0, soit pas d'elts
			  SetFils(newa);
			  if (nobj) cobj++; else{
				  // pas d'elt
				  objc = objn = newa;
			  }
		  }
		  newa->SetPere(this);
		  nobj ++;
	  }
  }  
  ////////////////////////////////////////////////////////////////////////////
  // Connaissant le maillon atom, la fonction insere l'atome newa apres la postion
  // de atom
  // On a pas le droit de passer un atom=NULL en entrée
  ////////////////////////////////////////////////////////////////////////////
  void	TList :: InsAft	(TAtom *aft, TAtom* newa)
  {
		  TAtom	*nxt		=	aft->os;

		  newa->op			=	aft;
		  newa->os			=	nxt;
		  if (nxt) nxt->op	=	newa; else {
			  objn = newa;
		  }
		  aft->os	=	newa;
		  newa->SetPere(this);
		  // On RESET le curseur en position de fin car on suppose qu'on aggrandit
		  // la liste vers la fin et il faut que le curseur ne s'éloigne pas de la
		  // position d'insertion. Et comme de plus on ne peut pas contrairement à Insert(pos, Atome)
		  // Savoir ou on est en train d'inserer, on est obligé d'arbitrer
		  objc = objn;
		  cobj = nobj;
		  nobj ++;
	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Connaissant le maillon atom, la fonction insere l'atome newa avant la postion
  // de atom bef.
  // On a pas le droit de passer NULL comme position before
  ////////////////////////////////////////////////////////////////////////////
  void	TList :: InsBef	(TAtom *bef, TAtom* newa)
  {
		  TAtom *prv		=	bef->op;

		  newa->op			=	prv;
		  newa->os			=	bef;
		  if (prv) prv->os	=	newa; else{
			  SetFils(newa);
		  }
		  bef->op	=	newa;
		  newa->SetPere(this);
		  // On RESET le curseur en position de début car on suppose qu'on aggrandit
		  // la liste vers la debut et il faut que le curseur ne s'éloigne pas de la
		  // position d'insertion. Et comme de plus on ne peut pas contrairement à Insert(pos, Atome)
		  // Savoir ou on est en train d'inserer, on est obligé d'arbitrer
		  objc = (TAtom *)GetFils();
		  cobj = 0;
		  nobj ++;
  }
  ////////////////////////////////////////////////////////////////////////////
  void TList :: Libere( )
  {
	  while (GetFils()) delete fils;	// en sortie fils=NULL
	  objn = objc = NULL;				// rem: a vérifier mais normalement inutile
	  nobj = cobj = 0;					// car objc, cobj, objn doivent être mis à jour par la destruction
  }
  ////////////////////////////////////////////////////////////////////////////
  long TList :: Delete ( long pos, long nb )
  {
	  long	i;
	  for (i = 0; i<nb; i++){
		  delete GotAt(pos);
	  }
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Fonction renvoyant le "contenant générique" (TAtom) à la position "pos"//
  // de la TList "this".													//
  // Retourne NULL si pos est supérieur au nombre de données dans la liste	//
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TList :: GetAt ( long pos )
  {
	TAtom	*aget;
	if (pos > nobj - 1) return(NULL); else
	{
		if (pos >= cobj)
		{
			// Partir d'objc ou d'objn selon le cas :
			if (pos - cobj < nobj -1 -pos)
			{
				// il est plus rapide d'incrementer en partant d'objc:
				aget = (TAtom *)objc;							//  !!!!!!!!!!!!!! plus la peine de CASTER puisque objc=TAtom *
				while (cobj != pos)
				{
					aget = aget->os; pos --;
				}
				return(aget);
			}else
			{
				// il est plus rapide de decrementer en partant d'objn:
				aget = (TAtom *)objn;							//  !!!!!!!!!!!!!! plus la peine de CASTER puisque objn=TAtom *
				while (nobj - 1 != pos)
				{
					aget = aget->op; pos ++;
				}
				return(aget);
			}
		}else
		{
			// Partir d'obj1 ou d'objc selon le cas:
			if (pos < cobj - pos)
			{
				// il est plus rapide de partir d'obj1:
				aget = (TAtom *)GetFils();
				while (pos)
				{
					aget = aget->os; pos --;
				}
				return(aget);
			}else
			{
				// il est plus rapide de decrementer en partant d'objc: */
				aget = (TAtom *)objc;							//  !!!!!!!!!!!!!! plus la peine de CASTER puisque objc=TAtom *
				while (cobj != pos)
				{
					aget = aget->op; pos ++;
				}
				return(aget);
			}
		}
	}
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TList :: MakObj ( ) const
  {
	TList *newl = new TList;
	newl->GetCopy(*this);
    return newl;
  }
  ///////////////////////////////////////////////////////////
  TContenu* TList :: GotObj ( long pos )
  {
	  TContenant	*r = GotAt(pos);
	  if (r){
		  return r->GetFils();
	  }else return NULL;
  }
  ///////////////////////////////////////////////////////////
  TContenant* TList :: GotAt ( long pos )
  {
	  if ((pos >= 0) && (pos < nobj)) {
		  TContenant	*r = GetAt(pos);	// virtuelle pure de TCtn
		  objc	=	(TAtom *)r;
		  cobj	=	pos;
		  return r;
	  }else return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// --------------------------- CLASSE TLINEVOID: ------------------------//
  ////////////////////////////////////////////////////////////////////////////
  /// Cette classe sert à représenter une ligne Fichier ou SGBD extraite	//
  //  par un objet de Lecture/écriture de classe TLectG dérivé.				//
  //  Dans ce cas les lignes sont représentées par un tableau de void*,		//
  //  soit un void**, qui possède les divers champs de la ligne.			//
  //  On se sert alors d'un objet de classe TContGen dérivé qui convient	//
  //  bien car elle dérive à la fois de TContenu et est donc stockable en	//
  //  container, et en plus possède un membre void* nommé 'data' qui servira//
  //  ici à stocker la "pseudo-structure" void**. On ajoute donc en plus	//
  //  un membre 'nch' qui représente le nombre de champs par ligne.			//
  ////////////////////////////////////////////////////////////////////////////
  TLineVoid :: TLineVoid(short n, void* donnee)
  {
	  nch	=	n;
	  if (!n){
		  data	=	NULL;
	  }else{
		  if (donnee){
			data	=	donnee;
		  }else{
			data	=	(void **)calloc(n, sizeof(void *));
		  }
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  // destructeur d'un objet de ligne de table mémoire générique.			//
  // Le contenu des infos est stocké sous forme de void**.					//
  // Comme les données issus des lectures (SELECT ou FICHIER) sont copiées	//
  // physiquement, le destructeur doit libérer physiquement, non seulement	//
  // le tableau void**, mais aussi chaque champ individuellement.			//
  ////////////////////////////////////////////////////////////////////////////
  TLineVoid :: ~TLineVoid ()
  {
	  short	i;
	  void	**d	=	(void **)data;
	  if (!d) return;
	  for (i = 0; i < nch; i++){
		  if (d[i]) free(d[i]);
		  d[i]	=	NULL;
	  }
	  if (data) free(data);
	  data	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// ----------------------- FONCTIONS DE LA CLASSE TLSTS: ----------------//
  ////////////////////////////////////////////////////////////////////////////
  TLstS :: TLstS( )
  {
    objn = objc = NULL;
	cobj = 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  TLstS :: TLstS( const long	nb)
  {
    objn = objc = NULL;
	cobj = 0;
	Append(nb);
  }
  ////////////////////////////////////////////////////////////////////////////
  TLstS :: ~TLstS( )
  {
	  Libere();
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TLstS :: MakObj ( ) const
  {
	TLstS *newl = new TLstS;
	newl->GetCopy(*this);
    return newl;
  }
  ////////////////////////////////////////////////////////////////////////////
  //	Renvoie le maillon de psition n° pos (pos=0..n). Si pos dépasse la fin
  //	de la liste, renvoie NULL, sauf dans le cas des listes fermées ou on
  //	recommence au début.
  //	REM: ATTENTION: pos doit forcément être >=0 sinon, lorsque la liste
  //	est fermée, la fonction risque fort de ne jamais s'arrêter !!
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TLstS :: GetAt (long pos )
  {
	  long	count;
	  TMaillon	*mc;

	  if (pos < 0){
		  return NULL;
	  }else
	  if (pos > cobj){
		  if (pos == nobj-1) return objn;	// pour éviter de longues pertes de tps
		  //	Partir de objc
		  mc	=	objc;
		  count	=	pos	-	cobj;

		  while (count){
			 mc = mc->os;
			 count--;
		  }

//		  while ((count--) && (mc = mc->os));
	  }else{
		  //	On part du debut
		  mc	=	(TMaillon *)GetFils();
		  count	=	pos;
		  while ((count--) && (mc = mc->os));
	  }
	  return mc;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TLstS :: GotAt (long pos )
  {
	  if ((pos >= 0) && (pos < nobj)) {
		  TContenant	*r = GetAt(pos);
		  objc	=	(TMaillon *)r;
		  cobj	=	pos;
		  return r;
	  }else return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TLstS :: GotObj (long pos )
  {
	  return GetAt(pos)->GetFils();
  }
  ////////////////////////////////////////////////////////////////////////////
  long TLstS :: Append (const long nb )
  {
	  long	i;
	  for (i = 0; i < nb; i++) { Append( );}
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Rem: Dans tous les containers, la fonction Append() est la même. Donc
  // voir si on ne pourrait pas factoriser toutes ces fonctions dans TCTN.
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TLstS :: Append ( )
  {
	  TMaillon	*nm	=	new	TMaillon;
	  return Append(nm);
  }
  ////////////////////////////////////////////////////////////////////////////
  TMaillon *TLstS :: Append (TMaillon	*nm )
  {
	  nm->SetPere(this);
	  if (objn){
		  nm->os	=	objn->os;	// ds le cas des listes fermées
		  objn->os	=	nm;
	  }else{
		  SetFils(nm);
		  objc	=	nm;
	  }
	  objn		=	nm;
	  IncSize();
	  return nm;
  }
  ////////////////////////////////////////////////////////////////////////////
  //	Remarque: valable aussi pour les TLISTs. Comme lorsque l'on insère en
  //	position courrante (pos=cobj), le curseur (objc) est décalé vers la fin
  //	de la liste. Si on fait n insertions successives en une position donnée,
  //	et que le nombre d'insertions est important, on perd du temps, car le
  //	curseur s'éloigne progressivement de la position d'insertion. Ceci n'est
  //	pas génant lorsque l'on insère très proche du début de liste ou de la fin
  //	mais peut l'être plus si l'on insère en milieu.
  //	On pourrait alors modifier les 2 versions (celle de TList et de TLstS)
  //	de la fonction Insert pour faire en sorte que l'orsque l'on insère
  //	précisement en positon = cobj, que le curseur ne soit pas déplacé vers
  //	la droite MAIS RESTE en cobj (le pointeur objc est alors positionné sur
  //	le nouvel objet inseré !!
  //	UNE AUTRE SOLUTION consisterait à mettre systématiquement l'objet courrant
  //	au point d'insertion.
  ////////////////////////////////////////////////////////////////////////////
  TContenant *TLstS :: Insert (long pos )
  {
	  TMaillon*	nm	=	NULL;
	  TMaillon*	mp;

	  if (pos > 0){
		  mp	=	(TMaillon *)GetAt(pos - 1);	//	Maillon précédent
		  if (!mp){
			  return Append();	//	ajout en fin
		  }else{
			  nm	=	new	TMaillon;
			  // Si liste fermée et qu'on insère après dernier maillon, l'instruction
			  // suivante assure que le pointeur suivant du dernier maillon
			  // (le nouveau inséré) pointera sur le suivant de l'ancien dernier qui
			  // est éventuelement le premier.
			  nm->os	=	mp->os;
			  mp->os	=	nm;
			  if (pos >= cobj) cobj++;
		  }
	  }else if (pos == 0) {
		  nm		=	new	TMaillon;
		  nm->SetPere(this);
		  nm->os	=	(TMaillon *)GetFils();
		  SetFils(nm);	// version TContenant::SetFils() (juste fils=ptr)
		  if (!Cardinal()){
			  objc	=	objn	=	nm;
			  cobj	=	0;
		  }else{
			  // cas oû la liste est fermée sinon ne change pas le comportement:
			  if (objn->os) objn->os	=	nm;
			  cobj++;
		  }
	  }
	  IncSize();
	  return nm;
  }
  ////////////////////////////////////////////////////////////////////////////
  void	TLstS :: Libere ( )
  {
	  while (GetFils()) delete fils;
	  objn = objc = NULL;				// rem: a vérifier mais normalement inutile
	  nobj = cobj = 0;					// car objc, cobj, objn doivent être mis à jour par la destruction
  }
  ////////////////////////////////////////////////////////////////////////////
  long	TLstS :: Insert (long pos, long nb )
  {
	  long	i;
	  for (i = 0; i < nb; i++) Insert(pos);
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  long	TLstS :: Delete (long pos, long nb )
  {
	  long	i;
	  for (i = 0; i<nb; i++){
		  delete GotAt(pos);
	  }
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// ----------------------- FONCTIONS MEMBRES TARRO: --------------------///
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TArrO :: TArrO( )
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  TArrO :: TArrO( const long n)
  {
	  Append(n);
  }
  ////////////////////////////////////////////////////////////////////////////
  TArrO :: ~TArrO( )
  {
    Libere();
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TArrO :: MakObj ( ) const
  {
	TArrO *newv = new TArrO();
	//*newv = *this;
	newv->GetCopy(*this);
    return newv;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TArrO :: GetAt ( long pos )
  {
	  TCase	*tab	= (TCase	*)fils;
	  return &(tab[pos]);	// retourne la partie contenant de la bonne case
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TArrO :: GotAt ( long pos )	// exactement  même code que GetAt
  {	// en ce qui concerne les TArrO (pour compatibilité avec TList)
	  TCase	*tab	= (TCase	*)fils;
	  return &(tab[pos]);
  }
  ///////////////////////////////////////////////////////////
  TContenu* TArrO :: GotObj ( long pos )
  {
	  if ((pos >= 0) && (pos < nobj)) {
		  TContenant	*r = GetAt(pos);	// virtuelle pure de TCtn
		  return r->GetFils();
	  }else return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  void TArrO :: Libere ( )
  {
	  if (fils) delete [] (TCase *)fils;
	  // Il est très important d'annuler fils, car TContenant::~ va ensuite
	  // être appelé et va essayer de faire un delete fils. Or, comme on
	  // a deja libéré les cellules il faut être sûr que fils est à NULL,
	  // puisque l'on est obligé de faire un delete[] pour les tableaux.
	  // Donc on fait le delete ici, mais on spécifie que fils a été
	  // éffacé
	  fils	=	NULL;
	  nobj	=	0;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenant* TArrO :: Append ( )
  {
	  // REM: PLUTOT FAIRE UN INSERT(nobj, 1° car SINON ON CREE UNE CELLULE
	  // POUR ENBSUITE L'EFFACER ET COPIER UN OBJET NULL ce qui ne sert à rien
    TCase	*NewCel = new TCase;
	return (Append(NewCel));
  }
  ////////////////////////////////////////////////////////////////////////////
  // Ajoute une Cellule en fin du tableau.									//
  // Le cellule est passée en paramètre et existe donc déjà (elle a été		//
  // crée au préalable par l'utilisateur).									//
  // - La cellule peut déjà avoir un contenu: dans ce cas la fonction gère	//
  //   le référencement de la cellule par rapport au container, mais aussi	//
  //   le référencement du contenu par rapport au container (via le membre	//
  //   "dual").																//
  // - La cellule peut également avoir un fils à NULL.						//
  // C'est parceque on a le système de "dualité" que l'on crée une nouvelle	//
  // cellule et que l'on détruit "NewCel" avant de sortir.					//
  ////////////////////////////////////////////////////////////////////////////
  TCase	*TArrO :: Append ( TCase *NewCel )
  {
	  Insert(nobj, 1);
	  TCase		*ci	=	((TCase *)fils) + nobj - 1;
	  TContenu	*oi	=	NewCel->GetFils();
	  ci->SetFils(oi);
	  if (oi)	oi->AddPere(ci);
	  NewCel->SetFils(NULL);	// ne pas effacer l'objet en effacant cellule
	  NewCel->SetPere(NULL);	// pas tenter de réduire TArrO automatiquement
	  delete NewCel;
	  return ci;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Ajoute "nb" Cellules en fin du tableau.								//
  // Les cellules sont "vides" c'est à dire que leur pointeur "fils" est à	//
  // NULL.																	//
  // C'est donc à l'utilisateur de renseigner leur contenu.					//
  ////////////////////////////////////////////////////////////////////////////
  long TArrO :: Append ( const long nb )
  {
	  return (Insert (nobj, nb));
  }
  ////////////////////////////////////////////////////////////////////////////
  // Ajout "Direct" d'une liste de "TContenu dérivés".						//
  // On appelle la fonction avec une liste de "TContenu Dérivés", séparés	//
  // par des virgules.														//
  // ATTENTION: cependant, il ne faut pas oublier de terminer la liste par	//
  // un NULL si l'on ne veut pas risquer un plantage "Brutal".				//
  // Contrairement à la fonction simillaire de la classe TList, et étant	//
  // donné que l'ajout répété de plusieurs cellules dans un TArrO est plus	//
  // coûteuse que l'ajout "Direct" de n cellules dans le tableau, on procède//
  // en 2 étapes:															//
  // - On compte le nombre de TContenu dérivés à ajouter et on stocke ces	//
  //   éléments dans une liste temporaire.									//
  // - Une fois fini le "Comptage", on insère en une fois le bon nombre de	//
  //   cellules, puis on transfère les Contenus.							//
  ////////////////////////////////////////////////////////////////////////////
  short TArrO :: Append(TContenu *o1, ...)
  {
	va_list		Marker;
	TContenu*	oi	=	o1;
	TList		*Temp = new TList();
   
	va_start (Marker, o1);
	while (oi){
		Temp->Append(new TAtom(oi));
		oi	=	va_arg(Marker, TContenu*);
	}
	va_end   (Marker);
	// Transférer les n contenus dans les cellules créées:
	MovInto(*Temp, 0, Temp->Cardinal(), 0);
	// Détruire la liste temporaire:
	delete Temp;
	return 0;	// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  // Insertion de "nb" Cellules dans le tableau, à la position "pos".		//
  // "pos" par de zéro poour aller jusqu'à n-1.								//
  // Si pos est égal au nombre d'objets du tableau, les "nb" cellules sont	//
  // simplement ajoutées en fin.											//
  //																		//
  // REMARQUE: l'insertion de cellules dans un tableau est plus coûteuse	//
  // que l'insertion de "maillons"  dans une TList car, en effet on procède	//
  // de la façon suivante:													//
  // - On crée un tableau temporaire de n+nb éléments, soit la taille que	//
  //   doit prendre le tableau après insertion.								//
  // - Ensuite, on se charge de transférer les objets existants dans les	//
  //   "bonnes" cases du tableau temporaire.								//
  //																		//
  // Par contre, l'avantage du Tableau "TArrO" par rapport à la TList est	//
  // que l'accès à un élément donné est "immédiat" car il n'y a pas de		//
  // "parcour" à effectuer.													//
  ////////////////////////////////////////////////////////////////////////////
  long TArrO :: Insert ( long pos, long nb )
  {
	  TCase *tbc	=	new TCase [nobj + nb];
	  TCase *ci		=	tbc;
	  TCase	*cj		=	(TCase	*)fils;
	  TContenu	*oi;

	  long	i;

	  if ((pos > nobj) || (pos < 0) || (nb < 0)) return 0;	// echec
	  // Transférer 1ere partie du tableau dans nouveau tableau
	  if (cj) for (i = 0; i < pos; i++){
		  // Le père de la case i du tableau temporaire est le nouveau tableau
		  ci->SetPere(this);
		  // Récupérer le contenu dans l'ancienne liste:
		  oi	=	cj->GetFils();
		  // Dire à la nouvelle cellule "ci" que le contenu "oi" lui appartient:
		  ci->SetFils(oi);
		  // Dire au contenu "oi" que sa nouvelle cellule est "ci"
		  if (oi)	oi->AddPere(ci);
		  // Inutile de faire un SetPere(NULL) sur un TRecip que on va
		  // immédiatement effacer (cj), car c'est TRecip::~qui déréférence le pere
		  //cj->SetPere(NULL);	// pas tenter de réduire TArrO automatiquement

		  // Incrémenter les pointeurs de "TCase" du bon nombre d'octets
		  cj++;
		  ci++;
	  }
	  // Initialisation des nb cases vides, c'est à dire de la partie centrale:
	  for (i = pos; i < pos + nb; i++){
		  ci->SetPere(this);
		  ci++;
	  }
	  // Copie du restant du tableau initial:
	  for (i = pos + nb; i< nb + nobj; i++){
		  // Le père de la case i du tableau temporaire est le nouveau tableau
		  ci->SetPere(this);
		  // Récupérer le contenu dans l'ancienne liste:
		  oi	=	cj->GetFils();
		  // Dire à la nouvelle cellule "ci" que le contenu "oi" lui appartient:
		  ci->SetFils(oi);
		  // Dire au contenu "oi" que sa nouvelle cellule est "ci"
		  if (oi)	oi->AddPere(ci);
		  // Incrémenter les pointeurs de "TCase" du bon nombre d'octets
		  cj++;
		  ci++;
	  }
	  // Effacer l'ancien tableau
	  if (fils) delete [] fils;
	  // Incrémenter le nombre d'objets du tableau
	  nobj	+=	nb;
	  // Renseigner le nouveau pointeur de début de tableau
	  fils = tbc;
	  // Retourner le nombre d'éléments créés:
	  return nb;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Insertion d'une cellule "Vide" dans le tableau à la postition "pos".	//
  // Les positions sont numérotées à partir de zéro.						//
  ////////////////////////////////////////////////////////////////////////////
  TContenant	*TArrO :: Insert ( long pos)
  {
	  TCase	*ci;
	  Insert(pos, 1);
	  ci	=	(TCase *)fils;
	  return (ci+pos);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Destruction des "nb" cellules se situant à partir de la position "pos".//
  // Les positions sont numérotées à partir de zéro.						//
  // Les cellules sont détruites, MAIS les objets contenus ne sont détruits	//
  // que si ils ne sont pas référencés par d'autres Containers.				//
  ////////////////////////////////////////////////////////////////////////////
  long TArrO :: Delete ( long pos, long nb )
  {
	  TCase *tbc;
	  TCase	*cj		=	(TCase	*)fils;
	  TContenu	*oi;
	  long	i;

	  if (nobj > nb) tbc	=	new TCase [nobj - nb]; else  tbc = NULL;
	  TCase *ci		=	tbc;

	  // Transférer 1ere partie du tableau dans nouveau tableau
	  for (i = 0; i < pos; i++){
		  ci->SetPere(this);
		  oi	=	cj->GetFils();

		  ci->SetFils(oi);
		  if (oi)	oi->AddPere(ci);
		  cj->SetPere(NULL);	// pas tenter de réduire TArrO automatiquement
		  cj++;
		  ci++;
	  }
	  for (i = pos; i < pos + nb; i++){
		  cj->SetPere(NULL);	// ne pas réduire TArrO mais effacer contenu
		  cj++;
	  }
	  // Copie du restant du tableau initial:
	  for (i = pos; i< nobj - nb; i++){
		  ci->SetPere(this);
		  oi	=	cj->GetFils();

		  ci->SetFils(oi);
		  if (oi)	oi->AddPere(ci);
		  cj->SetPere(NULL);	// pas tenter de réduire TArrO automatiquement
		  cj++;
		  ci++;
	  }
	  if (fils) delete [] fils;	// seuls les nb cases/obj à effacer ont encore objets
	  nobj	-=	nb;			// reférencés, ainsi ces objets uniquement seront deletés
	  fils = tbc;
	  return nb;				// OK retourne nombre d'objets effacés
  }

  
  ////////////////////////////////////////////////////////////////////////////
  /// --------------------FONCTIONS DE LA CLASSE TOBJAPP ------------------///
  ////////////////////////////////////////////////////////////////////////////
  TObjApp :: TObjApp ( )
  {
	  // Id unique incrémental des objets Applicatifs
	  IdObj = TObjApp::nxt;
	  // Nom par défaut de l'objet applicatif
	  NmObj.Format("Obj Générique App n°:%ld", IdObj);
	  // Maintient l'Id incrémental et du nombre d'objets (on incrémente l'Id)
	  TObjApp :: Incr_Obj( );
  }                   
  ////////////////////////////////////////////////////////////////////////////
  TObjApp :: TObjApp(CString name, TContenu *po, TGBTree *DicoN, TGBTree *DicoI)
  {
	  // Id unique incrémental des objets Applicatifs
	  IdObj = TObjApp::nxt;
	  // Nom par défaut de l'objet applicatif
	  NmObj = name;
	  // Maintient l'Id incrémental et du nombre d'objets (on incrémente l'Id)
	  TObjApp :: Incr_Obj( );
	  // Pointeur sur l'objet:
	  pObj	=	po;
	  // Création d'un objet KeyObj pour indexation par Id:
	  TList	*Atts	=	new TList();
	  Atts->Append(this, NULL);
	  TKeyObj	*TkO	=	new TKeyObj(new TLong(IdObj), Atts);
	  DicoI->InsKey(TkO);
	  // Création d'un objet KeyObj pour indexation par Nom:
	  Atts	=	new TList();
	  Atts->Append(this, NULL);
	  TkO	=	new TKeyObj(new TString(NmObj), Atts);
	  DicoN->InsKey(TkO);
  }                   
  ////////////////////////////////////////////////////////////////////////////
  TObjApp :: ~TObjApp ( )
  {	// On a rien a effacer car l'effacement du TContenu fera pointer l'atome pere->fils sur NULL
	// et la donnée elle meme (entier..) sera effacé par son propre destrucuteur
	// effacer à la limite le char *NmObj lorsqu'il sera alloué
	TObjApp :: Decr_Obj( );			// Un objet de -
  }  
  ////////////////////////////////////////////////////////////////////////////
  long TObjApp :: GetIdobj ( )
  {
    return IdObj;
  }
  ////////////////////////////////////////////////////////////////////////////
  CString TObjApp :: GetNmobj ( )
  {
    return NmObj;			// nom de classe
  }
  ////////////////////////////////////////////////////////////////////////////
  void TObjApp :: Incr_Obj ( )
  {
    	TObjApp :: nb  ++;	// nombre total courrant d'objets
    	TObjApp :: nxt ++;	// Id incremental unique objet suivant
  }
  ////////////////////////////////////////////////////////////////////////////
  void TObjApp :: Decr_Obj( )
  {
	  TObjApp :: nb --;		// Destruction:	Un objet de -
  }
  ////////////////////////////////////////////////////////////////////////////
  /// -----------------------FONCTIONS DE LA CLASSE TSTRING: ----------------//
  ////////////////////////////////////////////////////////////////////////////
  TString :: ~TString ( )
  {
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TString :: TString ( )
  {
	  data = "";
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TString :: TString (CString st)
  {
	  data	=	st;	// Copie physique de st dans CString data
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TString :: MakObj ( ) const
  {
	TString	*news = new TString(data);
    return (news);
  }
  ////////////////////////////////////////////////////////////////////////////
  short TString :: operator > ( TContenu& obj)
  {
	TString *s = (TString *)&obj;
	return (data > s->data);
  }
  ////////////////////////////////////////////////////////////////////////////
  short TString :: operator < ( TContenu& obj)
  {
	TString *s = (TString *)&obj;
	return (data < s->data);
  }
  ////////////////////////////////////////////////////////////////////////////
  short TString :: operator == ( TContenu& obj)
  {
	TString *s = (TString *)&obj;
	return (data == s->data);
  }
  ////////////////////////////////////////////////////////////////////////////
  short TString :: operator == ( char *str)
  {
	return (!strcmp(data, str));
  }
  ////////////////////////////////////////////////////////////////////////////
  short TString :: operator != ( char *str)
  {
	return (strcmp(data, str));
  }


  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator != ( long lng)
  {
	return (data != lng);
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator != ( double dbl)
  {
	return (data != (long)dbl);
  }


  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator != ( double dbl)
  {
	return (data != dbl);
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator != ( long lng)
  {
	return (data != (double)lng);
  }


  ////////////////////////////////////////////////////////////////////////////
  short	TContenu :: operator ==	(char   *str)
  {
	  return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TContenu :: operator ==	(long    lng)
  {
	  return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TContenu :: operator ==	(double  dbl)
  {
	  return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TContenu :: operator !=	(char   *str)
  {
	  return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TContenu :: operator !=	(long    lng)
  {
	  return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short	TContenu :: operator !=	(double  dbl)
  {
	  return 0;
  }

  ////////////////////////////////////////////////////////////////////////////
  short TString :: operator != ( TContenu& obj)
  {
	TString *s = (TString *)&obj;
	return (data != s->data);
  }
    ////////////////////////////////////////////////////////////////////////////
  //TCHAR TString :: operator [] (const	long	i ) const
  //TContenu&	TString :: operator [] (const	long	i ) const
  //{
//	return data[i];
//  }

  ////////////////////////////////////////////////////////////////////////////
  /// ---------------FONCTIONS DE LA CLASSE TCOMPOSITEKEY: -----------------//
  ////////////////////////////////////////////////////////////////////////////
  TCompositeKey :: TCompositeKey()
  {
	  lscol	=	NULL;
	  Desc	=	NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  TCompositeKey :: ~TCompositeKey()
  {
	  if (lscol) delete lscol;
	  if (Desc)  free(Desc);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur de clé d'index composite:									//
  // On passe:																//
  // - 'nobj': nombre d'objets instances TContenu dérivé participant à la	//
  //    clé composite.														//
  // - 'c1'  : premier objet instance TContenu dérivé représentant la valeur//
  //           de "poids fort" de la valeur de clé composite.				//
  // - 's1'  : sens attribué à cet objet (1=ASC pour tri ascendant, et		//
  //           0=DESC pour tri descendant).									//
  // - suivi de ('ci', 'si'), couples de valeur objet, sens du tri.			//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  TCompositeKey :: TCompositeKey(long nobj, TContenu *c1, short s1, ...)
  {
	  va_list		Marker;
	  TContenu		*ci = c1;
	  short			 si = s1, i = 0;

	  lscol		=	new TArrO(nobj);
	  Desc		=	(short *)calloc(nobj, sizeof(short));

	  va_start (Marker, s1);
	  while (ci){
		  lscol->GetAt(i)->SetFils(ci);
		  Desc[i]	=	si;
		  ci	=	va_arg(Marker, TContenu*);
		  if (!ci) break;
		  si	=	va_arg(Marker, int);
		  i++;
	  }
	  va_end   (Marker);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur de clé d'index composite:									//
  // On passe:																//
  // - 'lscols': liste (ou container) d'objet instances TContenu dérivé,	//
  //             dont les valeurs composent la clé compposite.				//
  // - 'sens'  : tableau d'entier représetnant le sens de tri de chaque		//
  //             colonne (1=ASC pour ascendant, ET 0=DESC pour descendant).	//
  //																		//
  // Attention:  le container de colonnes 'lscols' en entrée doit être créé	//
  //             rempli et initialisé avant l'appel du constructeur ET ne	//
  //             DOIT PAS être détruit en retour.							//
  //             le tableau 'sens' doit aussi être créé, initialisé avant	//
  //             l'entrée dans le constructeur ET ne doit pas être libéré	//
  //             en retour de fonction.										//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  TCompositeKey :: TCompositeKey(TCtn *lscols, short *sens)
  {
	  lscol		=	lscols;
	  Desc		=	sens;

  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de comparaison différent '!='.								//
  // Pour une clé composite, cela consiste à comparer 1 à 1 les valeur de	//
  // la clé composite. La 1ère comparaison qui donne 'différent'			//
  // (!= est TRUE) implique que les 2 clés composites sont différentes ET	//
  // on retourne 1.															//
  // Par contre, TANT que le résultat de la comparaison individuelle n'est	//
  // pas 'différent' (!= est FAUX donc == est VRAI), on continue avec le	//
  // champ suivant.															//
  // En fin de compte, si on passé tous les champ en revue, c'est que		//
  // l'opérateur est FAUX (!= est FAUX).									//
  //																		//
  // Remarque: on ne contrôle pas que le nombre d'élements de la 1ère clé	//
  // composite 'this' est bien le même que celui de la seconde 'obj'.		//
  // Par conséquence, c'est à l'utilisateur de faire attention à utiliser	//
  // des objets de clé compatibles.											//
  ////////////////////////////////////////////////////////////////////////////
  short TCompositeKey :: operator != ( TContenu& obj)
  {
	  long i, nb = lscol->Cardinal();
	  TCompositeKey	*src	=	(TCompositeKey *)&obj;

	  for (i = 0; i < nb; i++){
			if ((*lscol)[i] != (*src->lscol)[i]){
				return 1;
			}
	  }
	  return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de comparaison égal '=='.									//
  // Pour une clé composite, cela consiste à comparer 1 à 1 les valeur de	//
  // la clé composite. La 1ère comparaison qui donne 'différent'			//
  // (!= est TRUE) implique que les 2 clés composites sont différentes ET	//
  // on retourne 0 (l'opérateur == est FAUX).								//
  // Par contre, TANT que le résultat de la comparaison individuelle n'est	//
  // pas 'différent' (!= est FAUX donc == est VRAI), on continue avec le	//
  // champ suivant.															//
  // En fin de compte, si on passé tous les champ en revue, c'est que		//
  // l'opérateur est VRAI (== est VRAI).									//
  //																		//
  // Remarque: on ne contrôle pas que le nombre d'élements de la 1ère clé	//
  // composite 'this' est bien le même que celui de la seconde 'obj'.		//
  // Par conséquence, c'est à l'utilisateur de faire attention à utiliser	//
  // des objets de clé compatibles.											//
  ////////////////////////////////////////////////////////////////////////////
  short TCompositeKey :: operator == ( TContenu& obj)
  {
	  long i, nb = lscol->Cardinal();
	  TCompositeKey	*src	=	(TCompositeKey *)&obj;

	  for (i = 0; i < nb; i++){
			if ((*lscol)[i] != (*src->lscol)[i]){
				return 0;
			}
	  }
	  return 1;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de comparaison supérieur '>'.								//
  // Pour une clé composite, cela consiste à comparer 1 à 1 les valeur de	//
  // la clé composite. La 1ère comparaison qui donne 'inférieur ou égal'	//
  // (> est FALSE) implique que la clé 'this' est inférieure ou égale à la	//
  // clé composites 'obj' et on retourne donc zéro (> est FALSE donc stop).	//
  // Par contre, SI le résultat de la comparaison individuelle est			//
  // 'supérieur' (> est VRAI), on stoppe et on retourne 1 ('>' est TRUE).	//
  // Si 'this' n'est ni 'suppérieur', ni 'inférieur', c'est qu'il est 'égal'//
  // et dans ce cas on doit continuer pour savoir si 'this' est '>' ou bien	//
  // si il est < à 'obj'.													//
  //																		//
  // En fin de compte, si on passé tous les champ en revue, c'est que		//
  // l'opérateur est FAUX (== est VRAI pour tous les champs).				//
  //																		//
  // CEPENDANT: lorsqu'un champ n'est pas trié en 'ASC' (ascendant) mais en	//
  // 'DESC' (descendant), alors on inverse la comparaison (le '>' devient	//
  // '<' et vice versa.														//
  //																		//
  // Remarque: on ne contrôle pas que le nombre d'élements de la 1ère clé	//
  // composite 'this' est bien le même que celui de la seconde 'obj'.		//
  // Par conséquence, c'est à l'utilisateur de faire attention à utiliser	//
  // des objets de clé compatibles.											//
  ////////////////////////////////////////////////////////////////////////////
  short TCompositeKey :: operator > ( TContenu& obj)
  {
	  long i, nb = lscol->Cardinal();
	  TCompositeKey	*src	=	(TCompositeKey *)&obj;

	  for (i = 0; i < nb; i++){
		  switch (Desc[i]){
			case ASC:
				if ((*lscol)[i] > (*src->lscol)[i]){
					return 1;
				}else if ((*lscol)[i] < (*src->lscol)[i]){
					return 0;
				}
				// Si égal on continue
			break;
			
			case DESC:
				if ((*lscol)[i] > (*src->lscol)[i]){
					return 0;
				}else if ((*lscol)[i] < (*src->lscol)[i]){
					return 1;
				}
				// Si égal on continue
			break;

			default:
				// Erreur
			break;

		  }
	  }
	  return 0; // tous égaux
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de comparaison supérieur '<'.								//
  // Pour une clé composite, cela consiste à comparer 1 à 1 les valeur de	//
  // la clé composite. La 1ère comparaison qui donne 'suppérieur ou égal'	//
  // (< est FALSE) implique que la clé 'this' est suppérieure ou égale à la	//
  // clé composites 'obj' et on retourne donc zéro (< est FALSE donc stop).	//
  // Par contre, SI le résultat de la comparaison individuelle est			//
  // 'inférieur' (< est VRAI), on stoppe et on retourne 1 ('<' est TRUE).	//
  // Si 'this' n'est ni 'suppérieur', ni 'inférieur', c'est qu'il est 'égal'//
  // et dans ce cas on doit continuer pour savoir si 'this' est '>' ou bien	//
  // si il est < à 'obj'.													//
  //																		//
  // En fin de compte, si on passé tous les champ en revue, c'est que		//
  // l'opérateur est FAUX (== est VRAI pour tous les champs).				//
  //																		//
  // CEPENDANT: lorsqu'un champ n'est pas trié en 'ASC' (ascendant) mais en	//
  // 'DESC' (descendant), alors on inverse la comparaison (le '>' devient	//
  // '<' et vice versa.														//
  //																		//
  // Remarque: on ne contrôle pas que le nombre d'élements de la 1ère clé	//
  // composite 'this' est bien le même que celui de la seconde 'obj'.		//
  // Par conséquence, c'est à l'utilisateur de faire attention à utiliser	//
  // des objets de clé compatibles.											//
  ////////////////////////////////////////////////////////////////////////////
  short TCompositeKey :: operator < ( TContenu& obj)
  {
	  long i, nb = lscol->Cardinal();
	  TCompositeKey	*src	=	(TCompositeKey *)&obj;

	  for (i = 0; i < nb; i++){
		  switch (Desc[i]){
			case ASC:
				if ((*lscol)[i] < (*src->lscol)[i]){
					return 1;
				}else if ((*lscol)[i] > (*src->lscol)[i]){
					return 0;
				}
				// Si égal on continue
			break;
			
			case DESC:
				if ((*lscol)[i] < (*src->lscol)[i]){
					return 0;
				}else if ((*lscol)[i] > (*src->lscol)[i]){
					return 1;
				}
				// Si égal on continue
			break;

			default:
				// Erreur
			break;

		  }
	  }
	  return 0; // tous égaux
  }

  
  ////////////////////////////////////////////////////////////////////////////
  /// -----------------------FONCTIONS DE LA CLASSE TREEL: -----------------//
  ////////////////////////////////////////////////////////////////////////////
  TReel :: ~TReel ( )
  {
	  int i=1;
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel :: TReel ( )
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel :: TReel ( double reel )
  {
    data   = reel;
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel :: TReel ( TReel& r)
  {
    data   = r.data;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TReel :: MakObj ( ) const
  {
	TReel	*newr = new TReel(data);
    return (newr);
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel& TReel :: operator = ( const TReel& src )
  {
	  data = src.data;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel& TReel :: operator = (double dsrc)
  {
	  data = dsrc;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel :: operator double ()
  {
	  return data;
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel& TReel :: operator = ( const TLong& src )
  {
	  data = (double) src.data;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TReel :: operator = ( const TContenu& src )
  {
	  TReel *r = (TReel *)(&src);
	  data = r->data;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu&	TReel :: operator [] (const	long	i ) const
  {
	// La encore on est obligés de passer par un pointeur temporaire transtypé
	// (warning C4270) et erreur en cascade des CONST
	TReel *r = (TReel *)this;
	return (*(r+i));
  }
  ////////////////////////////////////////////////////////////////////////////
  TObj& TReel :: crochet( const long i)
  {
	return *((this+i));
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator > ( TContenu& obj)
  {
//  le 01/05/2002 !!! Ce code a été supprimé pour tester
//  les autres opérateurs de comparaison permettant notamment
//  de comparer les netier et reel même lorsqu'il sont sous
// forme de TContenu £££££
//	TReel *r = (TReel *)&obj;
//	if (data > r->data) return 1; else return 0;
	if (obj < data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator < ( TContenu& obj)
  {
//	TReel *r = (TReel *)&obj;
//	if (data < r->data) return 1; else return 0;
//  £££££
	if (obj > data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator < ( TLong& obj)
  {
	if (data < (double)obj.data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator > ( TLong& obj)
  {
	if (data > (double)obj.data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator < ( TReel& obj)
  {
	if (data < obj.data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator > ( TReel& obj)
  {
	if (data > obj.data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator == ( TContenu& obj)
  {
	TReel *r = (TReel *)&obj;
	if (data == r->data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator != ( TContenu& obj)
  {
	TReel *r = (TReel *)&obj;
	if (data != r->data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel TReel :: operator *	(const TReel& Rdroit)
  {
	  return TReel(data * Rdroit.data);
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel TReel :: operator +	(const TReel& Rdroit)
  {
	  return TReel(data + Rdroit.data);
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel TReel :: operator -	(const TReel& Rdroit)
  {
	  return TReel(data - Rdroit.data);
  }
  ////////////////////////////////////////////////////////////////////////////
  TReel& TReel :: operator *=	(double scal)
  {
	  data	*= scal;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de comparaison avec des types différents:
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator > ( double dbl)
  {
	if (data > dbl) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator > ( long lng)
  {
	if (data > ((double)lng)) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator < ( double dbl)
  {
	if (data < dbl) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator < ( long lng)
  {
	if (data < ((double)lng)) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator == ( double dbl)
  {
	if (data == dbl) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TReel :: operator == ( long lng)
  {
	if (data == ((double)lng)) return 1; else return 0;
  }

  ////////////////////////////////////////////////////////////////////////////
  /// -----------------------FONCTIONS DE LA CLASSE TLONG: -----------------//
  ////////////////////////////////////////////////////////////////////////////
  TLong :: ~TLong ( )
  {
	  int i=1;
  }
  ////////////////////////////////////////////////////////////////////////////
  TLong :: TLong ( TLong& l)
  {
    data   = l.data;
  }
  ////////////////////////////////////////////////////////////////////////////
  TLong :: TLong ( )
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  TLong :: TLong ( long entl )
  {
    data  = entl;
  }  
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TLong :: MakObj ( ) const
  {
	TLong	*newl = new TLong(data);
    return (newl);
  }
  ////////////////////////////////////////////////////////////////////////////
  TLong& TLong :: operator = ( const TReel& src )
  {
	  data = (long)src.data;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TLong& TLong :: operator = ( const TLong& src )
  {
	  data = src.data;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TLong :: operator = ( const TContenu& src )
  {
	  return TContenu :: operator = (src);
  }

  ////////////////////////////////////////////////////////////////////////////
  TContenu&	TLong :: operator [] (const	long	i ) const
  {
	// La encore on est obligés de passer par un pointeur temporaire transtypé
	// (warning C4270) et erreur en cascade des CONST
	TLong *l = (TLong *)this;
	return (*(l+i));
  }
  ////////////////////////////////////////////////////////////////////////////
  TObj& TLong :: crochet( const long i)
  {
	return *((this+i));
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator > ( TContenu& obj)
  {
	TLong *r = (TLong *)&obj;
	if (data > r->data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator < ( TContenu& obj)
  {
	TLong *r = (TLong *)&obj;
	if (data < r->data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator < ( TReel& obj)
  {
	if (data < (long)obj.data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator > ( TReel& obj)
  {
	if (data > (long)obj.data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator < ( TLong& obj)
  {
	if (data < obj.data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator > ( TLong& obj)
  {
	if (data > obj.data) return 1; else return 0;
  }

  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator == ( TContenu& obj)
  {
	TLong *r = (TLong *)&obj;
	if (data == r->data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator != ( TContenu& obj)
  {
	TLong *r = (TLong *)&obj;
	if (data != r->data) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de comparaison avec des types différents:
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator > ( long lng)
  {
	if (data > lng) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator > ( double dbl)
  {
	if (data > ((long)dbl)) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator < ( long lng)
  {
	if (data < lng) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator < ( double dbl)
  {
	if (data < ((long)dbl)) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator == ( long lng)
  {
	if (data == lng) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TLong :: operator == ( double dbl)
  {
	if (data == ((long)dbl)) return 1; else return 0;
  }
  ////////////////////////////////////////////////////////////////////////////
  /// ----------------------FONCTIONS DE LA CLASSE TPILE: ------------------//
  ///	Implémentation des PILES à l'aide de containers génériques.			//
  ///	Même si la classe TLstS est la plus qualifiée pour gérer les piles	//
  //	La classe TPILE est à même d'être gérée par tout container.			//
  ///																		//
  ////////////////////////////////////////////////////////////////////////////
  TPile::TPile( )
  {
	  //TMaillon::boucle = 0;
  }


  ////////////////////////////////////////////////////////////////////////////
  //	Description: empile l'objet obj en fin de container de PILE.		//
  //	Renvoie le contenant (cellule/Maillon) créé à cet effet.			//
  //	REM: Il est nettement mieux d'empiler et de dépiler au debut, car	//
  //	on a pas besoin de rechercher le précédent qui est une opération	//
  //	longue dès qu'il y a beaucoup d'elts.								//
  ////////////////////////////////////////////////////////////////////////////
  TContenant*	TPile::Empile(TContenu*	obj)
  {
	  InsObj(0, obj);
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  //	Description: dépile le dernier objet de la pile.					//
  //	La fonction renvoie l'objet pointé par ce dernier élément.			//
  //	Le maillon lui-même est supprimé de la pile et c'est à l'utilisateur//
  //	d'éffacer l'objet ainsi dépilé si il le veut.						//
  //	Le compteur de référence de l'objet dépilé quant à lui est			//
  //	décrémenté.															//
  ////////////////////////////////////////////////////////////////////////////
  TContenu*		TPile::Depile( )
  {
	  TMaillon*	last	=	(TMaillon*)GetFils();
	  TContenu*	obj		=	last->GetFils();
	  //	Enlever la référence de l'objet pour last
	  obj->PlusFilsDe(last);

	  //	Mettre fils à NULL pour que e Recip ne tente pas l'effacement de l'objet
	  //	et pas par la fonction SetFils (qui tente d'effacer l'ancien contenu)
	  last->fils	=	NULL;

	  //	Effacer le dernier élément du container:
	  //	Rem: pour cela on ne peut pas pour l'instant appeler directement delete last
	  //	Car si on gère la PILE avec un TArrO, on a pas implémenté de delete TCase
	  //	qui AUTO-REDUISE le container (à faire)
	  //Delete(Cardinal()-1, 1);
	  Delete(0, 1);
	  //	Retourner l'objet détaché:
	  return obj;
  }



  ////////////////////////////////////////////////////////////////////////////
  // Rem: pour les files, on a besoin que la liste soit fermee que si l'on ne maintient
  // qu'un pointeur (le dernier) dont le suivant point sur le dernier. Sinon, en maintenant
  // a la fois un pointeur sur le 1er elt et le dernier, la liste peut etre fermee ou non
  ////////////////////////////////////////////////////////////////////////////
  TFile::TFile( )
  {
	  //TMaillon::boucle = 0;
  }


  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TContenant*	TFile::Enfile(TContenu*	obj)
  {
	  AddObj(obj);
	  // Rem: comme pour TPile::Empile, si l'on veut retourner le contenant
	  // il est necessaire de decomposer en Append()..et de reprendre les instructions
	  // contenues dans TCtn::AddObj()
	  return NULL;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TContenu*		TFile::Defile( )
  {
	  TMaillon*	last	=	(TMaillon*)GetFils();
	  TContenu*	obj		=	last->GetFils();
	  //	Enlever la référence de l'objet pour last
	  obj->PlusFilsDe(last);

	  //	Mettre fils à NULL pour que e Recip ne tente pas l'effacement de l'objet
	  //	et pas par la fonction SetFils (qui tente d'effacer l'ancien contenu)
	  last->fils	=	NULL;

	  //	Effacer le dernier élément du container:
	  //	Rem: pour cela on ne peut pas pour l'instant appeler directement delete last
	  //	Car si on gère la PILE avec un TArrO, on a pas implémenté de delete TCase
	  //	qui AUTO-REDUISE le container (à faire)
	  //Delete(Cardinal()-1, 1);
	  Delete(0, 1);
	  //	Retourner l'objet détaché:
	  return obj;
  }


  ////////////////////////////////////////////////////////////////////////////
  /// ----------------------FONCTIONS DE LA CLASSE TMATRICE: ---------------//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice::TMatrice(long	nli,	long	nco)
  {
	data	=	(double **)malloc(nli*sizeof(double *));
	if (data){
		long	i;
		for (i=0; i<nli; i++){
			data[i]	=	new double[nco];
			memset(data[i], 0, (size_t)(nco*sizeof(double)));
		}
	}
	nl	=	nli;
	nc	=	nco;
	MatInv	=	NULL;		// Aucune inverse n'a été calculée
	Deter	=	0.0;		// Le determinant est inconnu
	Trace	=	0;			// La trace est inconnue
	ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	VecPro	=	NULL;
	MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Création d'un matrice (nl,nc) avec initialisation à une valeur donnée.	//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice::TMatrice(long	nli,	long	nco, double ValDef)
  {
	data	=	(double **)malloc(nli*sizeof(double *));
	if (data){
		long	i, j;
		for (i=0; i<nli; i++){
			data[i]	=	new double[nco];
			for (j = 0; j < nco; j++){
				data[i][j]	=	ValDef;
			}
		}
	}
	nl	=	nli;
	nc	=	nco;
	MatInv	=	NULL;		// Aucune inverse n'a été calculée
	Deter	=	0.0;		// Le determinant est inconnu
	Trace	=	0;			// La trace est inconnue
	ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	VecPro	=	NULL;
	MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur d'une matrice carrée.										//
  //																		//
  // Ce contructeur crée une matrice carrée, qui par défaut est la matrice	//
  // IDENTITE.																//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice::TMatrice(long	n)
  {
	// Constructeur de matrice Identité
	data	=	(double **)malloc(n*sizeof(double *));
	if (data){
		long	i, j;
		for (i=0; i<n; i++){
			data[i]	=	new double[n];
			for (j=0; j<n; j++){
				if (i!=j)	data[i][j]	=	0.0; else data[i][j]	=	1.0;
			}
		}
	}
	nl	=	nc	=	n;
	MatInv	=	NULL;		// Aucune inverse n'a été calculée
	Deter	=	(double)n;	// Le determinant est n
	Trace	=	n;			// La trace est toute calculée
	ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	VecPro	=	NULL;		// La matrice des vecteurs propres n'existe pas
	MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur d'une matrice non initialisée.							//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice::TMatrice( )
  {
	data	=	NULL;
	nl	=	nc	=	0;
	MatInv	=	NULL;		// Aucune inverse n'a été calculée
	Deter	=	(double)0;	// Le determinant est 0
	Trace	=	0;			// La trace est toute calculée
	ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	VecPro	=	NULL;
	MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur d'une matrice carrée.										//
  //																		//
  // Ce contructeur crée une matrice carrée, avec valeur initiale à ValDef	//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice::TMatrice(long	n, double ValDef)
  {
	data	=	(double **)malloc(n*sizeof(double *));
	if (data){
		long	i, j;
		for (i=0; i<n; i++){
			data[i]	=	new double[n];
			for (j=0; j<n; j++){
				data[i][j]	=	ValDef;
			}
		}
	}
	nl	=	nc	=	n;
	MatInv	=	NULL;		// Aucune inverse n'a été calculée
	Deter	=	(double)n;	// Le determinant est n
	Trace	=	n;			// La trace est toute calculée
	ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	VecPro	=	NULL;
	MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur d'une matrice copie de la matrice passée en paramètre.	//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice::TMatrice(const TMatrice& Source)
  {
	data	=	(double **)malloc(Source.nl*sizeof(double *));
	if (data){
		nl	=	Source.nl;
		nc	=	Source.nc;
		long	i, j;
		for (i=0; i<nl; i++){
			data[i]	=	new double[nc];
			for (j=0; j<nc; j++){
				data[i][j]	=	Source.data[i][j];
			}
		}
	}
	Deter	=	Source.Deter;
	Trace	=	Source.Trace;

	// Rem: Pour l'instant, lorsque l'on copie une matrice dans une autre, on
	// peut très copier les valeurs telles que le determinant, la trace...
	// mais on ne peut pas copier le pointeur sur la matrice inverse ou la
	// matrice des vecteurs propres, CAR EN EFFET, du coup plusieurs matrices
	// vont pointer sur la même matrice Inverse (ou diago). OR, lorsque la matrice
	// inverse va être détruite, seule sont reflet dans l'une des matrices dont elle
	// est l'inverse va être déréférencée. Ainsi on risque d'en avoir une qui pointe
	// sur une matrice inverse qui n'existe plus.
	// TANT que l'on ne gère pas le "multi-référencement" du lien Matrice-Inverse,
	// chaque matrice doit pointer sur SA propre version de la matrice inverse.
	// On verra éventuellement et ULTERIEUREMENT si l'on peut et l'on doit gérer des
	// liens multiples entre MATRICES et MATRICE INVERSE
	MatInv	=	NULL;
	ValPro	=	NULL;
	VecPro	=	NULL;
	MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Constructeur de Matrice en passant une liste de Vecteurs lignes.		//
  // Remarque:																//
  // Il est de la responsabilité du programmeur de passer des vecteurs		//
  // lignes qui fassent tous le même nombre de colonnes. De plus, il faut	//
  // terminer la liste par NULL.											//
  //																		//
  // Remarque importante: on a choisi, mais c'est arbitraire, de ne pas		//
  // copier physiquement les données des vecteurs dans la matrice, mais de	//
  // récupérer les pointeurs. C'est pourquoi, on remet les pointeurs des	//
  // vecteurs à NULL avant de sortir du constructeur, ce qui évite à la		//
  // destruction des vecteurs que cela ne plante.							//
  // MAIS dans ce cas, les vecteur ne sont plus utilisables de façon		//
  // individuelle.															//
  // Si l'on veut une version qui laisse intacte les vecteurs d'origine, il	//
  // faut spécifier le paramètre keep = TRUE.								//
  //																		//
  // Autre remarque: si les vecteurs lignes venaient à ne pas avoir tous la	//
  // même longueur (le même nombre de colonnes), on prendra le nombre de	//
  // colonnes le plus petit des différents vecteurs. Ceci ne posera pas de	//
  // problème de gestion de mémoire car quand on libère la mémoire (free)	//
  // le nombre de colonnes ne sert pas.										//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice::TMatrice(short keep, TVect* v1, ...)
  {
	  va_list	Marker;
	  TVect* vi	=	NULL;

	  nc	=	nl	=	0;
	  // Comptage du nombre de vecteurs lignes:
	  va_start (Marker, v1);
	  vi	=	v1;
	  while (vi){
		  nl++;
		  if (!nc){
			  nc	=	vi->nc;
		  }else{
			  if (vi->nc < nc) nc = vi->nc;
		  }
		  vi	=	va_arg(Marker, TVect*);
	  }
	  va_end   (Marker);
	  // Maintenant on a le nombre de vecteurs lignes
	  // Il nous reste à construire la matrice correspondante
	  data	=	(double **)calloc(nl, sizeof(double *));
	  long	i = 0;
	  va_start (Marker, v1);
	  vi	=	v1;
	  while (vi){
		  data[i]	=	vi->data[0];
		  if ((vi->data) && (vi->data[0])){
			  // On préviens le vecteur qu'il n'a plus de données
			  // mais seulement si le paramètre keep est FALSE
			  if (!keep)	vi->data[0]	=	NULL;
		  }
		  i++;
		  vi	=	va_arg(Marker, TVect*);
	  }
	  va_end   (Marker);
	  MatInv	=	NULL;		// Aucune inverse n'a été calculée
	  Deter	=	0.0;			// Le determinant est n
	  Trace	=	0.0;			// La trace est toute calculée
	  ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	  VecPro	=	NULL;
	  MatDia	=	NULL;		// Pas de matrice diagonale
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Cast d'une TMatrice en TVect.											//
  ////////////////////////////////////////////////////////////////////////////
/*  TMatrice :: operator TVect ()
  {
	  return (*(TVect *)this);
  }*/

  ////////////////////////////////////////////////////////////////////////////
  // Calcule la trace (Somme de la diagonale d'une matrice carrée et la		//
  // renvoie.																//
  ////////////////////////////////////////////////////////////////////////////
  double TMatrice::CalTrace()
  {
	  // Controle carré
	  if (!IsCarre()) return 0;
	  long i;
	  Trace = 0.0;
	  for (i = 0; i < nl; i++){
		  Trace += data[i][i];
	  }
	  return Trace;
  }
  
  ////////////////////////////////////////////////////////////////////////////
  // Cette fonction initialiseune matrice carrée à l'IDENTITE.				//
  // On réserve la possibilité d'initialiser la constante de diagonale à une//
  // autre valeur que 1.0, bien que cela ne serve pas forcément souvent.	//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::Identite(double dia)
  {
	  // Controle carré
	  if (!IsCarre()) return ISNOTCARR;
	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < i; j++){
			  data[i][j]	=	data[j][i]	=	0.0;
		  }
		  data[i][i]	=	dia;
	  }
	  Trace	=	((double )nl) * dia;// La trace est toute calculée
	  Deter	=	(double)nl;			// Le determinant est n

	  // On fait pointer la matrice diagonale sur elle même
	  // toutefois, il faudra faire attention
	  if (!MatDia) MatDia	=	this;
	  if (!ValPro) ValPro	=	this;
	  if (!VecPro) VecPro	=	this;
	  if (MatInv){
		  // On avait déjà inversé la martice courante et donc
		  // puisque on réinitialise this à Id, il faut prévenir
		  // la matrice invers de this qu'elle n'a plus pour inverse
		  // this.
		  MatInv->MatInv	=	NULL;
	  }
	  MatInv	=	this;

	  return MATOK;					// ok matrice Identité Initialisée
  }
  ////////////////////////////////////////////////////////////////////////////
  TMatrice :: ~TMatrice ( )
  {
	  Libere( );
  }
  ////////////////////////////////////////////////////////////////////////////
  // Inversion des matrices carrées:										//
  // La fonction analyse la matrice Source passée en paramètre et en calcule//
  // l'inverse qui est alors stockée dans la matrice Dest.					//
  //																		//
  // De plus, le determinant de la matrice source est alors stocké dans le  //
  // membre Source.Deter de la matrice source.								//
  // Une fois inversée, la matrice source voit sont pointeur MatInv			//
  // renseigné et pointer sur Dest, de même que Dest.Deter qui est renseigné//
  // à 1/Source.Deter et Dest.MatInv, qui pointe sur Source.				//
  // Ainsi, une fois une matrice inversée, un lien est créé entre les deux	//
  // matrices, qui quelque soit le programme et sont organisation générale,	//
  // permet à tout moment de savoir si l'inverse d'une matrice a déjà ou non//
  // été calculé et de retrouver alors son inverse sans calcul.				//
  // Par contre, il est IMPORTANT, dans le constructeur des matrices,		//
  // d'initialiser le pointeur MatInv à NULL, ainsi que le determinant à 0.	//
  // Dans le destructeur, il faudra défaire le lien entre la matrice Inverse//
  // et la matrice en cours de destruction.									//
  //																		//
  // Si tout se passe bien, la fonction renvoie 0.							//
  // Sinon les valeurs renvoyées sont les suivantes:						//
  // * 1 : ISNOTCARR si la matrice n'est pas carrée (non inversible)		//
  // * 2 : NOTSAMDIM si les deux matrices ne sont pas de même dimensions.	//
  //       rem: si l'on veut inverser une matrice sans avoir à se préocuper //
  //       des dimensions de la matrice destination, il suffit d'utiliser la//
  //       fonction d'inversion qui crée elle même la matrice dimension et  //
  //       renvoie un pointeur sur la matrice inverse ainsi créee.			//
  // * 3 : ISNOTINVE si la matrice n'est pas inversible (déterminant NULL)	//
  //																		//
  //																		//
  // Inversion des matrices REGULIERES:										//
  // On emploie la méthode des pivots de GAUSSS. On commence par copier		//
  // Source dans Dest, et on pose: Dest = ID * Source, ce qui équivaut à	//
  // Dest = ID * Dest (puisqu'on a copié Source dans Dest).					//
  //																		//
  // Au fur et à mesure que l'algorithme se déroule, Dest ainsi que ID sont //
  // transformés, mais Source ne bouge pas.									//
  // Peu à peu, Dest = ID * Source, se transforme par pivots successifs, en	//
  // ID = Inv * Source. C'est à dire que la matrice Dest se transforme peu	//
  // à peu en matrice IDentité, alors que la matrice Id se transforme en la	//
  // matrice inverse de Source. La matrice physique Source quant à elle		//
  // reste inchangée.														//
  // Pour effectuer une inversion à l'intérieur de la matrice Source et que //
  // au retours de la fonction ce soit la matrice de départ qui contient son//
  // propre inverse, il convient d'utiliser une autre version de			//
  // l'algorithme d'inversion: short TMatrice::Inverse(TMatrice& Mat)		//
  //																		//
  // REM: Le problème est que une fois fini, c'est la matrice Id qui		//
  // contient l'INVERSE. Du coup, cela nécéssite de copier avant la sortie	//
  // le contenu de Id dans Dest et de détruire la matricde Id.				//
  //																		//
  // Un autre solution serait de mettre la matrice Dest à la place de Id,	//
  // Ainsi, il suffirait de dtruire Id à la sortie de la fonction.			//
  // MAIS, dans ce cas, il faut s'assurer que:								//
  // Soit avant l'entrée dans la fonction, le programmeur passe une matrice	//
  // Dest, déjà initialisée à l'IDENTITE.									//
  // Soit que l'on initialise la matrice dest à l'identité, à l'entrée dans	//
  // la fonction et que l'on copie Source dans Id.							//
  //																		//
  //																		//
  // La SOLUTION retenue est la suivante:									//
  // En entrée:																//
  // - On initialise Dest à IDENTITE.										//
  // - On copie Source dans Mat (dans ce cas on appelera la matrice locale	//
  //   Mat et non Id.														//
  //																		//
  // REM: Src est en fait this !!!!											//
  // Attention: lorsque l'on utilse cette méthode, il faut le faire sur		//
  // des objets alloués sur le tas par l'opérateur "new", car à la			//
  // destruction, on effectue un delete(MatInv). Or si cette variable est	//
  // automatique et non sur le tas, on fait une destruction interdite et	//
  // cela plante.															//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::Inverse(TMatrice&	Dst)
  {
	  // Controle carré

	  // Controle des dimensions des matrices passées en paramètres:
	  // *Les deux matrices doivent avoir les mêmes dimensions (même nb
	  //  de lignes et de colonnes).
	  // * Les deux matrices doivent être carrées.
	  if (!IsCarre())		return ISNOTCARR;
	  if (!IsSamDi(Dst))	return NOTSAMDIM;

	  // S'assurer que Dest vaut initialement Identité
	  Dst.Identite(1.0);

	  // Creation d'une matrice copie de Source
	  TMatrice	Mat	=	TMatrice(*this);

	  // On pose MAT = ID * MAT

	  // Initialement le déterminant de Dest est à 1
	  Deter	=	1.0;

	  long	c, i, j, l;
	  double	Coef;
	  // Debut des PIVOTS:
	  for (c = 0; c < Mat.nl; c++){
		  if (Mat.data[c][c] == 0.0){
			  // Le coefficient de la diagonale est NULL, on ne peut donc
			  // pas s'en servir pour calculer le pivot et il faut donc
			  // rechercher une autre ligne pour "rappatrier" un pivot
			  // REMARQUE: Il suffit de trouver la première ligne dont le coef
			  // est différent de 0 sur la colonne en question. CEPENDANT, dans le
			  // cas d'une matrice SYMETRIQUE, la mise à 0 des colonnes précédentes
			  // a éfféctué une mise à 0 AUSSI des lignes précédentes.
			  // IL est donc largement PREFERABLE de commencer la recherche du
			  // pivot non NULL en partant de la dernière ligne !!

			  for (i = Mat.nl-1; i >= 0; i--){
				  if (Mat.data[i][c] != 0.0){
					  // PIVOT trouvé: On additionne la ligne du pivot avec celle
					  // ou la colonne du pivot est différente de 0.0
					  for (j = 0; j < Mat.nc; j++){
						  // La sommation de 2 lignes d'une matrice n'affecte pas
						  // la valeur du déterminant
						  Mat.data[c][j]+=Mat.data[i][j];
						  Dst.data[c][j]+=Dst.data[i][j];
					  }
					  // On BREAK la recherche
					  break;
				  }
			  }
			  if (i < 0){
				  // Cela signifie que l'on a pas trouvé car sinon i vaut 0 au plus
				  // petit (si i=-1 on a pas trouvé)
				  Deter	=	0.0;
				  // Détruire la matrice temporaire Mat n'est pas nécéssaire car elle
				  // a une durée de vie locale.
				  return ISNOTINVE;
			  }
		  }else{
			  // Le coefficient de la diagonale nous permet de calculer le pivot
			  // Donc ne rien faire cela sera fait dans la boucle d'annulation de
			  // colonne qui suit.
		  }
		  // En sortie on est sur d'avoir un pivot non NULL sur la cellule[c][c]

		  // Annulation des éléments autres que celui de la ligne c, pour la colonne c
		  for (l = 0; l < Mat.nl; l++){
			  if (l != c){
				  if (Mat.data[l][c] != 0.0){
					  // N'annuler la cellule que si elle n'est pas dejà NULLE
					  Coef	=	Mat.data[l][c] / Mat.data[c][c];
					  // La multiplication par un coeficient d'une des lignes de la matrice
					  // immplique la multiplication par le même facteur du déterminant de
					  // la matrice. Mais dans le cas présent on se contente d'effetuer une combinaison
					  // linéaire sans multiplier physiquement une ligne par un facteur
					  // ligne = ligne +- facteur*autre_ligne ne change pas le Determinant
					  // On fait la combinaison linéaire des 2 lignes pour annuler la cellule
					  // [l][c] sur toute la ligne:
					  for (j = 0; j < Mat.nc; j++){
						  Mat.data[l][j]	-=	Mat.data[c][j] * Coef;
						  Dst.data[l][j]	-=	Dst.data[c][j] * Coef;
						  // Test des débordements de capacité: En effet, on a pas toujours
						  // de 0.0 ABSOLUS. Donc soit à chaque fois que l'on teste un élément
						  // on y ajoute un facteur EPSILON, soit lorsque l'on modifie les
						  // valeurs des cellules, on teste si la valeur resultante est suffisament
						  // petite pour considérer qu'elle est NULLE, et auquel cas on force sa valeur
						  // à 0.0
						  if (fabs(Mat.data[l][j]) < EPSILOMAT) Mat.data[l][j] = 0.0;
						  if (fabs(Dst.data[l][j]) < EPSILOMAT) Dst.data[l][j] = 0.0;
					  }	// Fin du for j
				  }
			  }	// Fin du (if l!=c)
		  }		// Fin du For  l
	  }	// Fin du for c

	  // Dernière étape: CALCUL mise à jour du déterminant et de la matrice inverse en fonction des
	  // coefficients diagonnaux restants:
	  for (i = 0; i < Mat.nl; i++){
		  Coef	=	Mat.data[i][i];
		  Deter *= Coef;
		  if (fabs(Coef) < EPSILOMAT) return ISNOTINVE;
		  for (j = 0; j < Mat.nl; j++){
			  Dst.data[i][j]	/=	Coef;
		  }
	  }
	  // L'inversion s'est bien passée: Mettre à jour les liens entre Matrice et inverse
	  Dst.Deter		=	1/Deter;

	  if (MatInv){
		  // Si a déja un inverse, prévenir cette
		  // inverse que son inverse n'est plus Dst
		  MatInv->MatInv	=	NULL;
	  }
	  if (Dst.MatInv){
		  Dst.MatInv->MatInv	=	NULL;
	  }
	  MatInv	=	&Dst;
	  Dst.MatInv	=	this;

	  // A VOIR: EST il possible de calculer la TRACE des 2 Matrices en même temps ?????

	  return MATOK;	// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  // Effectue un inversion MAIS directement dans this->MatInv.				//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::Inverse()
  {
	  if (MatInv){
		  // Une matrice inverse est déjà allouée=>on s'en sert
		  return Inverse(*MatInv);
	  }else{
		  // Pas de matrice inverse est déjà allouée=>on la crée
		TMatrice	*I = new TMatrice(nl);	// nl==nc
		return Inverse(*I);
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  //																		//
  // Autre version de l'inversion de matrice avec le même algorithme que la	//
  // méthode précédente, mais en inversant à l'intérieur de la matrice elle	//
  // même.																	//
  // Les valeurs de retour sont quant à elles, le mêmes que pour la première//
  // méthode.																//
  // En sortie, la matrice initiale est donc perdue.						//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::Inverse(TMatrice&	Mat, int toto)
  {
	  // Controle carré
	  if (toto) return toto;
	  // Controle des dimensions des matrices passées en paramètres:
	  // *Les deux matrices doivent avoir les mêmes dimensions (même nb
	  //  de lignes et de colonnes).
	  // * Les deux matrices doivent être carrées.
	  if (!Mat.IsCarre()) return ISNOTCARR;

	  // Creation d'un matrice Identité
	  TMatrice	Id	=	TMatrice(Mat.nl);
	  return MATOK;	// ok
  }
  ////////////////////////////////////////////////////////////////////////////
  // Teste la symétrie d'une matrice.										//
  // Retour:																//
  // * 	1: ISNOTCARR la matrice n'est pas carrée.							//
  // *  4: ISNOTSYME la matrice n'est pas symétrique.						//
  // *  0: la matrice est bien symétrique OK.								//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::IsSymet( )
  {
	  // Controle carré
	  if (!IsCarre()) return ISNOTCARR;

	  long	i, j;
	  
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < i; j++){
			if (fabs(data[i][j] - data[j][i]) < EPSILOMAT){
				  return ISNOTSYME;
			}
		  }
	  }
	  return MATOK;	// ok matrice symétrique
  }
  ////////////////////////////////////////////////////////////////////////////
  // Teste si une matrice est diagonale.									//
  // Retour:																//
  // * 	1: ISNOTCARR la matrice n'est pas carrée.							//
  // *  4: ISNOTSYME la matrice n'est pas symétrique.						//
  // *  5: ISNOTDIAG la matrice n'est pas diagonale.						//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::IsDiago( )
  {
	  // Controle carré
	  if (!IsCarre()) return ISNOTCARR;

	  long	i, j;
	  
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < i; j++){
			if (fabs(data[i][j] - data[j][i]) > EPSILOMAT){
				  return ISNOTSYME;
			}else{
				if (fabs(data[i][j]) > EPSILOMAT){
					// La matrice n'est pas diagonale car au mois un des éléments
					// en dehors de la diagonale est non NULL.
					return ISNOTDIAG;
				}
			}
		  }
	  }
	  return MATOK;	// ok matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Teste si une matrice est égale à une autre.							//
  // Retour:																//
  // 2 : NOTSAMDIM Les 2 matrices n'ont pas les mêmes dimensions			//
  // 7 : ISNOTEQUA Les deux matrices sont différentes.						//
  // 0 : OK les deux matrices sont égales									//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::IsEqual( TMatrice& Other )
  {
	  if (!IsSamDi(Other))	return NOTSAMDIM;

	  long	i, j;
	  
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			if (fabs(data[i][j] - Other.data[i][j]) > EPSILOMAT){
				  return ISNOTEQUA;
			}
		  }
	  }
	  return MATOK;	// ok matrices égales
  }

  ////////////////////////////////////////////////////////////////////////////
  // Initialise la matrice courrante comme matrice de rotation autours
  // de l'axe spécifié (2D et 3D)
  // REM: la matrice doit déjà être une matrice Identité
  // REM: On peut très bien utiliser cette fonction dans le cadre de système
  // en 2 dimensions: en effet, si l'on veut effectuer une rotation d'un vecteur
  // 2D, on doit utiliser la matrice de rotation AXZ qui ne référence que
  // les élément X et Y et ne rique donc pas de déborder !!
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::MakRota( short axe, double angle)
  {
	  switch (axe){
		  case AXX:
			  data[1][1]	=	cos(angle);
			  data[2][1]	=	-sin(angle);
			  data[1][2]	=	-data[2][1];
			  data[2][2]	=	data[1][1];
		  break;

		  case AXY:
			  data[0][0]	=	cos(angle);
			  data[2][0]	=	sin(angle);
			  data[0][2]	=	-data[2][0];
			  data[2][2]	=	data[0][0];
		  break;

		  case AXZ:
			  data[0][0]	=	cos(angle);
			  data[1][0]	=	sin(angle);
			  data[0][1]	=	-data[1][0];
			  data[1][1]	=	data[0][0];
		  break;

	  	  default:
			  return MATERR;
		  break;
	  }
	  return MATOK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Multiplie une matrice par une autre.									//
  // Retour:																//
  // 8 : NOTCOMDIM Les 2 matrices n'ont pas des dimensions compatibles.		//
  // 0 : OK les deux matrices sont multipliées dans res.					//
  //																		//
  // REM: On a pas le droit de multiplier this*m2 dans une des deux matrices//
  // source (this ou m2). D'une part à cause des dimmensions et d'autre part//
  // car on ecraserait au fur et à mesure que l'on clacule.					//
  // De plus, la matrice res doit pour l'instant être crée et dimensionnée	//
  // à l'exterieur.															//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::Multiply( const TMatrice& m2, TMatrice& res )
  {
	  // Les 2 matrices à multiplier ont-elles des dimensions compatibles ?
	  if (nc != m2.nl)	return NOTCOMDIM;

	  // La matrice résultat crée à l'exterieur a-t-elle des dimensions
	  // compatibles ?
	  if ((res.nl != nl) || (res.nc != m2.nc))	return NOTCOMDIM;


	  long	i, j, k;
	  double sum;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < m2.nc; j++){
			  sum	=	0.0;
			  for (k = 0; k < nc; k++){
				  sum += data[i][k]*m2.data[k][j];
			  }
			  res.data[i][j]	=	sum;
		  }
	  }
	  return MATOK;	// OK matrice multipliées
  }
  ////////////////////////////////////////////////////////////////////////////
  // Multiplie une matrice par une autre.									//
  // Retour:																//
  // 8 : NOTCOMDIM Les 2 matrices n'ont pas des dimensions compatibles.		//
  // 0 : OK les deux matrices sont multipliées dans res.					//
  //																		//
  // La fonction crée la matrice résultat et renvoie un pointeur sur celle	//
  // ci.																	//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice *TMatrice::Multiply( TMatrice& Mby, short *status )
  {
	  *status	=	MATOK;
	  if (nc != Mby.nl){
		  *status = NOTCOMDIM;
		  return NULL;			// Echec
	  }
	  // Créer une matrice de la bonne taille:
	  TMatrice *res = new TMatrice(nl, Mby.nc);
	  if (!res){
		  *status	=	ERRMEMORY;
		  return res;	// Echec
	  }
	  long	i, j, k;
	  double sum;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < Mby.nc; j++){
			  sum	=	0.0;
			  for (k = 0; k < nc; k++){
				  sum += data[i][k]*Mby.data[k][j];
			  }
			  res->data[i][j]	=	sum;
		  }
	  }
	  return res;	// OK matrice multipliées
  }

  ////////////////////////////////////////////////////////////////////////////
  // Additinne une matrice a une autre.										//
  // Retour:																//
  // 8 : NOTSAMDIM Les 2 matrices n'ont pas des dimensions compatibles.		//
  // 0 : OK les deux matrices sont additionnées dans res.					//
  //																		//
  // REM: la matrice res doit pour l'instant être crée et dimensionnée		//
  // à l'exterieur.															//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::Addition( const TMatrice& m2, TMatrice& res )
  {
	  if (!IsSamDi(m2))	return NOTSAMDIM;

	  // Initialiser et ou créer la matrice res
	  // si celle ci ne l'est pas ou n'a pas la bonne taille
	  res.Resize(m2);

	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			  res.data[i][j]	=	data[i][j] + m2.data[i][j];
		  }
	  }
	  return MATOK;	// OK matrice Additionnées
  }
  ////////////////////////////////////////////////////////////////////////////
  // Soustrait une matrice a une autre.										//
  // Retour:																//
  // 8 : NOTSAMDIM Les 2 matrices n'ont pas des dimensions compatibles.		//
  // 0 : OK les deux matrices sont additionnées dans res.					//
  //																		//
  // REM: la matrice res doit pour l'instant être crée et dimensionnée		//
  // à l'exterieur.															//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::Soustrac( const TMatrice& m2, TMatrice& res )
  {
	  if (!IsSamDi(m2))	return NOTSAMDIM;

	  // Initialiser et ou créer la matrice res
	  // si celle ci ne l'est pas ou n'a pas la bonne taille
	  res.Resize(m2);

	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			  res.data[i][j]	=	data[i][j] - m2.data[i][j];
		  }
	  }
	  return MATOK;	// OK matrice Soustraites
  }
  ////////////////////////////////////////////////////////////////////////////
  TMatrice* TMatrice::Addition( TMatrice& m2, short *status)
  {
	  if (!IsSamDi(m2)){
		  *status = NOTSAMDIM;
		  return NULL;
	  }
	  // Créer une matrice de la bonne taille:
	  TMatrice *res = new TMatrice(nl, nc);
	  if (!res){
		  *status	=	ERRMEMORY;
		  return res;	// Echec
	  }
	  // Sommation:
	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			  res->data[i][j]	=	data[i][j] + m2.data[i][j];
		  }
	  }
	  *status	=	MATOK;	// OK matrice Additionnées
	  return res;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Multiplication par un scalaire
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::MultScal( double scal)
  {
	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			  data[i][j]	*=	scal;
		  }
	  }
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Adition avec un scalaire
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::AddScal( double scal)
  {
	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			  data[i][j]	+=	scal;
		  }
	  }
	  return MATOK;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Teste si une matrice est IDENTITE.										//
  // Retour:																//
  // * 	1: ISNOTCARR la matrice n'est pas carrée.							//
  // *  4: ISNOTSYME la matrice n'est pas symétrique.						//
  // *  5: ISNOTDIAG la matrice n'est pas diagonale.						//
  // *  6: ISNOTIDEN la matrice n'est pas symétrique.						//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice::IsIdent( )
  {
	  // Controle carré
	  if (!IsCarre()) return ISNOTCARR;

	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < i; j++){
			if (fabs(data[i][j] - data[j][i]) > EPSILOMAT){
				  return ISNOTSYME;
			}else{
				if (fabs(data[i][j]) > EPSILOMAT){
					// La matrice n'est pas diagonale car au mois un des éléments
					// en dehors de la diagonale est non NULL.
					return ISNOTDIAG;
				}
			}
		  }
		  if (fabs(data[i][i] - 1.0) > EPSILOMAT){
			  return ISNOTIDEN;
		  }
	  }
	  return MATOK;	// ok matrice Identité
  }
  ////////////////////////////////////////////////////////////////////////////
  //																		//
  // Opérateur de multiplication de matrices.								//
  //																		//
  // Remarque: pour l'opérateur * , on a un problème. En effet, il			//
  // fonctionne très bien, mais il pose problème lors d'instructions du		//
  // type de: mr = mr2 = ma * mb											//
  // En effet, le résultat de la multiplication des 2 matrices est par		//
  // nature temporaire. OR, si l'on crée une matrice à l'intérieur de la	//
  // fonction opérateur (ou bien dans la fonction de multiplication elle	//
  // même) par un new ou encore une variable locale, on obtient:			//
  // en variable locale:													//
  // warning C4172: returning address of local variable or temporary		//
  // car on crée une matrice temporaire MAIS qui est renvoyée en référence	//
  // car, en effet, comme l'opérateur = est défini avec une référence tant	//
  // à droite qu'à gauche cela génère un warnig. Donc, on peut essayer de	//
  // voir si l'opérateur = peut ou non se contenter d'une référence à		//
  // gauche et une variable par valeur à droite ?							//
  // Si c'est bien le cas, il faut en plus vérifier que le fait de renvoyer	//
  // une variable locale à la fonction opérateur, nous permet d'avoir		//
  // encore la bonne matrice de retours à l'appelant dans l'instruction:	//
  // mr = mr2 = ma * mb														//
  //																		//
  // Dans l'autre cas, lorsque l'on crée un matrice dans la multiplication	//
  // par allocation mémoire, comme au retours de la fonction, on a pas		//
  // d'identificateur (de nom) de variable associé, on perd la mémoire, ce	//
  // qui ne nous permet pas de chaîner les opérations comme dans			//
  // l'instruction exemple.													//
  // En effet, contrairement à l'instruction m1 = m2 = m3, où les matrices	//
  // ont des noms connus qui nous permettent de libérer les variables si	//
  // celles-ci ont été créees par allocation, dans l'opération de			//
  // multiplication, le résultat de la fonction opérateur est TEMPORAIRE et	//
  // devrait se détruire automatiquement.									//
  //																		//
  // Du coup, on va essayer de ne plus avoir une référence comme membre de	//
  // droite de l'opérateur =												//
  // MAIS, pour cela, et comme l'opérateur = fait appel à la fonction		//
  // GetCopy qui lui utilise une référence, cela nous oblige à changer		//
  // GetCopy, pour qu'elle utilise non plus une référence, mais un pointeur	//
  // ou bien une valeur.													//
  // APRES essai, on arrive à compiler, mais on obtient le warning suivant	//
  // pour l'instruction:													//
  // Mi = v1*M3;															//
  // warning C4270: nonstandard extension used: 'initializing':				//
  // a non-const 'class TMatrice &' must be initialized with an lvalue, not	//
  // a function returning 'class TMatrice'									//
  //																		//
  //																		//
  //																		//
  // REM: On a effectué les modifs suivante (30/08/1998) pour supprimer ce	//
  // warning. Si jamais cela venait à ne pas marcher on pourrait revenir en //
  // arrière. Fonctions mises en CONST FONCTION:							//
  // * Les opérateurs =														//
  // * Les opérateur []														//
  // * La fonction GetCopy													//
  // * La fonction CopyMat													//
  // * La fonction MakObj													//
  // * La fonction AllCopy													//
  // * La fonction ValCopy													//
  // * La fonction IsSamDi													//
  // * Les débuts de fonctions CONST où l'on a été obligé de transtyper les	//
  //   pointeur this en (Classe *)this										//
  //																		//
  //																		//
  //																		//
  // Pourtant, la fonction opérateur = était définie au moment du test avec	//
  // une matrice par valeur et non une référence comme terme de droite.		//
  // DONC, en CCL, on est obligés de procéder autrement.					//
  //																		//
  // IDEE:																	//
  // En constatant qu'il serait bien d'avoir un membre STATIC de TMatrice	//
  // qui serve de flag d'erreur, afin de stopper une suite de calculs		//
  // matriciels lorsqu'une ERREUR se produit, cela m'a donné une idée pour	//
  // contourner le problème.												//
  // En effet, lorsque on multiplie 2 matrice dont les dimensions sont non	//
  // compatibles, ou encore qu'une matrice non inversible intervient dans	//
  // un calcul et que ces erreurs se produisent dans une chaîne				//
  // d'instruction de calculs, il faut césser le calcul et ne pas finir la	//
  // chaîne car sinon on risque de corrompre les variables référencées.		//
  //																		//
  // Par exemple:  mr = m2 = ma * inverse(mb) * mc;							//
  //																		//
  // Si le calcul plante sur l'inverse, il ne faut surtout pas faire les	//
  // affectations et de même si une multiplication plante...				//
  //																		//
  // DONC, on va créer un static TMatrice :: Status et les opérateurs et	//
  // fonctions de TMatrice testeront le status avant de faire quoi que ce	//
  // soit.																	//
  // De même on créera un static TMatrice :: MatRes, de type TMatrice*, qui	//
  // servira à stocker les résultats temporaires des multiplications et		//
  // autres calculs dans les opérateurs.									//
  //																		//
  // Ce pointeur sera NULL en début de programme et la matrice pointée sera	//
  // détruite à chaque passage dans un opérateur, puis recréé par			//
  // l'opérateur même.														//
  // En fin de programme, cette matrice sera détruite.						//
  // AINSI, les résultats temporaires ne seront pas perdus de la mémoire..	//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
/*  TMatrice& TMatrice :: operator * ( TMatrice& Mdroit)
  {
	  TMatrice*	res;
	  short		status;

	  // Rem: gérer un positionnement de FLAG d'erreur en  STATIC membre des matrices
	  res	=	Multiply(Mdroit, &status);

	  // Si la matrice temporaire existe deja l'effacer, puis res prendra sa place
	  if (MatTmp) delete MatTmp;
	  MatTmp	=	res;

	  return *res;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator + ( TMatrice& Mdroit)
  {
	  TMatrice*	res;
	  short		status;

	  // Rem: gérer un positionnement de FLAG d'erreur en  STATIC membre des matrices
	  res = Addition(Mdroit, &status);
	  // Si la matrice temporaire existe deja l'effacer, puis res prendra sa place
	  if (MatTmp) delete MatTmp;
	  MatTmp	=	res;

	  return *res;
  }*/



  ////////////////////////////////////////////////////////////////////////////
  // NOUVEAU: par rapport à la version en commentaire ci dessus, on a mis
  // Mdroit en CONST, ainsi que le premier paramètre de la fonction Multiply
  // correspondante. Ainsi, on peut se passer de matrices temporaires pour
  // gérer les calculs chainés
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: operator * ( const TMatrice& Mdroit)
  {
	  TMatrice	res(nl, Mdroit.nc);
	  short		status;

	  // Rem: gérer un positionnement de FLAG d'erreur en  STATIC membre des matrices
	  status	=	Multiply(Mdroit, res);
	  return res;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Transposition de la matrice src.										//
  // Une matrice (nc,nl) est créée pour stocker la transposée de src(nl,nc)	//
  // Le resultat est renvoyé sous forme de matrice par la fonction.			//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: Transpose( )
  {
	  // Créer une matrice de taille de la transposée (nl=nc nc=nl)
	  TMatrice	res = TMatrice(nc, nl);
	  long	i, j;
	  for (i = 0; i < nc; i++){
		  for (j = 0; j < nl; j++){
			  res.data[i][j] = data[j][i];
		  }
	  }
	  return res;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de transposition de matrice.									//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: operator ! ( )
  {
	  return Transpose( );
  }
  ////////////////////////////////////////////////////////////////////////////

  ////////////////////////////////////////////////////////////////////////////
  // NOUVEAU: par rapport à la version en commentaire ci dessus, on a mis
  // Mdroit en CONST, ainsi que le premier paramètre de la fonction Addition
  // correspondante. Ainsi, on peut se passer de matrices temporaires pour
  // gérer les calculs chainés
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: operator + ( const TMatrice& Mdroit)
  {
	  TMatrice	res;
	  short		status;
	  // Rem: gérer un positionnement de FLAG d'erreur en  STATIC membre des matrices
	  status = Addition(Mdroit, res);
	  return res;
  }

  ////////////////////////////////////////////////////////////////////////////
  // NOUVEAU: par rapport à la version en commentaire ci dessus, on a mis
  // Mdroit en CONST, ainsi que le premier paramètre de la fonction Addition
  // correspondante. Ainsi, on peut se passer de matrices temporaires pour
  // gérer les calculs chainés
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: operator - ( const TMatrice& Mdroit)
  {
	  TMatrice	res;
	  short		status;
	  // Rem: gérer un positionnement de FLAG d'erreur en  STATIC membre des matrices
	  status = Soustrac(Mdroit, res);
	  return res;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: OpePlus ( const TMatrice& M2)
  {
	  TMatrice	res(nl, nc);
	  short		status;

	  status = AdditionX(M2, res);
	  return res;
  }

  short TMatrice::AdditionX( const TMatrice& m2, TMatrice& res )
  {
//	  if (!IsSamDi(m2))	return NOTSAMDIM;

	  // Initialiser et ou créer la matrice res
	  long	i, j;
	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			  res.data[i][j]	=	data[i][j] + m2.data[i][j];
		  }
	  }
	  return MATOK;	// OK matrice Additionnées
  }
  ////////////////////////////////////////////////////////////////////////////
  // Libération et réinitialisation d'une matrice existante.				//
  ////////////////////////////////////////////////////////////////////////////
  void TMatrice :: Libere( )
  {
	  long i;

	  // Detruire le lien éventuel entre la matrice inverse et la matrice en
	  // cours de destruction:
	  if (MatInv){
		  MatInv->MatInv	=	NULL;	// Eviter la destruction circulaire
		  delete MatInv;				// Detruire l'inverse
	  }
	  for (i=0; i<nl; i++){
		  if (data[i]){
			delete[] data[i];
			data[i]	=	NULL;
		  }
	  }
	  if (data){
		  free(data);
		  data		=	NULL;
	  }
	  nl		=	nc	=	0;
	  MatInv	=	NULL;		// Aucune inverse n'a été calculée
	  Deter		=	0;			// Le determinant est nul
	  Trace		=	0;			// La trace est toute calculée
	  ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	  VecPro	=	NULL;
	  MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Copie des valeurs de la matrice référencée par MSrc dans la matrice	//
  // this.																	//
  // De la mémoire est allouée en conséquence, et la copie des valeurs est	//
  // faite.																	//
  ////////////////////////////////////////////////////////////////////////////
  void TMatrice :: AllCopy( const TMatrice& Src)
  {
	data	=	(double **)malloc(Src.nl*sizeof(double *));
	if (data){
		long	i, j;
		for (i=0; i<Src.nl; i++){
			data[i]	=	new double[Src.nc];
			for (j = 0; j < Src.nc; j++){
				data[i][j]	=	Src.data[i][j];
			}
		}
	}
	nl	=	Src.nl;
	nc	=	Src.nc;
	Deter	=	0.0;		// Le determinant est inconnu
	Trace	=	0;			// La trace est inconnue

	// Pour l'instant on ne copie pas les références, mais il faudra y
	// penser ultérieurement.
	MatInv	=	NULL;		// Aucune inverse n'a été calculée
	ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
	VecPro	=	NULL;
	MatDia	=	NULL;		// Pas de matrice diagonale
  }
  ////////////////////////////////////////////////////////////////////////////
  // Copie des valeurs de la matrice référencée par MSrc dans la matrice	//
  // this.																	//
  // Le test de la compatibilité de dimensions est pour l'instant effectué	//
  // l'extérieur.															//
  // Aucune allocation de mémoire n'est effectuée.							//
  ////////////////////////////////////////////////////////////////////////////
  void TMatrice :: ValCopy( const TMatrice& Src)
  {
	  long	i, j;
	  for (i=0; i<nl; i++){
		  for (j = 0; j < nc; j++){
			  data[i][j]	=	Src.data[i][j];
		  }
	  }
	  Deter	=	0.0;		// Le determinant est inconnu
	  Trace	=	0;			// La trace est inconnue

	  // Pour l'instant on ne copie pas les références, mais il faudra y penser
	  // On laisse MatInv et Deter inchangés (ils restent NULL si ils n'ont
	  // jamais été initialisés et autre sinon)
	  //MatInv	=	NULL;	// Aucune inverse n'a été calculée
	  ValPro	=	NULL;	// La matrice des valeurs propres n'existe pas
	  VecPro	=	NULL;
	  MatDia	=	NULL;	// Pas de matrice diagonale
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Copie la matrice référencée par MSrc dans this.						//
  // La fonction libère au besoin le contenu de this et réalloue la bonne	//
  // quantité de mémoire.													//
  ////////////////////////////////////////////////////////////////////////////
  void TMatrice :: CopyMat( const TMatrice& MSrc)
  {
	  if (!IsSamDi(MSrc)){
		  Libere( );		// libérer la mémoire de this
		  AllCopy(MSrc);
	  }else{
		  ValCopy(MSrc);
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  void TMatrice :: Resize( const TMatrice& Src)
  {
	  if (!IsSamDi(Src)){
		  Libere( );		// libérer la mémoire de this
		  data	=	(double **)malloc(Src.nl*sizeof(double *));

		  if (data){
			  long	i;
			  for (i=0; i<Src.nl; i++){
				  data[i]	=	new double[Src.nc];
			  }
		  }
		  nl	=	Src.nl;
		  nc	=	Src.nc;
		  Deter	=	0.0;		// Le determinant est inconnu
		  Trace	=	0;			// La trace est inconnue
		  // Pour l'instant on ne copie pas les références, mais il faudra y
		  // penser ultérieurement.
		  MatInv	=	NULL;		// Aucune inverse n'a été calculée
		  ValPro	=	NULL;		// La matrice des valeurs propres n'existe pas
		  VecPro	=	NULL;
		  MatDia	=	NULL;		// Pas de matrice diagonale
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Operateur de comparaison de dimensions.								//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice ::	IsSamDi(const TMatrice&	other)
  {
	  return ((nl == other.nl)&&(nc == other.nc));
  }

  ////////////////////////////////////////////////////////////////////////////
  //						OPERATEURS de TMATRICE:							//
  ////////////////////////////////////////////////////////////////////////////

  ////////////////////////////////////////////////////////////////////////////
  // Operateur d'affectation d'une matrice dans une autre.					//
  // Copier MSrc dans This.													//
  // Il faut que this et src aient même dimension, sinon on doit libérer	//
  // this et lui allouer la bonne taille avant copie:						//
  // C'est GetCopy s'en charge, donc on a pas besoin de tester si			//
  // l'opération est possible ou non. Cependant, ultérieurement, il serait	//
  // souhaitable de tester si l'allocation mémoire est possible et que		//
  // GetCopy renvoie une erreur si l'opération est impossible.				//
  // GetCopy sera ulterieurement transformé au même format que la fonction	//
  // des Tcontenus dérivés (obligatoire)									//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator = ( const TMatrice& MSrc)
  {
	  CopyMat(MSrc);

	  // Si la matrice temporaire existe deja l'effacer
	  // En effet, MSrc peut tres bien être la matrice temporaire
	  if (MatTmp) delete MatTmp;
	  MatTmp	=	NULL;

	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Version de copie d'un objet qq à la place d'une matrice.				//
  // L'objet remplacant la matrice est de tout type sauf de type Matrice	//
  // puisque dans ce cas c'est la version TMatrice :: TMatrice operator...	//
  // qui est appellée.														//
  //																		//
  // Cette version de l'operator = se sert de la fonction virtuelle GetCopy	//
  // car les types de la source et de la destination de l'affection sont de	//
  // types différents. Donc l'expression lvalue de gauche est écrasée par le//
  // type de donnée du terme de droite.										//
  //																		//
  // Le GetCopy appelé est alors TContenu& TContenu::GetCopy(TContenu& src)	//
  // lequel fait un delete this si la matrice appartient à un container sous//
  // d'objet pointeur, et un transtypage dans les autres cas (transtypage	//
  // pas encore DEFINI et à ECRIRE).										//
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TMatrice :: operator = ( const TContenu& src )
  {
	  // Comme la matrice this va peut être être deletée, il faut prévenir
	  // son inverse et diagonale qu'elle n'existe plus.
	  if (MatInv) MatInv->MatInv	=	NULL;
	  //if (MatDia) MatDia->MatDia	=	NULL; A VERIFIER
	  //if (VlaPro) ValPro->ValPro	=	NULL; A VERIFIER

	  // La fonction virtuelle suivante, définie au niveau de la Classe
	  // TContenu, appelera la fonction virtuelle MakObj() suivante
	  return GetCopy(src);
  }
  ////////////////////////////////////////////////////////////////////////////
  // Méthode virtuelle obligatoire de copie héritée de TCOntenu.			//
  // La matrice retourne un pointeur sur une copie d'elle même.				//
  ////////////////////////////////////////////////////////////////////////////
  TContenu* TMatrice :: MakObj( ) const
  {
	  TMatrice	*no =	new TMatrice(nl, nc);
	  no->ValCopy(*this);
	  return no;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'accès indexé d'une matrice.								//
  // L'idéal serai que cet opérateur renvoie un vecteur ligne. Ainsi il		//
  // suffirait de redéfinir l'opérateur [] pour TVect de sorte à ce que la	//
  // version TVect renvoie un élément double indicé par une colonne.		//
  //																		//
  // Le problème est que l'on a pas de CAST de matrice[i] en vecteur, du	//
  // Coup, on va passer par la matrice temporaire, stockée sour forme de	//
  // vecteur.																//
  //																		//
  // PROBLEME	PROBLEME	PROBLEME										//
  // voir TVect :: operator [].												//
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TMatrice :: operator [] ( const long i  ) const
  {
	  if (MatTmp) delete MatTmp;

	  TVect *l = new TVect(*this, i);
	  MatTmp	=	l;			// PLUS POSSIBLE SI CONST! SI CAR STATIC ??!!!
	  return *l;
  }
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect (const TMatrice& Src, long i) : TMatrice((long)1, nc)
  {
	  data[0]	=	Src.data[i];
	  return;
  }


  // Le problème est que si on veut pouvoir faire Mat[i] = Vect
  // le présent opérateur doit renvoyer une référence sur le vecteur
  // dont le data doit pointer sur la ligne adressée dans la matrice
  // source. DONC, soit il faut que la présente fonction ne renvoie pas
  // un TVect& mais un TVect, ce qui interdit d'en faire un lvalue et qui
  // est impossible car TObj :: operator [] est une référecne.
  // Soit il faut renvoyer un vecteur qui soit un vraie référence dont le
  // data est l'adresse de Mat[i]. Le problème qqui se pose alors est
  // comment être à même de détruire celle ci le momment venu, puisqu'elle
  // n'est pas temporaire donc à destruction automatique.
  // De plus, si on passe par une matrice/vecteur temporaire sur le tas,
  // et que l'on a plusieurs a[i] = (x*b[i])+ (y*c[j]) , on se retrouve
  // à devoir maintenir plusieurs vecteur temporaires sur tas avant la
  // cloture de la chaîne de calcul, ce qui impliquerait de maintenir une
  // liste de références temporaires.
  // On aurait pas ce problème si les TMatrices avaient leur data défini
  // comme un tableau de TVect. MAIS dans ce cas on a pas besoin de créer
  // une classe TMatrice spécifique, il suffirait de définir un TArrO de
  // TVect, et l'accès à Mat[i][j] serait instantané. Au deumeurant, on
  // pensait en effet faire un type de matrice "objets hétérogènes" à base
  // de TArrO mais on pensait que les performances pures en calcul seraient
  // meilleurs (et c'est certainement le cas) en définissant une matrice en
  // double**.
  // EN CONCLUSION: On peut très bien laisser l'indicage tel quel avec un
  // vecteur temporaire sur le tas, et se limiter dans l'utilisation de
  // l'indicage à des expressions simple. De plus, ce qui nous intéresse
  // plus particulièrement dans les matrices sont les calculs
  // (inversion, multiplication...)
  // 
  //
  // REM: je pensait que l'on ne pouvait pas redefinir un second opérateur
  // virtuel ou non avec un type de retour différent. 5OR l'operateur []
  // est virtuel descendant de TObj.
  // Or   TVect	TMatrice :: operator []	(const long i ) fonctionne très
  // bien en renvoyant une variable TVect temporaire, qui convient aux
  // RVALUES. Pour les LVALUES, puisque EN GENERAL on aura besoin que d'1
  // fois dans une chaine d'instruction d'avoir Mat[i] = ..., on peut
  // passer par l'opérateur avec matrice temporaire au dessus




  TVect	TMatrice :: operator []	(const long i )
  {
	  TVect	l(data[i], nc);
//	  TVect	l(nc);
//	  l.data[0] = data[i];
	  return l;
  }

  
  ////////////////////////////////////////////////////////////////////////////
  TObj& TMatrice :: crochet( const long i)
  {
	  if (MatTmp) delete MatTmp;
	  TVect	*Ligne	=	new TVect(nc, 0.0);
	  // A FAIRE: Copier les valeurs de data[i][...] dans Ligne
	  MatTmp	=	(TMatrice *)Ligne;
	  return *Ligne;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Operateur de comparaison de supériorité.								//
  //																		//
  // Cet opérateur est obligatoire car il est défini en virtuel pur au		//
  // niveau de la classe TContenu.											//
  //																		//
  // La on a 2 possibilités:												//
  // -Soit on dit que l'opérateur > ne veut rien dire pour les matrices et	//
  //  on définit un code bidon qui ne fait rien en dehors de satsfaire le	//
  //  compilateur.															//
  // -Soit on invente un opérateur qui peut être utile dans certains cas	//
  //  particuliers.															//
  //  Dans ce cas il faut choisir entre:									//
  //   * Une comparaison élément par élément: si TOUS les éléments d'une	//
  //     matrice sont > à ceux de l'autre on retourne VRAI.					//
  //   * Une comparaison en termes de déterminants. Mais dans ce cas		//
  //     faut-il encore avoir déjà calculé celui-ci.						//
  //   * Un comparaison en termes de trace.									//
  //   * Une comparaison en termes de valeurs propres, ou d'inertie (mais là//
  //     encore, faut-il avoir fait le calcul).								//
  //																		//
  // Dans un premier temps, on se contentera de comparer élément à élément	//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice :: operator > ( TContenu& obj)
  {
	TMatrice	*m	=	(TMatrice *)&obj;
	long		i, j;
  
	// Si les matrices n'on pas même dimensions on retourne FAUX
	if (!IsSamDi(*m)) return FALSE;
	
	for (i = 0; i < nl; i++){
		for (j = 0; j < nc; j++){
			if (m->data[i][j] - data[i][j] >= EPSILOMAT) return FALSE;
		}
	}
	return TRUE;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice :: operator < ( TContenu& obj)
  {
	TMatrice	*m	=	(TMatrice *)&obj;
	long		i, j;

	// Si les matrices n'on pas même dimensions on retourne FAUX
	if (!IsSamDi(*m)) return FALSE;
	
	for (i = 0; i < nl; i++){
		for (j = 0; j < nc; j++){
			if (data[i][j] - m->data[i][j] >= EPSILOMAT ) return FALSE;
		}
	}
	return TRUE;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice :: operator == ( TContenu& obj)
  {
	TMatrice	*m	=	(TMatrice *)&obj;
	long		i, j;
	
	// Si les matrices n'on pas même dimensions on retourne FAUX
	if (!IsSamDi(*m)) return FALSE;
	
	for (i = 0; i < nl; i++){
		for (j = 0; j < nc; j++){
			if (fabs(m->data[i][j] - data[i][j]) > EPSILOMAT) return FALSE;
		}
	}
	return TRUE;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TMatrice :: operator != ( TContenu& obj)
  {
	TMatrice	*m	=	(TMatrice *)&obj;
	long		i, j;

	// Si les matrices n'on pas même dimensions on retourne FAUX
	if (!IsSamDi(*m)) return FALSE;
	
	for (i = 0; i < nl; i++){
		for (j = 0; j < nc; j++){
			if (fabs(m->data[i][j] - data[i][j]) > EPSILOMAT) return TRUE;
		}
	}
	return FALSE;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'auto-multiplication d'une matrice par un scalaire
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator *= ( double scal)
  {
	  MultScal(scal);
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de multiplication d'une matrice par un scalaire qui renvoie	//
  // une Matrice temporaire (pas une lvalue contrairement à la fonction *=)	//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: operator * ( double scal)
  {
	  // Copie de la matrice 'this' dans une matrice temporaire de rvalue
	  TMatrice Mcpy = TMatrice(*this);
	  Mcpy.MultScal(scal);
	  return Mcpy;
  }
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator /= ( double scal)
  {
	  // Attention: pas de contrôle si scal=0 !!!
	  // Donc à faire: positionner le système de flag erreur dans ce cas
	  MultScal(1/scal);
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator *= (TReel& scal)
  {
	  MultScal(scal.data);
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur d'auto-addition d'une matrice avec un scalaire
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator += ( double scal)
  {
	  AddScal(scal);
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator += (TReel& scal)
  {
	  AddScal(scal.data);
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator += ( const TMatrice& Mat)
  {
	  // Additionner this à Mat dans this
	  short res = Addition( Mat, *this);
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TMatrice :: operator -= ( const TMatrice& Mat)
  {
	  // Soustraire this à Mat dans this
	  short res = Soustrac( Mat, *this);
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur unaire -
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: operator - ( )
  {
	  long	i,	j;
	  TMatrice res(nl, nc);

	  for (i = 0; i < nl; i++){
		  for (j = 0; j < nc; j++){
			  res.data[i][j] = - data[i][j];
		  }
	  }
	  return res;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect(const TMatrice&	Mat)
  {
	  (*this)	=	Mat;
  }
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect(const CPoint& pt) : TMatrice((long)1, (long)2)
  {
	  data[0][0]	=	(double)pt.x;
	  data[0][1]	=	(double)pt.y;
  }
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect(const CSize& sz) : TMatrice((long)1, (long)2)
  {
	  data[0][0]	=	(double)sz.cx;
	  data[0][1]	=	(double)sz.cy;
  }

  ////////////////////////////////////////////////////////////////////////////
  // CAST d'un VECTEUR en un CPoint MFC.
  // Remarque: le vecteur doit être en 2D, ou bien ses autres dimensions
  // seront ignorées (projection orthogonale).
  ////////////////////////////////////////////////////////////////////////////
  TVect :: operator CPoint( )
  {
	  return CPoint((int)data[0][0], (int)data[0][1]);
  }
  ////////////////////////////////////////////////////////////////////////////
  //double TVect :: Distance( const TVect &src) const
  // Remarque importante !!! si on déclare la fonction présetne en const...const;
  // c'est la version TContenu& TVect :: operator [] ( const long i  ) const
  // qui est appellée et non l'opérateur qui renvoie un TReel
  // du coup l'instruction di	+= (((*this)[i] - src[i])*((*this)[i] - src[i]))
  // ne fonctionne pas car il n'existe pas d'operateur TContenu operator -
  double TVect :: Distance(TVect &src)
  {
	  long		i;
	  double	di	=	0.0;
	  for (i = 0; i < nl; i++){
		  di	+= (((*this)[i] - src[i])*((*this)[i] - src[i]));
	  }
	  return di;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de calcul de distance entre 2 matrices						//
  // en d'autre termes, il s'agit de la norme ² de la différence des 2		//
  // matrices.																//
  ////////////////////////////////////////////////////////////////////////////
  TMatrice TMatrice :: operator ^ (TMatrice &m2)
  {
	  TMatrice&	m1		=	*this;
	  TMatrice	diff	=	(m1 - m2)*!(m1-m2);
	  return diff;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Opérateur de calcul de distance² entre 2 matrices						//
  // Opérateur de calcul de distance entre 2 vecteur						//
  // la méthode utilise les fonctions de calcul matriciel suivantes:		//
  // - transposée:															//
  // - opérateur "-"														//
  // La formule de la distance étant:										//
  // (V1 - V2)*transposée(V1-V2)											//
  // Rem: ce n'est peut être pas la méthode la plus rapide, mais elle		//
  // illustre bien les possibilités de formules sur les matrices.			//
  // En effet, on pourrait peut être faire plus rapide car ici on calcule	//
  // par exemple 2 fois la différence des vecteurs.							//
  ////////////////////////////////////////////////////////////////////////////
  double TVect :: operator ^ (TVect &v2)
  {
	  TVect&	v1	=	*this;
	  TMatrice	diff	=	(v1 - v2)*!(v1-v2);
	  return diff.data[0][0];
  }

  ////////////////////////////////////////////////////////////////////////////
  // CLASSE VECTEUR:														//
  // Les vecteurs sont pour l'instant des vecteurs LIGNEs. Il serait bien	//
  // par la suite de voir si il est possible sans problèmes d'avoir des		//
  // vecteurs COLONNEs. Car, en effet, pour les repaires 3D, la translation //
  // se ferait plutôt par un vecteur colonne.								//
  //																		//
  ////////////////////////////////////////////////////////////////////////////

  ////////////////////////////////////////////////////////////////////////////
  // Définition d'un vecteur Ligne 2D.										//
  //																		//
  // REMARQUE IMPORTANTE:													//
  // On est obligé de transtyper les constantes 1 et 2 en type (long) car,	//
  // comme on a 2 constructeurs de TMatrice qui prennent 2 numériques en	//
  // entrée, le compilateur doit pouvoir décider, lorsque l'on passe non pas//
  // des variables typées, mais des constantes, s'il s'agit de la version	//
  // TMatrice(long, long) ou bien TMatrice(long, double)					//
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect (double x, double y) : TMatrice((long)1, (long)2)
  {
	  // Après avoir appelé le constructeur d'une matrice (1,2), on initialise
	  // Le vecteur ligne aionsi créé avec les valeurs passées en paramètre
	  data[0][0]	=	x;
	  data[0][1]	=	y;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Creation d'un TVect par un double*. On copie les n éléments contenus	//
  // dans le double * dans le vecteur construit.							//
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect (double *tab, long nelt) : TMatrice((long)1, (long)nelt)
  {
	  long j;
	  for (j = 0; j < nelt; j++){
		  data[0][j]	=	tab[j];
	  }
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Définition d'un vecteur Ligne 3D.										//
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect (double x, double y, double z) : TMatrice((long)1, (long)3)
  {
	  // Après avoir appelé le constructeur d'une matrice (1,3), on initialise
	  // Le vecteur ligne aionsi créé avec les valeurs passées en paramètre
	  data[0][0]	=	x;
	  data[0][1]	=	y;
	  data[0][2]	=	z;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Définition d'un vecteur Ligne nD initialisé à ValDef.					//
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect (long size, double ValDef) : TMatrice((long)1, size, ValDef)
  {
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Définition d'un vecteur Ligne nD non initialisé.						//
  ////////////////////////////////////////////////////////////////////////////
  TVect :: TVect (long size) : TMatrice((long)1, size)
  {
	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Définition de la NORME d'un vecteur Ligne nD.							//
  // Remarque IMPORTANTE: le vecteur doit être CENTRE: on considère qu'il	//
  // part de l'origine ce qui est le cas de tous les vecteurs, mais pas des	//
  // segments. Donc, si on a à faire à un segment, on doit le centrer sur 1	//
  // de ses extrémités.														//
  //																		//
  // Autre remarque: cette fonction porrait très bien être exécutée de la	//
  // façon suivante, qui serait cependant un peut moins rapide:				//
  // (*this)*(*Transpose(this)), ou encore, gràce aux opérateurs, en partant//
  // d'un vecteur TVect v, dont on veut la norme:							//
  // TMatrice M11 = Norme = v * !v, ou double norme = (v * !v).data[0][0].	//
  ////////////////////////////////////////////////////////////////////////////
  double TVect :: GetNorme( )
  {
	  double	N	=	0.0;
	  int		i;

	  for (i = 0; i < nc; i++){
		  N	+=	pow(data[0][i], 2);
	  }
	  return pow(N, 0.5);
  }
#include <float.h>
  ////////////////////////////////////////////////////////////////////////////
  // Opéateur de calcul du cosinus de l'angle entre 2 serie vecteurs lignes.//
  // pour les vecteur à une ligne le cosinus de l'angle est défini			//
  // (en radians) par:														//
  // COS(alpha) = (transposé(v1)*v2)/(Norme(v1)*Norme(v2)).					//
  //																		//
  // Ne pas confondre l'angle formé comme différence en 2 vecteurs v1 et v2	//
  // (ici) et l'angle formé par un segment allant du point v1 au pooint v2	//
  // qui est alors l'angle de v2-v1.										//
  ////////////////////////////////////////////////////////////////////////////
  double TVect :: operator | (TVect &v2)
  {
	  TVect& v1			=	(*this);
	  TMatrice	m1		=	v1*(!v2);	// Matrice(1,1)
	  // COS angle
	  double	n1	=	v1.GetNorme();
	  double	n2	=	v2.GetNorme();
	  if (!n1*n2){
		  // Un des 2 vecteur a une longueur zéro (il est égal à l'origine)
		  // en (0,0,0). Dans ce cas, l'angle entre les 2 vecteurs est de 0
		  // on retourne donc cos(0)=1
		  return 1;
	  }
	  return m1.data[0][0]/(n1*n2);
  }

  ////////////////////////////////////////////////////////////////////////////
  TMatrice& TVect :: operator = ( const TMatrice& MSrc)
  {
	  // Il faut que this et src aient même dimension, sinon on doit libérer
	  // this et lui allouer la bonne taille avant copie: GetCopy s'en charge
	  // GetCopy sera ulterieurement transformé au même format que la fonction
	  // des Tcontenus dérivés (obligatoire)

	  // DE PLUS GETCOPY REFUSE CAR EN ENTREE on lui passe un const TMatrice et
	  // que GetCopy attend un TMatrice&
	  CopyMat(MSrc);
	  // Si la matrice temporaire existe deja l'effacer
	  // En effet, MSrc peut tres bien être la matrice temporaire
	  if (MatTmp) delete MatTmp;
	  MatTmp	=	NULL;
	  return *this;
  }
  TVect& TVect :: operator = ( TVect VSrc)
  {
	  // Il faut que this et src aient même dimension, sinon on doit libérer
	  // this et lui allouer la bonne taille avant copie: GetCopy s'en charge
	  // GetCopy sera ulterieurement transformé au même format que la fonction
	  // des Tcontenus dérivés (obligatoire)

	  // DE PLUS GETCOPY REFUSE CAR EN ENTREE on lui passe un const TMatrice et
	  // que GetCopy attend un TMatrice&
	  CopyMat(VSrc);
	  // Si la matrice temporaire existe deja l'effacer
	  // En effet, MSrc peut tres bien être la matrice temporaire
	  if (MatTmp) delete MatTmp;
	  MatTmp	=	NULL;
	  return *this;
  }
  ////////////////////////////////////////////////////////////////////////////
  // PROBLEME	PROBLEME	PROBLEME
  //
  // D'une part dans une formule comme: m3 = ma * mb[i][j] * mc ou ma, mb
  // sont des matrices et mb[i][j] est un double, le fait d'utiliser la
  // matrice temporaire pour l'acces indice [][], va l'écraser alors qu'on
  // en a besoin dans la chaine de calcul !!!!
  //
  // D'autre part, ce n'est pas un double que la présente fonction DOIT
  // renvoyer, mais un TContenu& DONC un TReel !!!!
  ////////////////////////////////////////////////////////////////////////////
  TContenu& TVect :: operator [] ( const long i  ) const
  //TReel TVect :: operator [] ( const long i  ) const
  {
	  double	value	=	data[0][i];
	  // Effacer la matrice temporaire qui a été alloué pour renvoyer le
	  // vecteur ligne de la matrice
	  if (MatTmp) delete MatTmp;
	  MatTmp	=	NULL;
//	  TReel unr = (TReel)value;
	  TReel unr (value);
	  return unr;
  }
  TReel TVect :: operator [] (long i  )
  {
	  double	value	=	data[0][i];
	  // Effacer la matrice temporaire qui a été alloué pour renvoyer le
	  // vecteur ligne de la matrice
	  if (MatTmp) delete MatTmp;
	  MatTmp	=	NULL;
	  TReel unr = (TReel)value;
	  return unr;
  }

  /*double& TVect :: operator [] ( long i  )
  {
	  return(data[0][i]);
  }*/

  ////////////////////////////////////////////////////////////////////////////
  TObj& TVect :: crochet( const long i)
  {
	  return *this;
  }


  ////////////////////////////////////////////////////////////////////////////
  //																		//
  // CLASSE TSYSCOO															//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  TSysCoo :: TSysCoo(TMatrice*	MBase)
  {
	  Base	=	MBase;
	  // Construction du vecteur origine = vecteur NULL.
	  Orig	=	new TVect(MBase->nc, 0.0);

	  TMatrice	*Mr	=	new TMatrice(MBase->nc);
	  // Calcul de la matrice de passage de I à B
	  MBase->Inverse(*Mr);

	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TSysCoo :: TSysCoo( short nD, TVect* Org)
  {
	  if (!Org){
		  // Construction du vecteur origine = vecteur NULL.
		  Orig	=	new TVect((long)nD, 0.0);
	  }else{
		  Orig	=	Org;
	  }

	  // Matrice Identité
	  Base	=	new TMatrice(nD);
	  // Calcul de la matrice de passage de I à B
	  // En fait on pourrait très bien ne pas l'inverser car
	  // inverse(Id) = Id
	  TMatrice *P = new TMatrice(nD);
	  Base->Inverse(*P);

	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TContenu *TSysCoo :: MakObj ( ) const
  {
	TSysCoo *newsc = new TSysCoo();

    return newsc;
  }
  /////////////////////////////////////////////////////////////////////////////
  TSysCoo& TSysCoo :: operator = ( const TSysCoo& src )
  {
	*Base			=	*src.Base;
	*(Base->MatInv)	=	*(src.Base->MatInv);
	*Orig	=	*src.Orig;
    return *this;
  }

  ////////////////////////////////////////////////////////////////////////////
  TSysCoo :: TSysCoo(TMatrice*	MBase, TVect *o)
  {
	  Base	=	MBase;
	  // Construction du vecteur origine
	  Orig	=	o;

	  TMatrice	*Mr	=	new TMatrice(MBase->nc);
	  // Calcul de la matrice de passage de I à B
	  MBase->Inverse(*Mr);

	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Destructeur d'un système de coordonnées
  ////////////////////////////////////////////////////////////////////////////
  TSysCoo :: ~TSysCoo( )
  {
	  if (Base){
		  /*if (Base->MatInv){
			  delete Base->MatInv;
			  Base->MatInv = NULL;
		  } On efface plus MatInv puisque c'est fait automatiquement à la destruction de Base*/
		  delete Base;
		  Base = NULL;
	  }
	  if (Orig){
		  delete Orig;
		  Orig = NULL;
	  }
  }


  
  ////////////////////////////////////////////////////////////////////////////
  // Passage du repaire courrant vers un repaire exterieur:
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: ToCoor(TVect& Vto, TVect& Vfrom, TSysCoo *SysTo)
  {
	  if (!SysTo){
		  // Si SysTo=NULL on passe de la base courrante B vers la base I 
		  Vto	=	(Vfrom + (*Orig)) * (*Base);
	  }else{
		// Si SysTo!=NULL on passe de la base courante B vers la base B'
		  // La formule de passage de B à I est: B * vB + OB = vI
		  // Du coup, le passage de B vers B' donne:
		  // vB' = B'-1 * ((B * vB + OB) - OB')
		  //
		  // où OB' est le point origine du système B' en base I
		  // et OB, le point origine du système B en Base I
		  //
		  // Comme nos vecteurs sont des vecteurs lignes, c'est à dire que ce
		  // sont les lignes des matrices de base qui représentent les
		  // vecteurs de base, on met les multiplication dans l'autre sens
		  // vB'	=	[(vB*B + OB) - OB'] * B'-1
		  // où la base courrantre serait B
		  Vto	=	(Vfrom * (*Base) + (*Orig) -(*SysTo->Orig))  *  (*SysTo->Base->MatInv);
	  }
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Passage d'un repaire exterieur vers le repaire courrant:
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: FromCoor(TVect& Vto, TVect& Vfrom, TSysCoo *SysFrom)
  {
	  if (!SysFrom){
		  // Si SysFrom=NULL on passe de la base I vers la base courrante B
		  Vto	=	(Vfrom - (*Orig)) * (*Base->MatInv);
	  }else{
		// Si SysFrom!=NULL on passe de la base B' vers la base courrante B
		  // La formule de passage de B' à I est: B' * vB' + OB' = vI
		  // et on passe de I à B par vB = B-1 * (vI - OB)
		  // Du coup, le passage de B' vers B donne:
		  // vB = B-1 * ((B' * vB' + OB') - OB)
		  //
		  // où OB' est le point origine du système B' en base I
		  // et OB, le point origine du système B en Base I
		  //
		  // Comme nos vecteurs sont des vecteurs lignes, c'est à dire que ce
		  // sont les lignes des matrices de base qui représentent les
		  // vecteurs de base, on met les multiplication dans l'autre sens
		  // vB		=	[(vB'*B' + OB') - OB] * B-1 soit vB = vB' *B'*B-1
		  // où la base courrantre serait B
		  Vto	=	(Vfrom * (*SysFrom->Base) + (*SysFrom->Orig) -(*Orig))  *  (*Base->MatInv);
	  }
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Modification de l'ancienne origine du système de coordonnées et renvoi de
  // l'origine précédente.
  ////////////////////////////////////////////////////////////////////////////
  TVect	TSysCoo :: SetOrig(TVect&	NewOrig)
  {
	  TVect	OldO	=	*Orig;
	  *Orig			=	NewOrig;
	  return OldO;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Modification de l'ancienne base du système de coordonnées et renvoi de
  // la base précédente.
  ////////////////////////////////////////////////////////////////////////////
  TMatrice	TSysCoo :: SetBase(TMatrice&	NewBase)
  {
	  TMatrice	OldB	=	*Base;
	  *Base				=	NewBase;
	  TMatrice *P = new TMatrice(Base->nc);
	  // Maintenir la matrice inverse de passage
	  Base->Inverse(*P);
	  return OldB;
  }
  
  ////////////////////////////////////////////////////////////////////////////
  // Facteurs de multiplication de la matrice de base (x,y,z)
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: ScalSys(TVect &delta)
  {
	  // Comme on a pas encore un opérateur qui multiplie une matrice
	  // par un vecteur mais ligne à ligne (pas une multpiplicationde
	  // matrice ordinaire, on ecrit le code suivant
	  long i, j;
	  for (i = 0; i < Base->nl; i++){
		  for (j = 0; j < Base->nc; j++){		  
			  Base->data[i][j]	*=	delta.data[0][i];
		  }
	  }
	  // Maintenir la matrice inverse de passage
	  Base->Inverse(*Base->MatInv);
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Facteur unique de multiplication de la matrice de base
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: ScalSys(TReel &delta)
  {
	  // Utilisation de la multiplication d'une matrice par un double
	  (*Base) *= delta;

	  // Maintenir la matrice inverse de passage
	  // dans ce cas on mmultiplie par l'inversedu scalaire
	  (*Base->MatInv)	*= (1/delta.data);
	  Base->Deter		*= (1/delta.data);


	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Déplacer le système dans l'espace (panoramique)
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: MoveSys(TVect &delta)
  {
	  // Comme on a pas encore un opérateur qui multiplie une matrice
	  // par un vecteur mais ligne à ligne (pas une multpiplicationde
	  // matrice ordinaire, on ecrit le code suivant
	  long i, j;
	  for (i = 0; i < Base->nl; i++){
		  for (j = 0; j < Base->nc; j++){		  
			  Base->data[i][j]	+=	delta.data[0][i];
		  }
	  }
	  // Maintenir la matrice inverse de passage
	  Base->Inverse(*Base->MatInv);

	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Effectuer une Rotation d'angle alpha du système autours de l'axe X
  // Pour cette fonction il faut au moins 3D.
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: RotXSys(TReel &alpha)
  {
	  TMatrice	rota(3);				// matrice ID
	  rota.MakRota(AXX, alpha.data);	// devient matrice de rotation des X
	  (*Base)	=	(*Base) * rota;
	  // Maintenir la matrice inverse de passage
	  Base->Inverse(*Base->MatInv);
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Effectuer une Rotation d'angle alpha du système autours de l'axe Y
  // Pour cette fonction il faut au moins 3D
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: RotYSys(TReel &alpha)
  {
	  TMatrice	rota(3);				// matrice ID
	  rota.MakRota(AXY, alpha.data);	// devient matrice de rotation des Y
	  (*Base)	=	(*Base) * rota;
	  // Maintenir la matrice inverse de passage
	  Base->Inverse(*Base->MatInv);
	  return MATOK;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Effectuer une Rotation d'angle alpha du système autours de l'axe Z
  // Cette fonction peut fonctionner avec des repaire 2D ou 3D, une rotation
  // 2D equivalant à la rotation 3D autour des Z, mais sans la troisième
  // coordonnée.
  ////////////////////////////////////////////////////////////////////////////
  short	TSysCoo :: RotZSys(TReel &alpha)
  {
	  TMatrice	rota(Base->nl);			// matrice ID 2D ou 3D selon le contexte
	  rota.MakRota(AXZ, alpha.data);	// devient matrice de rotation des Z
	  (*Base)	=	(*Base) * rota;
	  // Maintenir la matrice inverse de passage
	  Base->Inverse(*Base->MatInv);
	  return MATOK;
  }
  
  ////////////////////////////////////////////////////////////////////////////
  //																		//
  // CLASSE TERROR:														//
  //																		//
  ////////////////////////////////////////////////////////////////////////////

  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TError :: TError( )
  {
	  Level	=	IGOOD;			// Pas d'erreur
	  Categ	=	0;				// Pas de catégorie
	  Cod	=	0;				// Pas de code erreur (ok)
	  Msg	=	"No Errors...";	// ¨Message = pas d'erreur
	  return;

  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TError :: TError(short	CodErr,	CString	MsgErr, short Cat, short Lev, short Typ)
  {
	  Level	=	Lev;
	  Categ	=	Cat;
	  TypeE	=	Typ;
	  Msg	=	MsgErr;
	  Cod	=	CodErr;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TError :: ~TError( )
  {
	  // Rien à faire (pour l'instant) car aucune allocation mémoire pour
	  // l'objet TError.
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  void TError :: Flush( )
  {
	  return;
  }



  
  ////////////////////////////////////////////////////////////////////////////
  // PROCEDURE D'INITIALISATION DU MODULE:									//
  // Cette fonction est appellée soit dans le constructeur de la classe		//
  // Application, soit dsans InitInstance (enfin, un fois par programme)	//
  //																		//
  ////////////////////////////////////////////////////////////////////////////
  short InitModule (void)
  {
	  // Initialisation des variables membres statiques du module
	  TObjApp :: nb  =0;			// nombre total courrant d'objets
	  TObjApp :: nxt =0;			// Id incremental unique objet suivant
	  TMaillon :: boucle = 1;		// Les Listes à "TMaillons sont-elles "bouclées"
	  // Gestion des erreurs: On doit libérer l'erreur en fin de processus si différente de NULL
	  TMatrice ::	MatErr	=	new TError();
	  // Gestion des calculs temporaires: On doit libérer la matrice temporaire en fin de processus si différente de NULL
	  TMatrice ::	MatTmp	=	new TMatrice((long)1,(long)1);	// matrice de taille mini

	  return IGOOD;	// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  short CloseModule (void)
  {
	  // Libération du module
	  if (TMatrice::MatErr) delete TMatrice::MatErr;
	  TMatrice :: MatErr	=	NULL;
	  if (TMatrice::MatTmp) delete TMatrice::MatTmp;
	  TMatrice ::	MatTmp	=	NULL;

	  return IGOOD;	// OK
  }


  ////////////////////////////////////////////////////////////////////////////
  // GRAPHES
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  // NOEUDS
  ////////////////////////////////////////////////////////////////////////////
  TGraphNode :: TGraphNode(CString nom, TGBTree *DicoI, TGBTree *DicoN, long *Id, TContenu *prp)
  {
	  props		=	prp;
	  ArcOut	=	new TList();
	  ArcIn		=	new TList();

	  // Si Id est non NULL, c'est que l'on a pris le parti de gérer les Id des Nodes
	  // et Arcs de façon externe et non automatisé
	  // Dans le cas contraire un Id est automatiquement attribué
	  if (Id){
		  IdNode	=	*Id;
	  }else{
		IdNode	=	TGraphNode::nxt++;
	  }
	  NmNode	=	nom;
	  if (DicoI && DicoN){
		// Gestion des dictionnaires de recherche:
		// 1: Création d'un objet KeyObj pour indexation par Id:
		TList	*Atts	=	new TList();
		// Ajout à la liste des attributs sous la clé numérique, du pointeur
		// sur l'Arc en cours de création:
		Atts->Append(this, NULL);
		// Création de l'objet de clé à proprement parler (Id+Objet):
		TKeyObj	*TkO	=	new TKeyObj(new TLong(IdNode), Atts);
		// Insertion dans l'arbre:
		DicoI->InsKey(TkO);
		// Création d'un objet KeyObj pour indexation par Nom:
		Atts	=	new TList();
		Atts->Append(this, NULL);
		TkO	=	new TKeyObj(new TString(NmNode), Atts);
		DicoN->InsKey(TkO);
	  }
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphNode :: ~TGraphNode()
  {
	  // Les destruction n'entrîne que la destruction des cellules et des listes
	  // mais pas la destruction des ARCS car ils sont encore référencés par la
	  // liste globale. Ce sont juste les compteurs de référence qui sont décrémentés
	  delete ArcOut;	// Destruction des ARCS sortants
	  delete ArcIn;		// Destruction des ARCS entrants
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  // ARCS
  ////////////////////////////////////////////////////////////////////////////
  // Création d'un ARC du Graphe.											//
  // Remarque: comme dans le module command.cpp, on procédait séparément à	//
  // la création des Arcs, puis à l'insertion des références IN et OUT dans	//
  // les Nodes associés à cet ARC, on a rajouté un paramètre MakeRefs qui	//
  // par défaut est à zéro.													//
  // Ainsi, dans le module command.cpp, le comportement continuera d'être	//
  // le même. Par contre le nouveau "Standard" (qui est plus logique) sera	//
  // de créer les Arcs en passant MakeRefs == 1. Cela permet de créer les	//
  // références à l'arc dans les Nodes concernés de façon automatique sans	//
  // avoir à appeler spécifiquement les instructions AddArcs(...) pour		//
  // chaque Node de l'arcs.													//
  //																		//
  // Par la suite, dans le module command.cpp, et pour plus de cohérence,	//
  // il faudra remplacer l'appel à new TGraphArc (... Makeref=0) par		//
  // TGraphArc (... Makeref=1) dans le constructeur de TCmdArc.				//
  // De plus, il faudra alors enlever toutes les instructions AddArcs dans	//
  // la création des ovjets de commandes.									//
  // C'est pour éviter de procéder à toutes ces modifications dès maintenant//
  // que l'on introduit le paramètre MakeRefs: on supprimera ultérieurement.//
  //																		//
  // Remarque importante:													//
  // De plus, lorsque l'on fait des appels à AddArcs(ARIN/AROUT ...), il	//
  // faut noter que le sens est normalement déduit et que l'on ne devrait	//
  // pas avoir à le spécifier.												//
  // En effet, lorsque l'on	ajoute un ARC allant du sommet s1 au sommet s2,	//
  // Comme la méthode AddArcs est une méthode de la classe TCmdNode, on		//
  // effectue l'appel s1->AddArcs(AROUT, a(s1, s2), a(s1, s3), a(s4, s1)..)	//
  // OR, si l'arc n° i a pour node de départ s1, c'est que c'est le AROUT	//
  // de s1 qui est concerné. De même, si l'arc a pour point d'arrivé s1		//
  // C'est aux arcs entrants de s1 qu'il faut ajouter l'arc donné.			//
  // Il semblerait donc que le parmètre ARIN ou AROUT soit inutile.			//
  ////////////////////////////////////////////////////////////////////////////
  // @@@@@																	//
  ////////////////////////////////////////////////////////////////////////////
  // Création d'un ARC du Graphe.											//
  // Les paramètres sont les suivants:										//
  // - from    : pointeur "TGraphNode dérivé" représentant le noeud de		//
  //             départ de l'arc.											//
  // - to      : pointeur "TGraphNode dérivé" représentant le noeud			//
  //             d'arrivée de l'arc.										//
  // - DicoI   : est un "TGBTree dérivé", soit un Arbre de recherche		//
  //             permettant l'accès Rapide à un élément ARC quelconque de	//
  //             la liste des Arcs du Graphe. L'indexation est faite, comme	//
  //             pour les TObjApp par "Id" (Id numérique) de l'Arc.			//
  // - DicoN   : est un "TGBTree dérivé", soit un Arbre de recherche		//
  //             permettant l'accès Rapide à un élément ARC quelconque de	//
  //             la liste des Arcs par "Nom" (nom de l'ARC).				//
  // - nom     : Identification de l'arc par son nom (chaîne de caractères).//
  //             Gràce au dictionnaire indexé par nom, il peut être			//
  //             pratique de retrouver un ARC par son nom comme par exemple //
  //             le nom d'une rue.											//
  // - MakeRefs: Flag déterminant si OUI ou NON il faut générer les			//
  //             références au sein des Nodes dans les membres IN et OUT.	//
  // Remarque:																//
  // Les parmètres DicoI et DicoN, sont passés depuis l'extérieur et		//
  // correspondent aux 2 membres de la classe "TGraph dérivée":				//
  // DicoArcsI et DicoArcsN.												//
  ////////////////////////////////////////////////////////////////////////////
  TGraphArc :: TGraphArc(
				TGraphNode	*from,
				TGraphNode	*to,
				TGBTree		*DicoI,
				TGBTree		*DicoN,
				CString		nom,
				short		MakeRefs)
  {
	// Id unique incrémental pour les ARCS.
	// Rem: on aurait pu prendre le même membre STATIQUE TObjApp:nxt
	// que ce soit pour les ARCS, les NODES et autres objets applicatifs.
	// Cependant, on préfèrera créer un embmre statique nxt pour les Arcs et
	// un autre pour les nodes (et un troisième pour les TObjApp).
	// Cependant, on pourra toujours revenir sur cette decision.
	// des objets Applicatifs
	props	=	NULL;

	IdArc = TGraphArc::nxt++;
	// Nom de l'ARC
	NmArc		=	nom;
	// Pointeur du Node de départ:
	FromNode	=	from;
	// Pointeur du Node d'arrivée:
	ToNode	=	to;

	if (DicoI && DicoN){
		// Gestion des dictionnaires de recherche:
		// 1: Création d'un objet KeyObj pour indexation par Id:
		TList	*Atts	=	new TList();
		// Ajout à la liste des attributs sous la clé numérique, du pointeur
		// sur l'Arc en cours de création:
		Atts->Append(this, NULL);
		// Création de l'objet de clé à proprement parler (Id+Objet):
		TKeyObj	*TkO	=	new TKeyObj(new TLong(IdArc), Atts);
		// Insertion dans l'arbre:
		DicoI->InsKey(TkO);
		// Création d'un objet KeyObj pour indexation par Nom:
		Atts	=	new TList();
		Atts->Append(this, NULL);
		TkO	=	new TKeyObj(new TString(NmArc), Atts);
		DicoN->InsKey(TkO);
	}

	// Si MakeResf est VRAI, on crée les références aux ARCS au sein des
	// sommets concernés
	if (MakeRefs){
		// Création des références dans les nodes from et to.
		// Ajout dans le Node to, et dans sa liste ArcIn de la référence
		// à l'arc this
		to->ArcIn->Append(new TAtom(this));
		// Ajout dans le Node from, et dans sa liste ArcOut de la référence
		// à l'arc this
		from->ArcOut->Append(new TAtom(this));
	}
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphArc :: ~TGraphArc()
  {
	  // On ne fera ni delete FromNode; ni delete ToNode;
	  // car c'est la delete de la liste globale des Nodes qui a déjà déclenché
	  // la destruction effective de tous les noeuds.
	  int i = 0;
	  if (i == 0){
		  int j = 1;
	  }
	  return;
  }

  ////////////////////////////////////////////////////////////////////////////
  // Permet d'ajouter plusieurs ARCS en une seule opération.
  // Le nombre de paramètres est variable et est sous la forme suivante:
  // - On passe le sens des ARCS en 1er paramètre: ce sens s'applique à TOUS
  //   les ARCS qui suivent.
  // - En second paramètre, on a le 1er ARC à ajouter. Ensuite, on a un nombre
  //   variable d'ARCS à ajouter toujours dans le sens cité en 1er paramètre.
  //
  // FORMAT: AddArcs(sens, a1, [a2, a3, ..., an])
  //
  ////////////////////////////////////////////////////////////////////////////
  short	TGraphNode :: AddArcs(short sens, TGraphArc *a1, ...)
  {
	va_list		Marker;
	TGraphArc*	ai	=	NULL;
   
	va_start (Marker, a1);
	ai	=	a1;
	while (ai){
		if (sens	==	AROUT){
			ArcOut->Append(new TAtom(ai));
		}else{
			ArcIn->Append(new TAtom(ai));
		}
		ai	=	va_arg(Marker, TGraphArc*);
	}
	va_end   (Marker);
	return 0;	// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  // Permet d'ajouter plusieurs ARCS en une seule opération.
  // Le nombre de paramètres est variable et est sous la forme suivante:
  // On passe une liste de couples (ARC, sens), ce qui donne l'appel suivant
  //
  // FORMAT: AddArcs([sens1, a1], [sens2, a2], [sens3, a3], ..., sensn, arcn)
  //
  ////////////////////////////////////////////////////////////////////////////
  short	TGraphNode :: AddArcs(TGraphArc *a1, short sens, ...)
  {
	va_list		Marker;
	TGraphArc*	ai	=	NULL;
	short		si	=	sens;
   
	va_start (Marker, sens);
	ai	=	a1;
	while (ai){
		if (si	==	AROUT){
			ArcOut->Append(new TAtom(ai));
		}else{
			ArcIn->Append(new TAtom(ai));
		}
		ai	=	va_arg(Marker, TGraphArc*);
		if (!ai) break;
		si	=	va_arg(Marker, int);
	}
	va_end   (Marker);
	return 0;	// OK
  }

	
  ////////////////////////////////////////////////////////////////////////////
  // Ajout "Direct" d'une liste de "TContenu dérivés".						//
  // On appelle la fonction avec une liste de "TContenu Dérivés", séparés	//
  // par des virgules.														//
  // ATTENTION: cependant, il ne faut pas oublier de terminer la liste par	//
  // un NULL si l'on ne veut pas risquer un plantage "Brutal".				//
  ////////////////////////////////////////////////////////////////////////////
  short TList :: Append(TContenu *o1, ...)
  {
	va_list		Marker;
	TContenu*	oi	=	o1;
   
	va_start (Marker, o1);
	while (oi){
		Append(new TAtom(oi));
		oi	=	va_arg(Marker, TContenu*);
	}
	va_end   (Marker);
	return 0;	// OK
  }
  ////////////////////////////////////////////////////////////////////////////
  short TList :: Append(TAtom *a1, TAtom *a2 ...)
  {
	va_list		Marker;
	TAtom*	ai	=	a1;
	if (a1){
		Append(a1);
		ai	=	a2;
	}
	va_start (Marker, a2);
	while (ai){
		Append(ai);
		ai	=	va_arg(Marker, TAtom*);
	}
	va_end   (Marker);
	return 0;	// OK
  }


  ////////////////////////////////////////////////////////////////////////////
  // GRAPHE
  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
  TGraphe :: TGraphe(CString nom, short oriented)
  {
	  // On crée une liste d'objets qui seront virtuel (Nodes dérivés et Arcs dérivés)
	  Nodes			=	new TList();
	  Arcs			=	new TList();
	  Nom			=	nom;
	  Oriented		=	oriented;
	  // @@@@@
	  DicoNodesI	=	new TGBTree();	// Arbre AVL dico recherche Nodes by Id
	  DicoNodesN	=	new TGBTree();	// Arbre AVL dico recherche Nodes by Name
	  DicoArcsI		=	new TGBTree();
	  DicoArcsN		=	new TGBTree();
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphe :: ~TGraphe()
  {
	  // 0: Détruire les Dictionnaires:	@@@@@
	  delete DicoNodesI;
	  delete DicoNodesN;
	  delete DicoArcsI;
	  delete DicoArcsN;

	  // 1: On delete la liste des Nodes.
	  //    Comme les Nodes ne sont référencés par des cellules que dans la liste générale
	  //    des noeuds, (les objets de classe ARCS n'ayant que des pointeurs unitaires sur
	  //    les noeuds et non des cellules de containers), les Nodes seront effacés, détruits
	  //    réélement dès le "delete Nodes".
	  //    Ce "delete Nodes" va donc effectuer un delete des listes ArcIn et ArcOut qui vont
	  //    détruire les listes et les cellules, mais pas tout de suite les ARCS, qui eux sont
	  //    encore référencés par la liste globale des ARCS non encore détruite.
	  //    A ce stade, il ne reste plus aucun Node.
	  delete Nodes;
	  // 2: On delete la liste des ARCS. Cette action va provoquer la destruction effective
	  //    des objets ARCS qui à ce stade ne sont plus référencés que par la liste globale
	  //    des ARCS. Cependant, chaque delete ARC, ne devra pas essayer de détruire les
	  //    objets pointés par From et To, car ce sont des Nodes qui ont déjà été détruits.
	  delete Arcs;
  }
  ////////////////////////////////////////////////////////////////////////////
  // CREATION d'un ARC et références associées.								//
  // Cette méthode crée un nouvel ARC avec des attributs par défaut reliant	//
  // les nodes Ndep (node de départ) et Narr (node d'arrivée) préalablement	//
  // créés.																	//
  // Cet Arc, ainsi que les 2 nodes sont ajoutés aux DICTIONNAIRES des		//
  // Nodes et des Arcs du Graphe et un Arc allant du node Ndep->Narr est	//
  // Créé.																	//
  // Cependant, si oriented==FALSE, on crée également l'arce symétrique		//
  // Narr->Ndep.															//
  //																		//
  // C'est cett méthode qui sera utilisée de préférence, si l'on veut gérer	//
  // des Graphes complexes et performants.									//
  ////////////////////////////////////////////////////////////////////////////
  TGraphArc	* TGraphe :: AddArc(TGraphNode *Ndep, TGraphNode *Narr, CString NmArc)
  {
	  // Création de l'arc:
	  TGraphArc *NewArc	=	new TGraphArc(Ndep, Narr, DicoArcsI, DicoArcsN, NmArc, 1);
	  // Si le Graphe est  non orienté, à chaque fois que l'on crée un
	  // Arcs n1->n2, on doit créer un Arc n2->n1
	  if (! Oriented){
		  // On appelle la construction de l'arc symétrique
		  TGraphArc *ArcSym = new TGraphArc(Narr, Ndep, DicoArcsI, DicoArcsN, NmArc, 1);
	  }
	  return NewArc;
  }
  ////////////////////////////////////////////////////////////////////////////
  // Calcul du Plus court chemin.											//
  ////////////////////////////////////////////////////////////////////////////
  short TGraphe :: Pcc() { return OK; }
  double TGraphe :: ShortestPath(TGraphNode* src, TGraphNode* dst, TList* out) {
    if(!src||!dst||!Nodes||!Arcs) return -1.0;
    long n=Nodes->Cardinal(),m=Arcs->Cardinal(); std::map<TGraphNode*,int> id;
    for(long i=0;i<n;++i) id[(TGraphNode*)Nodes->GotObj(i)]=(int)i;
    if(!id.count(src)||!id.count(dst)) return -1.0;
    int sId=id[src],tId=id[dst]; std::vector<double> d(n,1e18); std::vector<int> pN(n,-1); std::vector<TGraphArc*> pA(n,nullptr); std::vector<bool> vis(n,false); d[sId]=0.0;
    for(long st=0;st<n;++st){int u=-1;for(int i=0;i<n;++i)if(!vis[i]&&(u==-1||d[i]<d[u]))u=i;if(u==-1||d[u]>=1e17||u==tId)break;vis[u]=true;auto* uN=(TGraphNode*)Nodes->GotObj(u);
      for(long j=0;j<m;++j){auto* a=(TGraphArc*)Arcs->GotObj(j);TGraphNode* vN=(a->FromNode==uN)?a->ToNode:((!Oriented&&a->ToNode==uN)?a->FromNode:nullptr);
        if(vN&&id.count(vN)){int v=id[vN];double w=(a->cost>0)?a->cost:(a->longueur>0?a->longueur:1.0);if(d[u]+w<d[v]){d[v]=d[u]+w;pN[v]=u;pA[v]=a;}}}}
    if(d[tId]>=1e17) return -1.0;
    if(out){std::vector<TGraphArc*> ph;for(int c=tId;c!=-1&&pA[c];c=pN[c])ph.push_back(pA[c]);std::reverse(ph.begin(),ph.end());for(auto* a:ph)out->Append(a,NULL);}
    return d[tId];
  }
  // Destruction physique d'un ARC du Graphe, la fonction détruit en plus	//
  // toutes les références ou connexions associées.							//
  //																		//
  // Pour détruire physiquement les Arcs, il faut détruire toutes leur		//
  // références:															//
  // OR, ils sont référencés dans:											//
  // - Le Dictionnaire indexé par Id numérique.								//
  // - Le Dictionnaire indexé par Id texte.									//
  // - Le "Container liste" des Arcs En sortie du Node "FromNode"			//
  // - Le "Container liste" des Arcs En Entrée du Node "ToNode"				//
  //																		//
  // Eventuellement, ils pourraient être référencés dans "container liste"	//
  // globale des Arcs du Graphe "Arcs", MAIS ces liste "Arcs" et "Nodes" ne	//
  // sont pas gérées et remplies lorsque l'on décide d'utiliser les Graphes	//
  // avec des Dictionnaires de recherche plutôt que des listes.				//
  //																		//
  // En conclusion, un Arc est référencé par:								//
  // - Une fois dans la liste des Arcs Sortants (ArcOut) du Node "FromNode",//
  //   soit, "FromNode->ArcOut".											//
  // - Une fois dans la liste des Arcs Entrants (ArcIn) du Node "ToNode",	//
  //   soit, "ToNode->ArcIn".												//
  // - Une fois dans le dictionnaire de recherche des Arcs, indexé par Id	//
  //   numérique "DicoArcsI"												//
  // - Une fois dans le dictionnaire de recherche des Arcs, indexé par		//
  //   texte "DicoArcsN"													//
  //																		//
  // SOIT, 4 fois au TOTAL.													//
  // Le eul problème qui peut se poser dans la destruction d'un Arc, est la	//
  // recherche de sa référence dans le "Container" "FromNode->ArcOut", ainsi//
  // que dans le "Container" "ToNode->ArcIn".								//
  // En effet, si l'on recherche dans les listes, il faut parcourir			//
  // celles-ci. Si elles sont petites ça va, mais sinon cela peut prendre	//
  // du temps.																//
  //																		//
  // Une autre solution est de détruire les références à l'arc en passant	//
  // par liste des pères (références qui restente après destruction dans	//
  // les dictionnaires) de l'arc. On détruit alors tous les TAtom restants	//
  // dans la liste "pere" du TContenu qu'est le TGraphArc.					//
  //																		//
  // Une 3ième solution, que l'on mettra peut être plus tard en oeuvre,		//
  // mais qui nécessite de nouveaux développements, est de gérer les listes	//
  // des Arcs Sortants et Entrants des Nodes "FromNode" et "ToNode", par	//
  // des Dictionaires de recherche comme c'est déjà le cas pour la liste	//
  // Globale des Arcs et Nodes.												//
  // L'accès est alors rapide sans même se sevir de la liste "pere".		//
  ////////////////////////////////////////////////////////////////////////////
  short TGraphe :: DelArc(TGraphArc *arc)
  {
	  TContenu	*tc;
	  TLong		tl;
	  TString	ts;
	  
	  // Destruction de l'Id numérique de l'Arc dans le dictionnaire
	  // de recherche des Arcs indexé par Id numériques:
	  tl	=	TLong(arc->IdArc);
	  tc = (TContenu *)(&tl);
	  DicoArcsI->DelKey(tc);
	  // Destruction de l'Id texte de l'Arc dans le dictionnaire
	  // de recherche des Arcs indexé par Id texte:
	  ts	=	TString(arc->NmArc);
	  tc = (TContenu *)(&ts);
	  DicoArcsN->DelKey(tc);
	  // Destruction des référecnes restantes à savoir celles de
	  // FromNode->ArcOut et de ToNode->ArcIn
	  // Pour l'instant on se sert de la TList "pere" de l'Arc
	  // Mais attention si l'Arc est référencé par d'autres containers
	  // "externes", on risque de détruire aussi les TAtom des ces
	  // containers.
	  TList	*peres	=	(TList *)arc->pere;
	  long	n		=	peres->Cardinal();
	  long	i = 0;

	  TAtom	*ai, *aj, *as;
	  ai	=	(TAtom *)peres->fils;
	  while (i < n){
		  // Récuperer le maillon des la liste des références:
		  aj	=	(TAtom *)ai->fils;
		  // Récupérer le maillon suivant tout de suite car le delete aj
		  // va effacer le maillon dual ai et on aura plus accès à ai->os après
		  as	=	ai->os;

		  // Effacer ce maillon si il appartient à une des 2 listes
		  // ArcIn ou ArcOut.
		  // Normalement c'est là que l'Arc va être détruit physiquement
		  if (((TList *)aj->pere == arc->FromNode->ArcOut) || ((TList *)aj->pere == arc->ToNode->ArcIn)){
			delete aj;
		  }
		  i++;
		  if (i < n) ai	=	as;
	  }
	  return OK;
  }

  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoNode :: TGraphGeoNode(CString nom, short nd)
  {
	  NmNode	=	nom;
	  // A VERIFIER: par oû passe ce constructeur de CÖPIE ???!!!!
	  position	=	new TVect(nd);
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoNode :: TGraphGeoNode(CString nom, TVect& pos)
  {
	  NmNode	=	nom;
	  position	=	new TVect(pos);
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoNode :: TGraphGeoNode(CString nom, TVect& pos, TGBTree *DicoI, TGBTree *DicoN, long *Id, TContenu *prp) :
	TGraphNode(nom, DicoI, DicoN, Id, prp)
  {
	  position	=	new TVect(pos);
  }

  ////////////////////////////////////////////////////////////////////////////
  TGraphGraphicNode ::
	  TGraphGraphicNode(CString nom, TVect& pos, int extsize, int intsize, COLORREF color) :
		TGraphGeoNode(nom, pos)
  {
	  NmNode	=	nom;
	  position	=	new TVect(pos);

	  NodeColor	=	color;	// Couleur de cette polyligne
	  ExtSize	=	extsize;	// Diamètre externe
	  IntSize	=	intsize;	// Diamètre interne

  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGraphicNode :: TGraphGraphicNode() : TGraphGeoNode("sans nom")
  {
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoNode :: ~TGraphGeoNode( )
  {
	  delete position;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TGraphGraphicNode :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  if (!position || !Rp || !pDC) return 0;
	  double px = (*position)[0];
	  double py = (*position)[1];
	  CPen penExt(PS_SOLID, 2, RGB(25, 35, 50));
	  CBrush brExt(NodeColor);
	  CPen* oldP = pDC->SelectObject(&penExt);
	  CBrush* oldB = pDC->SelectObject(&brExt);

	  // Anneau externe
	  CPoint p1 = Rp->ToPoint(px - 0.5 * ExtSize, py + 0.5 * ExtSize);
	  CPoint p2 = Rp->ToPoint(px + 0.5 * ExtSize, py - 0.5 * ExtSize);
	  pDC->Ellipse(CRect(p1, p2));

	  // Pastille interne si IntSize > 0
	  if (IntSize > 0 && IntSize < ExtSize) {
		  CBrush brInt(RGB(255, 255, 255));
		  pDC->SelectObject(&brInt);
		  CPoint q1 = Rp->ToPoint(px - 0.5 * IntSize, py + 0.5 * IntSize);
		  CPoint q2 = Rp->ToPoint(px + 0.5 * IntSize, py - 0.5 * IntSize);
		  pDC->Ellipse(CRect(q1, q2));
		  pDC->SelectObject(&brExt);
	  }

	  // Etiquette du noeud
	  if (strlen((const char*)NmNode) > 0) {
		  COLORREF oldTxt = pDC->SetTextColor(RGB(15, 25, 45));
		  CPoint lbl = Rp->ToPoint(px, py - 0.65 * ExtSize);
		  CRect rLbl(lbl.x - 60, lbl.y - 12, lbl.x + 60, lbl.y + 12);
		  pDC->DrawText((const char*)NmNode, &rLbl, DT_CENTER | DT_VCENTER);
		  pDC->SetTextColor(oldTxt);
	  }

	  pDC->SelectObject(oldB);
	  pDC->SelectObject(oldP);
	  return 1;
  }

  ////////////////////////////////////////////////////////////////////////////
  /***TVect TVect :: operator - ( const TVect& Mdroit)
  {
	  TMatrice	res;
	  short		status;
	  // Rem: gérer un positionnement de FLAG d'erreur en  STATIC membre des matrices
	  status = Soustrac(Mdroit, res);
	  return res;
  } quand on rajoute cette fonction cela fait planter le - unaire de TVect ????***/
  
  ////////////////////////////////////////////////////////////////////////////
  double TGraphGeoArc ::ComputeLength( )
  {
	  // Calcul de la distance entre les deux positons des 2 Nodes e l'ARC
	  // pour cela il faut qu'une fonction de calcul de distance entre 2 TVect
	  // ait été programmée.
	  // 2ventuellement, la fonction peut se servir de la définition des points
	  // de la polyligne définie entre les 2 Nodes pour caluler non une distance
	  // mais une longueur de polyligne.
	  // Dans ce cas, il faut que les points de la polyligne aient déjà été définis.
	  TGraphGeoNode	*From, *To;
	  From = (TGraphGeoNode*)FromNode; To = (TGraphGeoNode*)ToNode; if (!From || !To || !From->position || !To->position) return 0.0;
	  To	=	(TGraphGeoNode*)ToNode;
	  return TVect(  (*(From->position) - *(To->position))  ).GetNorme();
	  // Voir à simplifer l'expression ci-dessus pour que on puyis avoir un opérateur
	  // TVect - TVect de classe TVect sans avoir appel au constructeur de copie TVect(TMatrice)
	  //return 0.0;
  }
  ////////////////////////////////////////////////////////////////////////////
  double TGraphGeoArc ::ComputeCost( )
  {
	  // Calcul du coût de la distance entre les deux positons des 2 Nodes e l'ARC
	  // pour cela il faut qu'une fonction de calcul de coût entre 2 Nodes
	  // ait été définie (par un pointeur de fonction se servant éventuellement
	  // d'informations supplémentaires sur les Nodes concernés ainsi que de l'ARC
	  // concerné (par exemple le type d'ARC: Autoroute, route nationnale, ...)
	  return 0.0;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoArc :: TGraphGeoArc(double lng, double cout)
  {
	  longueur	=	lng;
	  cost	=	cout;
	  lstvect	=	NULL;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoArc :: TGraphGeoArc(double lng)
  {
	  longueur	=	lng;
	  cost	=	ComputeCost( );
	  lstvect	=	NULL;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoArc :: TGraphGeoArc(TList *lsvec)
  {
	  lstvect	=	lsvec;
	  // La longueur est calculée par longueur de la polyligne
	  longueur	=	ComputeLength();
	  cost	=	ComputeCost( );
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoArc :: TGraphGeoArc( )
  {
	  lstvect	=	NULL;
	  // La longueur est calculée par distance entre les nodes
	  longueur	=	ComputeLength();
	  cost	=	ComputeCost( );
	  lstvect	=	new TList();

	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGraphicArc :: TGraphGraphicArc(TCtn* lstpts, int ep, COLORREF color)
  {
	  longueur	=	ComputeLength();
	  cost		=	ComputeCost();
	  
	  ArcColor	=	color;	// Couleur de cette polyligne
	  Epaisseur	=	ep;
	  lstvect	=	lstpts;

	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  TGraphGeoArc :: ~TGraphGeoArc( )
  {
	  cost	=	0;
	  delete lstvect;
	  return;
  }
  ////////////////////////////////////////////////////////////////////////////
  short TGraphGraphicArc :: Draw(CDC* pDC, TDocCoo	*Rp)
  {
	  if (!Rp || !pDC) return 0;
	  CPen penArc(PS_SOLID, Epaisseur > 0 ? Epaisseur : 2, ArcColor);
	  CPen* oldP = pDC->SelectObject(&penArc);

	  if (lstvect && lstvect->Cardinal() >= 2) {
		  TVect* v0 = (TVect*)&((*lstvect)[0]);
		  Rp->MoveTo(pDC, (*v0)[0], (*v0)[1]);
		  for (long i = 1; i < lstvect->Cardinal(); ++i) {
			  TVect* vi = (TVect*)&((*lstvect)[i]);
			  Rp->LineTo(pDC, (*vi)[0], (*vi)[1]);
		  }
	  } else if (FromNode && ToNode) {
		  TGraphGeoNode* fn = (TGraphGeoNode*)FromNode;
		  TGraphGeoNode* tn = (TGraphGeoNode*)ToNode;
		  if (fn->position && tn->position) {
			  Rp->MoveTo(pDC, (*(fn->position))[0], (*(fn->position))[1]);
			  Rp->LineTo(pDC, (*(tn->position))[0], (*(tn->position))[1]);
		  }
	  }

	  pDC->SelectObject(oldP);
	  return 1;
  }

  ////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////
