///////////////////////////////////////////////////////////////////////////////
///			MODULE de DEFINITION des CLASSES GENERIQUES APPLICATIVES		///
// SECONDE PARTIE= suite de CLASSB.H.										///
//																			///
// Ce module regroupe les classes dédiées à gestion des interfaces			///
// graphiques, c'est à dire:												///
//																			///
// * Gestion des systèmes de coordonnées.									///
// * Gestion de la souris et des fonctions graphhiques.						///
//																			///
///			Le Samedi 03/10/1998.											///
///		Auteur:	SIMON Guillaume.											///
///////////////////////////////////////////////////////////////////////////////

#ifndef CLASSB
	#include "classb.h"
	#define CLASSB
#endif

#ifndef CMATHS
	#include	"cmaths.h"
#endif
#define	CMATHS

#define IGRAPH



//////////////////////////////////////////////////////////////////////////////
// Classe definissant le volume/surface de projction d'une CAMERA.			//
// Comportement A DEFINIR.													//
//////////////////////////////////////////////////////////////////////////////
class TEcran
{
	public:
		short adefinir;
};

//////////////////////////////////////////////////////////////////////////////
// Definition d'une classe de système de vision et de projection			//
//																			//
// Le système courrant de coords définissant la position et orientation de	//
// la caméra est contenu dans la classe TSysCoo dont derive la présente		//
// classe.																	//
// CAMERA GENERIQUE: TCameraG.												//
//////////////////////////////////////////////////////////////////////////////
class TCameraG : public TSysCoo
{
	public:
		// Construction d'une caméra avec repaire identité de 3D par défaut
		TCameraG(short nD = 3);

		virtual ~TCameraG();
	// Données:
		TEcran		*Tube;		// Surface de projection de la caméra (objet virtuel TEcran dérivé)

	// Méthodes:
		// Méthode de projection d'un vecteur ND (2 ou 3 en général) vers un vecteur 2D
		// Virtuelle pure
		virtual short  Project(TVect& pt3D, TVect&	pt2D) = 0;
		virtual TVect* ProjInv(CPoint	ptdoc, TDocCoo *Rp) = 0;
		virtual short GetSubdivisions() const { return 1; }
};
//////////////////////////////////////////////////////////////////////////////
//																			//
// CAMERA la plus simple: TCameraO.											//
//																			//
// Effectue une simple projection Hortogonale par annulation de la 3ième	//
// coordonnée. C'est une vision sans perspective.							//
//////////////////////////////////////////////////////////////////////////////
class TCameraO : public TCameraG
{
	public:

		// Constructeurs:

		// Construction simple: repaire standard avec matrice d'annulation
		// des Z avec 3D par défaut
		TCameraO( short nD = 3, double Zp = 0.0);
		virtual ~TCameraO();


		// Données
		TMatrice	*Proj;		// Matrice de projection (si celle ci peut être définie)
		double		Zplan;		// Comme ortho, profondeur courante du dessin
		virtual short Project(TVect& pt3D, TVect&	pt2D);
		virtual TVect* ProjInv(CPoint	ptdoc, TDocCoo *Rp);
		virtual short GetSubdivisions() const { return 24; }
};
//////////////////////////////////////////////////////////////////////////////
//																			//
// CAMERA Fish Eyes.														//
// En fait c'est très simple: c'est le "Normage" du vecteur3D, puis on		//
// Applique la même transformation de projection hortogonale sur le vecteur //
// 3D normé.																//
//																			//
//////////////////////////////////////////////////////////////////////////////
class TCamFish : public TCameraO
{
	public:
		double	Ray;
		// Constructeurs:
		TCamFish( double R);
		virtual ~TCamFish();
		virtual short Project(TVect& pt3D, TVect&	pt2D);
		virtual TVect* ProjInv(CPoint	ptdoc, TDocCoo *Rp);
		virtual short GetSubdivisions() const { return 24; }
};

//////////////////////////////////////////////////////////////////////////////
//																			//
// CAMERA en perspective linéaire: TCameraP.								//
//																			//
// Effectue un projection linéaire sur le plan de vision en direction du	//
// point focal																//
//////////////////////////////////////////////////////////////////////////////
class TCameraP : public TCameraG
{
	public:

		// Constructeurs:

		// Construction simple: repaire standard avec matrice d'annulation
		// des Z avec 3D par défaut
		TCameraP( short nD = 3);
		TCameraP( double dfoc, double l, double h, short nD = 3);
		virtual ~TCameraP();

		// Données
		double	focale;		// Distance focale
		double	largeur;	// 1/2 largeur d'écran de vision
		double	hauteur;	// 1/2 hauteur d'écran de vision

		virtual short ReSize(double nfoc, double nl, double nh);
		virtual short Project(TVect& pt3D, TVect&	pt2D);
		virtual TVect* ProjInv(CPoint	ptdoc, TDocCoo *Rp);

		virtual TCameraG& operator = ( const TCameraP& src ) ;
};



//////////////////////////////////////////////////////////////////////////////
// CLASSE des attributs graphiques de saisie par défaut.
//////////////////////////////////////////////////////////////////////////////
class TGraAttr //: public TObj
{
	public:
		// Epaisseurs à Activer:
		short		PolyEpais;		// Epaisseur/defaut des polylignes
		short		ContEpais;		// Epaisseur/defaut des contours de formes
		short		TextEpais;		// Epaisseur/defaut des textes

		COLORREF	Contours;
		COLORREF	PolyColor;
		COLORREF	Rempliss;
		COLORREF	Textes;

		TGraAttr(
			short Polep,
			short ConEp,
			short TxtEp,
			COLORREF cont, COLORREF fil, COLORREF poly, COLORREF txt);
};

//////////////////////////////////////////////////////////////////////////////
// Definition d'une classe de système de coordonnées DOCUMENT windows		//
// (donc en 2D).															//
// L'objet possède un système de coordonnées en 2D avec une matrice de base	//
// et une origine. De plus, l'objet maintient les informations suivantes:	//
//																			//
// - Le type de mapping mode (MM_LOMETRIC, MM_TEXT ...).					//
// - Le facteur de zoom courrant.											//
// - Les extents document (la taille de document ne sera plus sauvée au		//
//   niveau CDocument mais au niveau TDocCoo.								//
// - Eventuellement (a verifier si nécéssaire) les valeurs courrantes du	//
//   scroling hscroll, vscroll.												//
// - Et peut être, à moins que l'on ne la stocke au niveau de la fenêtre	//
//   (CView dérivée), l'objet TMouse qui gère la souris, son curseur et sa	//
//   forme...																//
//////////////////////////////////////////////////////////////////////////////
class TDocCoo : public TSysCoo
{
	public:
		// Construction d'un repaire document avec repaire universel et origine
		// - en 0,0 si mode=MM_TEXT
		// - Au milieu de l'espace document si mode=autre
		TDocCoo( int mode = MM_TEXT);
		~TDocCoo();


		// Le système de coordonnées est contenu dans l'objet TSysCoo
		// Il est à l'échelle courrante et possède l'origine du document.
		// Cependant, l'origine du document est un flottant (double), alors
		// que l'origine du document windows est définie en int (4 octets)
		

		CSize	m_SizeDoc;	// taille courrante du document
		// Il ne faut pas confondre origine du système de coordonnées qui permet
		// de passer des données réelles aux points document, origine qui est la
		// plupart du temps=(0,0) avec l'origine de la vue qui permet que l'origine
		// figure au milieu de la vue-document
		CPoint	m_OrigDoc;	// Origine du document
		double	m_ScalDoc;	// echelle courrante de la vue sur le document
		int		m_ModeDoc;	// Mode du document (MM_TEXT, MM_LOMETRIC...)

		CPoint	m_ScrolPos;	// Positionnement courante du scrolling

		// Creation de la caméra, vue sur les coordonnées réelles.
		// Le système de coordonnées document est contenu dans le
		// TSysCoo dont dérive l'objet courrant
		// La caméra est virtuelle (cela peut être un TCameraO ou une TCameraP
		TCameraG	*CamDoc;

		// Objet contenant les caractéristiques de saisie des différentes
		// formes graphiques: epaisseur par défaut des VERTEX et autres
		// lignes, cercles ..., les couleurs par défaut...
		TGraAttr	*GrAtt;


		CPoint	GetDocOrig();
		CSize	GetDocSize();

		CPoint	SetDocOrig(int x, int y);
		CPoint	SetDocOrig(CPoint NewO);

		CSize	SetDocSize(int x, int y);
		CSize	SetDocSize(CSize NewS);

		CPoint	SetScroll(CPoint sc);
		CPoint	GetScroll();

		double	Scale(double NewS);
		double	GetScalDoc();

		// Transformation d'un vecteur 2D en CPoint pour document:
		// Transformation simple des valeurs floating en entiers au format
		// CPoint MFC
		CPoint GetPoint( TVect& Vec);

		// Transformation directe d'un vecteur 3D en CPoint MFC
		// Le vecteur 3D est mis en système caméra 3D, projetté, puis
		// exprimé en système 2D document. Le résultat est renvoyé sous
		// forme CPoint MFC
		CPoint ToPoint( TVect& Vec);
		CPoint ToPoint( double x, double y);
		// Même chose que CDC::MoveTo mais on passe directement un vecteur 3D en SCU
		CPoint MoveTo(CDC *pDC, TVect& Vec);
		CPoint MoveTo(CDC *pDC, double x, double y, double z=0.0);

		// Même chose que CDC::LineTo mais on passe directement un vecteur 3D en SCU
		BOOL LineTo(CDC *pDC, TVect& Vec);
		BOOL LineTo(CDC *pDC, double x, double y, double z=0.0);

		BOOL CircleText(double px, double py, double tfx, double tfy, CString txt, CDC *pDC);
		BOOL TextInRect(CRect rec , CString txt, CDC *pDC);

		// Renvoyer la caméra courrante du document:
		TCameraP	*GetCamera( ){ return (TCameraP*)CamDoc;};

		// Constructeur de COPIE pour sauvegarde des vues précédentes:
		// On gérera une LISTE d'objets TDocCoo, incluant la vue 2D
		// et la vue 3D qui permettra de remonter de n positions en arrière
		// dans les vues successives sur le document.
		// La valeur maximum du nombre de zoom arrière étant à fixer afin
		// de ne pas remplir indéfiniment la liste
		virtual TDocCoo& operator = ( const TDocCoo& src );
};

//////////////////////////////////////////////////////////////////////////////
// Encapsulation de la gestion de la souris.								//
//////////////////////////////////////////////////////////////////////////////
#define	NONE	0
#define	PUT		1
#define	GET		2
#define	RED		3
class TMouse //: public TObj
{
	public:
		// Constructeurs:
		TMouse( );
		TMouse(COLORREF BkShape,	COLORREF BkText,	COLORREF	FoText);

		// La souris redessine la partie supplémentaire du curseur standard
		// Cela peut être les coordonnées de la souris ou tout autre motif
		short	ReDraw(CDC	*pDC);
		short	ReDraw( );
		short	ReDraw(TDocCoo* pDoc);
		// La souris renvoie le rectangle à invalider
		CRect	GetRgn(CDC	*pDC);

		// decalage du round-rect pour que le pointeur ne soit pas
		// en partie a cheval sur le round rect
		short	depl;
		
		BOOL	Put(CDC	*pDC);
		BOOL	Get(CDC	*pDC, TDocCoo* DocSysCo);

		BOOL	Put2(CWnd	*cwnd);
		BOOL	Get2(CDC *pDC, CWnd	*cwnd);

		CRect	rprec;
		CView*	CurrView;
		
		// Gestion da dernière action effectuée pour synchronisation des
		// évennements de re-dessin de la souris:
		// On ne fait un GET/REDRAW que si l'action précédente était un PUT
		short	prev_state;

		short	BarreOut(CString texte);
		
		// Destructeur
		virtual	~TMouse();

		// Fonctions utilitaires:
		CPoint		SetMouse(CPoint	NewPt);
		CPoint		GetMouse();
		CPoint		GetLastPos();
		void		SetView(CView* curview){CurrView=curview;};
		CView*		GetView(){return CurrView;};

		COLORREF	GetBkS();
		COLORREF	SetBkS(COLORREF Bk);

		COLORREF	GetBkT();
		COLORREF	SetBkT(COLORREF Bk);

		COLORREF	GetFoT();
		COLORREF	SetFoT(COLORREF Fo);

	protected:
		CBitmap		*Bck;
		CDC			memDC;

		CPoint		Spt;		// Point courrant de la souris
		CPoint		Lpt;		// Point précédent de la souris
		COLORREF	BkS;
		COLORREF	BkT;
		COLORREF	FoT;

		void		*curseur;	// Ultérieurement, forme le souris

};


//////////////////////////////////////////////////////////////////////////////
// Classe d'objet graphique GENERIQUE.
// On n'instanciera pas d'objet de cette classe: elle est donc virtuelle
//////////////////////////////////////////////////////////////////////////////
class TObjGraph	: public TContenu
{
	public:

		// Caractéristiques d'un objet:
		// Le centre de gravité et le CUBE 3D l'englobant
		// doivent être mis à jour, à chaque fois qu'une opération de déplacement,
		// de retaille, ou de rotation a lieu. Ou alors, il faut spécifiquement appeler
		// une fonction de calcul, à chaque fois que l'on peut avoir à se servir de telles
		// informations. Choisir la mise à jour en temps réel ou bien la mise à jour
		// ponctuelle et spécifiée dépend du type d'application de de l'impact sur ses
		// performances.

		TVect		*CGrav;		// Centre de gravité (3D)
		TMatrice	*Extnd;		// Exends: limites englobant l'objet (3D)
								// Pour cela il faut définir un CUBE (parallélépipède)
								// englobant l'objet, et il faut 2 point 3D (matrice(2,3)
								// Un pour les coordonnées mini et 1 pour les maxi

		// Liste générale de points commune aux volumes et polygones
		TList	*LstPoints;

		// Constructeurs:
		TObjGraph( );
		// Destructeur:
		virtual ~TObjGraph ( );

		// Méthode virtuelle pure de dessin de l'objet:
//		virtual short	Draw(CDC* pDC, TDocCoo	*Rp) = 0; REPORTEE dans CLASS TContenu

		
		// Méthodes:
		// Ajout d'un ou plusieurs TVect(s) à l'objet graphique:
		// Le TVect 3D est ajouté telquel et le centre de GRAVITE est mis à
		// Jour.
		int	AddPoint(TVect*	v1,...);

		// Ajout d'un ou plusieurs CPoint: une projection inverse est effectuée
		// en fonction du type de Caméra/représentation utilisée, afin que le CPoint
		// 2D soit transformé en un TVect 3D adhoc.
		// Le centre de GRAVITE est mis à jour.
		int AddPoint(TDocCoo*	sys, CPoint	*p1, ...);

		// Retourner VRAI si le point est dans le cube englobant et FAUX sinon
		short	PointInExtnd( TVect &pt);
		// Pareil dans le cas d'un segment
		short	PointInExtnd( TVect &pt1, TVect &pt2);

		// Mise à jour du cube englobant:
		short	CalcCube();

		// Calcul du centre de gravité de l'objet:
		virtual	short	CentreGrav( );
		// Facteur d'échelle par rapport au centre de gravité
		virtual	short	EchObj( double scale);
		// Déplacement relatif de l'objet
		virtual	short	MovObj( const TVect& delta );
		// Changement de l'échelle de l'objet
		virtual	short	SizObj( double scale);
		// Mise à l'échelle par rapport à un point (MoveSizeObj)
		virtual	short	MvSObj( double scale, TVect& pt );

		///////////////////////  ROTATIONS /////////////////
		// Rotation non centrée de l'objet dans le système SCU
		virtual	short	RotSCUObj( short axe, double alpha);
		// Rotation centrée (gravité) de l'objet dans le système SCU
		virtual	short	RotCtrSCUObj( short axe, double alpha);

		// Rotation non centrée de l'objet par rapport
		// au système de vision (coordonnées Caméra) et +
		// précisément le système de coords sys
		virtual	short	RotCAMObj( short axe, TSysCoo*	sys,	double alpha);
		// Rotation centrée de l'objet par rapport
		// au système de vision (coordonnées Caméra) et +
		// précisément le système de coords sys
		virtual	short	RotCtrCAMObj( short axe, TSysCoo*	sys,	double alpha);
};
//////////////////////////////////////////////////////////////////////////////
// Classe d'objet graphique 3D constituant une surface finie (facette).
//////////////////////////////////////////////////////////////////////////////
class TPolyGon : public TObjGraph //, public TContenu
{
	public:

		// Constructeurs:
		TPolyGon( );				// constructeur basique
		TPolyGon(COLORREF coul);	// constructeur avec couleur de base
		TPolyGon(TList	*lspt);		// constructeur avec liste de points préalable
		TPolyGon(TVect	*pt1, ...);	// constructeur avec liste variable

		// Destructeur:
		virtual ~TPolyGon ( );

		// Attributs:
		// Remarque: plutôt que de stocker un objet CBrush*, qui ne possède pas
		// de constructeur de copie permettant de faire NewBrush = new CBrush(OldBrush)
		// On stocke la couleur de la brosse, ainsi que son hatching.
		// ainsi, lorsque l'on fera une copie d'objet de type TPolyGon, on sera à même
		// de dupliquer la brosse.

		COLORREF	PolyColor;
		int			nIndex;
		//CBitmap*	pBitmap;
		CBrush	*Opac;


		// Données:
		// L'objet est constitué d'un ensemble de facettes, chacune
		// définie par un ensemble de points.
		// Chaque facette, peut être associée à une couleur, ou à une texture
		// On peut choisir 2 options pour le stockage des points:
		// Soit on stocke les point sous forme de TMatrice, ce qui permettra
		// de bénéficier des opérateurs matriciels, mais l'inconvénient est la
		// gestion des transformations des polygones qui nécéssitent l'ajout de
		// sommets supplémentaires ou la suppression de sommets.
		// En effet, les listes sont plus faciles à gérer.
		// Donc, si les facettes peuvent être amenées à avoir des osmmets en
		// plus ou en moins il vaut mieux les stocker sous forme de liste.
		// Dans ce cas on appliquera les calculs matriciels sur chacun des points
		// De plus dans certains algorithmes, on pourra être amené à utilser des
		// arbres d'indexation AB trees ou autres pour ordonner les points, ce qui
		// n'est possible que si l'on stocke les éléments dans un TArrO ou une TList
//		TList	*LstPoints;


		virtual TPolyGon&	operator =	(const TPolyGon& Osrc);
		virtual	TContenu&	operator =	(const TContenu& src){return *this;};
		// Virtuelles obligatoire de par l'héritage de TContenu
		virtual TContenu*	MakObj( ) const;
		virtual short	operator > ( TContenu& obj){return 0;};
		virtual short	operator < ( TContenu& obj){return 0;};
		virtual short	operator == ( TContenu& obj){return 0;};
		virtual short	operator != ( TContenu& obj){return 0;};
		// Opérateur indicé uniquement du  côté lvalue:
		// Pour l'instant on a pas d'utilité de cet opérateur
		// donc on se contente de retourner *this car la fonction
		// est virtuelle pure héritée de TContenu donc obligatoire
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)(*this);};
		virtual TObj&		crochet		(const long i ){return *this;};

		// Méthode virtuelle de dessin
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);

};
//////////////////////////////////////////////////////////////////////////////
// Classe d'objet graphique 3D constituant une Polyligne
//////////////////////////////////////////////////////////////////////////////
class TPolyLine : public TObjGraph
{
	public:

		// Constructeurs:
		TPolyLine( );				// constructeur basique
		TPolyLine(COLORREF coul, short epais=1, short closed=0, short contour = 0, COLORREF contourcolor = RGB(0,0,0));
		TPolyLine(TList	*lspt);		// constructeur avec liste de points préalable
		TPolyLine(TVect	*pt1, ...);	// constructeur avec liste variable

		// Destructeur:
		virtual ~TPolyLine ( );

		// Attributs:
		// Remarque: plutôt que de stocker un objet CBrush*, qui ne possède pas
		// de constructeur de copie permettant de faire NewBrush = new CBrush(OldBrush)
		// On stocke la couleur de la brosse, ainsi que son hatching.
		// ainsi, lorsque l'on fera une copie d'objet de type TPolyLine, on sera à même
		// de dupliquer la brosse.

		short		Contour;	// Vrai si la polyligne est "double" et à entourer d'un contour
		COLORREF	ContourColor;
		COLORREF	PolyColor;
		short		IsClosed;
		short		Epaisseur;	// Attention: epaisseur du trait Windows

		double		EpaissLin;	// Epaisseur des polylignes doubles

		// Liste de point à afficher: on conserve la liste d'origne
		// dans LstPoint, alors que LstAffich est la liste qui permet
		// d'afficher la polyligne sous forme de polygône de polyligne
		// à double epaisseur
		TList		*LstAffich;
		// Modifie l'épaisseur double
		short		Epaissir(double demi);


		virtual TPolyLine&	operator =	(const TPolyLine& Osrc);
		virtual	TContenu&	operator =	(const TContenu& src){return *this;};
		// Virtuelles obligatoire de par l'héritage de TContenu
		virtual TContenu*	MakObj( ) const;
		virtual short	operator > ( TContenu& obj){return 0;};
		virtual short	operator < ( TContenu& obj){return 0;};
		virtual short	operator == ( TContenu& obj){return 0;};
		virtual short	operator != ( TContenu& obj){return 0;};
		// Opérateur indicé uniquement du  côté lvalue:
		// Pour l'instant on a pas d'utilité de cet opérateur
		// donc on se contente de retourner *this car la fonction
		// est virtuelle pure héritée de TContenu donc obligatoire
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)(*this);};
		virtual TObj&		crochet		(const long i ){return *this;};

		// Méthode virtuelle de dessin
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);

};
//////////////////////////////////////////////////////////////////////////////
// Classe d'objet graphique 3D constitué de facettes.
//////////////////////////////////////////////////////////////////////////////
class TPolyEdre : public TObjGraph //, public TContenu
{
	public:

		// Constructeurs:
		TPolyEdre( );
		TPolyEdre(TList	*lsfa);
		TPolyEdre(TPolyGon	*py1, ...);
		// Destructeur:
		virtual ~TPolyEdre ( );


		// Données:
		// L'objet est constitué d'un ensemble de facettes, chacune
		// définie par un ensemble de points.
		// Chaque facette, peut être associée à une couleur, ou à une texture
		// Pour l'instant, on définira les ensembles de points par des TList
		TList	*LstFaces;
		// De plus, on stocke une seconde référence à chaque point de chaque face
		// dans une liste globale de points où ceux-ci ne figurent qu'une fois.
		// Ce sont les mêmes points "physiques" juste référencés une seconde fois
		// L'intérêt de la méthode est de ne pas stocker plusieurs fois le même point
		// parcequ'il figure dans plusieurs faces ou encore qu'il est présent une
		// seconde fois pour fermer la face.
		// Ainsi lorsque l'on bouge un volume, il suffit de bouger tous ses points
		// plutôt que de bouger chaque point de chaque face.
		// En outre, le fait de stocker plusieurs fois le même point pose problème lorsque
		// l'on bouge le volume. En effet, en déplaçant, ou tournant les faces, comme on
		// retrouve le même objet à plusieurs endroits, on risque de l'affecter plusieurs
		// fois.
		// Donc, du coup, gràce à la possibilité offerte par le modèle objet que l'on
		// a défini, on est à même sans difficultés de gestion de référencer ces points
		// plusieurs fois.
		// Enfin, le centre de gravité du volume n'étant pas la moyenne des centre de
		// gravité des faces, il suffit alors pour calculer le centre du volume de se
		// servir de la liste de points du volume (d'ailleurs le centre serait faux
		// si l'on dupliquait les points de fermeture des surfaces).
//		TList	*LstPoints;

		// Méthodes:
		int	AddFace(TPolyGon*	newf);

		virtual TPolyEdre&	operator =	(const TPolyEdre& Osrc);
		virtual	TContenu&	operator =	(const TContenu& src){return *this;};
		// Virtuelles obligatoire de par l'héritage de TContenu
		virtual TContenu*	MakObj( ) const;
		virtual short	operator > ( TContenu& obj){return 0;};
		virtual short	operator < ( TContenu& obj){return 0;};
		virtual short	operator == ( TContenu& obj){return 0;};
		virtual short	operator != ( TContenu& obj){return 0;};
		// Opérateur indicé uniquement du  côté lvalue:
		// Pour l'instant on a pas d'utilité de cet opérateur
		// donc on se contente de retourner *this car la fonction
		// est virtuelle pure héritée de TContenu donc obligatoire
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)(*this);};
		virtual TObj&		crochet		(const long i ){return *this;};

		// Méthode virtuelle de dessin
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);
};


//////////////////////////////////////////////////////////////////////////////
// Objet Anneau Elliptique:
// Celui-ci est défini par:
// - Un centre
// - Un rayon interne en x
// - Un rayon interne en y
// - Un rayon externe en x
// - Un rayon externe en y
// - Des attributs (couleur...)
//   Du coup, chacun des 2 ellipses sera définie par 4 points, car les points sont
//   plus faciles à gérer et qu'on a des fonctions de conversion ainsi que
//   d'antiprojection.
// - les points seront les milieu des 4 segments englobant l'ellipse
// - On stockera en plus les deux centres pour plus de facilité
// A: Centre = p1
// A:Ellipse interne:
// - p2 = milieu du segment vertical de droite du rectangle englobant
// - p3 = milieu du segment horizontal du dessus du rectangle englobant
// - p4 = milieu du segment vertical de gauche du rectangle englobant
// - p5 = milieu du segment horizontal du dessous du rectangle englobant
// A:Ellipse externe:
// - p6 = milieu du segment vertical de droite du rectangle englobant
// - p7 = milieu du segment horizontal du dessus du rectangle englobant
// - p8 = milieu du segment vertical de gauche du rectangle englobant
// - p9 = milieu du segment horizontal du dessous du rectangle englobant
//////////////////////////////////////////////////////////////////////////////
class TCircle : public TObjGraph //, public TContenu
{
	public:

		// Constructeurs:
		// 1: Crée un cercle (anneau sans epaisseur) de centre pt1
		TCircle(
			TVect *pt1,
			int eray=10,
			int iray=10,
			short fill=1,
			COLORREF Ccoul=RGB(255,0,0),
			COLORREF Ecoul=RGB(0,0,0),
			int ep = 2);
		// 2: crée un anneau elliptique qq: on evra remplir la liste des points
		TCircle(
			short fill,
			COLORREF Ccoul,
			COLORREF Ecoul, int ep,
			TVect *v1, ...);
		TCircle(
			short fill = 0,
			COLORREF Ccoul = RGB(255,0,0),
			COLORREF Ecoul = RGB(255,0,0), int ep = 2);

		// Destructeur:
		virtual ~TCircle ( );

		COLORREF	CColor;		// Couleur de remplissage
		COLORREF	EColor;		// Couleur des contours
		int			ExtRay;		// Rayon externe
		int			IntRay;		// Rayon inter si anneau
		short		filled;		// vrai si doit être rempli
		int			Epaiss;		// Epaisseur des contours

		// Pas de fonctionnalité implémentée pour les virtuelles pures
		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};

		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};
		// Méthode virtuelle de dessin
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);

};

// FRonction de TEST temporaire appellée depuis NEWBASEDOC.CCP
void TestIV (void);

//////////////////////////////////////////////////////////////////////////////
// Classe definissant le volume/surface de projction d'une CAMERA.			//
// Comportement A DEFINIR.													//
//////////////////////////////////////////////////////////////////////////////
int InterLstPtIndice(
	 TVect&		pt1,
	 TVect&		pt2,
	 TPolyLine&	poly,
	 long	&ipos,
	 TVect	&ptinter );
