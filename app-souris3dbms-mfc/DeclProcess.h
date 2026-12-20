#ifndef DECL_PROCESS
	#define DECL_PROCESS
#endif


#define	N_RESERVED_WORDS	9
char *RESERVED_WORDS[N_RESERVED_WORDS] = {
	"for",
	"while",
	"if",
	"else",
	"switch",
	"case",
	"return",
	"break",
	"continue"
};

#define	N_PREDEFIN_TYPES	7
char *PREDEFIN_TYPES[N_PREDEFIN_TYPES] = {
	"int",
	"short",
	"long",
	"float",
	"double",
	"char",
	"void"
};

#define	N_UNARY_OPERATOR	16
char *UNARY_OPERATOR[N_UNARY_OPERATOR] = {
	"|",
	"!",
	"^",
	"!",
	"&",
	"~",
	"->",
	">>",
	"<<",
	".",
	"-=",
	"+=",
	"*=",
	"/=",
	"--",
	"++"
};

#define	N_BNARY_OPERATOR	11
char *BNARY_OPERATOR[N_BNARY_OPERATOR] = {
	"||",
	"!=",
	"==",
	":=",
	"+",
	"-",
	"*",
	"/",
	"=",
	"<",
	">"
};

// Ponctuation (les ponctuation servent aussi de délimiteurs/ séparateurs)
#define	N_PONCUATI_TYPES	8
char *PONCUATI_TYPES[N_PONCUATI_TYPES] = {
	";",
	":",
	"}",
	"{",
	"]",
	"[",
	")",
	"("
};
// Délimiteurs, ou séparateurs:
#define	N_SEPARATOR	4
char *SEPARATOR[N_SEPARATOR] = {
	" ",
	"\t",
	"\n",
	","
};
// Flags définissant la nature de l'élément syntaxique:
#define		ISA_WORD	1		// c'est un mot réservé
#define		ISA_TYPE	2		// c'est un type de donnée
#define		ISA_FUNC	4		// c'est une fonction/procédure
#define		ISA_BOPE	8		// c'est un opérateur Binaire
#define		ISA_UOPE	16		// c'est un opérateur Unaire
#define		ISA_VARS	32		// c'est une variable
#define		ISA_IDEN	64		// c'est un identificateur mais on ne sait
								// pas encore de quel type
#define		ISA_PONC	128		// c'est un Ponctuateur
#define		ISA_SEPA	256		// c'est un Séparateur
#define		ISA_CONS	512		// c'est une constante

// Précision quant à la constante:
// Dans la 1ère phase d'analyse sémantique, on peut quand
// même distinguer les ocnstantes chaînes délimitées avec
// des "", des constantes caractères délimitées avec des ''
// les autres étant des constantes numériques même si on ne
// sait pas encore quel type exact leur affecter
// Soit on prévoiera un champs supplémentaire dans la classe
// TSemantic, ou bien on codera de nouvelles valeurs
#define		ISA_NUM		1024	// c'est une constante numérique
#define		ISA_CHA		2048	// c'est une constante caractère
#define		ISA_STR		4096	// c'est une constante chaîne


//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// Définition des particularités des Nodes et Arcs d'un graphe grammatical.	//
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
#define		META		1
#define		UNIT		2
#define		DEF_BEHAVE	1

char	*CharIdentifier = "abcdefghijklmnopqrstuvwxyz1234567890_";
char	*ConstBeginning = "1234567890.\"'";
char	*StatementEnding= ";\n\13";
// Visiblement ponctuation possèdera aussi des opérateur
// en fait c'est tout ce qui est séparateurs par opposition aux délimiteurs (' ', \t ...)
char	*CharPonctuation	= ":}{][()*,=<>+-";
int titi=0;

#define	BLOCK_BEGIN	"{"
#define	BLOCK_END	"}"

// et OK à 0 comme d'habitude
#define	AMBIGUOUS	1
#define	NOTFOUND	2
#define	ENDSTAEM	3

//////////////////////////////////////////////////////////////////////////////
// Attributs de Nodes:														//
//////////////////////////////////////////////////////////////////////////////
#define META_NODEP	1		// déclaration d'un MétaNode "Père"
#define META_NODEF	1		// déclaration d'un MétaNode "Fils"
#define SMPL_NODEP	2		// déclaration d'un node simple "Père"
#define SMPL_NODEF	2		// déclaration d'un node simple "Fils"
//////////////////////////////////////////////////////////////////////////////
// Attributs de Arcs: ce sera un combinaison logique binaire				//
// de l'attribut du Node de départ et de celui du Node d'arrivée			//
// Exemple: un arc allant d'un MeétaNode vers un MétaNode					//
// sera META_NODEP | META_NODEF soit:										//
// 00000001 | 00000010 = 00000011 (soit 3)									//
// On pourra de plus effectuer tout type d'opérations logiques				//
// du type if (ProprieteArc | META_NODEP) ... qui équivaut à				//
// Si l'arc commence par un MétaNode (le 'P' signifie "père")				//
// ou expl if (ProprieteArc | META_NODEF) ... qui équivaut à				//
// Si l'arc finit par un MétaNode (le 'F' signifie "fils")					//
// etc ...																	//
// Combinaisons des attributs des Nodes de départ (P = Pères) et			//
// des attributs des Nodes d'arrivée (F = Fils)								//
//																			//
// Par dessus cela on aura aussi l'ajout LOGIQUE de 2 constantes:			//
// Soit IS_FOLOW_BY															//
// Soit IS_A_OR_ISA															//
//////////////////////////////////////////////////////////////////////////////
#define IS_FOLOW_BY		16
#define	IS_A_OR_ISA		32
#define	UDEF_NODEP		128		// Node Père non identifié
#define	UDEF_NODEF		256		// Node Fils non identifié

// Combinaisons différente de l'état de base pour les  Arcs
#define	META_META	META_NODEP | META_NODEF
#define	META_SMPL	META_NODEP | SMPL_NODEF
#define	SMPL_META	SMPL_NODEP | META_NODEF
#define	SMPL_SMPL	SMPL_NODEP | SMPL_NODEF
#define	SMPL_UDEF	SMPL_NODEP | UDEF_NODEF
#define	UDEF_UDEF	UDEF_NODEP | UDEF_NODEF
#define	META_UDEF	META_NODEP | UDEF_NODEF


