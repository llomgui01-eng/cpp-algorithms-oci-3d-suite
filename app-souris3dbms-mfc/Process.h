//////////////////////////////////////////////////////////////////////////////
// MODULE d'analyse de Syntaxe et programmes								//
//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// Inclusion de la librairie commune d'objets "maison".						//
//////////////////////////////////////////////////////////////////////////////
#ifndef CLASSB
	#include "classb.h"
#endif

#ifndef SOURISDOC
	#include "sourisdoc.h"
#endif
#define SOURISDOC

//////////////////////////////////////////////////////////////////////////////
// Définition du flag de non duplication de l'inclusion.					//
//////////////////////////////////////////////////////////////////////////////
#define PROCESS
//////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <string.h>


//////////////////////////////////////////////////////////////////////////////
// Instruction individuelle ou bloc d'instructions.
//////////////////////////////////////////////////////////////////////////////
class TStmt :  public TContGen
{
	public:
		TStmt(){;};
		~TStmt(){;};
		virtual short	Execute(void	*params){return OK;};
};
//////////////////////////////////////////////////////////////////////////////
// Instruction individuelle.												//
// Une instruction individuelle est définie comme compris entre instruction	//
// précédente et le prochain ';' de ponctuatioon.							//
// Une instruction individuelle sera définie par un arbre syntaxique de		//
// pseudo-code (donc précompilé), qu'il suffira de "dérouler" pour en venir	//
// "à bout".																//
//																			//
// Typiquement, une instruction individuelle peut être:						//
// - Une affectation,														//
// - Une instruction de contrôle (if, else, switch, case ...).				//
// - Une itération (for, while ...)											//
// - Une déclaration: selon la phylosophie du programme, on peut ou non		//
//   assimiler une déclaration à une instruction (à voir).					//
//																			//
// Remarque: en général, une instruction est délimitée par des ";".			//
// L'instruction courrante commence après le dernier ";" et finit juste		//
// avant le ";" suivant.													//
// Cependant, si l'on considère qu'une boucle 'for' est une instruction, on	//
// remarque qu'il existe entre les parenthèses du code d'initialisation,	//
// des "sous-instructions", qui également finissent pas des ";".			//
//																			//
// Comment représenter cela ?												//
// for (<structure de contrôle>) <instruction;>								//
//																			//
// <instruction;> peut être:												//
// Une instruction simple, terminée par un ";", ou bien un bloc contenant	//
// une ou + d'instructions élémentaires terminées par des ";".				//
// {																		//
//		instr1;																//
//		instr2;  ...														//
// }																		//
// <strcuture de contrôle> est définie par:									//
//																			//
// (<Initialisation;> <évaluation;> <réaction:>) avec:						//
// - Initialisation est une instruction (en général une affectation)		//
// - Evaluation est une instruction également, mais renvoyant une			//
//   expression logique. Exemple: i <= 100;									//
// - Réaction: i++; est aussi une instruction en général d'incrémentation	//
//   ou d'affectation.														//
//																			//
// DONC, en conclusion, une structure de boucle est bien une instruction	//
// élémentaire dans la mesure où ce n'est pas un bloc, mais on peut avoir	//
// comme instruction répétée, un { ...}.									//
//																			//
// Peut être faudrait-il alors faire une distinction entre structures de	//
// contrôle et instructions élémentaires (à voir).							//
//////////////////////////////////////////////////////////////////////////////
class TStmtI :  public TStmt
{
	public:
		TGraphe	*SyntaxTree;	// Arbre syntaxique "précompilé" pseudo-code

		TStmtI();
		~TStmtI();
		// Variante d'exécution d'un seul statement unitaire
		virtual short	Execute(void	*params);
};
//////////////////////////////////////////////////////////////////////////////
// Instruction multiple.													//
// Un bloc est défini par un ensemble de statements unitaires compris entre	//
// les ponctuations '{}' ou encore ','										//
// Un bloc est un tableau de n instructions élémentaires de pseudo code,	//
// donc de classe TStmtI, exécutées séquentiellement.						//
//////////////////////////////////////////////////////////////////////////////
class TStmtM :  public TStmt
{
	public:
		TList	*Stmts;		// Container de statements unitaires

		TStmtM();
		~TStmtM();

		// Variante d'exécution d'un statement BLOC ou multiple
		virtual short	Execute(void	*params);
};
//////////////////////////////////////////////////////////////////////////////
// Cette CLASSE sert à décrire les éléments de base constituant des			//
// instructions simples ou complexes, ou encore des déclarations ...		//
// Cette forme de représentation du code source n'est pas encore compilée,	//
// ni exécutable. C'est simplement que chaque mot, opérateur, ponctuation ..//
// a été identifié et classifié.											//
//																			//
// Une fois tout le code source analysé sous forme d'éléments sémantiques	//
// de base, on peut effectuer l'analyse Syntaxique.							//
// Les éléments sémantiques sont stockés en liste sous forme de "phrases".	//
// Chaque phrase est une liste d'éléments sémantiques de base.				//
// Une phrase peut être terminée par un ou plusieurs symboles, dont bien	//
// évidemment le ";".														//
//																			//
// La donnée membre type donne une indication générale sur le type d'élément//
// sémantique: par exemple "variable" ou "Identificateur", ou encore		//
// "Constante" etc...														//
// Par contre, l'élément sémantique ne stocke pas son type précis à savoir	//
// si la Constante, ou bien l'Identificateur est une entier, ou bien une	//
// chaîne de caractères ...													//
// En effet, c'est dans le Dictionnaire des constantes, où l'on a pris soin	//
// d'ajouter les constantes trouvées, que l'on stockera le détail du type	//
// correspondant à l'élément Sémantique. Par exemple, la constante 4,		//
// qui est une constante numérique, générera plusieurs éléments Sémantiques	//
// de base dans les instructions:											//
// char toto[3][4];															//
// ....																		//
// int i = 4;																//
//																			//
// On aura 2 éléments sémantiques de base qui valent 4: constante (code 512)//
// dans leur Phrase respective. Par contre, il est inutile de créer 2 fois	//
// la même constante numérique dans le Dictionnaire des constantes (c'est	//
// même déconseillé pour les recherches). Donc, du coup, on aura un seul	//
// élément de dictionnaire des constantes, qui vaudra "4" comme clé de		//
// recherche, MAIS qui aura, (entre autres), un attribut type=ISA_NUM=1024	//
// qui lui précisera définitivement le type de la constante générale:		//
// ISA_CONST=512.															//
//																			//
// REMARQUE: l'adresse du TKeyObj RefKey, donne un accès direct à la clé	//
// du DICO où figurent les informations détaillées concernant l'émlément	//
// Sémantique concerné.														//
// L'élément RefTree est simplement l'adresse du TGenTree contenant cette	//
// clé, car on a pas de lien direct entre un TKeyObj et son TGenTree* de	//
// 'père' (pour des raisons évidentes d'économie).							//
//////////////////////////////////////////////////////////////////////////////
class TSemantic : public TContGen
{
	public:
		short		type;		// Type d'élément (type, function...)
		TKeyObj		*RefKey;	// Référence clé dans l'arbre
		TGenTree	*RefTree;	// Réference Arbre
		CString		contenu;	// valeur: 'char', 'toto', '='

		// Constructeur
		TSemantic(short t, TKeyObj	*rkey, TGenTree	*rtree,	CString val);
		// destructeur
		virtual ~TSemantic();
};
//////////////////////////////////////////////////////////////////////////////
// CLASSE définissant les attributs "Sémantiques" d'un élément de			//
// Dictionnaire qui peut être:												//
// - Le dictionnaire des Constantes.										//
// - Le dictionnaire des Identificateurs.									//
//   (de fonctions, de variables ...)										//
//																			//
// Bien entendu, pour les éléments de dictionnaire, non créés dynamiquement	//
// mais extraits du MétaLangage (par exemple les instructions, for else...)	//
// On a pas besoin d'attributs supplémentaires en tout cas pas au niveau	//
// des DICO si ce n'est à l'extrème limite au niveau des Phrases sémantiques//
// (occurences du DICO).													//
//																			//
// Cette classe est utilisée comme attribut (optionnel) associé à la clé de	//
// l'arbre binaire de recherche (DICO).										//
//																			//
// REMARQUE: ce n'est pas encore sûr, mais il peut être intéréssant, pour	//
// chaque élément que l'on crée dans un DICO (constantes par exemple),		//
// d'avoir un accès rapide aux éléments sémantiques qui dépendent de cet	//
// élément. Par exemple, si une constante est utilisée 4 fois dans un code	//
// source, il peut être intéréssant de retrouver rapidement sans "scanner"	//
// les 4 éléments sémantiques qui y font référence.							//
// Peut être ce ne sera pas à ce niveau que cela sera nécéssaire, mais au	//
// niveau du concept "Instruction" (étape suivante dans l'analyse) par		//
// opposition au concept élément Sémantique, mais on verra plus tard.		//
//////////////////////////////////////////////////////////////////////////////
class TTokenAtt : public TContGen
{
	public:
		short		type;		// Type détaillé (entier, chaîne, function...)
		short		OrigType;	// Type d'origine si CAST

		TList		*Semantics;	// Liste TSemantics, ref à cet elt de DICO

		// Constructeur
		TTokenAtt(short t);
		// destructeur
		virtual ~TTokenAtt();
};
//////////////////////////////////////////////////////////////////////////////
// Classe définissant un process (programme, fonction ...)					//
// Celle-ci comporte notamment:												//
// - Un dictionnaire de variables: DicoVARS. Celui-ci comportera les vars	//
//   locales, ains que les variables dont la portée est accessible donc		//
//   "visibles". Il faut noter que une variable peut figurer dans la liste	//
//   de plusieurs process (par exemple une globale figurera en référence	//
//   dans toutes les listes).												//
// - Un dictionnaire qui sera STATIQUE (donc commun à tous les sous-process)//
//   des mots réservés: DicoWORD											//
// - Un dictionnaire qui sera STATIQUE (donc commun à tous les sous-process)//
//   des opérateurs: DicoOPER												//
// - Un dictionnaire des process acessibles depuis le process courrant en	//
//   en fonction de la "portée" ou "visibilité" de ces process: DicoFUNC.	//
// - Une "Pile" servant à l'exécution des instruction et sous-programmes du	//
//   process ou sous-process courrant: Stack.								//
//////////////////////////////////////////////////////////////////////////////
class TGrammaire;
class TProcess : public TContGen
{
	public:

		TProcess();
		~TProcess();

		TGBTree		*DicoIDEN;	// Identificateurs en attendant +
		TGBTree		*DicoCONS;	// Constante
		TGBTree		*DicoVARS;	// Variables
		TGBTree		*DicoWORD;	// Mots réservés
		TGBTree		*DicoBOPE;	// Opérateurs Binaires
		TGBTree		*DicoUOPE;	// Opérateurs Unaires
		TGBTree		*DicoFUNC;	// Fonctions/procédures sous programmes ...
		TGBTree		*DicoTYPE;	// types prédéfinis
		TGBTree		*DicoSEPA;	// séparateurs
		TGBTree		*DicoPONC;	// ponctuations

		TPile		*Stack;		// Pile

		TList		*Statements;// Liste (ou peut être mieux TArrO) d'instructions
								// unitaires ou encore de blocs d'instructions du
								// process ou de la sous-fonction

		TGrammaire	*Gram;		// Arbres syntaxiques

		// Liste d'éléments unitaires composants l'instruction ou
		// "phrase courante". On les stocke en liste, car il faut pouvoir
		// re parcourrir la phrase à nouveau, sans avoir perdu des éléments
		// ni être obligés de réanalyser la phrase.
		// Chaque élément est composé:
		// du texte:		'char'
		// de son type:		type de variable
		// Par exemple, dans la phrase char unchar = 't';
		// on a les éléments suivants:
		//
		// char			type de variable		Arbre des types
		// unchar		identificateur			Arbre des identificateurs (ajouté)
		// =			opérateur				Arbre des opérateurs
		// 't'			constante caractère		Arbre des constantes (ajouté)

		// Donc en fait, phrase est une liste de liste
		TList	*Phrase;
		long	line;

		// Liste "chaîne" de nodes "étapes" d'analyse
		// qui permettent ensuite de "compiler l'instruction
		// à la sortie de la fonction récursive de comparaison
		// de la syntaxe à l'arbre grammatical
		TList	*chaine;

		// Elément Sémantique de départ dans l'algorithme Syntaxique:
		// On part initialement du 1er elt:
		TSemantic	*si;
		long		i, j;


		short SetNextSem2(long& l, long& c, TSemantic*& sc);
		short SetNextSem();

		// Variante d'exécution d'un statement Process
		virtual short	Execute(void	*params);

		// Variante d'exécution d'un statement Process
		virtual short	Parse(void	*params);

		TKeyObj *WhatObject(char *mot, int& type, TGenTree **reft);

		short NeedNextStat2(TGraphNode *cn, long l, long c, TSemantic	*sc);
		short NeedNextStat(TGraphNode *cn);
		int	  GetNextStat(char **src, TKeyObj*& newstmt, int& type);
		
		TKeyObj* AddUnKnownIdent(int& type, char *mot);
		TKeyObj* AddUnKnownConst(int& type, char *mot);
		TKeyObj* AddKnownSemantics(int& type, TKeyObj *tko, TGenTree *reft, char *mot);
		short	Possible(char *mot);
};


//////////////////////////////////////////////////////////////////////////////
// Définition de la GRAMMAIRE:												//
// Va être défini à l'aide de multiples arbres syntaxiques avec états		//
// transitoires.															//
// Chaque "phrase syntaxique" doit avoir sa définition						//
// Remarque: pour l'instant on ne génrera pas de "préprocesseur".			//
//																			//
// A la racine on ne peut commencer que par des déclarations:				//
//																			//
// - Des déclaractions de variables:										//
//   on aura alors des sous-arbres de syntaxe de déclaration de variables.	//
//																			//
// - Des déclaractions de fonctions/procédures:								//
//   on aura alors des sous-arbres de syntaxe de déclaration de procédures.	//
//   Il faut noter que dans la grammaire de déclaration des procédures, on	//
//   a possibilité de déclarer des paramètres, donc des variables et que	//
//   par extension, une des branches de la grammaire de déclaration de		//
//   fonctions, permettra de se brancher sur l'abre de syntaxe de			//
//   déclaration des variables.												//
//																			//
// Une fois que l'on rentre dans le corps d'une fonction/sous-programme, on	//
// rentrera à nouveau dans l'analyse d'une "racine "						//
// donc dans un cycle déclarations, code (instructions=corps de fonction).	//
//																			//
// Il y a donc un aspect RECURSIF, dans l'analyse!!							//
//																			//
// - Un noeud est un état de l'analyse.										//
// - A chaque état, il y a une liste de possibilités qui débouchent sur un	//
//   autre arbre "partiel", ou un Node final lorsque l'on arrive à la fin	//
//   de la "phrase" (par exemple, le ";" en fin d'instruction ou encore le	//
//   "}" en fin de procédure.												//
// - Donc, chaque Node ou état, débouche sur des Arcs ou transitions amenant//
//   à d'autres arbres et conduisant donc à d'autres états.					//
//																			//
//																			//
// On devra tout de même distinguer 2 sortes de niveaux dans l'arbre		//
// syntaxique. En effet, cela facilitera l'nanalyse.						//
//																			//
// Par exemple, une instruction pourra être soit:							//
// - Une Affectation: donc l'ensemble des possibilités et les enchaînements	//
//   seront différents de ceux d'autres instructions.						//
// - Un appel de focntion: dans ce cas aussi, les enchaînements possibles	//
//   seront différents.														//
// - Une itération.															//
// - Un test.																//
// - Un bloc d'instructions.												//
//																			//
// Ceci sera caractérisé par un niveau de l'arbre qui est porteur de la		//
// relation "Est Un ...". En d'autre termes, c'est une relation d'héritage.	//
//																			//
// Par opposition, les sous-arbres dépendants de ces niveaux de				//
// "Méta éléments", seront des arbres de dépendance "simple" qui dicteront	//
// simplement une relations "Après Un ... il peut y avoir Un...".			//
// Cela définira l'ensemble des enchaînements "Légaux" pour aller jusqu'à	//
// la fin de la structure grammaticale. Ces éléments sont alors des éléments//
// syntaxiques de base.														//
//																			//
// Le principe est que toutes les feuilles de l'arbre sont des éléments		//
// unitaires ou élémentaires.												//
// Si en analysant la suite des possibles on n'arrive pas à une structure	//
// cohérente (légale), on remonte au "MétaNiveau" précédent et on change la	//
// classe d'instruction (ou plus précisément la classe de méta éléments)	//
//																			//
// En effet, si l'instruction échoue sur "Affection3 c'est peut être		//
// parce que la chaîne "Collait" à une "Itération", ou un "Test"...			//
//																			//
// En se débrouillant bien, on peut même écrire la grammaire dans un fichier//
// texte qui sera chargé automatiquement par l'objet de classe TGrammaire.	//
//																			//
//																			//
// DANS ce fichier, la syntaxe initiale sera la suivante:					//
// - Pour les méta éléments la relation "Est Un ..." sera codée:			//
// : META_ELT1						-- déclarations du méta élément			//
//     :META_ELT1 : META_ELTA		-- ELT1 peut être un ELTA ou bien		//
//     :META_ELT1 : META_ELTB		-- ELT1 peut être un ELTB ou bien		//
//																			//
// : META_ELT1->ELTX				-- ELT1 peut être suivi de ELTX			//
//									-- lequel est ou non un méta élément	//
// : META_ELT1->ELTY				-- ELT1 peut être suivi de ELTY			//
//									-- lequel est ou non un méta élément	//
// : META_ELT1->[					-- ELT1 peut être suivi de l'elt		//
//									-- unitaire "["							//
//																			//
//																			//
// En conclusion: l'analyse du source est un parcours déscendant et			//
// remontant d'un arbre où l'on choisit toujours le possible.Si une			//
// extremité est atteinte et que l'information est incomplète, on remonte	//
// pour essayer un autre méta élément.										//
// D'une façon pratique, un méta élément est une sous-arbre des possibilités//
// pouvant contenir soit d'autres méta éléments, soit des éléments unitaires//
// Par contre, chaque niveau de l'arbre est homogène (soit des méta ou elts	//
// abstraits, soit des éléments unitaires.									//
//																			//
// Dans les structures arborescentes, il peut y avoir des boucles sur le	//
// même Node (auto-boucle), comme pour les déclarations de variables ou on	//
// peut "empiler" les niveaux de pointeur "char ***[2]". Ici l'étoile est	//
// répétée 'n' fois.														//
// On peut également avoir des boucles qui renvoient à un autre Node "Amont"//
// NORMALEMENT, tout dépend de la Méta-Définition donnée dans lme fichier	//
// et qui sert à remplir l'arbre grammatical.								//
//																			//
//																			//
// Autre remarque: ce qui permet de distinguer un nom de méta élément d'un	//
// caractère ou chaîne d'élément unitiare est le fait que le méta élément	//
// doit avoir été "Annoncé" par un label :METAX.							//
// Tout autre élément figurant à doite d'une flèche de dépendance sera		//
// considéré comme élément unitaire (ex: le "]").							//
//////////////////////////////////////////////////////////////////////////////
class TGrammaire : public TContGen
{
	public:
		TList			*Graphs;	// Liste d'arbres partiels
		TList			*Datas;		// Données d'état transitoire
		TGraphNode		*status;	// Node état courant (au début la racine)
		TGraphNode		*racine;	// racine de l'arbre

		// Constructeur:
		TGrammaire(char *fichier = NULL);
		// Destructeur:
		~TGrammaire();
		// Chargement de la définition du langage dans un fichier
		short	Load(char *fichier);
		short	AddRelation(char *nom1, char *nom2, short typeND, short typeNF, short typeA);
		short	VerifArcs(TGraphNode	*Ndp, TGraphNode	*Ndf, short typeA, char *nom1, char *nom2, TGraphe *Graph);

};


short	AnalyzeString(char	*fic);
