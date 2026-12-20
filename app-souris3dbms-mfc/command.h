///////////////////////////////////////////////////////////////////////////////
///			MODULE de DEFINITION des Saisies de COMMANDES					///
///			Le Samedi 18/11/2000.											///
///			Auteur:	SIMON Guillaume.										///
///////////////////////////////////////////////////////////////////////////////



// Definition d'objets permetant la saisie:
// - Les saisies ou commandes sont définies comme une suite de 1..n évènements
// - Chaque évènement peut être composé d'évènements, ce qui signifie qu'une commande
//   peut être la répétition d'une séquence d'évènement (d'où une récursivité)
// - Les évènements élémentaires sont définis comme suit:
//		* clic gauche est enfoncé => positionnage d'un flag
//		* clic droit est enfoncé => positionnage d'un flag
//		* clic gauche est relaché => positionnage d'un flag
//		* clic droit est relaché => positionnage d'un flag
//		* la souris bouge => positionnage d'un flag
//
// - Les commandes peuvent être emboîtées, d'où la notion de niveau de commande

// Une séquence "Dragg to point" serait ainsi initialisée avec les évènements
// élémentaires suivants:
// - Un clic gauche (ou droit)
// - Une succession de mouvement avec le flag de clic gauche VRAI
// - Un relachement de bouton
// Une séquence "Line to point" serait composée de:
// - Un clic
// - Succession de mouvements (clic relaché)
// - Un second clic
// Bien entendu, on peut combiner toutes ces séquences avec des doubles clics ou avec
// tout autre évènement "capturable par le dispositif"

#ifndef CLASSB
	#include "classb.h"
	#define CLASSB
#endif

#define COMMAND



// Exemple: clic gauche puis dragg et relacher
//
// 1er evènement:			2nd evènement
// -------------            -------------
// A	1			 1 LineTo	0  --> devient non enfoncé
// B	0			 0			0
// C	0			 0			0
// D	0			 0			0
// E	0			 0			1  --> Relachement gauche
// F	0			 0			0
// G    0			 1			0  --> plus de mouvements
// H    1			 0			0
// I    0			 0			0
// J    0			 1			0  --> mouvement intermédiaire

// Exemple: clic gauche puis line et re-clic gauche
// Ici on a 3 évènement dont un état intermédiaire
// 1er evènement:			2nd evènement
// -------------            -------------
// A	0			0   LineTo	0  --> a nouveau enfoncé non postionné car clic ponctuel (**)
// B	0			0			0
// C	0			0			0
// D	0			0			0
// E	0			0			0
// F	0			0			0
// G    0			1			0  --> plus de mouvements
// H    1			0			1  --> bouton gauche cliqué (ponctuel)
// I    0			0			0
// J    0			1			0  --> mouvement intermédiaire


// Remarque:
// L'évènement A (clic gauche maintenu) sera détécté lorsque l'on aura les
// conditions suivantes:
// - La position de la souris a changé depuis la dernière mesure
// - Le bouton est enfoncé et il l'était déjà la dernière fois


#define		ALLWAYS		0		// Evnt toujours vérifié
#define		INTERMED	1		// code à supprimer
#define		SMPCLICD	2
#define		SMPCLICG	4
#define		MVTMOUSE	8
#define		RELCLICD	16
#define		RELCLICG	32
#define		DBLCLICD	64
#define		DBLCLICG	128
#define		STACLICD	256
#define		STACLICG	512
#define		CAR			1024	//	retour chariot
#define		ESC			2048	//	escape
#define		UND			4096	//	undo
#define		EXT			8192	//	EXT
#define		SWI			16384	//	SWITCH
#define		MIL			SWI*2	//	MILIEU
#define		CEN			MIL*2	//	CENTRE
#define		TAN			CEN*2	//	TANGEANTE
#define		PER			TAN*2	//	PERPENDICULAIRE




#define		KEYBRELE	1024
#define		KEYBDOWN	2048


int StatusToString(unsigned long status, char *stst);
unsigned long MajWinEvnt(unsigned long laststatut, unsigned long evnt, unsigned short key);

class TCmd;
class TCmdArc;

TCmd* PolyLigneCmd(void);
TCmd* ZoomGenCmd(void);
TCmd* CircleCmd(void);
TCmd* SnapCmd(void);
TCmd* ChooseColorCmd( );
TCmd* ZoomPrevCmd( );
TCmd* ChooseFontCmd( );
TCmd* AddDelTreeKeyCmd( );
TCmd* AddDelABKeyCmd( );

// Pointeur de fonction de type post-traitement de commande
typedef short (*PFCT_POST_TRT)(TCmd *saisie, CDC *pDC, TDocCoo	*Rp);

// Pointeur de fonction de type réaction graphique
typedef short (*PFCT_VISU)(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp);

// Pointeur de fonction de type remontée (empilage/dépilage des données saisies:
typedef short (*PFCT_DATA)(TCmd *saisie, TCmdArc *a, CDC *pDC, TDocCoo	*Rp);

// Pointeur de fonction de type rafraichissement graphiqe en cours de commande:
typedef short (*PFCT_REFRESH)(TCmd *saisie, CDC *pDC, TDocCoo	*Rp);

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
class TCmdNode : public TGraphNode
{
	public:
		CString		libel;
		// Constructeurs:
		TCmdNode(
			CString		lib	=	"Ce qu'affiche la commande dans cet ETAT"
		);
		// Destructeur:
		virtual ~TCmdNode ( );
};
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
class TCmdArc : public TGraphArc
{
	public:
		CString				libel;
		unsigned long		mask;	//	liste de masques déclencheurs
		PFCT_VISU			cbkvue;
		PFCT_DATA			cbkdat;

		// Constructeurs:
		TCmdArc( );
		TCmdArc(
			unsigned long declencheur,
			TCmdNode	*from,
			TCmdNode	*to,
			PFCT_VISU	visu,
			PFCT_DATA	cbkdata,
			CString		lib	=	"Ce qu'affiche la commande lors de cette ACTION"
		);
		// Destructeur:
		virtual ~TCmdArc ( );
};

class CSourisDoc;
//////////////////////////////////////////////////////////////////////////////
// Définition de la  CLASSE des commandes.
// Les commandes peuvent être stockées en containers.
//////////////////////////////////////////////////////////////////////////////
class TCmd : public TContenu
{
	public:
		CString			name;
		TGraphe			*GrCmd;
		TList			*Datas;
		TCmdNode		*status;	// Node d'état courrant (au début racine de l'arbre)
		PFCT_POST_TRT	posttrt;

		CDC				*pDC;
		CView			*pView;
		CWnd			*pCapt;		// fenêtre capturée par la commande
		CSourisDoc		*pDoc;

		PFCT_REFRESH	cbkredraw;

		// Autres variables servant d'infos tampon entre 2 états pour les callbacks
		// graphiques:
		short	last;
		CRect	Bounding;	// Rectangle englobant l'objet (coords logiques)

		short	Switch;		// Pour les commandes poouvant basculer dans un autre
		// mode en cours de saisie sans que l'on veuille créer des états, arcs
		// supplémentaires: exemple: passer de la saisie d'un cercle à une ellipse

		// Constructeurs:
		TCmd(
			TGraphe			*grcmd,
			TCmdNode		*racine,
			//CDC				*dcfrom,
			//CView			*vwfrom,
			//CSourisDoc		*docfrom,
			CString			nom		=	"COMMANDE ANNONYME",
			PFCT_POST_TRT	post	=	NULL,
			PFCT_REFRESH	cbkred	=	NULL
		);
		// Destructeur:
		virtual ~TCmd ( );
		// Méthodes
//		short ExecCmd(unsigned long WEvnt);
		unsigned long CheckStatus(unsigned long condition, unsigned long WEvnt);

		// Màj du bounding rectangle en ajout (=> calcul partiel):
		short	UpdBound(CPoint pt);
		// Recalcul complet du bounding rectangle (après un effacement de point
		// par exemple=>obligé)
		short	CalBound( );
		short	CmdInvalide(TDocCoo *Rp, CDC *pDC, short ep);
		short	ReDrawZomWin(CDC *pDC, short numfen, short isfini, short lastmo);
		short   ActiveCmd(CView *vwfrom);

		// La commande doit savoir se redessiner (redessiner les données
		// en cours de validation) en cas de rafraichissement:
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);

		// Dans cette classe, la méthode Execute prend son sens: en effet,
		// c'est elle qui va à chaque évènement effectuer les tâches nécessaires
		// à la progression de la saisie de la commande.
		// Dans ce contexte, le void* sera un pointeur sur un unsigned long
		// contenant le masque d'évènements WINDOWS NT
		virtual short	Execute(void *params);


		// ------- pour l'instanciabilité -------
		// Pas de fonctionnalité implémentée pour les virtuelles pures
		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};

};


/* $$$ EXTPoint $$$ */

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// ESSAI de dérivation d'une classe avec héritage multiple de CPoint et
// de TContenu. Ceci permetttrait de remplacer la classe TPoint
// Ceci permettrait d'ajouter un pointeur de TXPoint direcement dans une
// Liste chaînée.
// MAIS aussi, d'utiliser des TXPoint à la place des CPoints dans les
// fonctions qui ont besoin de CPoint.
// ALors qu'a l'heure actuelle, on est obligé d'extraire un TPoint* de
// la liste, puis de récupérer le CPoint contenu par le TPoint,
// puis d'utiliser le CPoint dans les fonctions qui en demandent.
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
/*class TXPoint : public CPoint, public TContGen
{
	public:

		// Constructeurs:
		TXPoint( );
		TXPoint(CPoint pt);
		// Destructeur:
		virtual	~TPoint( ){delete((CPoint *)data); data = NULL;};
};*/

