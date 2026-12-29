//////////////////////////////////////////////////////////////////////////////
// Inclusion de la librairie commune d'objets "maison".						//
//////////////////////////////////////////////////////////////////////////////
#ifndef CLASSB
	#include "classb.h"
#endif
//////////////////////////////////////////////////////////////////////////////
// Définition du flag de non duplication de l'inclusion.					//
//////////////////////////////////////////////////////////////////////////////
#define APPLIRDBMS
//////////////////////////////////////////////////////////////////////////////
extern "C"
{
	#include <stdio.h>
	#include <windows.h>
	#include <oratypes.h>
	#include <ociapr.h>
	// demo constants and structs
	#include <ocidem.h>
} 
//////////////////////////////////////////////////////////////////////////////
extern "C"
{
	#include <oratypes.h>
	#include <ocidfn.h>
	#include <ocidem.h>
} 
//////////////////////////////////////////////////////////////////////////////
// Includes standards utiles.												//
//////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdarg.h>


#define	OPARSE	54
//////////////////////////////////////////////////////////////////////////////
// Nombre de fonctions ORACLE différentes référencées par la couche OCI		//
//////////////////////////////////////////////////////////////////////////////
#define	N_OCI_FUNCTIONS					77
//////////////////////////////////////////////////////////////////////////////
// CODES définissant les types de REQUETES possibles: on le retrouve dans	//
// le membre cda.ft.														//
//////////////////////////////////////////////////////////////////////////////
#define OCI_NOT_AN_OCI					0
#define OCI_CREATE_TABLE				1
#define OCI_SET_ROLE					2
#define OCI_INSERT						3
#define OCI_SELECT						4
#define OCI_UPDATE						5
#define OCI_DROP_ROLE					6
#define OCI_DROP_VIEW					7
#define OCI_DROP_TABLE					8
#define OCI_DELETE						9
#define OCI_CREATE_VIEW					10
#define OCI_DROP_USER					11
#define OCI_CREATE_ROLE					12
#define OCI_CREATE_SEQUENCE				13
#define OCI_ALTER_SEQUENCE				14
#define OCI_DROP_SEQUENCE				16
#define OCI_CREATE_SCHEMA				17
#define OCI_CREATE_CLUSTER				18
#define OCI_CREATE_USER					19
#define OCI_CREATE_INDEX				20
#define OCI_DROP_INDEX					21
#define OCI_DROP_CLUSTER				22
#define OCI_VALIDATE_INDEX				23
#define OCI_CREATE_PROCEDURE			24
#define OCI_ALTER_PROCEDURE				25
#define OCI_ALTER_TABLE					26
#define OCI_EXPLAIN						27
#define OCI_GRANT						28
#define OCI_REVOQUE						29
#define OCI_CREATE_SYNONYM				30
#define OCI_DROP_SYNONYM				31
#define OCI_ALTER_SYSTEM_SWITCH_LOG		32
#define OCI_SET_TRANSACTION				33
#define OCI_PL_SQL_EXECUTE				34
#define OCI_LOCK_TABLE					35
#define OCI_NOT_USED_1					36
#define OCI_RENAME						37
#define OCI_COMMENT						38
#define OCI_AUDIT						39
#define OCI_NOAUDIT						40
#define OCI_ALTER_INDEX					41
#define OCI_CREATE_EXTERNAL_DATABASE	42
#define OCI_DROP_EXTERNAL_DATABASE		43
#define OCI_CREATE_DATABASE				44
#define OCI_ALTER_DATABASE				45
#define OCI_CREATE_ROLLBACK_SEGMENT		46
#define OCI_ALTER_ROLLBACK_SEGMENT		47
#define OCI_DROP_ROLLBACK_SEGMENT		48
#define OCI_CREATE_TABLESPACE			49
#define OCI_ALTER_TABLESPACE			50
#define OCI_DROP_TABLESPACE				51
#define OCI_ALTER_SESSION				52
#define OCI_ALTER_USER					53
#define OCI_COMMIT						54
#define OCI_ROLLBACK					55
#define OCI_SAVEPOINT					56
#define OCI_CREATE_CONTROL_FILE			57
#define OCI_ALTER_TRACING				58
#define OCI_CREATE_TRIGGER				59
#define OCI_ALTER_TRIGGER				60
#define OCI_DROP_TRIGGER				61
#define OCI_ANALYZE_TABLE				62
#define OCI_ANALYZE_INDEX				63
#define OCI_ANALYZE_CLUSTER				64
#define OCI_CREATE_PROFILE				65
#define OCI_DROP_PROFILE				66
#define OCI_ALTER_PROFILE				67
#define OCI_DROP_PROCEDURE				68
#define OCI_NOT_USED_2					69
#define OCI_ALTER_RESOURCE_COST			70
#define OCI_CREATE_SNAPSHOT_LOG			71
#define OCI_ALTER_SNAPSHOT_LOG			72
#define OCI_DROP_SNAPSHOT_LOG			73
#define OCI_CREATE_SNAPSHOT				74
#define OCI_ALTER_SNAPSHOT				75
#define OCI_DROP_SNAPSHOT				76
//////////////////////////////////////////////////////////////////////////////
// oparse flags
#define		DEFER_PARSE		1
#define		NATIVE			1
#define		VERSION_7		2 

//////////////////////////////////////////////////////////////////////////////
// Error number macros
#define		CONERR_ALRCON	-1			// already connected
#define		CONERR_NOTCON	-2			// not connected
#define		CURERR_ALROPN	-3			// cursor is already open
#define		CURERR_NOTOPN	-4			// cursor is not opened

//////////////////////////////////////////////////////////////////////////////
// exit status upon failure
#define		EXIT_FAILURE	1 
#define		ORA_LROW		24			// Long Raw
#define		AXSQL_MAXSRVERR AXERR_MAXMES-30

//////////////////////////////////////////////////////////////////////////////
// Erreurs de FETCH sur les colonnes
#define		SUCCESS			0
#define		NULLFET			1405
#define		TRUNCAT			1406
#define		INVCONV			1454
#define		OVERFLO			1456
#define		DATATYP			3115

//////////////////////////////////////////////////////////////////////////////
// taille maxi d'un identificateur SQL
#define		MAX_SQL_IDENTIFIER		31
#define		OK				0
#define		KO				1
#define		FIN				2			// Indicateur de fin pour fichiers/curseurs
#define		BLK				3
#define		NXT				4

#define		CANCE			8
//////////////////////////////////////////////////////////////////////////////
#define		YES				1
#define		NO				0

//////////////////////////////////////////////////////////////////////////////
#define		STBIG	4000				// Chaînes MAXI pour les requêtes
//////////////////////////////////////////////////////////////////////////////
#define		WARNOFF			0
#define		WARNON			1
#define		WARNERR			2
#define		OK				0
#define		KO				1

//////////////////////////////////////////////////////////////////////////////
// Types de données internes à ORACLE:										//
//////////////////////////////////////////////////////////////////////////////
#define		ORACHAR			1		// CHAR
#define		ORANUMB			2		// NUMBER
#define		ORALONG			8		// LONG
#define		ORAROWI			11		// ROWID
#define		ORADATE			12		// DATE
#define		ORACRAW			23		// RAW
#define		ORALRAW			24		// LONG RAW
//////////////////////////////////////////////////////////////////////////////
// Comportement des NULLS dans les synchro:									//
// Si NULL_ON est vrai, NULL est considéré comme égal à NULL				//
// Si NULL_ON est faux, NULL est considéré comme différent de NULL			//
//////////////////////////////////////////////////////////////////////////////
#define		NULL_ON			1
#define		NULL_OFF		0

//////////////////////////////////////////////////////////////////////////////
// Types de donnees en lecture:												//
//////////////////////////////////////////////////////////////////////////////
// Types de données externes:												//
#define		ORA_INT			3
#define		ORA_FLO			4
#define		ORA_STR			5
// Types spéciaux (ne doivent pas interférer avec les types externes):		//
#define		GROUP			6
#define		ENDGR			7
//////////////////////////////////////////////////////////////////////////////
// Defines pour les SYNCHRO et RUPTURES:									//
//////////////////////////////////////////////////////////////////////////////
#define		MAXEVNT			24	// Nombre max d'evnt de synchro
#define		MAXRUPT			10	// Nombre maxi de champs pour les ruptures
#define		RUPTON			1
#define		RUPTOR			2
#define		RUPTOF			0
//////////////////////////////////////////////////////////////////////////////
// Options de lecture des chaînes de caractères (communes avec les defines	//
// de Synchro:																//
//////////////////////////////////////////////////////////////////////////////
#define		DELSPACBEG	1	// 1er bit=bit effacement blancs en fin de chaîne
#define		DELSPACEND	2	// 2nd bit=bit effacement blancs en déb de chaîne
#define		IGNORECASE	4	// 3èm bit=bit conversion en majuscules de chaîne
//////////////////////////////////////////////////////////////////////////////
// Defines d'indicateurs de Synchro.										//
//////////////////////////////////////////////////////////////////////////////
#define		MAXSYNC		16	// Nombre Maxi de Synhros
#define		SYNCHRO		1	// Indicateur de Synchro
#define		SYNCINF		0	// Indicateur de valeur <
#define		SYNCSUP		2	// Indicateur de valeur >
#define		SYNCNUL		3	// Indicateur de valeur NULLE
//////////////////////////////////////////////////////////////////////////////
// Defines d'indicateurs d'acitvité des actions dépendantes d'un évènement	//
// de Synchro.																//
//////////////////////////////////////////////////////////////////////////////
#define		INACTIV		0	// Non activé
#define		ISACTIV		1	// En activité
//////////////////////////////////////////////////////////////////////////////
#define		MAX_CHSY	4	// Nombre maxi de champs à synchroniser
//////////////////////////////////////////////////////////////////////////////
// Options de lecture des chaînes de caractères (communes avec les defines	//
// de TLectF.																//
//////////////////////////////////////////////////////////////////////////////
#define		DELSPACBE	1	// 1er bit: non prise en compte blancs fin chaîne
#define		DELSPACEN	2	// 2nd bit: non prise en compte blancs déb chaîne
#define		IGNORECAS	4	// 3èm bit: non prise en compte majusc ds  chaîne
//////////////////////////////////////////////////////////////////////////////
// Pour les chiffres, par exemple on peut génerer un arrondi qui sera		//
// utilisé dans les comparaisons.											//
//////////////////////////////////////////////////////////////////////////////
#define		RROUNDFLT	8


//////////////////////////////////////////////////////////////////////////////
// ICI c'est une define spécifique de test (nombre d'évènements pour un cas	//
// particulier: ne devrait normalement pas se trouver dans ce fichier qui	//
// est à vocation générale.													//
//////////////////////////////////////////////////////////////////////////////
#define		NEVNT	2

//////////////////////////////////////////////////////////////////////////////
// Nombre maximum de place-holders pour les binds-variables dans une		//
// requête quelle qu'elle soit.												//
//////////////////////////////////////////////////////////////////////////////
#define		MAX_PLACE_HOLDERS	100
//////////////////////////////////////////////////////////////////////////////
// Définition des états de la connection:									//
//////////////////////////////////////////////////////////////////////////////
enum conn_state{
	DISCONNECTED,		// 0	=> déconnecté
	CONNECTED,			// 1	=> connécté
	KILLED				// 2	=> session tuée
};
//////////////////////////////////////////////////////////////////////////////
// Définition des états d'un curseur:										//
//////////////////////////////////////////////////////////////////////////////
enum cursor_state{
	CLOSED,				// 0	=> Fermé
	OPENED,				// 1	=> Ouvert
	UNDEFI				// 0	=> Indéfini
};
//////////////////////////////////////////////////////////////////////////////
// Classe purement VIRTUELLE dérivant de TContenu pour permettre le			//
// stockage dans les containers.											//
//////////////////////////////////////////////////////////////////////////////
class TObjDB : public TContenu
{
	public:
		TObjDB( ){;};

		virtual		~TObjDB( ){;};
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
// Déclaration reportées:													//
//////////////////////////////////////////////////////////////////////////////
class TCursor; 
class TLectB;
class TObjRDBMS;
class TMemTable;

#define	MEMVOID		0		// les lignes mémoire sont sous forme void**
#define	MEMOBJE		1		// les lignes mémoire sont sous forme TArrO

class	TLineO;
//////////////////////////////////////////////////////////////////////////////
// CLASSE représentant une CONNECTION ORACLE								//
// Stockable par un container, puisque TContenu dérivé.						//
//////////////////////////////////////////////////////////////////////////////
class TConnection : /*virtual*/ public TObjDB
{
	friend class TCursor;	// Amie de TCursor

	public:
		// Membres publics:
		char	Server[31];
		char	Base[31];
		char	User[31];
		char	Pwd[31];
		// Référence à l'application "mère"
		TObjRDBMS		*refapp;
		// Constructeur:
		TConnection();
		// Destructeur:
		virtual ~TConnection();
		// Connexion
		sword Connect(TObjRDBMS *appli, char *username, char *password, char *descriptor=NULL);
		// Deconnexion:
		sword disconnect();
		// Affichage de l'erreur:
		void display_error(char *file, int line, char *txt="no app msg") const;
	
		int Cclcur(TCursor *excur, TCursor *incur);
		TCursor* Cnx2open(TCursor *excur, TCursor *incur);
		int exereq(TCursor *excur, char *req);
		int Cnxexec(TCursor *cur);
		int Cnxopen( TCursor *cur);
		int Cclose(TCursor *cur);
		int vaexrq(TCursor *excur, char *req, ...);
		int vaexrq2(TCursor *excur, char *req, ...);
		int defin2(TCursor *cur, int numvar, void *buf, int lbuf, int typ, short *indp);
		int exn(TCursor *cur, int nr, int offset);
		int fen( TCursor *cur, int nr);
		int Commit();
		conn_state	GetState(){return state;};

		TMemTable	*LoadTable(short mode, char *req);

		TMemTable	*LoadFichi(short mode, char *fic);

	private:
		// Membres privés:
		Lda_Def lda;			// Connexion AREA
		ub1 hda[HDA_SIZE];		// Data AREA
//		ub4 hda[64]; //[HDA_SIZE];		// Data AREA
		conn_state state;

		char *EnCrypt(char *pwd);
}; 
//////////////////////////////////////////////////////////////////////////////
// CLASSE représentant un CURSEUR ORACLE:									//
// Egalement Stockable dans des Containers.									//
//////////////////////////////////////////////////////////////////////////////
class TCursor : public TObjDB
{
	public:
		// Constructeur:
		TCursor(char *stmt = NULL);
		// Destructeur:
		virtual ~TCursor();
		// Ouverture du curseur:
		sword open(TConnection *conn_param);
		// Fermeture du curseur:
		sword close();
		// Compilation de l'ordre SQL
		sword parse(const text *stmt);
		// Bind an input variable
		sword bind_by_position(sword sqlvnum, ub1 *progvar, 
						       sword progvarlen, sword datatype, 
							   sword scale, sb2 *indicator);
		// Define an output variable
		sword define_by_position(sword position, ub1 *buf, 
			                     sword bufl, sword datatype,
								 sword scale, sb2 *indicator, 
					             ub2 *rlen, ub2 *rcode);
		// Retour de description des données du SELECT:
		sword describe(	sword position, sb4 *dbsize, sb2 *dbtype, 
						sb1 *cbuf, sb4 *cbufl, sb4 *dsize, sb2 *prec,
						sb2 *scale, sb2 *nullok);
		// Exécution:
		sword execute();
		// Fetch du curseur:
		sword fetch();
		// Recupération du code erreur:
		sword get_error_code() const;
		void display_error(char *file, int line, char *txt="no app msg") const;
		int	vabndrv(TCursor *pcur, ...);
		int	bndrv(char *nomvar, void *buf, int lbuf, int typ, sb2* indic = NULL);
		int vabndrn(TCursor *pcur, ...);
		int bndrn(int numvar, void *buf, int lbuf, int typ, sb2* indic = NULL);
		int bndra(	char *nomvar, void *buf, int lbuf, 
					int typ, sb2 *indic , ub2 *alen, ub2 *arcode, long  maxsiz, long *cursiz);
		int defin(int numvar, void *buf, int lbuf, int typ, sb2 *indic = NULL, ub2 *rlen=NULL, ub2 *rcode=NULL);
		int vadefin(TCursor *pcur, ...);
		int Cparse(char *req, int delflg);
		void SetCnx(TConnection *cnx){conn = cnx;};
		TConnection *GetCnx(){return conn;};
		short IsOpened(){return ((state == OPENED) ? 1:0);};
		Cda_Def* GetCda(){return &cda;};
		int sql3(char *req = NULL);
		int dsc(int pos, sb4 *dbsize, sb2 *dbtype,
				char *cbuf, sb4 *cbufl, sb4 *dsize,
				sb2 *prec, sb2 *scale, sb2 *nullok);
		int sqasql3(char *req);
		int sqasqlN(int n);
		int prepare_select_list(int n);
		int sqbsqlNA(char *req, int n);
		int sqbsqlNV(char *req, int n);
		int LitRequ(int n);
		int	LitIntoRequ();
		int	UpdateRequ();
		int InsUpdArray(int nl, int nk, short retry, short commit);
		int GenBindsIN(char *req, int nl);
		int FetchLine(int n);
		int OpenCursor(int n);
		int FetchData();
		int	NewCursor(TLectB *l, char *req = NULL);
		int set_bind_variables(int ln, char	*rq = NULL);
		
		char *FormatErr() const;

	protected:
		Cda_Def			cda;
		TConnection		*conn;
		cursor_state	state;

	public:
		// Type d'ordre SQL: chaque type d'ordre SQL (INSERT, SELECT, DELETE,
		// UPDATE...) possède une valeur particulière
		sword	sql_function;
		// Liste de définition des colonnes récupérées de la requête analysée
		// Liste d'objets de de classe TtypCol (SELECT LIST Buffers):
		TList	*deflst;
		// Liste de binds (ou binds Arrays) de la requête (INPUTs BINDs)
		TList	*bndlst;
		// Liste de binds (ou binds Arrays) de la requête (OUTPUTs BINDs)
		TList	*bnolst;

		// Remarque:
		// On gère un jeu de compteurs à la fois pour la classe TCursor et
		// pour la classe TLectG.
		// Ces compteurs auront toujours la même signification ET la même
		// valeur.
		// Cela permet simplement d'utiliser un Curseur bufferisé
		// indépendemment d'un objet de type TLectG.
		// MaxBuf:	taille totale d'un Buffer de Binds Vars
		// NBuf:	Nombre d'éléments réélement renseignés dans le Buffer
		//          courrant
		// CurBuf:	Position courante de lecture au sein des NBuf lignes
		//          réélement présentes
		// NbLine:	Nombre TOTAL de lignes lues soit MaxBuf*nblectures + NBuf
		// CurLine: Position de la ligne courrante au sein de l'ensemble des
		//          NbLine lignes lues
		int		MaxBuf;
		int		NBuf;
		int		CurBuf;

		TLectB		*reflec;	// Référence objet de Lecture ou NULL
		TObjRDBMS	*refgen;	// Référence objet APPLI ou NULL
		char		*requ;		// Texte de la requête
}; 
//////////////////////////////////////////////////////////////////////////////
//	CLASSE de SELECT DECRIPTEUR												//
//////////////////////////////////////////////////////////////////////////////
class TTypCol	: public TObjDB
{
	public:
		// Partie "description de l'item de SELECT":
		sb4		dbsize;		// Taille en interne en BD ORACLE
		sb2		dbtype;		// Type interne en BD
		char	*cbuf;		// Nom colonne
		sb4		cbufl;		// Taille nom colonne
		sb4		dsize;		// Maximum display size
		sb2		prec;		// precision of numeric items
		sb2		scale;		// scale of numerics
		sb2		nullok;		// whether null values are permitted in the column
		sb4		exsize;		// Taille externe de la donnée (langage C)
		sb2		extype;		// Type externe de la donnée (langage C)
		// Partie "Retour du FETCH":
		char	*dbbuf;		// buffer de contenu de dbsize de long * n lignes
		sb2		*indic;		// tableau d'indicateurs. Remarque: si ce pointeur
							// est NULL et que l'on tente de FETCHER un NULL,
							// on a une ERREUR ORACLE 1405.
							// Lorsque l'on défini ce tableau, il n'y a pas
							// d'erreur, mais on peut récupérer le code 1405
							// dans le tableau "rcode".
		ub2		*rlen;		// taille ou tableau de tailles (octets) de la
							// donnée d'origine ORACLE.
							// permet si on a une erreur de débordement de
							// savoir la taille d'origine de la donnée.
							// Si fetch en tableau, possède n éléments.
		ub2		*rcode;		// pointeur ou tableau de codes retour pour les
							// fetchs de la colonne concernée
							//	0 Success.
							//	1405 A null was fetched.
							//	1406 ASCII or string buffer data was truncated. The converted
							//	data from the database did not fit into the buffer. Check
							//	the value in indp, if specified, or rlen to determine the orig-inal
							//	length of the data.
							//	1454 Invalid conversion specified: integers not of length 1, 2, or
							//	4; reals not of length 4 or 8; invalid packed decimal con-versions;
							//	packed decimal with more than 38 digits speci-fied.
							//	1456 Real overflow. Conversion of a database column or
							//	expression would overflow a floating point number on
							//	this machine.
							//	3115 Unsupported datatype.
		// Constructeurs:
		TTypCol( );
		TTypCol(	sb4 pdbsize, sb4 extsize, sb2 pdbtype, sb2 exttype, char *pcbuf,
					sb4 pcbufl,  sb4 pdsize,  sb2 pprec,   sb2 pscale,
					sb2 pnullok, int nl = 1);
		// Destructeur:
		virtual ~TTypCol ( );
};
//////////////////////////////////////////////////////////////////////////////
//	CLASSE de INPUT Bind Variables											//
//////////////////////////////////////////////////////////////////////////////
class TBindVar	: public TObjDB
{
	public:
		// Partie "description de l'item de SELECT":
		sb4		dbsize;		// Taille en interne en BD ORACLE
		sb2		dbtype;		// Type en BD
		// Partie Buffer INPUT:
		char	*dbbuf;		// buffer de contenu de dbsize de long * n lignes
		char	*nombind;
		sb2		*indic;		// tableau d'indicateurs. Remarque: si ce pointeur
							// est NULL et que l'on tente de FETCHER un NULL,
							// on a une ERREUR ORCALE 1405.
							// Lorsque l'on défini ce tableau, il n'y a pas
							// d'erreur, et on peut alors récupérer le code
							// 1405 dans le tableau "rcode".
		ub2		*alen;		// tableau Longueur en IN ou OUT des valeurs
		ub2		*arcode;	// tableau codes retour des action pour chaque
							// ligne du tableau de la Bind Variable
		long	cursiz;		// Taille courrante du tableau <= n
		short	Auto;		// VRAI si la Bind est liée en Automatique à une
							// source de lecture.
							// FAUX si elle est gérée et remplie par programme
							// ou par saisie utilisateur.
		// Constructeurs:
		TBindVar( );
		TBindVar(	sb4 pdbsize, sb2 pdbtype, char *pnombind, int nl = 1, short AutoM = FALSE);
		// Destructeur:
		virtual ~TBindVar ( );
};
/************************************************************************/
/* PARTIE NON TESTEE et NOUVELLE: gestion des structures de LECTURE		*/
/* et des SYNCHROS:														*/
/* A VERIFIER: je crois qu'en fait tout cela a été testé et Validé MAIS	*/
/* qu'on a oublié d'enlever le COMMENTAIRE!!!!!							*/
/************************************************************************/

//////////////////////////////////////////////////////////////////////////////
// Types de lectures possibles:												//
// -Par FETCH d'une procédure stockée: FETCH.								//
// -Par lecture de FICHIER: FICHI.											//
//////////////////////////////////////////////////////////////////////////////
typedef enum {
	FETCH=0,
	FICHI=1,
	NODEF=2
}TYP_LECT;
//////////////////////////////////////////////////////////////////////////////
// Niveaux d'erreur possibles:												//
//////////////////////////////////////////////////////////////////////////////
#define		WARN		1		// Warning
#define		ERRO		2		// Error
#define		FATA		3		// Fatal Error
//////////////////////////////////////////////////////////////////////////////
// Typologie des erreurs:													//
//////////////////////////////////////////////////////////////////////////////
#define		APPL		1		// Erreur Applicative
#define		ORAC		2		// Erreur ORACLE
#define		OCI			3		// Erreur OCI
#define		SYST		4		// Erreur Système
#define		NONE		0
//////////////////////////////////////////////////////////////////////////////
class TSynchro;		// Définition déportée
class TLectG;		// Définition déportée

//////////////////////////////////////////////////////////////////////////////
// Description de la donnée champ ou colonne en sortie (écriture SGBD, ou	//
// ultérieurement vers un fichier de sortie).								//
// Pour l'instant ne sert qu'aux écritures SGBD, car il est rès facile de	//
// gérer les écritures FICHIERS dans les callbacks sans utiliser ce type.	//
// IMPORTANT:																//
// Même si les noms de champs diffèrent entre les types UTI_TYPI et UTI_TYPO//
// Les structures doivent être similaires pour pouvoir passer un TYPO à la	//
// place d'un TYPI en le "castant" dans une fonction, sans pour autant que	//
// les champs adréssés "plantent" (donc même ordre, nombre et type de		//
// données dans les 2 structures).											//
// En fait, si l'on créait une classe, TYPI et TYPO devraient dériver de la	//
// même classe commune.														//
//////////////////////////////////////////////////////////////////////////////
typedef struct TYPO{
	short		posO;		// Position de sortie (si < 0 pas de sortie)
							// ou position de la BindVar dans cas des requêtes
							// dans ce cas c'est la pos dans la struc source
	short		poslect;	// position de la source dans la liste globale des
							// sources. Source possédant la bind à écrire
	short		Type;		// type de la donnee à lire
	short		Lng;		// longueur de la donnee a lire en caract/octets
	// Pointeur de methode d'affichage (inutilisé pour l'instant):
	short		(*Affich)(TLectG *pTLect, FILE *ficout, short elt);
	char		*Sep;		// Separateur de sortie du champ
	char		*Name;		// Nom de la colonne ou du champ

	short		Leng;		// Nombre de digits
	short		Prec;		// nb de decimales
}UTI_TYPO;
//////////////////////////////////////////////////////////////////////////////
// Description de la donnée champ ou colonne en entrée:						//
//////////////////////////////////////////////////////////////////////////////
typedef struct TYPI{
	short		posI;		// Position de référence si le champ est "calculé"
							// par rapport à un autre champ d'une autre
							// structure ou de la même. <0 si ne se réfère à
							// aucune autre variable.
	short		poslect;	// position de la source de référence (pour une
							// bind "calculée") dans liste globale des sources
							// de lecture.
	short	Type;			// type de la donnee à lire (voir liste defines
							// ORA_CHAR...)
	short	Lng;			// longueur de la donnee a lire en caracteres ou
							// octets.
	// Pointeur de méthode de conversion:
	// - A la lecture de la ligne de fichier (transformation à l'aide d'un ou
	//   plusieurs champs et/ou colonnes d'une ou plusieurs sources de lecture
	//   fichiers et/ou SGBD selon qu'il existe ou non une synchro...)
	// - A la lecture de la ligne individuelle SGBD avec transformation
	//   éventuelle de la même façon, mettant en oeuvre un ou plusieurs
	//   champs/colonnes
	// - Si la méthode n'est pas précisée (NULL), dans ce cas la colonne est
	//   inchangée, et dans le cas des fichiers, une fonction "Standarde" de
	//   conversion du texte extrait en élément typé du "bon type" est
	//   automatiquement appelée.
	short	(*Convert)(TLectG *pTLect, short elt);
	char	*Sep;			// Separateur du champ (inutilisé pour les
							// colonnes SGBD)
	char	*Name;			// Nom de la colonne ou du champ
	short	Suiv;			// Indice de reprise pour les OCCURS emboîtables
							// (code de fin de groupe 'ENDGR'): non mis en
							// oeuvre actuellement.
	// Champ spécifique pour les expression SQL dans notre SQL*LOADER intégré:
	// Ce champ ne sert que dans la phase préparatoire du LOADER.
	char	*SQLExpr;
}UTI_TYPI;
//////////////////////////////////////////////////////////////////////////////
// Indicateur de méthode pour les séparateurs, et donc pour la lecture des	//
// fichiers.																//
// Valeurs pour TypPos:														//
//////////////////////////////////////////////////////////////////////////////
#define		NOSEPARATOR	0	// Pas de séparateur
#define		CHSEPARATOR	1	// Séparateur
#define		FIELDSNAMES	2	// Par noms de champs
//////////////////////////////////////////////////////////////////////////////
// Defines servant à l'analyseur syntaxique:								//
//////////////////////////////////////////////////////////////////////////////
#define		HAUT	1
#define		BAS		0
#define		GAUCHE	1
#define		DROITE	0
//////////////////////////////////////////////////////////////////////////////
// SQLLoader:																//
//////////////////////////////////////////////////////////////////////////////
#define	MAXWHEN		100		// Nombre MAXI de clauses WHEN
//////////////////////////////////////////////////////////////////////////////
// Structure spécifique servant aux actions suivantes:						//
// - Dans les LOADER, pour évaluer les conditions des clauses WHEN.			//
// - Dans les traitements des filtres de niveau fichier, conditions			//
//   définies lors de la lecture pour déterminer si OUI ou NON il faut		//
//   filtrer ou retenir la ligne de données.								//
//																			//
// Cette structure représente un élément syntaxique élémentaire, c'est à	//
// dire un "Noeud" dans un arbre binaire.									//
// A chaque niveau la condition est évaluée à l'aide des 2 fils et d'un		//
// opérateur logique binaire (OR, AND !=, ...etc). Le résultat de			//
// l'évaluation (VRAI ou FAUX) est stocké dans le "Noeud" 'père' des 2 fils	//
// ayant servi à l'évaluation.												//
// En conclusion, une condition complexe composée de tests imbriqués avec	//
// éventuellement des parenthèses, se résume à l'évaluation successive de	//
// tests élémentaires en finissant par la racine.							//
//////////////////////////////////////////////////////////////////////////////
typedef struct wh{
	short		PosTst;		// Position en caractères ou en champ de l'élément
							// de TEST dans évaluation des conditions (LOADER)
	short		TypPos;		// Type de position: la position peut être
							// exprimée de plusieurs façon différentes:
							// - CHAR => en position caractères
							// - SEPARATOR: en n° de champ (qu'il y ait ou non
							//   des séparateurs de champs)
	char		NomChp[30];	// Renseigné si le nom du champ est nécessaire
							// si CHAMP=> position en n° de champ dans fichier
	char		ValTst[100];// Valeur constante qui déclenche le chargement
							// dans les conditions WHEN (lorsque l'élément
							// syntaxique de la condition est un élément
							// "terminal" les éléments intermédiaires pointant
							// non sur des constantes mais des résultats
							// intermédiaires d'évaluation)
	short		verified;	// VRAI si condition (cet élément syntaxique
							// élémentaire) est verifiée pour cette ligne de
							// données (du fichier ou de  la DB).
	struct	wh	*pere;		// "Père" de l'élément syntaxique courant
	struct	wh	*filg;		// "Fils Gauche" de l'élément syntaxique courant
	struct	wh	*fild;		// "Fils Droit" de l'élément syntaxique courant

	char	*Sep;			// Si SEPARATOR, on pointe (pour la RACINE
							// uniquement) sur le séparateur de défini dans le
							// fichier de contrôle de chargement (.CTL)
	char	op[10];			// Opérateur logique et binaire (OR AND...) à
							// appliquer aux 2 fils du Node courant
	char	Operator;		// Opérateur relationnel (>, < !=, ...etc)

	// Ce qui suit ne sert qu'au filtres hors SQLLoader:
	// des regles de gestion sont contrôllées par ligne au momment de l'appel
	// à la fonction 'CopyDatToBind', alors que le loader filtre dès la
	// lecture du fichier, les lignes pouvant être hétérogènes en terme de
	// longueur et de structure.
	UTI_TYPO	PosVar;	// Dans le cas ou ce n'est pas un SQLLoad, mais une
						// règle de Gestion "multi-sources", definit la source
						// de lecture de l'operation de comparaison.
	UTI_TYPO	TstVar;	// Dans ce même cas, le membre de droite à comaprer
						// peut être aussi une variable lue et non une
						// constante.
}When;
// Valeur pour le membre state de la classe TFichier:
#define	F_ISOPEN	1	// Le fichier est ouvert
#define	F_ISCLOS	2	// Le fichier est fermé
#define	F_OERROR	0	// Erreur d'ouverture
#define	F_IORROR	3	// Erreur de lecture ou d'écriture
#define	F_EOF		4	// Fin de fichier


//////////////////////////////////////////////////////////////////////////////
// Classe permettant d'encapsuler et de gérer les fichiers disques de façon	//
// plus simple. De plus, on prévoit la possibilité de "bufferiser" les		//
// lectures (puis les écritures dans un second temps).						//
//////////////////////////////////////////////////////////////////////////////
class TFichier : public TObjDB
{

	public:
	CString	name;
	CString	mode;
	FILE	*hFichier;
	long	NbEnreg;
	// Etat du fichier:
	short	state;
	// Taille du buffer de Lecture/Ecriture
	long	szbuf;
	// Taille de l'élément individuel (en général sizeof(char) == 1)
	long	szelt;
	// Nombre d'éléments couramment dans le buffer peu être <= à szbuf
	// selon que l'on est en fin du fichier ou non
	long	nelts;
	// Position courante dans le buffer:
	long	fpos;
	char	*ppos;
	// Buffer Général de lecture/Ecriture
	char	*fbuf;
	// Initialisation du buffer de Lecture/Ecriture
	void	SetBuff(long nb);
	void	Close();
	char*	Fgets(char *string, int n);
	size_t	Fread( );


	// Constructeur: 1 seul constructeur pour tout faire y compris ouvrir
	// éventuellement le fichier:
	TFichier(CString nom="stdout", short opening=FALSE, CString md="r", long nb = 5000, long selt = sizeof(char));
	virtual ~TFichier();
	int Open(CString md);
	int Write(char *format, ...);
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE Application dédiée aux opérations sur un SGBD ORACLE/OCI.			//
// Cette classe dérivée des Applications Windows CWinApp, permet d'accéder	//
// à ORACLE avec de multiples connections et curseurs simultannés.			//
// Elle permet notamment la lecture et l'écriture de façon optimale par la	//
// bufferisation systématique des données effectuées par tableaux.			//
//////////////////////////////////////////////////////////////////////////////
class TObjRDBMS : public TObjDB
{
	public:
		TList		*Connexis;	// Liste de "TConnection"
		TList		*Commands;	// Liste de "TCursor"
		TList		*TbLect;	// Liste de structures de Lecture/Ecriture
		TSynchro	*refsync;	// Référence à la Synchro courante ou NULL
		TConnection	*ConCur;	// Référence à la Connexion courante ou NULL
		TCursor		*CurCsr;	// Référence au Curseur courant ou NULL
		TFichier	*Log;
		TFichier	*Ano;

		int			ErrCode;	// Code retour Applicatif (n° d'erreur ou warning)
		int			ErrLevel;	// Niveau de gravité d'erreur (WARNING, ERROR, FATAL)
		int			ErrType;	// Type de l'Erreur (APPLICATIVE, OCI, ORACLE...)
		
		// Constructeurs:
		TObjRDBMS();
		TObjRDBMS(TFichier *pLog, TFichier *pAno);
		~TObjRDBMS();
		// Fonctions de Sortie et d'écriture dans des fichiers ou stdout
		int	SetErr(char* format,...);
		int GetErr();
		int	Trace( short level, char* format,...);
		short AddCnx(TConnection *cnx);	// Ajoute une connexion déjà créee
		short AddCursor(TCursor *cur);	// Ajoute un curseur déjà crée et
										// sa connexion associée
		// Effectue la connexion et associe curseur et connexion
		short Connect(char *username, char *password, char *descriptor);
		TConnection *CurCon();			// Retourne la connection courante
		TCursor		*CurCur();			// Retourne le curseur courant
		// Analyse de syntaxe d'une condition complexe:
		When *SyntaxAnalyze(char	*instruc, int line);
		// Exécution d'un SQL*LOADER "maison":
		short UtiSQLLoader(char	*ficctl, char *user, char *passwd,char *base, int SzBuf = 100);
		// Configuration des Binds Variable de sortie:
		int ConfigBindVar(UTI_TYPO *typo, char *LectName);
		// Recherche d'un Objet de Lecture en fonction de son nom
		// Renvoie un pointeur sur un objet générique TLectG si trouvé
		// et NULL dans le cas contraire:
		TLectG	*FindLectG(char *lectname);
};
//////////////////////////////////////////////////////////////////////////////
// Définition déportée de la classe de lecture générique.					//
//////////////////////////////////////////////////////////////////////////////
class TLectG;
typedef int MASK[MAXRUPT];

//////////////////////////////////////////////////////////////////////////////
// type de données, sous forme d'un pointeur de fonction, pour décrire		//
// la méthode de réaction lors de la détection d'une rupture.				//
//////////////////////////////////////////////////////////////////////////////
typedef short (*UTI_FCTRUPT)(TLectG *l, short evS);


//////////////////////////////////////////////////////////////////////////////
// Defines concernant le mode de chargement dans la base:					//
// Mode de chargement: correspond au champ MODE des structures d'ecriture	//
// du LOADER.																//
//																			//
// Le mode chargement est également actif pour les insertions de tableaux	//
// autres que celles du LOADER.												//
// Les modes suivants existent:												//
//																			//
// EXIT_ON_ERROR: lorsque une erreur se produit sur la nième ligne du		//
// tableau, on ne réessaye pas les lignes suivantes du tableau et on sort	//
// en erreur du loader (ou du processus d'écriture) et on EXIT du			//
// programme.																//
//																			//
// CANCEL_BLOCK: lorsque une erreur se produit sur la nième ligne du		//
// tableau, on continue le traitement, mais on vide le buffer (tableau)		//
// dans le fichier BAD, et aucune des lignes du buffer contenant la ligne	//
// incriminée ne sera chargée/écrite.										//
//																			//
// CANCEL_LINE: on écrit la nième ligne du tableau (celle incriminée) dans	//
// le fichier BAD et on reprend à la ligne suivante de celle ayant provoqué //
// l'erreur, ainsi, si plusieurs lignes sont en erreur, on reprendra autant	//
// de fois que nécessaire pour écrire toutes les lignes correctes du		//
// tableau, les lignes en erreur finissant dans le fichier BAD. Cependant,	//
// attention à ce MODE, car il peut considérablement ralentir le traitement	//
// dans le cas ou beaucoup d'erreurs se produisent.							//
//																			//
// TRY_TO_UPDATE: si l'erreur est une erreur de duplicate key, la ligne		//
// sera stockée dans le buffer d'une structure d'écriture de type UPDATE.	//
// Cette option est compliquée à gérer et ne sera pas mise à disposition	//
// pour l'instant: elle nécessite en effet, de créer 2 structures d'écriture//
// par table (clause WHEN du fichier CTL), une pour INSERT et une pour		//
// UPDATE, et de générer outre une requête INSERT, une requête UPDATE adhoc.//
// Il faut ensuite surveiller le code erreur de l'insertion et transférer la//
// ligne incirminée du buffer d'insert au buffer d'UPDATE lorsque le		//
// problème est du à la clé primaire.										//
// Par contre l'avantage serait de fournir une option de LOADER inexistante	//
// Dans ORACLE et qui permettrait de faire un LOADER sur le mode "INSERT if	//
// not EXISTS, else UPDATE", ce qui pourrait être intéressant.				//
//////////////////////////////////////////////////////////////////////////////
#define		EXIT_ON_ERROR	0
#define		CANCEL_BLOCK	1
#define		CANCEL_LINE		2
#define		TRY_TO_UPDATE	3
//////////////////////////////////////////////////////////////////////////////
// Définition d'un pointeur de méthode "filtre" (règle de gestion), utilisée//
// avant la méthode 'CopyDatToBind' et déterminant si la ligne sera retenue	//
// ou non.																	//
//////////////////////////////////////////////////////////////////////////////
typedef short (*UTI_PFCTRG) (TLectG *l, short evS);
//////////////////////////////////////////////////////////////////////////////
// CLASSE générique de LECTURE:												//
// Cette classe est commune à la lecture des FICHIERS et des FETCH dans la	//
// base ORACLE.																//
// Les classes dérivées seront stockables dans des containers ARRAY ou LIST	//
// car dérivées elles-même de TContenu.										//
//////////////////////////////////////////////////////////////////////////////
class TMemTable;
class TLectG
{
	public:
		// FETCH ou FICHIER.
		// Rem: ce membre 'TypeLecture' est indicatif en language OBJET, car
		// en effet c'est par le jeu de l'héritage et de la virtualité que
		// l'on appelera tantôt une méthode ou l'autre. Ce champ est donc
		// facultatif.
		TYP_LECT	TypeLecture;
		// Structure d'infos générales (pointeur d'application "mère"):
		TObjRDBMS		*pGen;
		int				FirstTme;
		// Nom Symbolique de struc Lecture/ecriture: ce nom sert à retrouver
		// le bon pointeur lorsque la structure de lecture est nommée dans les
		// requêtes utilisant en entrée ses données.
		char			ReqName[10];
		// Indice de this dans 'TbLect' (tableau général des structures de
		// lecture/écriture) afin d'y accéder + rapidement lorsque une Bind
		// Variable fait référence à un objet de lecture/écriture de la liste
		// de pGen, comme préfixe de nom de bind "LectRW#nom_colonne"
		short		poslect;
		short		Nchp;		// Nombre TOTAL de champs renseignés: champs
								// de lecture "pure" ou spécifiques aux règles
								// de gestion (dans ce cas champs
								// intermédiaires ou de calcul ...)
		short		NfmtI;		// Nombre de champs Fmt en lecture (hors
								// champs générés par RdG), donc définis dans
								// le tableau des formats d'entrée.
		short		NfmtO;		// Nombre de champs Fmt en écriture, donc
								// définis dans le tableau des formats de
								// sortie.
		// Actions effectuées lorsqu'un problème de lecture survient par
		// rapport au tableau de définition des formats d'entrée:
		// Soit que le nombre de champs ne correspond pas
		// Ou que les champs sont trop long ...
		// Dans ce cas on a le choix entre générer des erreur, ou simplement
		// des warnings.
		short		NWarnErr;	// Que fait on lorsque le Nelt ne colle pas.
		short		LWarnErr;	// Que fait on lorsque le Lng ne colle pas et
								// que malgre tout il y a un Séparateur.
		struct TYPI	*FmtI;		// Tableau de format de lecture(genre .fmt)
		struct TYPO	*FmtO;		// Tableau de format d'écriture(genre .fmt)
		void		**Data;		// Structure Receptrice des données.
		int			nglu;
		// Informations sur le buffer de lignes:
		long		NbLine;		// Nombre de lignes TOTAL cumulées depuis le
								// début de lecture/écriture
		long		CurLine;	// Indice de la ligne courante dans l'ensemble
								// de toutes les lignes depuis le début
		
		//////////////////////////////////////////////////////////////////////
		// Champs spécifiques aux RUPTURES:									//
		//////////////////////////////////////////////////////////////////////
		// Tampon sauvegarde de la lecture de la ligne précédente utile dans
		// les calculs de ruptures:
		void		***SDat;
		// Tableau d'indicateur: on a un élément pour chaque évènement de Synchro.
		// Une élément n°e vaut 1 si on a chargé qq chose dans SDat pour
		// l'évènement de Synchro n°e, 0 sinon. Cela sert simplement à savoir
		// si l'on a le droit ou non de comparer Dat à SDat.
		short		LastSD[MAXEVNT];
		// Nombre de champs de rupture (si ruptures définies)
		int			NRupt;
		// Flags de Ruptures positionnés ou non selon que les champs sont
		// en rupture ou non:
		short		TbRupt[MAXRUPT];
		// Tableau contenant les positions des champs de rupture dans l'ordre
		// où ils interviennent par rapport à l'ordre "naturel": l'ordre des
		// ruptures n'est en efet pas forcément l'ordre des champs dans la
		// structure de lecture.
		short		*OrdeRupt;
		// Tableau de masques de ruptures à comparer à l'état courant
		// pour déclencher ou non des ACTIONS:
		MASK		*MaskRupt;
		// Nombre d'évènements de Ruptures à surveiller:
		short		Nevnt;
		// Tableau des Callbacks d'évènements pour chaque masque de rupture
		// vérifié (pointeurs de fonctions FCTRUPT).
		UTI_FCTRUPT	*EvnRupt;
		// Status de l'objet de lecture: OK, FIN ou KO
		short		status;
		
		//////////////////////////////////////////////////////////////////////
		// Champs spécifiques aux FILTRES:									//
		//////////////////////////////////////////////////////////////////////
		// Nombre de filtres de lecture "actifs":
		short	nfilters;
		// Liste de filtres de règles de gestion permettant de rejetter
		// Ou de traiter le façon spécifique une ligne possédant la
		// structure adéquate (contrairement aux lignes rejettés dans un
		// Loader. Ces règle typiquement, interviendront comme filtres
		// à l'écriture plutôt qu'en amont à la lecture.
		struct	wh*		Filtres[10];

		//////////////////////////////////////////////////////////////////////
		// Champs spécifiques aux LOADERS:									//
		//////////////////////////////////////////////////////////////////////
		// Arbre des conditions du SQLLoader si toutefois il est défini.
		// Racine de l'arbre syntaxique: ce champ n'est valable que pour
		// les structures de lecture participant au Loader:
		struct wh	*TreeCond;
		// Description du Champ CtLink:
		// Le champ CTLLink sert dans les structures de lecture et d'écriture
		// du LOADER:
		// Dans les structures d'écriture:
		// Lorsque l'on doit décider de transférer ou non la dernière ligne
		// lue vers le buffer d'écriture, on doit savoir quelle est la
		// structure de lecture associée pour tester le flag VRAI/FAUX issu
		// de l'analyse de l'arbre syntaxique et de la ligne lue.
		// Or pour l'instant, le Loader associe une UNIQUE structure de
		// lecture par TABLE du Loader (comme le fait ORACLE d'ailleurs).
		// Du coup, à l'analyse du fichier CTL et lorsque l'on crée les
		// structures de lecture et d'écriture du Loader, on stocke l'indice
		// de la structure de lecture associée à la structure d'écriture dans
		// la table.
		// Remarque: on aurait aussi pu procéder différement, car dans
		// la fonction CopyDatToBind, on peut avoir plusieurs sources de
		// lecture différentes pour alimenter la buffer d'écriture. On
		// a donc une boucle, qui pour chaque champ d'écriture FmtO,
		// récupère l'indice de la structure de lecture associée à la
		// colonne (expression to->FmtO[i].poslect).
		// Donc, si l'on décide que pour une table donnée du Loader, les
		// colonnes peuvent être alimentées par des sources différentes
		// (plusieurs fichiers différents par table), on pourrait se
		// passer de ce champ. MAIS alors, pour que la ligne courrante
		// doive être écrite, il faudrait tester TOUS les champs
		// verified de chaque source de lecture. De plus, il faudrait
		// une syntaxe dans le fichier CTL pour spécifier de quelle
		// source provient tel ou tel champ. En plus, il faudrait une
		// règle de SYNCHRONISATION des sources de lecture participant
		// au chargement d'une même table.
		// Dans les structures de lecture:
		// CTLLink est alors un lien vers la structure d'écriture
		// correspondante qui sert simplement à savoir quelle structure
		// d'écriture utiliser conjointement à la structure de lecture.
		TLectG	*CTLLink;
		// remarque: on a un relation (1,1) entre les structures du CTL
		// mais cela ne signifie pas que l'on ne peut pas écrire dans
		// plusieurs tables différentes avec un seul fichier. Simplement
		// on ouvre autant de fois que necéssaire le fichier en lecture.
		UTI_PFCTRG	WHEN;		// Pointeur de méthode de filtre
		FILE	*Bad;			// Fichier BAD (Bad Records)
		FILE	*Dis;			// Fichier DIS (Discarded Records)
		
		//////////////////////////////////////////////////////////////////////
		// Méthode "VIRTUELLES PURES" donc reféfinies dans les classes
		// de lecture par FICHIER ou bien par FETCH
		//////////////////////////////////////////////////////////////////////
		// Méthode de lecture des données
		virtual int		FetchOrRead() = 0;
		// Méthode d'écriture des données
		virtual short	UtiWrite(short evnS, short status) = 0;
		virtual TContenu* GetLineAddr()=0;
		TKeyObj* CopyKeys(short *tbKeyPos, short nkeys, short *tbs);
		short	 ExternalSort(short nsupport, TLectG *fluxout, long nmax);

		//////////////////////////////////////////////////////////////////////
		// Méthode de chargement d'une table mémoire que ce soit à partir d'un
		// fichier ou à partir d'un SELECT.
		// chp1 et les paramètres suivants sont les noms des champs sur
		// lesquels on veut créer un arbre d'indexation (un index mémoire AVL)
		// donc de type Binary Tree.
		TMemTable*		LoadTable(short mode, char *chp1, ...);
		short			ReadSortO(TKeyObj *MinMonoto, TMemTable **mtb, long nmax, char *chp1, short s1, ...);
		// Récupération de la définition du champ de nom 'nomchp' si il existe
		// et renvoie NULL si il n'est pas trouvé.
		UTI_TYPI*	GetFieldDef(char *nomchp, short *pos);
		void**			CopyDAT();
		TLineObj*		CopyOBJ();


		//////////////////////////////////////////////////////////////////////
		// METHODES COMMUNES donc non virtuelles, puisque la forme des données
		// est la même dans les 2 cas:
		//////////////////////////////////////////////////////////////////////
		// Méthode de calcul des Ruptures.
		short	ComputeRupt(short evnS);
		// Méthode d'initialisation de calculs de Ruptures.
		short	UtiLectInitRupt2(
				short Nevnt, MASK *MaskRupt, UTI_FCTRUPT *EvnRupt,
				short NRupt, short NCalc, ...
			);

		// Constructeur:
		TLectG(TObjRDBMS *pGen = NULL, long nbuf = 0, char *LectName="none");
		// Destructeur
		virtual ~TLectG();
		// Libération de la mémoire pour les tableaux de format IN et OUT
		void FmtIODel( );
};
//////////////////////////////////////////////////////////////////////////////
// Méthode Standard pour le filtrage des LOADER. La ligne est retenue  si
// le champ 'verifed' de l'arbre syntaxique est VRAI.
//////////////////////////////////////////////////////////////////////////////
short	StdWhen(TLectG *to, short evnS);
//////////////////////////////////////////////////////////////////////////////
// Méthodes de conversion stardard des chaînes lues en champs "typés".		//
// Ce sont ces méthodes qui sont apellées par défaut et on peut les			//
// apparenter à des règles de gestion basiques.								//
//////////////////////////////////////////////////////////////////////////////
short	StdConvLong(TLectG *pTLect, short elt);
short	StdConvInt(TLectG *pTLect, short elt);
short	StdConvChar(TLectG *pTLect, short chp);
short	StdConvDouble(TLectG *pTLect, short elt);
//////////////////////////////////////////////////////////////////////////////
// Classe de LECTURE générique dans le cadre du module d'accès aux SGBD et	//
// basé sur la lecture/écriture de FICHIERS.								//
// Comme cette classe dérive de la classe TLectG mais aussi de la classe	//
// TFichier, on a plus besoin de déclarer un membre de classe TFichier à	//
// l'intérieur de la classe ci dessous.										//
// Simplement, le constructeur de la classe TLectF appelera à la fois le	//
// constructeur de la classe TLectG et celui de la classe TFichier.			//
//////////////////////////////////////////////////////////////////////////////
class TLectF : public TLectG , public TFichier
{
	public:
		long		SeekPos;		// Position dans le fichier pour "tris externes"
		long		NlHead;			// Nombre de lignes à sauter en début de
									// fichier pour tenir compte d'une
									// éventuelle entête.
		short		Option;			// options de lecture sous forme de bits
		// Tampons de lecture:
		char		*tampon;
		char		*buffer;
		// PRECISION de la Méthode virtuelle de lecture (FICHIER)
		virtual int FetchOrRead();
		
		virtual TContenu* GetLineAddr();

		// PRECISION de la Méthode virtuelle d'écriture dans un FICHIER
		// (non définie pour l'instant)
		virtual short UtiWrite(short evnS, short status);
		// Méthode spécifique d'initialisation de la pseudo-structure de
		// pointeurs dans le cas FICHIER
		int	InitStruc(short evn);
		// Méthode spécifique de lecture/extraction d'une ligne de données
		// à destination de la pseudo-structure
		int		ReadLine();
		// CONSTRUCTEURS pour l'objet de lecture de type FICHIER:
		TLectF();
		TLectF(
			char		*fic,
			TObjRDBMS	*ppGen,
			short		pNfmtI,
			short		pNchp,
			UTI_TYPI	*pFmtI,
			long		NlHead = 0,
			char*		LectName="none",
			char*		ficmode = "r",
			short		option=0,
			UTI_TYPO	*pFmtO = NULL,
			short		pNfmtO = 0);
		// DESTRUCTEUR
		virtual ~TLectF();
};
////////////////////////////////////////////////////////////////////////////////
// Classe deLECTURE du SGBD:
// Dérive en même temps de TLectG et de TCursor
////////////////////////////////////////////////////////////////////////////////
class TLectB : public TLectG, public TCursor
{
	public:
		char		*RowId;		// Champs correswpondant à SeekPos dans
								// TLectG et sevant aux tris externes
								// Voire fonction virtuelle GetLineAddr

		// Gestion des connexions multiples: n° de la connexion correspondant
		// à l'objet de lecture courrant:
		short		cnx;
		// Le paramètre MODE indique ce que l'on doit faire lorsqu'une
		// ligne est rejettée à cause d'une ERREUR ORACLE. On peut:
		// - Reprendre le chargement à la ligne suivante de celle ayant
		//   provoqué l'erreur.
		// - Arrêter tout.
		// - Continuer simplement en rejettant le buffer contenant la
		//   C'est alors tout le buffer courrant qui sera DUMPE dans le
		//   fichier BAD.
		short	MODE;
	// PRECISION de la Méthode virtuelle de lecture du SGBD
	virtual int FetchOrRead();

	virtual TContenu* GetLineAddr();

	// PRECISION de la Méthode virtuelle d'écriture dans le SGBD
	virtual short UtiWrite(short evnS, short status);
	// PRECISION de la Méthode d'initialisation de la pseudo-structure (BD)
	int	InitStruc(short evn);
	// Méthode spécifique de transfert de différentes parties des lignes
	// de différentes pseudo-structure issues de diverses sources de lecture
	// FICHIERS et/ou SGBD en entrée, vers le buffer d'écriture à destination
	// du SGBD. Donc n'existe que pour la présente classe
	short CopyDatToBind(short evnS);
	// Méthode spécifique d'écriture du buffer dans la BD
	short LectWriteLine();
	// Méthode spécifique de transfert d'un bloc de lignes (BD) vers le buffer
	int LectFetchLine();
	// Méthode spécifique de copie de la pseudo-structure vers la pseudo-structure "précédente"
	short CopyDatToPrev(short i, short evn);
	// CONSTRUCTEURS:
	TLectB();
	TLectB(		 TConnection	*conn,
				 TObjRDBMS	*ppGen,
				 char			*DynStmt,
				 char			*RqName,
				 int			n);
	// DESTRUCTEUR:
	virtual ~TLectB();
};
// Méthode "globale" de copie des données de formattage paramètre 'FmtI'
// dans l'objet 'to' avec 'n' éléments à copier
UTI_TYPI *FmtICopy(UTI_TYPI *to, UTI_TYPI *FmtI, short n);
UTI_TYPO *FmtOCopy(UTI_TYPO *to, UTI_TYPO *FmtO, short n);

//////////////////////////////////////////////////////////////////////////////
//							SYNCHROS										//
//////////////////////////////////////////////////////////////////////////////
// definition d'un type pointeur sur fonction de comparaison pour synchro	//
// qui doit renvoyer 1=synchro 0=inférieur.									//
// La fonction compare deux TLectG* dont l'un est le maitre. On passe des	//
// indices qui sont des n° de sources de lecture.							//
//////////////////////////////////////////////////////////////////////////////
typedef short	(*UTI_FCTSYNC)(TSynchro *S, short i, short j);
//////////////////////////////////////////////////////////////////////////////
// Fonction standarde de comparaison de 2 champs.							//
//////////////////////////////////////////////////////////////////////////////
short StdCmp(TSynchro *S, short i, short j);
//////////////////////////////////////////////////////////////////////////////
// Action de l'évènement: prend une information de synchro. Comme cette		//
// dernière possède les pointeurs de lecture ainsi donc que les structures	//
// de lecture... elle est à même de déclencher par exemple l'écriture des	//
// données lues (et éventuellement modifiées) dans un fichier...			//
//////////////////////////////////////////////////////////////////////////////
typedef short	(*UTI_FCTACTI)(class TSynchro *S);


//////////////////////////////////////////////////////////////////////////////
// Definition d'un type de donnee pour les évènements de SYNCHRO			//
// Un évènement est un tableau de Sy->ns triplet au maximum	où chaque		//
// triplet contient:														//
// - l'indice de la source n°i												//
// - l'indice de la source n°j												//
// - la valeur du flag pour ce couple (SYNCHRO, SYNCINF, SYNCSUP).			//
// Ce tableau est une matrice carré de relations entre les différentes		//
// structures de lecture et n'a d'importance que pour sa partie située sous //
// la diagonale de la matrice. En effet si i < j alors j > i, si i=j j=i ..	//
//////////////////////////////////////////////////////////////////////////////
typedef struct TRIPLET{
	short	est;
	short	flg;		// Valeur flag: (SYNCHRO, SYNCINF, SYNCSUP)
	short	avec;
} UTI_TRIPLET;
//////////////////////////////////////////////////////////////////////////////
// Evènement de Synchro. Un "triplet" 'source' 'relation' destination,		//
// déclenche une action DoEvnt, si celle-ci est active.						//
//////////////////////////////////////////////////////////////////////////////
typedef struct EVNT{
	UTI_TRIPLET	*lsflag;
	UTI_FCTACTI	DoEvnt;		/* Pointeur d'action déclenchée					*/
	short		IsActiv;
} UTI_EVNT;
//////////////////////////////////////////////////////////////////////////////
// CLasse de SYNCHRO entre N sources de lecture FETCH ou Fichier avec ou	//
// sans séparateurs).														//
//////////////////////////////////////////////////////////////////////////////
class TSynchro : public TObjDB
{
	public:

	TLectG		*ToSync[MAXSYNC];				// Table sources à synchroniser
	UTI_FCTSYNC	TbCmpS[MAXSYNC][MAXSYNC];	// Table méthodes de comparaison
	short		IsSync[MAXSYNC][MAXSYNC];	// Table indicateurs de synchro
	short		ns;							// nombre de sources
	UTI_EVNT	*Events;					// tableau d'évènements
	short		NEvts;						// Nombre d'évènements à surveiller
	short		SyState[MAXSYNC];			// Table des indicateurs d'état
											// des sources de lecture FIN, KO..
	// Tableau des états de chaque évènements de la synchro
	// 1: vérifié 0 :non vérifié
	short		EvState[MAXEVNT];
	// Nombre de champs de synchro pour les synchros simples (sans ruptures)
	short		nchps;

	// Indice des champs de synchro:
	// Pour chaque source, on l'indice de chaque colonne participant
	// à la synchro: exe codbanqu est le n°0 dans la sorce 1 mais le
	// n°2 dans la seconde...
	short		IChps[MAXSYNC][MAX_CHSY];
	// Facon de traiter les comparaisons contenant des NULL:
	short		null_on;

	/// DEBUT VOIRE SUPPPRIMER ??!!
	short		Option;
	/// FIN VOIRE SUPPRIMER

	// Reférence à l'objet de travail sur la Base (pour facilité d'accès)
	TObjRDBMS	*rGen;

	// Constructeur:
	TSynchro();
	TSynchro (TObjRDBMS *pGen, short nsrc, short Options, TLectG *l1, UTI_FCTSYNC f1,...);
	TSynchro (TObjRDBMS *pGen, short nsrc, short nchp, short Options, TLectG *l1,...);
	TSynchro (TObjRDBMS *pGen, short Options, short nsrc, short nchp,...);
	// Destructeur
	virtual ~TSynchro();
	// Mise à jour des relations entre sources après lecture
	short MajRel();
	// Initialisation de la Synchro
	short SyncInit ();
	// Recherche du + petit élément
	short SyncFindSmall();
	// Réactivation des évènements
	short SyncReactiv(short small);
	// Fonction principale de Synchronisation:
	short Synchronize();
};
//////////////////////////////////////////////////////////////////////////////
// Fonction utilitaires sur chaînes de caractères:							//
//////////////////////////////////////////////////////////////////////////////
char	*Sup_TBRC(char	*st);	// Suppression des Retour chariots tabulations
char	*Sup_Trim(char	*st);	// Enlever les blancs à droite/gauche
char	*Upper(char	*st);		// Mise en majuscules
char	*Lower(char	*st);		// Mise en minuscules
void	err_report(FILE *file, text *errmsg, sword func_code);
void	myfflush(); 



//////////////////////////////////////////////////////////////////////////////
// Classe d'Index mémoire pour accéder aux infos d'une table mémoire		//
//////////////////////////////////////////////////////////////////////////////
class	TMemIndex : public TObjDB
{
	public:
		char	*colonne;	// Colonne de la structure de lecture sur laquelle
							// repose l'index (single column index)

		TGBTree	*Index;
		TMemIndex(char *col){
			colonne	=	col;
			Index	=	new TGBTree();
		};

		~TMemIndex(){
			if (Index) delete Index;
		};
};
//////////////////////////////////////////////////////////////////////////////
// Classe définissant une Table mémoire:									//
// Celle-ci est chargée:													//
// - Soit par un SELECT.													//
// - Soit par la lecture des lignes dans un Fcihier.						//
//																			//
// On crée un Arbre d'indexation par champ voulu lors de l'appel à la		//
// méthode LoadTable de la classe TLectGen qui liste les noms de champs		//
// pour lequels on veut une indexation.										//
// Ces indexs sont stockés dans une liste nommée LstAVL.					//
// On crée une liste de lignes "mémoire" LstLig qui est une liste dans		//
// laquelle il y a un tableau de pointeur par ligne.						//
//////////////////////////////////////////////////////////////////////////////
class	TMemTable : public TObjDB
{
	public:
		TGBTree	*Idx;			// Index général pour les external sorts
		TList	*LstAVL;		// Liste de TMemIndex
		short	*TbFieldsPos;	// Tableau des indices des champs sur lesquels
								// les arbres d'indexation sont créés.
		TList	*LstLig;		// Liste de tableaux de pointeurs représentant
								// chacun une ligne, chaque tableau de
								// pointeurs est au format habituel des lecture
		TLectG	*reflec;		// Pointeur de référence à la structure de
								// lecture ayant servi au chargement et
								// permettant d'avoir la définition (nom et
								// type de chaque champ).
								// Cela est indispensable par la suite pour
								// effectuer des recherches dans la liste, ou
								// encore tout simplement savoir comment
								// afficher ou accéder aux divers champs de
								// chaque ligne.
		CString	name;
		short	Mode;			// MEMVOID ou MEMOBJE

		TMemTable(short mode = MEMVOID, CString nomtable="tbl mem sans nom");
		~TMemTable();
		TList* FindLine(short OR, int nchp, char *chp1, ...);
};

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
class	TColumn : public TObjDB
{
	public:
		char	*column_name;
		char	*data_type;
		double	*data_length;
		double	*data_precision;
		double	*data_scale;
		char	*nullable;
		double	*column_id;
		char	*data_default;
};

/****************************************************************************/
typedef struct IDX_COL{
	char	*index_owner;
	char	*index_name;
	char	*table_owner;
	char	*table_name;
	char	*column_name;
	long	*column_position;
	double	*column_length;
}UTI_COL_IDX;
/****************************************************************************/
typedef struct CTR_COL{
	char	*owner;
	char	*constraint_name;
	char	*table_name;
	char	*column_name;
	long	*position;
}UTI_COL_CTR;

char	*LTrim(char *desti, char *src);
char	*RTrim(char *desti, char *src);
char	*STrim(char *desti, char *src, char *filter);
char	*TTrim(char *desti, char *src, char *filter);
char	*XTrim(char *desti, char *src, char *filter);

// Fonction de TEST de la SYNCHRO/RUPTURE
short Test6(TObjRDBMS	*pGen);


int toto_main(TObjRDBMS	*DBapp);
int Test_Synchro(TObjRDBMS	*pGen);
