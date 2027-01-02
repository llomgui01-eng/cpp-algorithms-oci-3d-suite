#pragma once
///////////////////////////////////////////////////////////////////////////////
///		MODULE de DEFINITION des CLASSES GENERIQUES APPLICATIVES			///
//		--------------------------------------------------------			///
///			CLASSB.H.														///
///																			///
///		Création début 1998.												///
///																			///
///		Dernièere MàJ: Le Samedi 20/10/201.									///
///																			///
///		Auteur:	SIMON Guillaume.											///
///		Développement purement privatif et domestique et exclusivement		///
///		réalisé sur mon temps libre, AVEC mes outils et machine personnelle	///
///		et à mon domicile.													///
///																			///
///																			///
///////////////////////////////////////////////////////////////////////////////
#define CLASSB

//////////////////////////////////////////////////////////////////////////////
// Identifiants non utilisés pour l'instant, MAIS pouvant servir + tard lors//
// de la mise en place d'une méthode virtuelle IsA(Object)					//
//////////////////////////////////////////////////////////////////////////////
typedef enum{
	aucun,
	entier,
	entlon,
	flott,
	doubl,
	objet,
	sommet,
	arc,
	liste,
	vecf,
	matf,
	mati,
	veco
} Tidobj;


#define	OK		0	// Code retour généraique OK
#define	KO		1	// Code retour généraique KO
#define	ADD_ATT	2	// Pour les arbres d'indexation retour lorsque la clé
					// existe déjà et que l'on ajoute des attributs
					// (lignes de table) sous la clé
#define	NEXT	1
#define	STOP	2



class	TContenu;
//////////////////////////////////////////////////////////////////////////////
// CLASSE virtuelle pure des objets les plus génériques.					//
// Tout objet dérive de cette classe.										//
//////////////////////////////////////////////////////////////////////////////
class TObj
{
	public:
		// Constructeur par défaut:
							TObj( );
		// Constructeur de copie (définition du prototype):
							TObj( const TObj& objectSrc ){;};
		// Destructeur (virtuel):
		virtual				~TObj();
		// Opérateur d'accès par tableau:
		virtual	TContenu&	operator []	(const long i ) const = 0;
		// Opérateur d'accès par tableau (fonction servant à l'opérateur):
		virtual TObj&		crochet		(const long i ) = 0;
		// Méthode de base pour le comptage ensembliste:
		virtual	long		Cardinal	( ) const {return 1;};
		// Opérateur d'affectation:
		TObj&				operator =( const TObj& src ){return *this;};
};
class	TContenu;
class	TRecip;
//////////////////////////////////////////////////////////////////////////////
// CLASSE virtuelle pure des objets pouvant représenter tous types de		//
// contenants, que ce soit cellulles, containers (ordonnés ou non, liste ou	//
// tableaux, arbres et autres ensembles), ...								//
//////////////////////////////////////////////////////////////////////////////
class TContenant : virtual public TObj
{
	public:
		// Données membres:
		TContenu*	fils;

		// Constructeur par défaut:
		TContenant( );
		// Destructeur (virtuel):
		virtual				~TContenant( );
		// Affectation d'un fils aux contenant:
		virtual	void		SetFils (TContenu *contenu);
		// Récupération du pointeur de "fils" du contenant
/* ùùù */	TContenu*	GetFils( );			// Anciennement "inline"
		// Transmission des "fils" d'un contenant vers un autre
		virtual	void		TransMet( TContenu *c) = 0;
		// virtual pure car on pourra faire de meme pour savoir si contenu
		// dans une liste:
		// Ainsi toute classe dérivée de TContenant devra renseigner cette fonction
		virtual	TContenu*	EstPereDe( TContenu *f ) = 0;
};
class	TCtn;
class	TDocCoo;
class	TContenu;
class	TFichier;
//////////////////////////////////////////////////////////////////////////////
// CLASSE virtuelle pure des objets destinés à être contenus dans tous types//
// de containers et autres objets permettant le MULTI-REFERENCEMENT d'objets//
// physiques.																//
//																			//
// Mais ne permettant pas la serialisation.									//
//////////////////////////////////////////////////////////////////////////////
class TContenu : virtual public TObj
{
	public:
		// Données membres:
		TContenant*	pere;
		
		// Constructeur par défaut:
		TContenu( );
		// Destructeur:
		virtual		~TContenu( );
		// Opérateur d'affectation (générique descendant):
		virtual	TContenu&	operator =	(const TContenu& src);
		// Copie d'1 source contenue qq (utile pour l'Opérateur d'affectation)
		virtual TContenu&	GetCopy		(const TContenu& src);
		// Fabrication  d'un objet identique à l'objet courant
		virtual TContenu*	MakObj		( ) const = 0;
		// Méthode virtuelle pure de dessin de l'objet:
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp) = 0;
		// Méthode virtuelle pure d'exécution de l'objet:
		// Remarque: cette méthode ne sera pas souvant dérivée car
		// seuls certains types d'objets contenus ont une signification
		// pour la méthode "Execute". C'est le cas par exemple des objets
		// de classe "TCmd" (commandes).
		// Cela pourra également être le cas d'objets futurs du genre
		// "Threads"...
		virtual short	Execute(void	*params){return 0;};
		// Nouveau: multi-reférencement:
		// Le contenant doit être ajouté à la liste des pères de 'this'
		virtual void		AddPere		(TContenant	*p);
		// Ou l'on peut simplement affecter le contenant comme père de 'this'
		inline void			SetPere		(TContenant	*p);	// inline "reporté"
		inline	TContenant*	GetPere		( );				// inline "reporté"

//		TContenu*	GetFils( ); /* ùùù */

		// Le contenant OldPere doit être enlevé de la liste des pères:
		virtual	long		PlusFilsDe	(TRecip *OldPere);
		// Renvoie le nombre de pères (reférences à l'objet) restants:
		inline	long		NbPere		(void);
		// Teste si "this" est "Orphelin" ou non
		inline	BOOL		Orphelin	(void);				// inline "reporté"
		// Le contenant 'searchP' est-il "père" de 'this' ?
		virtual	TContenant* HasPere		(TContenant*	searchP);
		// 'this' a-t-il pour "père":'searchP' ?
		virtual	TContenu*	NaQunPere	(TContenant*	searchP);
		// 'this' n'a-t-il qu'un "père" ?
		virtual	TContenant* NaQunPere	(void);
		// 'this' est-il "fils" de:'SearchObj' ?
		virtual	TRecip*		EstFilsDe	(TCtn*	SearchObj);

		// Operateurs de comparaison permettant aux contenus d'être
		// comparés, donc triés ou bien mis en index...
		virtual	short	operator >	(TContenu& obj) = 0;
		virtual short	operator >	(double dbl) { return 0;};
		virtual short	operator >	(long lng) { return 0;};
		virtual	short	operator <	(TContenu& obj) = 0;
		virtual short	operator <	(double dbl) { return 0;};
		virtual short	operator <	(long lng) { return 0;};
		virtual	short	operator ==	(TContenu& obj) = 0;
		virtual	short	operator !=	(TContenu& obj) = 0;
		virtual	short	operator ==	(char   *str);
		virtual	short	operator ==	(long    lng);
		virtual	short	operator ==	(double  dbl);
		virtual	short	operator !=	(char   *str);
		virtual	short	operator !=	(long    lng);
		virtual	short	operator !=	(double  dbl);

		// Méthode temporaires de test alternative à la serialisation
		virtual short		Write(TFichier *f);
		static	TContenu*	Read (TFichier *f);
		virtual	CString		GetClassName();
		static	CString		ReadClassName(TFichier *f);
};
//////////////////////////////////////////////////////////////////////////////
// Classe Contenu pouvant être serializée.									//
// Contrairement à TContGen, qui elle ne dérive pas de CObject. Cela vient	//
// du fait que sinon on ne peut stocker aucun objet MFC dérivé de CObjet	//
// dans un container "maison" (TList ou autre), si la classe dérive déjà	//
// de CObject. Par exemple les classes de CDialog dérivées ne pouvaient pas	//
// être mises en liste. En effet, pour cela il aurait fallu que la classe	//
// CDialog dérive en virtuel de CObject, pour notre classe à nous dérivié	//
// aussi en virtuel de CObject puisse fonctionner en heritage multiple.		//
// Sinon on a 2 COBject dans la classe finale MFC dérivée, d'où				//
// impossibilité de la mettre en TList.										//
//																			//
// En conclusion, la classe suivante permettra à tous nos objets de dériver	//
// de CObject et d'être sérialisés tandis que TContGen, permettra aux objets//
// MFC dérivant déjà de CObject, d'hériter de nos capacitées à être mises	//
// en containers.															//
//////////////////////////////////////////////////////////////////////////////
class TContSerial : public TContenu
{
	public:
		// Constructeur par défaut ne faisant rien (construit simplement
		// un objet TContenu avec les fonctionalités de serialisation):
		TContSerial(){return;};

		// Opérateur d'affectation pour transmettre cette fonctionalité
		// aux classes descendantes:
		virtual	TContSerial&	operator =	(const TContSerial& src);
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE de CONTENU générique SIMPLIFIE: c'est exactement un contenu qui	//
// possède un pointeur void sur une donnée.									//
// Cette classe sert aux objets de classe indéterminée que l'on veut mettre	//
// dans des containers, mais pour lesquels on ne veut pas à avoir à définir	//
// toutes les méthodes virtuelles pures (qui sont donc définies mais ne font//
// rien).																	//
//////////////////////////////////////////////////////////////////////////////
class TContGen : public TContenu
{
	public:
		// Données membres:
		void*	data;
		// Constructeur par défaut:
		TContGen( ){data = NULL;};
		// Constructeur renseignant 'data'
		TContGen(void* donnee){data = donnee;};
		// Destructeur (virtuel):
		virtual		~TContGen( ){if (data) free(data);};

		// Implémentation "vide" pour les virtuelles pures:
		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE générique virtuelle pure représentant une cellule de container.	//
// C'est donc à la fois un contenu serialisable, et un contenant.			//
//////////////////////////////////////////////////////////////////////////////
class TRecip :  public TContenant, public TContSerial
{
	public:
		// Données membres:
		TRecip*	dual;		// nouveau: pointeur sur la cellule duale (liste des pères) pour accès direct

		// TContenu*	GetFils( );/* ùùù */

		// Constructeur par défaut:
		TRecip( );
		// Desctructeur (virtuel):
		virtual				~TRecip	( );
		// Maillon ou Case suivante:
		virtual	TRecip*		GetNext	( )	=	0;
		// Maillon ou Case précédente:
		virtual	TRecip*		GetPrev	( )	=	0;
		// Fabrication d'un objet identique (pas besoin de définition):
		virtual TContenu*	MakObj	( ) const { return NULL;};
		// Dessin (pas besoin de dessin pour l'instant):
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return 1;};

		// Gestion du multi-reférencement:
		// Signaler à 'this' que 'OldFils' n'est plus son fils si
		// toutefois il l'était au paravent:
		virtual	long		PlusPereDe	(TContenu *OldFils);
		// Prévenir 'this' que son fils est maintenant 'NewFils':
		virtual	void		SetFils		( TContenu *NewFils);
		// Prévenir 'this' (en temps que contenu) qu'il n'a plus pour
		// père 'OldPere' et qu'il n'est donc plus fils de 'OldPere':
		virtual	long		PlusFilsDe	(TCtn *OldPere);
		// Transmet la liste des références au nouveau contenu
		virtual	void		TransMet( TContenu *c);
		// Interroge la liste des "pères" de 'f' pour voir si 'this'
		// est dedans:
		virtual	TContenu*	EstPereDe( TContenu *f );
		// On est obligé de definir l'operateur bien qu'il ne veuille rien dire
		// pour les TRecip:
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		// Opérateur d'affectation:
		virtual TContenu& operator = ( const TContenu& src );
};
//////////////////////////////////////////////////////////////////////////////
// MAILLON double-chaînage pour listes doubles (avant/arrière), avec "index"//
// par dichotomie.															//
//////////////////////////////////////////////////////////////////////////////
class TAtom : public TRecip
{
	public:
		// Données membres:
		TAtom*	os;
		TAtom*	op;

		// Constructeur par défaut:
		TAtom( );
		// Constructeur avec pointeur:
		TAtom(TContenu*	ptobj);
		// Destructeur (virtuel):
		virtual				~TAtom	( );
		// Maillon suivant:
		virtual	TRecip*		GetNext	( );
		// Maillon précedent:
		virtual	TRecip*		GetPrev	( );
		// Accès par tableau
		virtual TContenu&	operator [] (const long i) const;
		// Accès par tableau (fonction)
		virtual TObj&		crochet	( const long i );

		// Opérateur de post/pré décrémentation
		TAtom* TAtom:: operator -- ();
		// Opérateur de post/pré incrémentation
		TAtom* TAtom:: operator ++ ();

		// Dettachement de 'this'
		virtual	void		Detach	( );
		// Dettachement de 'this' avec renvoi du pointeur:
		virtual	TAtom*		GetDetach ( );
		// Dessin: ne fait rien:
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return 1;};
};
//////////////////////////////////////////////////////////////////////////////
// MAILLON mono-chaînage pour listes simples.								//
//////////////////////////////////////////////////////////////////////////////
class TMaillon : public TRecip		// Version Mono-chaînée des LISTES
{
	public:
		// Si le membre statique boucle vaut VRAI, la liste simplement chaînée
		// pointe en fin sur le premier maillon
		static	short	boucle;

		TMaillon*	os;
		TMaillon( );
		TMaillon(TContenu*	ptobj);
		virtual				~TMaillon	( );
		virtual	TRecip*		GetNext	( );
		virtual	TRecip*		GetPrev	( );
		virtual TContenu&	operator [] (const long i) const;
		virtual TObj&		crochet	( const long i );
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE représentant une case d'un TABLEAU à accès séquentiel indexé du	//
// type ARRAY[] destiné à être un élément des TARRO (type de TCTN)			//
//////////////////////////////////////////////////////////////////////////////
class TCase : public TRecip
{
	public:
		TCase( );
		TCase(TContenu*	ptobj);
		virtual				~TCase	( );
		virtual	TRecip*		GetNext	( );
		virtual	TRecip*		GetPrev	( );
		virtual TContenu&	operator [] (const long i) const;
		virtual TObj&		crochet	( const long i );
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE GENERIQUE virtuelle pure de CONTAINERS dont dérivent les diverses	//
// LISTES, TABLEAUX, FILES, PILES ...										//
//////////////////////////////////////////////////////////////////////////////
class	TCtn:	  public TContenant, public TContSerial//, public CObject
{
	 public:
		long	nobj;
		TCtn( );

		// Virtuelles génériques héritées: et définies à ce niveau
		virtual	void		TransMet( TContenu *c);
		virtual long		Cardinal( ) const {return nobj;};
	    virtual TContenu&	operator []( const long i ) const;
		virtual TObj&		crochet	(const long i );
		virtual TContenu&	operator = (const TContenu& src);
		virtual TContenu&	GetCopy	(const TContenu& src);		

		virtual short		Draw(CDC* pDC, TDocCoo	*Rp);
		virtual short		Execute(void	*params);

		// Génériques non virtuelles:
		long				IncSize	(void){return ++nobj;};
		long				DecSize	(void){if (nobj) nobj--; return nobj;};
		void				SetSize	(const long	nb){nobj = nb;};
		TContenant*			AddObj	(TContenu * obj );
		TContenant*			SetAt	(long pos, TContenu *obj);
		long				InsObj	(long pos, TContenu* obj );
		TContenant*			GetCelWhere(TContenu	*SearchObj);
		TContenu*			GetObjWhere(TContenu	*SearchObj);

		long		MovInto (TCtn& src, long pos_src, long nmov, long pos_dst);
		long		MovFrom (TCtn& dst, long pos_src, long nmov, long pos_dst);
		long		CpyInto (TCtn& src, long pos_src, long nmov, long pos_dst);
		long		CpyFrom (TCtn& dst, long pos_src, long nmov, long pos_dst);
		long		Extrac	(long pos, long nb, long pos_dst, TCtn& src);
		long		Duplic	(long pos, long nb, long pos_dst, TCtn& src);

		// Fonctions virtuelles pures dont le code doit être obligatoirement
		// redéfini pour que les fonctions communes fonctionnent correctement
		virtual TContenant*	GetAt	(long pos)						=	0;
		virtual TContenant*	GotAt	(long pos)						=	0;
		virtual	TContenu*	GotObj	(long pos )						=	0;
		virtual	long		Append	(const long nb)					=	0;
		virtual TContenant*	Append	( )								=	0;
		virtual	TContenant*	Insert	(long pos)						=	0;
		virtual	void		Libere	( )								=	0;
		virtual long		Insert	(long pos, long nb ) = 0;
		virtual	long		Delete	(long pos, long nb)  = 0;

		// Nouveau (16/06/2002) @@@@ la fonction Append(liste de de TContenu)
		// Devient virtuelle. Mais "non pure", càd définie au niveeau TCtn et
		// Appelant la fonction virtuelle correspondante dans la classe dérivée
//		virtual	short		Append(TContenu *o1, ...);

		virtual	TContenu*	EstPereDe( TContenu *f );


		// On est obligé de definir l'operateur bien qu'il ne veuille rien dire
		// pour les TRecip
		virtual	short	operator >	(TContenu& obj);
		virtual	short	operator <	(TContenu& obj);
		virtual	short	operator ==	(TContenu& obj);
		virtual	short	operator !=	(TContenu& obj);
};
///////////////////////////////////////////////////////////////////////////////
// LISTE SIMPLE CHAINEE
///////////////////////////////////////////////////////////////////////////////
class TLstS: public TCtn
{
	public:
		TMaillon*	objn;
		TMaillon*	objc;
		long		cobj;

		TLstS( );
		TLstS(const long n);
		virtual ~TLstS( );

		TMaillon*	Append	(TMaillon * nm );
		
		// Virtuelles obligatoires (dérivées des VPures):
		virtual TContenu*	MakObj	( )  const;
		virtual TContenant*	GetAt	(long pos );
		virtual TContenant*	GotAt	(long pos );
		virtual	TContenu*	GotObj	(long pos );
		virtual	long		Append	(const long nb );
		virtual TContenant*	Append	( );
		virtual	TContenant*	Insert	(long pos);
		virtual	void		Libere	( );
		virtual long		Insert	(long pos, long nb );
		virtual	long		Delete	(long pos, long nb);
};
///////////////////////////////////////////////////////////////////////////////
// CLASSE DE LISTE CHAINEE DOUBLE AVEC fonctionnallités multiples.
///////////////////////////////////////////////////////////////////////////////
class TList: public TCtn
{
	public:
		TAtom*	objn;
		TAtom*	objc;
		long	cobj;
		TList( );
		TList(const long n);
		virtual ~TList( );

		virtual TList&	operator = (const TList& src);// ???

		// Fonctions d'accès utiles si on met les membres en privé:
		TAtom*				GetLast	( ){return objn;};
		TAtom*				GetCour	( ){return objc;};
		void				SetLast	(TAtom* newlast ){objn = newlast;};
		void				SetCour	(TAtom* newcour ){objc = newcour;};
		void				SetICur	(long	newcur ) {cobj = newcur;};
		long				GetICur	(void){return cobj;};
		long				DecICur	(void){if (cobj) cobj--;return cobj;};
		long				InCICur	(void){return ++cobj;};
		TAtom*				Append	(TAtom * ato );

		// Nouvelle méthode permettant d'ajouter en fin de liste plusieurs objets
		// en une seule instruction (et dans l'ordre des paramêtres)
		short				Append	(TContenu *o1, ...);
		virtual short		Append	(TAtom *a1, TAtom *a2, ...);	/* ++  rajouté virtual 29/03/2002 */

		void				InsAft	(TAtom *atom, TAtom* newa);
		void				InsBef	(TAtom *atom, TAtom* newa);

		// Virtuelles obligatoires (dérivées des VPures):
		virtual TContenu*	MakObj	( ) const;
		virtual TContenant*	GetAt	(long pos );
		virtual TContenant*	GotAt	(long pos );
		virtual	TContenu*	GotObj	(long pos );
		virtual	long		Append	(const long nb );
		virtual TContenant*	Append	( );
		virtual	TContenant*	Insert	(long pos);
		virtual	void		Libere	( );
		virtual long		Insert	(long pos, long nb );
		virtual	long		Delete	(long pos, long nb);
		virtual void		Insert	(long pos, TAtom *obj ); // même ds TArrO?

		// Fonctions intéressantes notamment pour la gestion des arbres A-B
		// FUSION de listes et SPLITTAGE de listes
		TList*	SplitFrom(long pos, long nb);
		TAtom*	FusList(TList *LstFrom);
		// Retourner la liste
		short	Reverse();


		virtual	short	Write(TFichier *f);
		static	TContenu*	Read (TFichier *f);
		virtual	CString GetClassName();

};
///////////////////////////////////////////////////////////////////////////////
// CLASSE de TABLEAU GENERIQUE d'OBJETS avec gestion DYNAMIQUE du nombre
// d'éléménts.
///////////////////////////////////////////////////////////////////////////////
class TArrO: public TCtn
{
	public:
		TArrO( );
		TArrO( const long n);
		virtual ~TArrO( );

		// Virtuelles obligatoires:
		virtual TContenu*	MakObj	( ) const;
		virtual	TContenu*	GotObj	(long pos );
		virtual	long		Append	(const long nb );
		virtual TContenant*	Append	( );

		TArrO& operator = ( const TArrO& src );	// ???
		TArrO& operator = ( const TList& src );	// ???

		TCase		*Append (TCase * NewCel );	//Anciennement virtuelle
		short		Append(TContenu *o1, ...);

		virtual	void		Libere	( );
		virtual TContenant*	GetAt	(long pos );
		virtual TContenant*	GotAt	(long pos );
		virtual	TContenant*	Insert	(long pos);
		virtual	long		Insert	(long pos, long nb );
		virtual	long		Delete	(long pos, long nb);	
		//virtual	short		Insert	(long	pos,	TContenant	*sous_ctn);
};      
///////////////////////////////////////////////////////////////////////////////
// Classe générique pour les objets applicatifs.
// Les objets applicatifs possèdent:
// - Un nom, passé dans le constructeur, ou bien généré par défaut.
// - Un Id incrémental unique.
//
// Un dictionnaire, sous forme d'arbre AVL sera créé et maintenu par
// l'application pour accéder rapidement à n'importe quel objet applicatif,
// par son nom, ou bien son Id.
// Lorsque l'application possèdera plusieurs centaines ou miliers d'objets
// ce dictionnaire sera fort utile pour accéder rapidement aux objets.
///////////////////////////////////////////////////////////////////////////////
class TGBTree;
class TObjApp : public TContSerial //, public CObject
{
	public:
		long		IdObj;		// Id long unique
		CString		NmObj;		// Nom d'objet Applicatif
		static long nxt;		// Id suivant
		static long	nb;			// Nombre d'objets applicatifs
		TContenu	*pObj;		// Pointeur de l'objets Applicatif

		TObjApp( );
		TObjApp(CString name, TContenu *po, TGBTree *DicoN, TGBTree *DicoI);
		virtual ~TObjApp ( );
		long				GetIdobj ( );
		CString				GetNmobj ( );
		static	void		Incr_Obj ( );
		static	void		Decr_Obj ( );

		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
};
///////////////////////////////////////////////////////////////////////////////
class TReel;
class TLong: public TContSerial //, public CObject
// !!!!! ATTENTION, si on fait dériver de CObject en +, une simple instruction
// TLong l = TLong(3); ne marche plus !!!! , /*(*)*/ public CObject /*(*)*/
{
	public:
		long	data;
		TLong( );
		TLong(TLong& l);
		TLong(long entl);
		virtual ~TLong ( );
		virtual TContenu*	MakObj	( ) const;
		virtual TContenu&	operator [](const long i ) const;
		virtual TObj&		crochet	(const long i );
		virtual long		Cardinal	( ) const {return 1;};

		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
		//virtual short	Execute(void	*params){return 0;};

		TLong&		operator =	(const TReel& src);
		TLong&		operator =	(const TLong& src);
		// Copie avec changement de classe pour les objets pointés
		TContenu&	operator =	(const TContenu& src);

		virtual	short	operator >	(TContenu& obj);
		virtual	short	operator <	(TContenu& obj);
		virtual	short	operator ==	(TContenu& obj);
		virtual	short	operator !=	(TContenu& obj);

		virtual short operator > ( double dbl);
		virtual short operator > ( long lng);
		virtual short operator < ( double dbl);
		virtual short operator < ( long lng);
		virtual short operator == ( double dbl);
		virtual short operator == ( long lng);
		virtual short operator != ( double dbl);
		virtual short operator != ( long lng);
		virtual short operator > ( TReel& obj);
		virtual short operator < ( TReel& obj);
		virtual short operator > ( TLong& obj);
		virtual short operator < ( TLong& obj);
};
///////////////////////////////////////////////////////////////////////////////
class TReel: public TContenu //, public CObject
{
	public:
		double	data;
		TReel( );
		TReel(TReel& r);
		TReel(double reel);

		virtual ~TReel ( );
		virtual TContenu*	MakObj	( ) const;
		virtual TContenu&	operator []	(const long i ) const;
		virtual TObj&		crochet		(const long i );
		virtual long		Cardinal	( ) const {return 1;};

		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
		//virtual short	Execute(void	*params){return 0;};
		TReel&		operator =	(const TReel& src);
		TReel&		operator =	(const TLong& src);
		TReel&		operator =	(double dsrc);
		TContenu&	operator =	(const TContenu& src);

		operator double ();

		// Pour pouvoir comparer de maniere homogène et générique des scalaires
		// (ou + généralement des contenus) comment faire ???
		// dans la fonction de comparaison en entrée, on est obligé de caster
		// le TContenu générique obj en type LOCAL (this) afin de pouvoie comparer sa
		// donnéee data
		virtual	short	operator >	(TContenu& obj);
		virtual	short	operator <	(TContenu& obj);
		virtual	short	operator ==	(TContenu& obj);
		virtual	short	operator !=	(TContenu& obj);

		TReel	operator *	(const TReel& Rdroit);
		TReel	operator +	(const TReel& Rdroit);
		TReel	operator -	(const TReel& Rdroit);
		TReel&	operator *=	(double scal);


		virtual short operator > ( double dbl);
		virtual short operator > ( long lng);
		virtual short operator < ( double dbl);
		virtual short operator < ( long lng);
		virtual short operator == ( double dbl);
		virtual short operator == ( long lng);

		virtual short operator != ( double dbl);
		virtual short operator != ( long lng);

		virtual short operator > ( TLong& obj);
		virtual short operator < ( TLong& obj);
		virtual short operator > ( TReel& obj);
		virtual short operator < ( TReel& obj);

		virtual	short	Write(TFichier *f);
		static	TContenu*	Read (TFichier *f);
		virtual	CString GetClassName();
};
///////////////////////////////////////////////////////////////////////////////
// CLASSE permettant de mettre les CString dans mes containers
///////////////////////////////////////////////////////////////////////////////
class TString : public TContSerial
{
	public:
		CString	data;
		
		TString( );
		TString (CString st);
		virtual	~TString( );

		virtual TContenu*	MakObj		( ) const;
		virtual	short	operator >	(TContenu& obj);
		virtual	short	operator <	(TContenu& obj);
		virtual	short	operator ==	(TContenu& obj);
		virtual	short	operator ==	(char *str);
		virtual short	operator != (char *str);

		virtual	short	operator !=	(TContenu& obj);
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
//		TCHAR operator [] (const	long	i ) const;
		virtual TObj&		crochet		(const long i ) {return *this;};
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
		//virtual short	Execute(void	*params){return 0;};
};
///////////////////////////////////////////////////////////////////////////////
//// IMPLEMENTATION d'un PILE par un container générique
//// Rem: Depile fera un fils->PlusFilsDe(this) puis renverra l'objet dépilé
//// décroché de la pile
///////////////////////////////////////////////////////////////////////////////
class	TPile: virtual public TLstS
{
	public:

	TPile( );		// Corps vide juste pour la logique du mode step by step
	TContenant*		Empile			(TContenu*	obj);
	//long			Empile			(TRecip*	cel);
	TContenu*		Depile			( );
};
///////////////////////////////////////////////////////////////////////////////
/// FILE FIFO (la liste doit etre bouclee)
//  On fait toujour sortir le 1er objet et on insere toujours
//  apres objn
///////////////////////////////////////////////////////////////////////////////
class	TFile: virtual public TLstS
{
	public:

	TFile( );		// Corps vide juste pour la logique du mode step by step
	TContenant*		Enfile			(TContenu*	obj);
	//long			Empile			(TRecip*	cel);
	TContenu*		Defile			( );
};
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Definition des classes d'ARBRES:
// -------------------------------
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//
// Remarque préliminaire:
// On aurait très bien pu dériver les classes arborescentes de la classe des
// containers TCtn. Mais tout compte fait, cela ne présente pas beaucoup
// d'intérêt.
// En effet, on peut très bien dériver les arborescences des classes
// TContenu+TContenant comme pour les TCtn, ce qui nous assure de pouvoir les
// utiliser dans tous les containers, que ce soit des listes chaînées ou
// encore des tableaux.
// Par contre pouvoir utiliser des arbres comme containers génériques,
// comme pour les tableaux et les liste ne présente pas beaucoup d'intérêt
// dans l'immédiat (peut être plus tard) car cela nécéssiterait de définir les
// méthodes d'insertion, d'append...de manière basique pour les arbres simples
// (arbres binaires génériques), puis de surcharger à nouveau ces méthodes pour
// les arbres binaires plus qualifiés (arbres binaires de recherche, tas...)
// qui ne se comportent pas pareil pour ces méthodes.
// La virtualité impliquerait alors des performances moindres (quoique ce ne
// serait pas forcément flagrant).
// De plus, où a-t-on besoin de remplacer de manière virtuelle, un tableau ou
// une liste par un arbre binaire ?
// Au début je pensait que l'on pourrait être amené à remplacer les listes
// chaînées de reférences aux listes de pères par un arbre d'indexation.
// Mais en fait cela est devenu inutile gràce à l'introduction de la "dualité"
// dans le modèle de relations pères/fils.
//
// DONC en conclusion, il est inutile pour l'instant de pouvoir remplacer
// tout tableau ou toute liste par un arbre.
// Là où deumeure un possble intérêt est pour les files et piles.
// En effet, si on veut créer un file ou une pile de priorité, gràce à un arbre
// indexé, muni d'un operator [] surchargé renvoyant le sommet dans l'ordre
// d'indexation, on pourrait quasiement avoir la même définition pour une file
// "normale" et un file de "priorité" d'autant plus que MAINTENANT (depuis
// octobre 2001) où j'ai défini la gestion des ARBRES AVL, qui sont des tas
// (arbres binaires de recherhce pafaits tournois) EN PLUS des ABRES A-B, qui
// tous 2 permettent l'implémentation d'indexations, de dictionnaires, de tris...
// ON RETROUVE un certain nombre de caractéristiques communes à tous les
// containers et AUSSI aux différents types d'arbres:
//
// - L'accès à l'élément de rang n° i opértator[] peut être effectué aussi bien
//   dans le cas des ARBRES binaire AVL que dans le cas des ARBRES A-B.
// - La fonction APPEND pour ces 2 types d'abres correspond à l'insertion d'une
//   clé
// - Les fonction Delete(position, nombre) aussi peuvent être retrouvées par
//   rapport aux TCTN.
// - La concaténation de deux ARBRES lorsque ce sont des MONOTONIES peut avoir
//   un sens ainsi que la scission...
//
//
// MAIS pour l'instant on développe une nouvelle hierarchie de classes, basée
// sur une CLASSE virtuelle pure TTree, englobant tous types d'abres
// implémentés.
// CEPENDANT: A MEDITER, l'intégration à la famille de classes CONTAINERS
// serait à terme une bonne chose !!!!!
//
//
// REMARQUE à propos des CONTAINERS dans la relation pères-fils:
// Si on avait fait un TArrO dont les cellules peuvent s'auto-détruire
// (Delete(pos, nobj)), on aurait dû gérer un indice dans chaque cellule et
// la fonction aurait étée moins preformante car que l'on efface 1 ou 1000
// cellules, à l'heure actuelle, on ne procède qu'à un décalage et
// désallocation mémoire. Par contre, on y gagnerait en généricité, car on
// ne serait alors pas obligé de faire une fonction Delete(pos, nobj) par
// container dérivé.
// Cela permettrait de plus, même si cela ne présente pas un intérêt crucial,
// de gérer les listes de pères avec un TArrO, ce qui n'est pas possible à
// l'heure actuelle, car il faut un container à AUTO-REDUCTION.

//////////////////////////////////////////////////////////////////////////////
// Classe représetnant une ligne de donnée Fichier ou bien SGBD, MAIS au	//
// format "natif" de la librairie, c'est à dire sous forme de void**.		//
// Dans ce cas, et contrairement à la classe de base TContGen, le			//
// destructeur doit effectuer une boucle sur chaque pointeur void* du		//
// tableau void**, afin de faire les "free(data[i])" nécessaires AVANT de	//
// procéder au "free(data)" habituel.										//
//////////////////////////////////////////////////////////////////////////////
class TLineVoid : public TContSerial
{
	public:
		void	*data;

		short	nch;	// nombre de champs du tableau void**
		// Constructeur (assume aussi la construction par défaut)
		TLineVoid(short n = 0, void* donnee = NULL);
		// Destructeur
		virtual ~TLineVoid();

		// ------- pour l'instanciabilité -------
		// Pas de fonctionnalité implémentée pour les virtuelles pures
		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};

};
//////////////////////////////////////////////////////////////////////////////
// Classe représetnant une ligne de donnée Fichier ou bien SGBD, MAIS cette	//
// fois-ci dans un format tel que chaque colonne soit un objet de classe	//
// TContenu dérivé, permettant d'utiliser pleinement les fonctionalités de	//
// la librairie de classes CLASSB.											//
// Plus précisément, cela signifie que l'on pourra utiliser tous les		//
// opérateur virtuels de comparaison, de calcul, ...						//
//																			//
// Une ligne ORACLE, ou bien FICHIER, sera alors stockée comme un TArrO de	//
// colonnes, qui elles seront de classe TContenu dérivé à savoir:			//
// - un TLong,																//
// - un TReel																//
// - Un TString.															//
// Dans ce cas le chargement d'une table mémoire se fera exactement de la	//
// même façon qu'avec les lignes au format TLineVoid, sauf que les lignes	//
// elles même ne seront pas formattées pareil.								//
//																			//
// La classe dérive de TArrO uniquement pour distinguer le nom, car elle	//
// est vraiement identique à TArrO.											//
//////////////////////////////////////////////////////////////////////////////
class TLineObj : public TArrO
{
	public:
		// Constructeur
		TLineObj(long n = 0) : TArrO(n){return;};
		// Destructeur
		virtual ~TLineObj(){return;};
};

//////////////////////////////////////////////////////////////////////////////
//																			//
// GESTION des ARBRES dits arbres(a,b) (A-B BALANCE) et incluant les B-TREE.//
//																			//
//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// Classe générique virtuelle pure représentant les noeuds					//
// que ce soit dans des arbres ou des graphes								//
//////////////////////////////////////////////////////////////////////////////
class TNode : public TAtom
{
	public:
		TNode();
		TNode(TContenu *key);
		virtual ~TNode();
		virtual short IsLeaf( ){return 0;};
};

//////////////////////////////////////////////////////////////////////////////
// Noeud Racine du TQUadNode (sans la symétrie pères fils)					//
// Pour les arbres AVL par exemple. ICI, chaque noeud est une VRAIE clé (pas//
// de balises.																//
//////////////////////////////////////////////////////////////////////////////
class TBinNode : public TNode
{
	public:
		TBinNode*		NdG;
		TBinNode*		NdD;
		
		//TContenu	*GetFils( );

		TBinNode( );
		TBinNode(TContenu*	ptobj);
		virtual		~TBinNode	( );
		virtual short IsLeaf( ){return (!(NdG || NdD));};
};

//////////////////////////////////////////////////////////////////////////////
// Classe générique de Noeuds pour lesquels il y a 2 fils					//
// Ce sont les noeuds qui servent aux arbres binaires, ou encore			//
// aux feuilles et balises des arbres AB									//
// ATTENTION !!																//
// La méthode delete de cette classe ne fonctionne que pour les TABTree car	//
// elle suppose des liens réciproques: NdG->NdD == this et NdD->NdG == this	//
// entre père et fils G/D, ce qui n'est pas adapté aux simples arbres		//
// binaires genre AVL ou on a simplement NdD (fils G), NdG (fils D) et		//
// p (père).																//
// Ceci est dû au fait que dans les arbres AB, ce sont les 2 classes		//
// différentes (Balises et NoeudsAB) qui interagissent (symétrie père/fils)	//
//////////////////////////////////////////////////////////////////////////////
class TQuadNode : public TBinNode
{
	public:

		TQuadNode( );
		TQuadNode(TContenu*	ptobj);
		virtual		~TQuadNode	( );
		virtual short IsLeaf( ){return 0;};

};
class TABNode;
class TBalise;
//////////////////////////////////////////////////////////////////////////////
// CLASSE ABNODE pour les arbres A-B (nodes  à 4 pointeurs).				//
// Permet un tri par TAS, car l'arbre maintenu est AVL						//
//////////////////////////////////////////////////////////////////////////////
class TABNode : public TQuadNode
{
	public:
		// Uniquement pour représentation graphique:
		long	X;	// limite gauche du roundrect du node
		long	Y;	// limite droite du roundrect du node
		// Seuls les noeuds possèdent un lien vers le noeud père
		// (en + d'un lien vers la balise gauche et droite)
		TABNode *p;

		// Un noeud est de forme identique a une balise:
		// La difference est que le noeud a pour fils une liste de balises
		TABNode(TBalise*	bal);
		TABNode(TList*	lsbal);
		TABNode( );
		virtual short IsLeaf( ){return 0;};
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE BALISE pour arbres balisés et notamment ARBRES A-B.				//
//////////////////////////////////////////////////////////////////////////////
class TBalise : public TQuadNode
{
public:
		// Pas de membres
		// Un noeud est de forme identique a une balise:
		// La balise a pour fils un TContenu* qui est une valeur clé
		TBalise(TContenu *obj);
		TBalise(TContenu *obj, TQuadNode	*fg, TQuadNode	*fd);
		virtual short IsLeaf( ){return 0;};
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE de FEUILLES pour arbres A-B (à 4 pointeurs).						//
// Permet un tri par TAS, car l'arbre maintenu est AVL						//
//////////////////////////////////////////////////////////////////////////////
class TLeaf : public TQuadNode
{
	public:
		// Pas de membres
		// Un noeud est de forme identique a une balise:
		// Une feuille est un ATome ayant pour fils une valeur clé
		TLeaf(TContenu *key);
		virtual short IsLeaf( ){return 1;};
		virtual ~TLeaf();
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE GENERIQUE et VIRTUELLE pour les ARBRES Binaires.					//
// Cela recourvre les arbres AVL ainsi que les arbres AB.					//
//////////////////////////////////////////////////////////////////////////////
class TKeyObj;
class TGenTree : public TCtn // @@@@@ TContenu
{
	public:
		// Construction d'un Arbre "à vide":
		TGenTree();
		
		// Construction d'un Arbre à l'aide d'une liste
		// (revient à trier la liste ou le tableau):
		TGenTree(TCtn *ToTri);

		// Destructeur:
		virtual ~TGenTree();
		
		// Fonction virtuelle pure d'insertion de clé:
		virtual short InsKey(TKeyObj *obj);
		// Fonction virtuelle pure d'insertion de clé:
		// Exactement pareil que la précédente MAIS
		// permet d'appeler une fonction de même nom
		// que pour les autres containers, ce qui evite
		// de modifier le code source
		short Append(TKeyObj *o1, ...);
		
		// Fonction virtuelle pure d'effacement d'une clé:
		virtual short DelKey(TContenu *obj);
		
		// Fonction virtuelle pure de remplacement d'une clé:
		virtual short RepKey(TContenu *oldk, TContenu *newk);

		// Fonction retournant la clé en position n°i:
		virtual TKeyObj *KeyPos(const long i) const = 0;
		
		// Fonction retournant la valeur de clé en position n°i:
		virtual TContenu *ValPos(const long i) const = 0;
		
		// Opérateur renvoyant une référence au TKeyObj n° i:
		// virtual	TContenu& operator [] (const long i ) const = 0;
		
		// Fonction retournant le nombre d'éléments de l'arbre
		// (nombre de clé distinctes et non nombre d'éléments):
		//virtual long Cardinal( ) const = 0;
		
		// Fonction retournant la clé ayant de valeur val:
		virtual TKeyObj *GetWhere(TContenu *val) = 0;

		// Concaténation de 2 arbres (à implémenter + tard):
		virtual short Concat(TGenTree *src) {return OK;};

		// Pour compatibilité avec les CONTAINERS: @@@@@
		virtual TContenant*	GetAt	(long pos );
		virtual TContenant*	GotAt	(long pos );
		virtual	TContenu*	GotObj	(long pos );
		virtual TContenant*	Append	( ) {return NULL;};
		virtual	long		Append	(const long nb){return NULL;};
		virtual long		Insert	(long pos, long nb ){return 0;};
		virtual	TContenant*	Insert	(long pos){return NULL;};
		virtual	void		Libere	( ){return;};
		virtual	long		Delete	(long pos, long nb ){return 0;};
		virtual	TContenu*	MakObj  ( ){return NULL;};
};

//////////////////////////////////////////////////////////////////////////////
// CLASSE GENERIQUE pour les ARBRES A-B.									//
// Permet un tri, index, dictionnaire très efficace.						//
// L'avantage sur les arbres binaire en TAS AVL, est que toutes les feuilles//
// sont sur un même niveau.													//
// De plus, il sont très performants, MAIS sont plus coûteux en mémoire, à	//
// cause de leurs listes de BALISES avec un système à 4 pointeurs			//
//////////////////////////////////////////////////////////////////////////////
class TABTree : public TGenTree //TContenu
// et ainsi un TABTree pour devenir un Contenu d'un autre container
{
	// Un AB Tree est une liste de listes de TABNodes
	// pour les niveau du dessus
	// ou une liste de TKey pour le dernier niveau
	public:
		short a;
		short b;
		TList *Levels;

		// Taille d'une case pour représentation graphique:
		short	tf;
		// Position en X du coin H/Gauche rectangle englobant graph du TABTree
		short	deltaX;
		// Position en Y du coin H/Gauche rectangle englobant graph du TABTree
		short	deltaY;

	void SetPosition(short x, short y){deltaX = x; deltaY = y;};

	virtual ~TABTree( );
	TABTree(short sa, short sb);
	// Insertion de la clé représentée par obj
	// les objs doivent être munis d'un opérateur de comparaison
	// Renvoie l'atome Key ou a été placée la clé
	// MAINTENANT, comme les clé sont des TKeyObj, toutes les balises et feuilles
	// ayant la même valeur de clé représentent le même objet physique !!
	// Il y a simplement de multiples références à la même TKeyObj.
	// De plus, sous chaque valeur de clé, la classe TKeyObj permet d'avoir une liste
	// de liste de champs, ce qui équivaut à une liste de lignes de table ORACLE
	// par exemple. On a donc la gestion d'indexs non-uniques !
	short InsKey(TKeyObj *obj);
	
	// Effacement d'une clé (si elle existe)
	// Renvoie vrai si la clé a été supprimée (trouvée)
	short DelKey(TContenu *obj);

	short RepKey(TContenu *OldKey, TContenu *NewKey);

	// Renvoie le contenant de la clé obj si trouvée
	TLeaf* GetKey(TContenu *obj);

	// Renvoie la feuille la + proche pour insertion de clé
	// En même temps que le noeud père.
	// La feuille permet de remonter aux balises par NdD et NdG
	// et le fait de remonter le noeaud père évite que toutes les feuilles
	// n'aient un pointeur noeud Pere
	TLeaf* SearchKey(TContenu *obj, TABNode** np);

	void	SplitNode(TABNode	*NdP);
	void	GivFus(TABNode	*NdP,	TABNode	*Orp);
	void	GivNode(TABNode	*NdG, TABNode	*NdD, short FlFrom, TABNode	*Orp);
	void	FusNode(TABNode	*NdG, TABNode	*NdD, TABNode	*Orp);


	virtual short	Draw(CDC* pDC, TDocCoo	*Rp);
	//virtual short	Execute(void	*params){return 0;};


	void DrawCadre( CDC* pDC, double ABTy, long nleaves, TDocCoo	*Rp );
	void DrawBea(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo	*Rp );
	void DrawGauche(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo	*Rp );
	void DrawDroite(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo	*Rp );
	void DrawPoly(TBalise	*bea, double posX, double posY, CDC* pDC, TDocCoo *Rp);
  	void DrawNode(TABNode	*abn, double posY, CDC* pDC, TDocCoo *Rp);

	long	GetPosX(TBalise	*bea);

	// Virtuelles obligatoire de par l'héritage de TContenu
	virtual TContenu*	MakObj( ) const;
	virtual short	operator > ( TContenu& obj);
	virtual short	operator < ( TContenu& obj);
	virtual short	operator == ( TContenu& obj);
	virtual short	operator != ( TContenu& obj);
	// Renvoie la ieme clé dans l'ordre
	// grace à Levels[nobj][i]
	virtual	TContenu&	operator []	(const long i ) const;
	virtual	TObj& crochet( const long i);

	// Fonction virtuelles héritées de TGenTree:
	virtual TKeyObj *KeyPos(const long i) const;
	// Fonction retournant la valeur de clé en position n°i:
	virtual TContenu *ValPos(const long i) const;
	virtual long Cardinal( ) const;
	// Fonction retournant la clé ayant la valeur val:
	virtual TKeyObj *GetWhere(TContenu *val);


	// Pour compatibilité avec les CONTAINERS: @@@@@
	virtual TContenant*	GetAt	(long pos );
	virtual TContenant*	GotAt	(long pos );
	virtual	TContenu*	GotObj	(long pos );
};



//////////////////////////////////////////////////////////////////////////////
// ARBRES BINAIRES de recherche
// ----------------------------
//////////////////////////////////////////////////////////////////////////////
// CLASSE GENERIQUE pour les SOUS-ARBRES AVL.								//
// Permet un tri par TAS, car l'arbre maintenu est AVL						//
// L'avantage des arbres binaires AVL est qu'ils sont plus légers à			//
// maintenir que les arbres a-b.											//
// Par contre, toutes les feuilles ne sont pas sur le même niveau les unes	//
// que les autres, ce qui fait que le maintient d'un CONTAINER à accès []	//
// sur les éléments ordonnés, ne peut se faire qu'après le tris et parcours	//
// du tas, afin de ré-ordonner les maillons/objets de la liste initiale.	//
//////////////////////////////////////////////////////////////////////////////
//
/// REMARQUE: nous avons procédé à une modification dans la gestion de la
//  classe TBTree par rapport à l'ancienne version (sauvée dans classb.h.sav).
//  Maintenant, un TBTree est un TQuadNode dérivé, qui possède 4 pointeurs, donc
//  un frère gauche et un frère droit en plus d'un fils gauche et d'un fils droit.
//  Cet ajout a été mis en place pour permettre d'obtnir une liste linéaire ordonnée
//  et que l'on peut parcourir sans être obligé d'utiliser le parcour en profondeur
//  récursif (qui malgré tout continuera à fonctionner).
// CEPENDANT, chaque NODE prendra un peu plus de place en mémoire.
// AUSSI, on pourrait très bien envisager d'avoir 2 version des arbres AVL: une
// version avec juste (fils gauche, fils droite et père) et un autre avec:
// (fils gauche, fils droite, frère gauche, frère droite et père).
class TKeyObj;
class TBTree : public TBinNode
{
	public:
		TBTree*		p;		// Sur-Arbre AVL (père)
		//TBTree*	NdG;	// Sous_Arbre AVL (gauche) hérité de TQuadNode
		//TBTree*	NdD;	// Sous_Arbre AVL (droit)  hérité de TQuadNode

		// Clé sous forme de contenus génériques comparables, donc, du coup,
		// Homogène ou hétérogène du momment que l'opérator virtual de
		// comparaison >, >=, <, <= et == sont définis.
		// Cela permettra notamment de stocker des dictionnaires ou indexs
		// d'objets différents (exemple: Camion >= Voiture...) en fait toute
		// relation d'ordre.
		//
		// TContenu*	cle;
		// CEPENDANT cette clé est contenue dans la classe mère dont dérive TQuadNode
		// à savoir TAtom, TNode...
		//
		// Niveau du sous-arbre AVL: zéro est le niveau des feuilles.
		// La racine est au niveau maximum. Les sous-arbres Gauche et Droite
		// d'un node quelconque diffèrent d'au + de 1 en profondeur (attention,
		// cela ne signifie pas qu'il n'y a qu'au + 1 niveau de différence entre
		// toute feuille (il faut entendre niveau des Sous-arbres G et D d'un
		// node qq ce qui est différent). Cela explique pourquoi avec un arbre
		// de (2 puissance(n+1)) - 1 qui devrait avoir au minimum n niveaux, on
		// peut très bien avoir une racine avec n+2 ou n+3 niveaux. Tout ce dont
		// on est sûr, c'est que le nombre de niveaux sera très proche de n, et
		// que l'arbre sera bien BALANCE (AVL)
		short		LsA;

		TBTree *Fg(){return (TBTree *)NdG;};
		TBTree *Fd(){return (TBTree *)NdD;};

		// Constructeur:
		TBTree(TContenu *key = NULL);
		// Destructeur:
		virtual	~TBTree( );


		short SetLevel( );

		// Insertion de la clé contenue par obj
		short	InsKey(TBTree *newcle, TKeyObj *TkO, TBTree **racine);

		// Suppression de la clé contenue par obj
		short	DelKeyOld(TContenu *DelKey, TBTree **racine);
		short	DelKey(TContenu *DelKey, TBTree **racine);
		short	DelMovLeaf(TBTree *clecur, TBTree *DelLeaf, TBTree **racine);

		short	RepKey(TContenu *OldKey, TContenu *NewKey, TBTree **racine);

		short	SimpleRotateRight(TBTree *x, TBTree *u, TBTree **racine);
		short	DoubleRotateRight(TBTree *x, TBTree *u, TBTree *v, TBTree **racine);
		short	SimpleRotateLeft(TBTree *x, TBTree *u, TBTree **racine);
		short	DoubleRotateLeft(TBTree *x, TBTree *u, TBTree *v, TBTree **racine);

		short	RotateRightAndLeft(TBTree *x, TBTree *u, TBTree *v, TBTree **racine);
		short	RotateLeftAndRight(TBTree *x, TBTree *u, TBTree *v, TBTree **racine);

		// Parcour en profondeur de l'abre pour vérifier le tri
		short	DeepWalk( );

		// Parcour en profondeur récursif:
		// Remarque: on peut ici mettre un fonction récursive car celle-ci est
		// très simple et le degré de récursivité ne dépasse pas le chiffre
		// maximum du LsA de la racine. De plus aucun parmamètre n'est empilé,
		// donc on a pas de problème de PILE !!
		long	RecurDeepWalk();
		short	CheckTree();


		TContenu	*GetFils();

		TBTree	*SearchKey(TContenu *ValKey, TBTree **racine);
		//virtual short	Draw(CDC* pDC, TDocCoo	*Rp){return 1;};
};
//////////////////////////////////////////////////////////////////////////////
// ARBRE AVL, mais avec les diverses infos complémentaires qu'un sous-arbre
// ne possède pas:
// - Informations graphiques:
//   position de départ, taille des cercles/texte, couleurs ...
// - Nombre Global d'élements NODES (ou sous-arbres).
// - Liste globale de ces nodes
// - Node Racine
//////////////////////////////////////////////////////////////////////////////
class TGBTree : public TGenTree // TContenu //TContGen
{
	public:
		TGBTree();
		// Destructeur:
		virtual	~TGBTree();

		TBTree	*racine;

		// Remarque: le container suivant maintient en temps
		// réel à l'insertion/suppression de clé l'ordre "naturel" des clés
		// CEPENDANT, le choix d'un tableau ou bien d'un liste chaînée
		// dépend du type d'usage que l'on fait de l'arbre.
		// Si l'on fait juste un tri, il suffit d'une liste chaînée et l'on restitue
		// les clé dans l'ordre.
		// Si il s'agit de faire de multiples opérations d'accès direct ou la position
		// de la clé par rapport aux autre est importante (par exemple trouver la clé n° i)
		// Alors, un tableau est + efficace car il est à accès direct.
		// Cependant, il est + long à maintenir lors de l'insertion ou de la suppression
		// à cause des décalages d'éléments nécessaires aux tableaux
		TList	*LsNode;

		// Taille d'une case pour représentation graphique:
		short	tf;
		// Position en X du coin H/Gauche rectangle englobant graph du TABTree
		short	deltaX;
		// Position en Y du coin H/Gauche rectangle englobant graph du TABTree
		short	deltaY;
		
		// Nombre maximum de feuilles sur le dernier niveau
		int	nbmaxleaf;
		// Taille maximum de la base = nbmaxleaf*tf
		int	szmaxleaf;

		CPen	*CrCi;	// Crayon des cercles
		CPen	*CrTr;	// Crayon des traits
		CBrush	*BrCi;	// Brosse des ronds
		
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);
		long			DrawAVL(CDC* pDC, TDocCoo	*Rp, TBTree *t, int px, int py, int niv);
		
		void TBTreeRandom(short nblevel);
		short InsKey(TKeyObj *TkO);
		short InsKey(TContenu *ValKey, TList *Atts);
		short DelKey(TContenu *ValKey);
		short RepKey(TContenu *oldk, TContenu *newk);



		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		virtual TObj&		crochet		(const long i ) {return *this;};

		// Fonction virtuelles héritées de TGenTree:
		virtual TKeyObj *KeyPos(const long i) const;
		// Fonction retournant la valeur de clé en position n°i:
		virtual TContenu *ValPos(const long i) const;
		virtual	TContenu& operator [] (const long i ) const;
		virtual long Cardinal( ) const;
		// Fonction retournant la clé ayant la valeur val:
		virtual TKeyObj *GetWhere(TContenu *val);

		// Pour compatibilité avec les CONTAINERS: @@@@@
		virtual TContenant*	GetAt	(long pos );
		virtual TContenant*	GotAt	(long pos );
		virtual	TContenu*	GotObj	(long pos );
};



//////////////////////////////////////////////////////////////////////////////
// REFLEXION à MENER sur UNE CLASSE générique d'OBJETS dédiés à stocker
// des CLES d'indexation dans les ARBRES de RECHERCHE.
//
// Remarque: Une clé est un contenu comme les autres.
// Comme les autres contenus il peut être référencé par plusieurs objets
// On définira une classe TKeyObj qui tiendra à la fois du contenu et du
// Contenant comme pour les CONTAINERS.
//
// En effet on envisage la possibilité que les contenus puissent à la fois
// être référencés par des cellules et par d'autres contenus.
// Il peut etre en effet bien qu'un contenu puisse etre partagé par
// plusieurs autres contenus (ayant un pointeur identique). Cela evite de dupliquer
// plusieur fois les données et donne acces à un meme objet au sein de differents
// autres objets.
// Pour cela il faut que la classe de contenu spécial ait la meme structure q'un
// TRecip et ait un membre DUAL.
//
// Ainsi dans le TABTree, les BALISES ou les FEUILLES feront réference à un simple
// contenu qui est une clé. Dans le cas d'objets de grosse taille, ou de clés
// complexes et volumineuses, le fait qu'ils figurent à la fois comme BALISE et
// comme objets des feuilles terminales (et évetuellement en plus référencés
// ailleurs) ne sera pas pénalisant en terme de stockage mémoire et permettra
// en outre des modifications d'attributs d'objets "HORS CLE" qui pourront être
// répercutés partout en même temps !
//
// A MEDITER SERIEUSEMENT !!!!
//
// clé->pere donnera accès à tous les objets ayant la meme clé
// Mais comme une clé peut n'etre referencé que par une balise mais n'avoir aucun
// objet reel autre qui correspond à celle ci, il ne faut pas que la clé soit
// systematiquement effacée lorsqu'elle n'a plus aucun objet qui la reference
// Donc on pourrait mettre la balise dans la liste des objets peres de la clé
// Mais alors le problème est de savoir comment retrouver avec une clé, la liste
// des objets reels ayant pour clé celle ci. (car sinon la balise va figurer avec
// les vrais objets).
// La seule solution, est que la balise ne figure pas comme pere de la clé, mais lors
// de l'éffacement d'une clé, lorsque une balise prend la valeur d'une clé disparue
// il faut copier physiquement la clé de l'objet dont la clé est enlevée de l'arbre.
//////////////////////////////////////////////////////////////////////////////
class TKeyObj : public TContSerial //TContGen//TAtom
{
	// Le fils pointe sur la clé commune à plusieurs TKeyObj
	// le dual sur la cellule coorespondant à clé->pere qui est la
	// liste des references de la clé
	public:
		TContenu	*ValKey;
		TKeyObj(TContenu *Valkey, TContenu *atts = NULL);
		virtual ~TKeyObj();
		void AddAttr(TContenu *Attrib);
		TList	*LstData;		// Liste d'attributs de la clé peut être hétérogène

		TContenu*	GetFils();

		virtual	short	operator >	(TContenu& obj);
		virtual	short	operator <	(TContenu& obj);
		virtual	short	operator ==	(TContenu& obj);


		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short		operator !=	(TContenu& obj){return 0;};
		virtual	TContenu&	operator []	(const long i ) const;
		virtual TObj&		crochet		(const long i );
		TContenu*			GetAttrib(const long i, const long j ) const;
		virtual short		Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};

};
//////////////////////////////////////////////////////////////////////////////
// Classe particulière de TContenus permettant de gérer un clé d'INDEX		//
// Qui soit COMPOSITE.														//
// Pour cela il faut gérer un tableau de p TContenus dérivés (colonnes de	//
// l'index composite), mais aussi un tableau d'indicateurs pemettant de		//
// savoir si l'objet participe de façon ascendante ou descendante au tri.	//
// Il faut ensuite définir les opérateurs de comparaison:					//
// <, >, <=, >=, ==, !=														//
// Ces opérateurs se comporteront de la façon suivante:						//
// - Une instance de la classe TCompositeKey 'comp1' sera supérieure à		//
//   l'instance 'comp2' de la même classe SSI.								//
// Pour i=0; i < p; i++ comp1.Colonne[i] > comp2.Colonne[i].				//
// Enfin, si une colonne participe de façon descendante à l'indexation		//
// (DESC pour descending), dans ce cas, on inversera le sens de la			//
// comparaison pour cette colonne.											//
//////////////////////////////////////////////////////////////////////////////
#define ASC		1
#define	DESC	0

class TCompositeKey : public TContSerial
{
	public:
		TCtn	*lscol;		// Liste, ou plutôt TArrO d'instance TContenus
		short	*Desc;

		TCompositeKey();
		TCompositeKey(long nobj, TContenu *c1, short s1, ...);
		TCompositeKey(TCtn *lscols, short *sens);

		virtual ~TCompositeKey();

		virtual	short	operator >	(TContenu& obj);
		virtual	short	operator <	(TContenu& obj);
		virtual	short	operator ==	(TContenu& obj);
		virtual	short	operator !=	(TContenu& obj);

		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
		virtual	long	Cardinal() const {return lscol->Cardinal();};

};
//////////////////////////////////////////////////////////////////////////////
// CLASSE TERROR															//
// Gestion des Erreurs.														//
// Pour l'instant on gère les erreurs de manière très simple, c'est à dire	//
// que l'on ne gère qu'une seule erreur, celle qui a provoqué la faute mais	//
// on ne garde pas de liste des erreurs et warnings précédents. Par la suite//
// on gérera peut être les erreurs de manière plus fine.					//
//////////////////////////////////////////////////////////////////////////////

// Defines pour les TError->Level
#define	IGOOD	0	//	Traitement OK
#define	WARIN	1	//	Au moins 1 warning
#define	IERRO	2	//	Erreur de type définie par les autres champs

// Erreur Vision périphérique
#define	IOOK	0	// Pas d'erreur
#define	TIOS	1	// Erreur Entrées Sorties (Fichiers...à détailler)
#define	TMEM	2	// Erreur de Mémoire
#define	TAPP	3	// Erreur Logicielle
#define	TXXX	11	// Erreur Entrées Sorties de types variés	

// Erreur Vision Type de module impliqué
#define	CSOK	0	// Pas d'erreur
#define	CSYS	1	// Erreur Système
#define	CAPP	2	// Erreur Applicative
#define	CLIB	3	// Erreur Librairie Applicative


// Defines pour les catégories d'erreurs TError->Categ
#define	ECMAT	0	// Erreurs matricielles de calcul
#define	ECMEM	1	// Erreurs d'allocation mémoire
#define	ECAPP	2	// Erreurs applicatives
#define	ECSYS	3	// Erreurs système


// Defines pour les codes erreur TError->Cod
// Voir dans chaque classe les defines spécifiques

//////////////////////////////////////////////////////////////////////////////
class TError //:public TContenu
{
	public:

		// Données membres:
		CString	Msg;		// Message d'erreur
		short	Cod;		// Code Erreur
		short	Level;		// Niveau (Erreur ou Warnig)
		//	IGOOD	0
		//	WARIN	1
		//  IERRO	2


		short	Categ;		// Catégorie d'erreur ou ORIGINE orientation Module
		// qui pourrait être quelque chose comme:
		// CSYS		:	Erreur Système
		// CAPP		:	Erreur Applicative
		// CLIB		:	Erreur Librairie Applicative

		short	TypeE;		// Type d'erreur ORIGINE orientation Périphériques
		// TIOS	:	Entrées Sorties
		// T???	:	Entrées Sorties de types variés
		// TMEM	:	Erreur de Mémoire
		// TAPP	:	Erreur Logicielle


		// Constructeurs:
		TError( );
		TError(short	CodErr,	CString	MsgErr, short Cat, short Lev = IERRO, short Typ=TAPP);
		// Destructeur:
		virtual	~TError( );

		// Fonctions membres:
		void Flush( );

};
//////////////////////////////////////////////////////////////////////////////
// CLASSE MATRICE															//
//////////////////////////////////////////////////////////////////////////////
# define	MATOK		0
# define	ISNOTCARR	1
# define	NOTSAMDIM	2
# define	ISNOTINVE	3
# define	ISNOTSYME	4
# define	ISNOTDIAG	5
# define	ISNOTIDEN	6
# define	ISNOTEQUA	7
# define	NOTCOMDIM	8
# define	ERRMEMORY	9		// Erreur d'allocation de création de matrice
# define	MATERR		128		// Erreurs diverses

// Axes
#define AXX	0
#define	AXY	1
#define	AXZ	2

# define	EPSILOMAT	0.0000000001

class TVect;
//////////////////////////////////////////////////////////////////////////////
class TMatrice : public TContSerial
{
	public:
		// Gestion des ERREURS:
		static	TError		*MatErr;
		// Gestion des calculs temporaires:
		static	TMatrice	*MatTmp;

		double	**data;
		long	nl,	nc;

		// Stockage persistant des informations relatives au calcul
		// d'inversion dejà effectué
		TMatrice	*MatInv;	// Reférence à l'inverse dejà calculé
		double		Deter;		// Déterminant de la matrice si carrée

		// Stockage persistant des informations relatives au calcul de
		// diagonalisation dejà effectué
		double		Trace;		// Trace de la matrice si carrée
		TMatrice	*ValPro;	// Valeurs propres dejà calculées
		TMatrice	*MatDia;	// Reférence à la diagonale dejà calculée
		TMatrice	*VecPro;	// Reférence à la matrice des vecteur propres
								// laquelle aura éventuellement un lien sur
								// son inverse dans le cas des matrices
								// diagonalisables non symétriques (cas que
								// l'on ne traitera pas pour l'instant.
		// Constructeurs:
		TMatrice( );							// Matrice Non Initialiséee (NULLE)
		TMatrice(long	nl,	long	nc);		// Matrice quelquonque
		TMatrice(long	n);						// Matrice Identité
		TMatrice(long	nl,	long	nc, double ValDef);
		TMatrice(long	n, double ValDef);
		TMatrice(const TMatrice& Source);	// Matrice init par copie
		TMatrice(short keep, TVect *v1, ...);

		// Contstruit une matrice de rotation autour de l'axe n° axe
		short MakRota(short	axe, double angle);
		// Destructeur:
		virtual ~TMatrice ( );


		// Méthodes:
		// Méthodes informatives:
		long	Cardinal( ) const { return nl*nc;};
		short	IsCarre( ){ return nl == nc;};
		short	IsSamDi( const TMatrice&	other);
		short	IsSymet( );
		short	IsDiago( );
		short	IsIdent( );
		short	IsEqual(TMatrice& Other);
		short	Identite( double dia);

		double CalTrace();

		// Calcul de la norme de chacun des vecteurs et retour d'un vecteur de NORMES
		// A FAIRE + TARD !!!!
		// Faire aussi des calculs de variances, vecteurs centrés ...

		// Méthodes de calculs;
		short	Inverse(TMatrice&	Mat, int toto);		// Inverse Dst ds this
		short	Inverse(TMatrice&	Dst);				// inverse this ds Dst
		short	Inverse();

		short		Multiply(const TMatrice& m2, TMatrice& res);
		TMatrice*	Multiply(TMatrice&	Mby, short *status);
		
		short		MultScal(double scal);	// Multiplication par un scalaire
		short		AddScal(double scal);	// Multiplication par un scalaire

		
		short Addition( const TMatrice& m2, TMatrice& res );
		short Soustrac( const TMatrice& m2, TMatrice& res );
		TMatrice* Addition( TMatrice& m2, short *status);
		// Méthodes de Copies:
		void CopyMat( const TMatrice& MSrc);
		void AllCopy( const TMatrice& Src);
		void ValCopy( const TMatrice& Src);
		void Resize( const TMatrice& MSrc);
		void Libere( );
		// Opérateurs:

/*		TMatrice&	operator *	(TMatrice& Mdroit);
		TMatrice&	operator +	(TMatrice& Mdroit);*/

		TMatrice	operator *	(const TMatrice& Mdroit);
		TMatrice	operator +	(const TMatrice& Mdroit);
		TMatrice	operator -	(const TMatrice& Mdroit);
		TMatrice&	operator *=	(double scal);
		TMatrice	operator * ( double scal);
		TMatrice&	operator /=	(double scal);

		TMatrice&	operator *=	(TReel& scal);

		TMatrice&	operator +=	(double scal);
		TMatrice&	operator +=	(TReel& scal);
		TMatrice&	operator +=	(const TMatrice& Mat);
		TMatrice&	operator -=	(const TMatrice& Mat);

		// Operateur unaire de signe de la matrice:
		TMatrice	operator -	( );

		// opérateur de distance: (m1-m2)*transposée(m1-m2)
		// c'est un vecteur de n distances.
		// Appliqué à 2 vecteur cela donne une matrice (1,1)
		// soit une distance unique.
		TMatrice operator ^ (TMatrice &m2);

		virtual TMatrice&	operator =	(const TMatrice &Msrc);
		virtual	TContenu&	operator =	(const TContenu& src);
		//TVect&  operator = (const TVect VSrc);
		// Virtuelles obligatoire de par l'héritage de TContenu
		virtual TContenu*	MakObj( ) const;
		virtual short	operator > ( TContenu& obj);
		virtual short	operator < ( TContenu& obj);
		virtual short	operator == ( TContenu& obj);
		virtual short	operator != ( TContenu& obj);

		// Opérateur indicé uniquement du  côté lvalue:
		virtual	TContenu&	operator []	(const long i ) const;

		// Opérateur indicé à mettre en rvalue
		TVect	operator []	(const long i );

		virtual TObj&		crochet		(const long i );

		// Operateur de Cast d'une TMatrice en TVect
//		operator TVect ();


		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
		//virtual short	Execute(void	*params){return 0;};


		// Transposition de Matrice:
		TMatrice	Transpose( );
		// Opérateur de transposition:
		TMatrice	operator !	( );
		// Génération de la matrice carrée de Steiner
TMatrice OpePlus (const TMatrice& Mdroit);
short AdditionX( const TMatrice& m2, TMatrice& res );


};
//////////////////////////////////////////////////////////////////////////////
// CLASSE TVECT:															//
//																			//
// Cette classe ne définit rien de nouveau mais sert simplement à définir	//
// Le cas particulier des matrices (1, n) c'est à dire des vecteurs lignes	//
//////////////////////////////////////////////////////////////////////////////
class TVect : public TMatrice
{
	public:
		// Constructeurs:
		TVect(const TMatrice& Src, long i);
		// Définition d'un vecteur 2D:
		TVect(double x, double y);
		// Définition d'un vecteur 3D:
		TVect(double x, double y, double z);
		// Définition d'un vecteur a nD:
		TVect(long size = 3);
		TVect(long size, double ValDef);
		// Definition d'un vecteur a partir d'un tableau de doubles
		TVect (double *tab, long nelt);
		// Définition d'un vecteur 2D en partant d'un CPoint:
		TVect(const CPoint& pt);
		TVect(const CSize& sz);

		// Gràce au constructeur suivant, une instruction du type:
		// fonction(mat); où fonction attend un TVect alors que mat est une
		// TMatrice, il y aura une conversion implicite et pas d'erreur de compil.
		// En effet lorsque l'on a:
		// fonction2(vect); où fonction2 attend une matrice et que vect est un TVect,
		// la conversion est automatique car TVect dérive de TMatrice. Mais dans l'autre
		// sens (du père vers le fils), la conversion n'est pas automatique.
		TVect(const TMatrice&	Mat);
		// Conversion d'un vecteur en matrice: normalement on peut
		// car le vecteur dérive de la matrice:
		TMatrice *GetMat( ){return (TMatrice *)this;};
		// Calcul de la norme du vecteur
		double	GetNorme( );
		// Calcul du COS de l'angle entre 2 vecteur nD:
		double	operator | (TVect &v2);

		//double	Distance( const TVect &src) const;
		double	Distance(TVect &src);
		double	operator ^ (TVect &v2);

		// A FAIRE ULTERIEUREMENT: ces fonction étant identiques à leur homologues
		// matricielles.
		// Multiplication d'un vecteur par un vecteur
		// Multiplication d'un vecteur par une matrice
		// Multiplication d'une matrice par un vecteur
		// Addition de deux vecteurs
		virtual TMatrice&	operator =	(const TMatrice& Msrc);

		virtual	TContenu&	operator []	(const long i ) const;
		TReel operator [] (long i  );

		TVect&  operator = (TVect VSrc);

		//virtual	double&	operator []	(long i );

		virtual TObj&		crochet		(const long i );
		//TVect operator - ( const TVect& Mdroit);
		operator CPoint();
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE TSysCoo															//
// Modélisation d'un repaire en 2 ou 3D.									//
//																			//
// Il s'agit de repaire générique, dont on dérivera ultérieurement des		//
// repaires plus spécialisés pour les vues et documents.					//
//////////////////////////////////////////////////////////////////////////////
class TSysCoo	: public TContSerial
{
	public:
		// L'objet possède une matrice (nXn), ou n est en général égal à 2 ou
		// parfois 3, définissant la transformation du repaire (O,x,y)
		// universel vers le repaire courrant avec sa translation.
		// La translation est un vecteur (n)
		// la matrice nXn possède aussi un pointeur vers sont inverse qui
		// permet d'opérer la trnasformation inverse.
		
		// Passage de B à I par Base
		// Le passage de I à B se fait par B-1 contenu dans Base
		TMatrice	*Base;
		TVect		*Orig;



	public:
		// Méthodes:

		// Constructeurs:

		// Definition d'un système standard avec matrice unité et origine=0
		// par défaut n dimensions=2, et Org=NULL définira une origine en
		// (0,..,0)
		TSysCoo( short nD=2, TVect* Org=NULL);

		// Definition d'un repaire basé sur les vecteurs élémentaires de la
		// matrice Mbase. La dimension du repaire est définie par celle de
		// la matrice et l'origine est le vecteur nul.
		TSysCoo(TMatrice*	Mbase);

		// Idem avec une origine définie par le vecteur
		TSysCoo(TMatrice*	Mbase, TVect *o);
		
		// Definition d'un repaire en 2D basé sur les vecteurs
		// élémentaires définis par les parmètres:
		TSysCoo(double x1, double y1, double x2, double y2){return;};
		// Definition d'un repaire en 3D basé sur les vecteurs
		// élémentaires définis par les parmètres:
		TSysCoo(
			double x1, double y1, double z1,
			double x2, double y2, double z2,
			double x3, double y3, double z3){return;};
		// Definition d'un repaire en 2D basé sur les vecteurs
		// élémentaires définis par les parmètres:
		TSysCoo(TVect& v1, TVect& v2){return;};
		// Definition d'un repaire en 3D basé sur les vecteurs
		// élémentaires définis par les parmètres:
		TSysCoo(TVect& v1, TVect& v2, TVect& v3){return;};


		// Passage d'un repaire exterieur vers le repaire courrant:
		short	FromCoor(TVect& Vto, TVect& Vfrom, TSysCoo *SysFrom = NULL);

		// Passage du repaire courrant vers un repaire exterieur:
		short	ToCoor(TVect& Vto, TVect& Vfrom, TSysCoo *SysTo = NULL);

		// Passage d'un repaire X vers un repaire Y:
		short	FToCoor	(
						TVect& Vto,
						TVect& Vfrom,
						TSysCoo *SysTo		=	NULL,
						TSysCoo *SysFrom	=	NULL
						){return 0;};

		TVect		SetOrig(TVect&	NewOrig);
		TVect*		GetOrig( ){ return Orig;};
		TMatrice	SetBase(TMatrice&	NewBase);
		TMatrice*	GetBase( ){ return Base;};

		// Multiplier chacun des x,y,z par un scalaire contenu dans le vecteur
		// delta
		short		ScalSys(TVect &delta);
		// Multiplier tous les x,y,z par un scalaire contenu dans le reel
		short		ScalSys(TReel &delta);
		// Déplacer le système dans l'espace (panoramique)
		short		MoveSys(TVect &delta);
		// Effectuer une Rotation d'angle alpha du système autours de l'axe X
		short		RotXSys(TReel &alpha);
		// Effectuer une Rotation d'angle alpha du système autours de l'axe Y
		short		RotYSys(TReel &alpha);
		// Effectuer une Rotation d'angle alpha du système autours de l'axe Z
		short		RotZSys(TReel &alpha);

		virtual ~TSysCoo( );

		virtual TContenu *MakObj ( ) const;
		virtual TSysCoo& operator = ( const TSysCoo& src );

		// ------- pour l'instanciabilité -------
		// Pas de fonctionnalité implémentée pour les virtuelles pures
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};
		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
};

///////////////////////////////////////////////////////////////////////////////
// GRAPHES divers (orientés, non orientés...)
///////////////////////////////////////////////////////////////////////////////

#define		ARIN		0	// l'arc est entrant
#define		AROUT		1	// l'arc est sortant
///////////////////////////////////////////////////////////////////////////////
// CLASSE de noeud servant aux divers types de GRAPHES.
///////////////////////////////////////////////////////////////////////////////
class TGraphArc;

class TGraphNode : public TContSerial
{
	public:
		TContenu	*props;
		// Propriétés du Noeud:
		long	IdNode;			//	Identifiant
		CString	NmNode;			//	Nom du noeud
		// Ensuite on aura un certain nombre de propriétés décrivant
		// les caractéristiques du noeud, selon l'applicatif concerné
		// par le graphe

		TList	*ArcOut;	// Liste des Arcs Sortants
		TList	*ArcIn;		// Liste des Arcs Entrants
		static long	nxt;	// Id pour la création du prochain Node

		// Ajout d'un liste d'arcs entrants ou sortants en une seule instruction
		short	AddArcs(short sens,	TGraphArc *a1, ...);
		short	AddArcs(TGraphArc *a1, short sens, ...);

		// Constructeur: @@@@@
		TGraphNode(CString nom="", TGBTree *DicoI = NULL, TGBTree *DicoN = NULL, long *Id = NULL, TContenu *prp = NULL);
		// Destructeur:
		~TGraphNode();

		// Rem: à vérifier, mais normalement on est pas obligé de définir
		// la méthode virtuelle Draw qui ne fait rien, puisque la présente
		// classe dérive de TNode, qui lui même dérive de TRecip, pour laquelle
		// la méthode virtuelle Draw est déjà définie et
		// ne fait rien!
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
		// idem, pas la peine de re-définir une virtuelle Execute qui
		// ne fait rien ca c'est déjà fait
		//virtual short	Execute(void	*params){return 0;};

		virtual	TRecip* EstFilsDe( TCtn	*Arout);

		// Une fonction GetWhere Où l'on passe en paramètre le Node de
		// d'arrivée et qui regarde dans tous les Node de la liste sortante
		// si le Node souhaité existe.
		// Si ou i elle renvoie l'addresse
		// Si on utilisait un AVL ou autre arbre TGenTree, on aurait
		// directement à un fonctionalité GetWhere
		// Ici on se ser de 'TList : GetObjWhere(TContenu	*SearchObj);', car
		// on a pas rapporché les classes TCtn générale à la classe
		// TGenTree: MAIS ON DEVRAIT !!!!!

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
///////////////////////////////////////////////////////////////////////////////
// CLASSE représentant les ARCS servant aux divers types de GRAPHES.
///////////////////////////////////////////////////////////////////////////////
class TGraphArc : public TContSerial
{
	public:

		double	longueur;		// longueur de l'ARC
		double		cost;

		TContenu	*props;
		long	IdArc;			// Identifiant de l'ARC

		TGraphNode	*FromNode;	// Noeud de départ
		TGraphNode	*ToNode;	// Noeud d'arrivé
		CString		NmArc;
		static long	nxt;		// Id pour la création du prochain Arc

		// Constructeurs:
		TGraphArc(
				TGraphNode	*from	=	NULL,
				TGraphNode	*to		=	NULL,
				TGBTree		*DicoI	=	NULL,
				TGBTree		*DicoN	=	NULL,
				CString		nom		=	"",
				short		MakeRefs=	0);

		// @@@@@ TGraphArc(TGraphNode *from=NULL, TGraphNode *to=NULL, CString nom="", short MakeRefs=0);

		// Destructeur:
		~TGraphArc();

		// Pas de fonctionnalité implémentée pour les virtuelles pures
		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};

		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};

		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};

		// Remarque: on pourrait pour éviter de définir un virtual Execute
		// qui ne fait rien à chaque classe (car la méthode virtuelle pure
		// éxige que l'on définisse la méthode dans les classes dérivés),
		// définir une fonction Execute "non pure", qui ne fait rien pas défaut!
		//virtual short	Execute(void	*params){return 0;};
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE représentant le GRAPHES.											//
//																			//
// La liste des Nodes et Arcs du Graphe peut être gérée, soit par liste		//
// Simple: on se sert alors des listes "Nodes" et "Arcs".					//
// Ou bien, pour des graphes plus complexes et performants, on se servira	//
// Des dictionnaires pour maintenir les listes générales d'arcs et de Nodes //
// De plus, on peut multiplier le nombre de dictionnaires, pour indéxer les	//
// objet selon les caractéristiques (débit de l'arc, vitesse, type, longueur//
// ect...																	//
// Par contre pour des graphes comme celui des commandes, on a pas besoin de//
// ces capacités et on peut ne se servir que des TList.						//
//////////////////////////////////////////////////////////////////////////////
class TGraphe : public TContSerial
{
	public:
		TList	*Nodes;		// Liste générale des Noeuds du GRAPHE
		TList	*Arcs;		// Liste générale des Arcs du GRAPHE

		// @@@@@
		TGBTree	*DicoNodesI;// Dictionnaire de recherche sur les Nodes par Id
		TGBTree	*DicoNodesN;// Dictionnaire de recherche sur les Nodes par Nom
		TGBTree	*DicoArcsI;	// Dictionnaire de recherche sur les Arcs par Id
		TGBTree	*DicoArcsN;	// Dictionnaire de recherche sur les Arcs par Nom

		CString	Nom;		// Nom du GRAPHE

		short	Oriented;	// VRAI ou FAUX selon que le GRPAHE est orienté ou NON

		// Constructeur:
		TGraphe(CString nom="GRAPHE sans NOM", short oriented=FALSE);
		// Destructeur:
		~TGraphe();

		virtual	TGraphArc	*AddArc(TGraphNode *Ndep, TGraphNode *Narr, CString NmArc = "");
		short		DelArc(TGraphArc *arc);

		short	Pcc();
		double	ShortestPath(TGraphNode* src, TGraphNode* dst, TList* outArcs);

		// Pas de fonctionnalité implémentée pour les virtuelles pures
		virtual TContenu*	MakObj		( ) const {return NULL;};
		virtual	short	operator >	(TContenu& obj){return 0;};
		virtual	short	operator <	(TContenu& obj){return 0;};
		virtual	short	operator ==	(TContenu& obj){return 0;};
		virtual	short	operator !=	(TContenu& obj){return 0;};

		virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
		virtual TObj&		crochet		(const long i ) {return *this;};

		virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};
		//virtual short	Execute(void	*params){return 0;};
};

///////////////////////////////////////////////////////////////////////////////
// CLASSE Nodes et ARCS dérivés, pour des applicatifs spécifiques.
// Notamment, le Node possède une position dans l'espace
///////////////////////////////////////////////////////////////////////////////
class TGraphGeoNode : public TGraphNode
{
	public:
		TVect*	position;	// Position 2D ou 3D

		TGraphGeoNode(CString nom, TVect& pos);
		TGraphGeoNode(CString nom, short nd=2);
		TGraphGeoNode(CString nom, TVect& pos, TGBTree *DicoI, TGBTree *DicoN, long *Id=NULL, TContenu *prp = NULL);
		~TGraphGeoNode( );
};
///////////////////////////////////////////////////////////////////////////////
// CLASSE Nodes et ARCS dérivés, pour des applicatifs GEO-POSITIONNES.
// et à caractères GRAPHIQUE. Le Node en plus d'une position dans l'espace
// possède des caractéristiques graphiques communes aux objets de
// "localisation ponctuelle"
///////////////////////////////////////////////////////////////////////////////
class TGraphGraphicNode : public TGraphGeoNode
{
	public:
		TGraphGraphicNode();
		TGraphGraphicNode(CString nom, TVect& pos, int extsize, int intsize, COLORREF color);
		// REM: à voir si on ne pourrait pas mettre un simple pointeur sur un objet de
		// classe TOBjGraph comme objet graphique de représentation des Nodes et Arcs
		// graphiques !!!!
		COLORREF	NodeColor;	// Couleur de cette polyligne
		int			ExtSize;	// Diamètre externe
		int			IntSize;	// Diamètre interne

		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);
};

//////////////////////////////////////////////////////////////////////////////
// ARC GEO-LOCALISE.
//////////////////////////////////////////////////////////////////////////////
class TGraphGeoArc : public TGraphArc
{
	public:
		// Suit une liste de propriétés, caratéristiques de l'ARC selon
		// l'applicatif
/*		double	longueur;		// longueur de l'ARC
		double		cost;*/
		TCtn*		lstvect;	// polyligne représentant le dessin de l'ARC

		// Calcul auytomatique de la longueur en fonction de la postion des Nodes
		// extrémités, en fonction d'une distance entre les 2 nodes, ou bien d'une
		// longueur de polyligne:
		double ComputeLength( );
		// Cacule le coût de l'ARC en fonction de la longueur, ainsi que d'une formule de
		// calcul: A FAIRE: on mettra ne paramêtre un pointeur de fonction qui donnera la
		// méthode de calcul du coût.
		double ComputeCost( );
		
		TGraphGeoArc(double lng, double cout);
		TGraphGeoArc(double lng);
		TGraphGeoArc( );
		TGraphGeoArc(TList *lsvec);
  		~TGraphGeoArc( );
};
//////////////////////////////////////////////////////////////////////////////
// ARC GEO-LOCALISE avec Représentation GRAPHIQUE.
//////////////////////////////////////////////////////////////////////////////
class TGraphGraphicArc : public TGraphGeoArc
{
	public:
		TGraphGraphicArc(TCtn* lstpts, int ep, COLORREF color);
		COLORREF	ArcColor;	// Couleur de cette polyligne
		int			Epaisseur;
		virtual short	Draw(CDC* pDC, TDocCoo	*Rp);
};

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// TESTEE et ADOPTEE !!
// A priori, si cela s'avère bien FONCTIONNER, cette classe serait beaucoup
// mieux que la classe TPoint, qui a été crée dans le but de stocker
// des Cpoint dans une TList.
// En effet, la classe TPoint oblige à de nombreuses conversion/CAST et opérations
// afin de pouvoir utiliser les CPoint qu'elle contient normalement des les fonctions
// graphiques.
// Alors qu'avec la classe présente, tout XPoint est directement utilisiable
// par les fonctions graphiques.
// Comme en plus on a défini une conversion des TContenus en XPoint, on peut
// directement récupérer des CPoint depuis les listes.
//
// Cette CLASSE Remplace complètement l'ancienne classe TPoint et est
// bien mieux gràce à l'héritage multiple de CPoint et de TContenu.
// Cela permet d'avoir des XPoints Utilisables dans toutes les fonctions
// graphiques MFC tout en étant stockables dans nos containers.
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
class XPoint : public TContSerial, public CPoint
{
	public:
	// Constructeurs:
	XPoint( ) : CPoint () { return;};
	XPoint(CPoint& pt);
	XPoint(XPoint& pt);
	XPoint(TVect& pt);

	// Destructeur:
	~XPoint(){return;};

	// Pas de fonctionnalité implémentée pour les virtuelles pures
	virtual TContenu*	MakObj		( ) const {return NULL;};
	virtual	short	operator >	(TContenu& obj){return 0;};
	virtual	short	operator <	(TContenu& obj){return 0;};
	virtual	short	operator ==	(TContenu& obj){return 0;};
	virtual	short	operator !=	(TContenu& obj){return 0;};

	virtual	short	operator >	(XPoint& obj);
	virtual	short	operator <	(XPoint& obj);
	virtual	short	operator ==	(XPoint& obj);
	virtual	short	operator !=	(XPoint& obj);

	virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
	virtual TObj&		crochet		(const long i ) {return *this;};

	virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};

	// Contructeurs de copie:
	virtual TContenu& operator = (const TContenu& src);
	XPoint& operator = (const XPoint& src);
	XPoint& operator = (const CPoint& src);
	XPoint& operator = (const TVect& src);
};
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
#define FILE_BUFFER		1000

void	CircleIn2(CRect	cercle,	CRect	*pRect);


///////////////////////////////////////////////////////////////////////////////
///////////////////////// ~~ FIN du MODULE CLASSB.H ~~/////////////////////////
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
///////////////////////// ~~ Fonction TESTS ~~/////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
short CloseModule (void);
short InitModule (void);

