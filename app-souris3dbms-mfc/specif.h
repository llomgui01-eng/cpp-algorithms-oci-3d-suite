//////////////////////////////////////////////////////////////////////////////
//					DIVERS TESTS --> et FIN									//
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// Définition d'un loggin des test "spécifique".							//
//////////////////////////////////////////////////////////////////////////////
char *username = "USER_DEMO";
char *password = "PASSWORD_DEMO"; 
char *descript = "ORCL_DEMO"; 


char *username2 = "USER_DEMO";
char *password2 = "PASSWORD_DEMO"; 
char *descript2 = "ORCL_DEMO"; 

//////////////////////////////////////////////////////////////////////////////
// Requête exemple à supprimmer ultérieurement de ce fichier.				//
//////////////////////////////////////////////////////////////////////////////
const text *seldept = (text *) "SELECT dname FROM dept WHERE deptno = :1"; 



short Evnt1(TSynchro *S);
short Evnt2(TSynchro *S);
UTI_TRIPLET	E1tri[2] = {{0, SYNCINF, 1}, {1, SYNCSUP, 0}};
UTI_TRIPLET	E2tri[2] = {{0, SYNCHRO, 1}, {1, SYNCHRO, 0}};
UTI_EVNT EVN[2] ={
	{E1tri,	Evnt1,	ISACTIV},
	{E2tri,	Evnt2,	ISACTIV}
};

//////////////////////////////////////////////////////////////////////////////
// Types de données spécifiques pour tests.									//
//////////////////////////////////////////////////////////////////////////////
typedef struct{
	long	*chp1;
	char	*chp2;
	char	*chp3;
	char	*chp4;
}TFic1;
//////////////////////////////////////////////////////////////////////////////
typedef struct{
	long	*deptno;
	char	*Dname;
	char	*Loc;
}Tldb1;
UTI_TYPI	FmtIFic[4]=
{
	{0, 0, ORA_INT,	10,	StdConvLong,		"|",			"deptno",	0},
	{0, 0, ORA_STR,	14,	StdConvChar,		"|",			"dname",	0},
	{0, 0, ORA_STR,	13,	StdConvChar,		"|",			"loc",		0},
	{0, 0, ORA_STR,	13,	StdConvChar,		NULL,			"nb",		0}
};

#define	NRUPT	3
short ORDERUPT[NRUPT] = {0, 1, 2};
#define NEVNRUPT	8

/* Rem: la première des conditions RUPTOR verifiée courcircuite les suivantes:	*/
/* donc on a intérêt à la mettre en fin si on veut déclencher les évènement		*/
/* précédents:																	*/
/* Rem: la rupture sur guicht netrîne la rupture sur compte=> on réduit le		*/
/* nombre de cas et le CALLBACK de guicht appelera le CALLBACK de compte.		*/
	/* CODBANQU			CODGUORI			NUMCOMPT				*/
	/* --------			--------			--------				*/
	/* FALSE			FALSE				TRUE					*/
	/* Changement de guichet:										*/
	/* ---------------------										*/
	/* CODBANQU			CODGUORI			NUMCOMPT				*/
	/* --------			--------			--------				*/
	/* TRUE				FALSE				FALSE					*/
	/* FALSE			TRUE				FALSE					*/
	/* TRUE				TRUE				FALSE					*/
	/* FALSE			TRUE				TRUE					*/
	/* TRUE				FALSE				TRUE					*/
	/* TRUE				TRUE				TRUE					*/
	/* Incrémentation simple:										*/
	/* ---------------------										*/
	/* CODBANQU			CODGUORI			NUMCOMPT				*/
	/* --------			--------			--------				*/
	/* TRUE				FALSE				FALSE					*/

MASK MASKRUPT[NEVNRUPT] ={
	{RUPTOF, RUPTOF, RUPTON},	// Cas des rupture compte seulement

	{RUPTOF, RUPTON, RUPTOF},	// Cas rupture guichet=>compte
	{RUPTOF, RUPTON, RUPTON},

	{RUPTON, RUPTOF, RUPTOF},	// Cas rupture banque=>guichet=>compte
	{RUPTON, RUPTON, RUPTOF},
	{RUPTON, RUPTOF, RUPTON},
	{RUPTON, RUPTON, RUPTON},

	{RUPTOF, RUPTOF, RUPTOF}	// Aucune rupture mais sommation/comptabilisation
};
// Les 8 cas de ruptures rencensés se résument à 3 Actions de CallBacks
short CallOnRuptCompt(TLectG *l, short evS);
short CallOnRuptGuich(TLectG *l, short evS);
short CallOnRuptNone (TLectG *l, short evS);
// Corespondance entre les évènements et les 3 actions
UTI_FCTRUPT EVNRUPT[NEVNRUPT] = {
	CallOnRuptCompt,

	CallOnRuptGuich,
	CallOnRuptGuich,
	CallOnRuptGuich,
	CallOnRuptGuich,
	CallOnRuptGuich,
	CallOnRuptGuich,

	CallOnRuptNone
};
// Type de structure descriptive (sert uniquement en cas de debug pour accéder
// de façon claire aux variables de calcul)
typedef struct{
	long	*codbanqu;				//	N5
	long	*codguori;				//	N5
	char	*numcompt;				//	C11
	char	*codvareg;				//	C12
	double	*nbrtival;				//	Dbl
	// Variables calculées
	double	*TOT00nbrtival;			// total nbrtival		niveau hierarchique 0
	double	*TOT01nbrtival;			// total nbrtival		niveau hierarchique 1
	long	*TOT02codguori;			// comptage codguori	niveau hierarchique 0
}TypeA;

// Définition de la SYNCHRO associée à le Synchro/Rupture
short EvntA(TSynchro *S);
short EvntB(TSynchro *S);
UTI_TRIPLET	EAtri[2] = {{0, SYNCINF, 1}, {1, SYNCSUP, 0}};
UTI_TRIPLET	EBtri[2] = {{0, SYNCHRO, 1}, {1, SYNCHRO, 0}};
#define NEVNT2 2
// Remarque: les évènements de synchro doivent être définis (obligatoire)
// Par contre on aurait pu laisser les CallBacks de Synchro à NULL car ils
// sont vides, les calculs étant pris en charge par les CallBacks de Rupture
UTI_EVNT EVN2[2] ={
	{EAtri,	EvntA,	ISACTIV},
	{EBtri,	EvntB,	ISACTIV}
};
