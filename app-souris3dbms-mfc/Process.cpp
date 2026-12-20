#include "stdafx.h"

#ifndef PROCESS
	#include "Process.h"
#endif

#ifndef DECL_PROCESS
	#include "declProcess.h"
#endif


#ifndef APPLIRDBMS
	#include "applirdbms.h"
#endif

//////////////////////////////////////////////////////////////////////////////
// Fonction de chargement d'un Dictionnaire à l'aide d'un tableau de		//
// chaînes de caractères.													//
//////////////////////////////////////////////////////////////////////////////
short DICOLoad(TGBTree *dico, long nelt, char** tbst)
{
	TKeyObj		*elt;		// Pointeur de clé pour l'insertion dans les DICOs
	long		i;

	for (i = 0; i < nelt; i++){
		elt = new TKeyObj(new TString(tbst[i]), NULL);
		dico->InsKey(elt);
	}
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// CLASSE TSemantic. Rprésente la phrase courante en cours d'analyse.		//
//////////////////////////////////////////////////////////////////////////////
TSemantic :: TSemantic(short t, TKeyObj	*rkey, TGenTree	*rtree,	CString val)
{
	type	=	t;
	RefKey	=	rkey;
	RefTree	=	rtree;
	contenu	=	val;
	return;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TSemantic :: ~TSemantic( )
{
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Construction du Process.													//
// Chargement des dictionnaires à l'aide des tableaux définis en mémoire.	//
//////////////////////////////////////////////////////////////////////////////
TProcess :: TProcess()
{
	// Chargement du Dictionnaire des mots réservés:
	DICOLoad(DicoWORD = new TGBTree, N_RESERVED_WORDS, RESERVED_WORDS);
	// Chargement du dictionnaire des opérateurs Binaires:
	DICOLoad(DicoBOPE	=	new TGBTree, N_BNARY_OPERATOR, BNARY_OPERATOR);
	// Chargement du dictionnaire des opérateurs Unaires:
	DICOLoad(DicoUOPE	=	new TGBTree, N_UNARY_OPERATOR, UNARY_OPERATOR);
	// Dictionnaire des types prédéfinis:
	DICOLoad(DicoTYPE = new TGBTree, N_PREDEFIN_TYPES, PREDEFIN_TYPES);

	// Dictionnaire des séparateurs:
	DICOLoad(DicoSEPA = new TGBTree, N_SEPARATOR, SEPARATOR);

	// Dictionnaire des ponctuations:
	DICOLoad(DicoPONC = new TGBTree, N_PONCUATI_TYPES, PONCUATI_TYPES);

	// Dictionnaires "dynamiques" càd non remplis à l'avance:
	// Dictionnaire des Variables
	DicoVARS	=	new TGBTree;
	// Dictionnaire des Fonctions/procédures sous programmes ...
	DicoFUNC	=	new TGBTree;

	// Dictionnaire des ID (en attendant de savoir ce que c'est)
	DicoIDEN		=	new TGBTree;
	
	// Dictionnaire des ID (en attendant de savoir ce que c'est)
	DicoCONS		=	new TGBTree;

	// Pile d'exécution
	Stack		=	new	TPile;
	// Liste d'instructions simples ou multiples (vide initialement):
	Statements	=	new TList;

	// Chargement de la grammaire
	Gram	=	new TGrammaire("C:\\MSDEV\\Projects\\Souris3DBMS\\meta.txt");

	// Initialisation de la liste 'Phrase' courante:
	Phrase	=	new TList();
	Phrase->Append(new TList(), NULL);
	line	=	0;
	si		=	NULL;

	chaine	=	NULL;
}
//////////////////////////////////////////////////////////////////////////////
// Destruction du Process.													//
//////////////////////////////////////////////////////////////////////////////
TProcess :: ~TProcess()
{
	if (DicoVARS)	delete DicoVARS;
	if (DicoIDEN)	delete DicoIDEN;
	if (DicoCONS)	delete DicoCONS;
	if (DicoWORD)	delete DicoWORD;
	if (DicoBOPE)	delete DicoBOPE;
	if (DicoUOPE)	delete DicoUOPE;
	if (DicoFUNC)	delete DicoFUNC;
	if (DicoTYPE)	delete DicoTYPE;
	if (DicoSEPA)	delete DicoSEPA;
	if (DicoPONC)	delete DicoPONC;

	if (Stack)		delete Stack;
	if (Statements)	delete Statements;
	if (Phrase)		delete Phrase;
}
//////////////////////////////////////////////////////////////////////////////
// VIRTUELLE de compilation.												//
// C'est cette partie qui examine l'arbre syntaxique pour décomposer en		//
// opérations élémentaies l'expression passée en paramètre.					//
//////////////////////////////////////////////////////////////////////////////
short TProcess :: Parse(void	*params)
{
	int i = 0;
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// VIRTUELLE d'exécution.													//
// C'est cette partie qui execute le pseudo code créé à l'étape de compil.	//
//////////////////////////////////////////////////////////////////////////////
short TProcess :: Execute(void	*params)
{
	int i = 0;
	return OK;
}

//////////////////////////////////////////////////////////////////////////////
// Recherche dans tous les DICOs d'un identifieur 'mot'.					//
// Retour:																	//
// TKeyObj*		: null si ne figure dans aucun DICO, pointeur sinon.		//
// &type		: on renseigne l'entier avec le type de l'objet trouvé et	//
//				  zéro, si l'objet a été identifié dans + d'un DICO.		//
// On renvoie surtout le premier que l'on trouve:							//
// Si on retourne 0 même si le pointeur tko est non NULL c'est une erreur	//
//																			//
// Il n'y a donc que si tout a été identifié que l'on a les 2 informations	//
// et que dans ce cas que l'on peut créer un élément faisant partie de la	//
// phrase.																	//
//
// IMPORTANT:																			//
// Je pense qu'il est préférable se séparer l'étape "décorticage" des mots	//
// avant de ne chercher à croiser les phrases en cours de construction avec	//
// la Méta Grammaire contenu et décrite au niveau premiser du langage sous	//
// la forme évoluée d'un graphe complet, unidirectionnel, avac des			//
// méchanisemes complexe pour boucler sur des des expresions dès fois n fois//
// sur la même séquence, ou encore ce qui n'est pas facile, de supperposer	//
// la partie description "simple des possibles suivants, simple commande,	//
// avec les MétaArbres qui eux sont comme une "empreinte qui ordonne"		//
// d'essayer récursivement toutes les sous "classes héritières" possibles,	//
// afin que l'on puisse dire ou non si il existe une instruction dont		//
// l'arbre des successecrices" possède un arbre de choix amenant à une		//
// analyse correcte et complète de la phrase à exécuter.					//
// Une fois seulement cette phase fine, on pourra s'attaquer à transformer	//
// le langage "compris" en méchanisme d'arbres binaires avec boucles		//
// s'éxecutant comme des automates.											//
// char unchar[1][2][3] etc...												//
//																			//
// DONC:																	//
// - On décortique: on obtient une succession de phrase composée uniquement //
//   de mots catalogués.													//
// - On rééxamine chaqyue phrase, et là, on la compare au MétaGraphe et ses	//
//   quirielles de minis arbres syntaxisques (mais il ont doit d'être gros)	//
//   - On part du node racine pour le méta Graphe							//
//   - On part de la première phrase, premier mot "compris du texte".		//
//   - On part donc du postulat que si il est compris ET SI il fonctionne	//
//     avec une des arbres syntaxiques existants, alors on peut				//
//	   nécessairemment dire que la phrase est "exécutable". Une fois une	//
//	   phrase sous forme "exécutable", il est très facile d'y appliquer un	//
//     mini arbre syntaxique d'exécution cette fois qui se chargera			//
//	   d'exécuter "l'ordre compris" avec bien entendu:						//
//		- la gestion d'un PILE.												//
//		- La gestion d'un TAS.. et de multipples objet de classe			//
//		  "dictionnaire" qui permettent un accès instantanné aux données du	//
//		- Momment que l'on passe les informations nécessaires.				//
//	- Tout est donc dans la communication entre le MétaGraphe est arbres	//
//	  Syntaxiques (eux même de la classe TGraphe car il faut qu'elle puisse	//
//	  aussi proceder à des "LOOPS", ...et cette classe s'y prête becoup		//
//	  mieux puisque par exemple la classe fille est TGraphCmd qui s'applique//
//	  particulièrement bien d'exécuter des graphes de commandes avec		//
//	  "Repétitions: on peut donc s'en ispirer pour la classe dont on a		//
//	  besoin.																//
//	- Quand doit de faire changer le Node courant du MétaNode d'un			//
//	  Node du MémaNode à un autre au profit d'un nouveau ?					//
//  - Quand doit-on au contraire exploiter une sous arbre Syntaxique		//
//	- ordinaire ?															//
//  - Comment communique-t-on du métaNode vers les Nodes Syntaxiques pour	//
//    savoir prendre le relai, ET le résituer ?								//
//																			//
//																			//
//	- je pense qu'avec un algorithme récursif qui essayerait les MétaNodes	//
//	  les uns après les autres, pour s'arrêter dès qu'il trouve un Arbre	//
//    Syntaxique qui réponds "c'est ok l'instruction est valide pour		//
//    exécution imédiate.													//
//	- Le problème qui peut se poser est le suivant: si jamais la			//
//    "MétaGrammaire" (MétaGraphe") est trop lourde, l'appel récursif de	//
//    l'héritage de chaque forme grammaticale associée risque de ralentir	//
//	  le processus: ce qui est normal: plus un langage est subtil et plus	//
//    il est complexe et long à transformer en logique.						//
//    "Au concepteur du méta Langage de bien apprécier la compacité et/ou	//
//    l'élégance de telle ou telle facçon de progammer.						//
//																			//
//  * Quelles doivent ête les informations passées du graphe Syntaxique au	//
//    MétaGRaphe ? Simplent ou c'est correct, non c'est incerrect.			//
//    Bien entendu, un classe entière d'erreurs, pemrettra de commenter		//
//    largement l'origine de l'erreur.										//
//  * Quelles doivent être au contraire les informations et comportement du	//
//    MétaGraphe, qui "rappellons-le mène la danse" ?						//
//    Lui de façon récuresive à chacun de ses niveaux, appelle ses			//
//	  "successeurs".														//
//    MAIS, entre temps, chaque "membre" des ces successeurs (ses filles)	//
//    se doivent "d'appeller immédiatement" "l'arbre Syntaxqiue" qu'il		//
//    possède. C'est au rôle du père qu'incombe la "responsabilité" de dire	//
//    à	sa(s) fillle(s) à quel graphe on doit se connecter en sortant de	//
//    l'arbre Syntaxique:													//
//		- cela peut être un Autre métaNode.									//
//		- Cela peut être un autre arbre syntaxique.							//
//		- Les Méta éléments aurons aussi le droit de donner l'orde à ses	//
//		  filles de "répéter 'n' fois" le branchement sur demande / ou sur	//
//		  requête d'évaluation (bouler n fois, ou encore evaluer une		//
//		  expression simple sous forme de CallBack. Dans ce cas, on peut	//
//        même considérer que le père demande un service à ses filles).		//
//		  En conclusion les métaNode enverrons des signaux avev une			//
//		  ardesse ou "sauter", des ordres de boucle..., et un ordre			//
//		  d'évaluation simples, soit 3 parmètres à tout casser.				//
// * A l'issure du parcour de gauche à droite, puis de générations en		//
//   génération on finit toujour par sortir de l'algorithme, sauf su une	//
//   boucle existe dans le MétaArbre qui est alors "erroné". La détéction	//
//   de ce genre de boucles est facile.										//
//////////////////////////////////////////////////////////////////////////////
TKeyObj *TProcess :: WhatObject(char *mot, int& type, TGenTree **reft)
{
	TKeyObj	*tko	=	NULL, *tki	=	NULL;
	TString	ts(mot);

	*reft	=	NULL;
	// Par défaut type reste à 0 (echec)
//	type			=	0;
// non on laisse type car on l'a initialisé à zéro dans l'appelant
// et la 1ère fois où l'on rencontre un identifiant, on est content
// de garder le type "évalué" pour sa 1ère création dans les DICOs

	// Il suffit que le mot soit repéré + d'une fois
	// parmis ces dictionnaires (ambiguités) pour
	// que type soit reourné à "échec"
	// Par contre si on ne trouve le mot que dans 1 seul
	// DCIO, c'est correct

	// Un mot réservé ?
	tko		=	DicoWORD->GetWhere(&ts);
	if (tko){
		type	=	ISA_WORD;
		*reft	=	DicoWORD;
	}

	// Un type ?
	tki		=	DicoTYPE->GetWhere(&ts);
	// Le test suivant signifie:
	// Si type est vrai (renseigné) on annule type=>echec
	// Sinon  (type non rensiegné) on dit que c'est un

	// TYPE de donées ?
	if (tki){
		type = (type ? 0 : ISA_TYPE);
		*reft	=	DicoTYPE;
	}
	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Un opérateur binaire ?
	tki		=	DicoBOPE->GetWhere(&ts);
	if (tki){
		type = (type ? 0 : ISA_BOPE);
		*reft	=	DicoBOPE;
	}
	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Un opérateur unaire ?
	tki		=	DicoUOPE->GetWhere(&ts);
	if (tki){
		type = (type ? 0 : ISA_UOPE);
		*reft	=	DicoUOPE;
	}
	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Un process ?
	tki		=	DicoFUNC->GetWhere(&ts);
	if (tki){
		type = (type ? 0 : ISA_FUNC);
		*reft	=	DicoFUNC;
	}
	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Une variable ?
	tki		=	DicoVARS->GetWhere(&ts);
	if (tki){
		type = (type ? 0 : ISA_VARS);
		*reft	=	DicoVARS;
	}

	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Un Séparateur ?
	tki		=	DicoSEPA->GetWhere(&ts);
	if (tki){
		type = (type ? 0 : ISA_SEPA);
		*reft	=	DicoSEPA;
	}
	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Un Ponctuateur ?
	tki		=	DicoPONC->GetWhere(&ts);
	if (tki){
		type = (type ? 0 : ISA_PONC);
		*reft	=	DicoPONC;
	}

	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Un ID dont on ne connait pas encore le type ?
	tki		=	DicoIDEN->GetWhere(&ts);
	if (tki){
		type = (type ? 0 : ISA_IDEN);
		*reft	=	DicoIDEN;
	}
	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	// Une Constante dont on ne connait pas encore le type ?
	tki		=	DicoCONS->GetWhere(&ts);
	if (tki){
		type = (((type!=ISA_NUM) && (type !=ISA_STR) && (type !=ISA_CHA)) ? 0 : ISA_CONS);
		*reft	=	DicoCONS;
	}
	// 2 définitions => Echec
	if (tko && tki) tko = NULL; else if (tki) tko = tki;

	return tko;
}
//////////////////////////////////////////////////////////////////////////////
// Ajoute une variable 'mot' dans l'arbre des variables déclarées dans le	//
// sous/programme.															//
// Remarque: on ne recherche pas avant si il existe déjà dans le DICO AVL	//
// parceque la fonction WhatObjet(...) appelée précédement a déjà "scanné"	//
// tous les DICOs, y compris ceux des identificateurs, constantes, fonctions//
// Donc si l'identificateur avait déjà été rencontré, la fonction WhatObject//
// aurait déjà renvoyé toutes les infos nécessaires et on aurait pas à		//
// passer par là.															//
//////////////////////////////////////////////////////////////////////////////
TKeyObj* TProcess :: AddUnKnownIdent(int& type, char *mot)
{
	// Pour les variables, on pourrait faire comme pour les constantes en
	// partant de l'hyppothèse que le dernier type rencontré est celui de la
	// variable déclarée, ce qui est VRAI en C où le type précède le nom ou Id.
	// Mais ce n'est pas vrai dans tous les langages. Donc il vaut apparamment
	// mieux le faire plus tard à l'analyse Syntaxique qui elle dépend du
	// MétaLangage. Donc pour l'instant le type du TTokenAtt sera simplement
	// non initilaisé:
	TTokenAtt	*Atts	=	new TTokenAtt(0);

	// On ajoute un Id, même si pour l'instant on ne sait pas encore
	// si c'est une variable ou bien un type utilisateur ou une fonction
	TKeyObj	*tko = new TKeyObj(new TString(mot), Atts);
	// Si on erreur d'insertion de clé=> Erreur:
	if (DicoIDEN->InsKey(tko) == KO) return NULL;
	// Créer l'élément sémantique de base à ajouter
	type = ISA_IDEN;
	TSemantic	*elt = new TSemantic(type, tko, DicoIDEN, mot);

	// Ajout dans les attributs du DICO de la référence à cet élément sémantique:
	Atts->Semantics->Append(elt, NULL);
	
	// Ajout en fin de phrase de cet élément:
	// Phrase[Phrase->cobj] renvoie la phrase courante puisque 'Phrase'
	// Est une liste de liste.
	// On ajoute toujours le mot en fin de phrase et toujours dans la
	// dernière phrase. Le mieux serait peut être alors de renommer 'Phrase'
	// En 'Source' ou 'Code' afin que l'on comprenne mieux que 'Phrase' ne
	// comprend pas qu'une ligne d'instruction.
	TList	*Instruction	=	(TList *)Phrase->GotObj(line);
	Instruction->Append(elt, NULL);
	return tko;
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur d'un attribut d'élément dynamique de DICO.					//
//////////////////////////////////////////////////////////////////////////////
TTokenAtt :: TTokenAtt(short t)
{
	OrigType	=	type	=	t;
	Semantics	=	new TList();
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Destructeur d'un attribut d'élément dynamique de DICO.					//
//////////////////////////////////////////////////////////////////////////////
TTokenAtt :: ~TTokenAtt( )
{
	if (Semantics) delete Semantics;
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Même méthode que celle du dessus, mais pour les constantes de tout type.	//
//																			//
// IMPORTANT: on pourra si l'on veut regrouper cette méthode et celle du	//
// dessus. Pour l'instant je les ai séparées juste pour que le nom de la	//
// méthode soit parlant. Mais il suffirait de passer l'adresse de l'arbre	//
// AVL soit DicoIDEN ou DicoCONS, pour créer le bon élément et économiser	//
// du code. Donc à vooir utlérieurement.									//
//////////////////////////////////////////////////////////////////////////////
TKeyObj* TProcess :: AddUnKnownConst(int& type, char *mot)
{
	// On ajoute une constante. Son type pourra être:
	// - ISA_NUM
	// - ISA_CHA, ou
	// - ISA_STR
	// Les attributs d'un élément de dictionnaire des Constantes
	// seront pour l'instant simplement le type initial de la
	// constante.
	// Contrairement aux arbres binaires de recherche représentant un Index
	// sur les lignes d'une Table, et où dans ce cas, chaque ligne d'attribut
	// est une occurence d'une table (donc une ligne) ayant la même valeur
	// de clé pour l'index, ici, on a par besoin de gérer des listes de
	// lignes (donc de listes), mais il suffit de gérer une liste d'attributs
	// "simples" qui seront de simples TContenu dérivés, qui posséderont les
	// informations souhaitées.
	TTokenAtt	*Atts	=	new TTokenAtt(type);

	TKeyObj	*tko = new TKeyObj(new TString(mot), Atts);
	// Si on a une erreur d'insertion de clé=> Erreur:
	if (DicoCONS->InsKey(tko) == KO) return NULL;
	// Créer l'élément sémantique de base à ajouter

	// Ici on a à faire au type général constante défini dans
	// l'élément sémantique: on peut rencontrer plusieurs éléments
	// sémantiques pointant sur le même élément du dictionnaire
	// (par exemple, plusieurs fois la même constante, mais qui ne sera
	//  stockée qu'une fois en dictionnaire).
	type = ISA_CONS;

	// Création de l'élément Sémantique:
	TSemantic	*elt = new TSemantic(type, tko, DicoCONS, mot);
	// Ajout dans les attributs du DICO de la référence à cet élément sémantique:
	Atts->Semantics->Append(elt, NULL);

	// Récupération de l'adresse de la "Phrase" ou "Instruction":
	TList	*Instruction	=	(TList *)Phrase->GotObj(line);
	// Ajout de l'élément Sémantique dans la Phrase appropriée:
	Instruction->Append(elt, NULL);
	return tko;
}
//////////////////////////////////////////////////////////////////////////////
// Ajout d'un élément sémantique complètement identifié et existant déjà	//
// dans un DICO AVL, à la phrase courante.									//
//////////////////////////////////////////////////////////////////////////////
TKeyObj* TProcess :: AddKnownSemantics(int& type, TKeyObj *tko, TGenTree *reft, char *mot)
{
	// Création de l'lément sémantique à l'aide de toutes les informations
	// complètes et disponibles:
	TSemantic	*elt = new TSemantic(type, tko, reft, mot);

	// Récupération des attributs DICO existants:
	TAtom	*a	=	(TAtom *)tko->LstData->fils;
	// On n'ajoute la référence que si l'on a déjà un TTokenAtt
	// car on ne va pas gérer les références de toutes les instructions
	// à 'char', 'int' ...
	if (a){
		// On a a faire à une constante déjà connnue, ou un Id déjà
		// vu auparavant ...
		TTokenAtt	*Atts	=	(TTokenAtt *)(a->fils);
		// Ajout de la référence 'elt' à la liste des refs au TSémantics de
		// cette clé de DICO
		Atts->Semantics->Append(elt, NULL);
	}

	// Ajout en fin de phrase de cet élément:
	TList	*Instruction	=	(TList *)Phrase->GotObj(line);
	Instruction->Append(elt, NULL);
	return tko;
}
//////////////////////////////////////////////////////////////////////////////
// Teste si après le dernier élément syntaxique lu, il est ppossible ou non	//
// d'avoir un nom de variable nommée 'mot'.									//
//																			//
// Remarque: peut être on va enlever ce test car en effet, nous avons déjà	//
// NeedNextStat() et GetNextStat(), qui vérifient si le mot courant est		//
// légal. Par ailleurs, si l'on veut que la présente fonction Possible()	//
// puisse fonctionner, il faudrait lui passer aussi un TKeyObj représentant	//
// l'élément syntaxique précédent, ce qui n'est pas le cas pour l'instant.	//
//																			//
// Donc pour l'instant on renvoie toujours 'YES'.							//
//////////////////////////////////////////////////////////////////////////////
short TProcess :: Possible(char *mot)
{
	return YES;
}
//////////////////////////////////////////////////////////////////////////////
// 1: L'arbre syntaxique doit "répondre" oui ou non à la question:			//
// - A-t-on encore besoin d'informations ?									//
// - Doit-on-mettre fin en erreur											//
// - Doit on mettre fin car OK												//
// 2: La méthode doit renvoyer l'information suivante: YES ou NO selon		//
//    que l'on doit ou non continuer.										//
//																			//
// Pour savoir si on a besoin ou non d'un élément syntaxique suivant, il	//
// faut:																	//
// - Avoir connaissance de l'ensemble des éléments syntaxiques déjà trouvés	//
//   et analysés dans le cadre de la "phrase en cours". Donc, les éléments	//
//   déjà analysés et trouvés doivent être stockés quelque part dans		//
//   l'instance objet de la classe TProcess: cet objet sera le membre		//
//	'Phrase' de cette classe qui est destinée à être un Liste de Lsite	.	//
// - Ayant donc connaissance de la suite d'éléments déjà analysés ET		//
//   forcément cohérents/légaux (attention, du point de vue des mots,		//
//   c'est à dire du point de vue sémantique et non syntaxique) jusqu'au	//
//   point courrant (sinon une erreur survient), Ensuite, il nous faudra	//
//   "scanner" l'ensemble des "possibles"									//
//   dictés par la grammaire (càd notre fichier de méta-langage chargé en	//
//   graphe dans la méthode TGrammaire::Load(...) du constructeur de		//
//   TGrammaire.															//
//																			//
// - Il faut donc que l'on mémorise l'endroit d'où l'on part dans le		//
//   "Méta-Graphe", pour continuer l'exploration. Il faut aussi que l'on	//
//   ait connaissance (souvenir) du dernier élément syntaxique analysé (et	//
//   forcément correct), pour pouvoir examiner la légalité de la			//
//   succession de l'instruction à venir.									//
//																			//
// En conclusion:															//
// - il nous faut sauvegarder l'élément précédent, que l'on retrouve dans le//
//   pointeur **newstmt et qui sera rempli avec le nouvel élément en sortie.//
// - il nous faut savoir d'où l'on part dans le méta-graphe. Il faut donc	//
//   que l'objet TProcess, ou bien l'objet TGraphe dérivé possède un		//
//   pointeur de position courante dans le méta-graphe: c'est le membre		//
//   'process->Gram->status' qui nous servira de point de départ dans le	//
//   Méta-Graphe.															//
//																			//
// En sortie, nous aurons un nouveau *newstmt, et l'on retournera une		//
// valeur short dont la signification sera une des suivantes:				//
//																			//
// YES: valeur différente de zéro. On a besoin de continuer au point où		//
//       l'on en est.														//
// NO : valeur nulle (zéro). Nous n'avons plus besoin d'élément suivant		//
//																			//
// Initialement, cette fonction retourne toujours YES, car au début on a	//
// forcément besoin d'un élément syntaxique.								//
//																			//
// Exemple: si l'on arrive à la fin d'une insqtruction de déclaration et que//
// l'on a déjà extrait les éléments syntaxiques suivants:					//
// 1:	'char'																//
// 2:	'*'																	//
// 3:	'unchar'															//
//																			//
// La suite peut très bien être ';' et dans ce cas la phrase est finie, mais//
// cela peut très bien aussi être '=', et dans ce cas la phrase continue	//
// avec une initialisation de constante caractères (par exemple '= "chaîne"'//
//																			//
// En observant le MétaGraphe, on verra que l'on a les 2 possibilités, et	//
// que donc, il nous faut un élément suivant pour déterminer si la phrase	//
// va s'achever ou non. Donc la fonction va renvoyer YES car il reste		//
// encore plusieurs possibilités.											//
//																			//
// Au tour suivant, si l'élément syntaxique extrait est ';', le MétaGraphe	//
// indiquera que l'on a plus d'autre choix possible et donc que c'est la fin//
// de la phrase. Auquel cas, la fonction renverra NO.						//
// Si au contraire à l'étape suivante un élément suyntaxique '=' a été		//
// extrait, le MétaGraphe indiquera que l'on peut avoir à venir une			//
// expression formant une constante caractères, ou bien une constante		//
// caractère pure et que donc ce n'est pas fini. Dans ce dernier cas c'est	//
// YES qui sera renvoyé.													//
//																			//
// Dans le cas où l'on a par exemple déjà analysé: 'char *unchar', on aura	//
// une phrase composée de 3 TKeyObj*, addresse des éléments correspondants	//
// dans les Arbres de "Mots réservés", ou de "Noms de Variables" ou de		//
// "Nom de Type" ...etc. Par contre, il faudra gérer une liste simple		//
// permettant d'ordonner les mots dans la phrase:							//
// n°1='char' n°2='*' n°3='unchar' soit une liste {n°1, n°2, n°3} avec des	//
// TKeyObj* qui seront respectivement classés dans les TGBTree:				//
// - Arbre des Types.														//
// - Arbre des mots reservé ('*' soit poointeur)							//
// - Arbre des identificateurs.												//
//																			//
// Dans cet exemple et à cette étape, le pointeur newstmt sera rempli en	//
// entrée avec 'unchar' élément classé dans l'Arbre des nom de variables.	//
//////////////////////////////////////////////////////////////////////////////
// VERSION qui "dépile" en remontant
// Je crois que l'on ne doit pas dépiler ce que l'on a déjà analysé
short TProcess :: NeedNextStat2(TGraphNode *cn, long l, long c, TSemantic	*sc)
{
	// Que peut-il y avoir après cn ? qui initialement est
	// la racine du MétaGraphe

	// On essaye, pour chaque héritier du TGrapheNode courant ('cn')
	// les sous graphes possibles.
	// Donc, on explore les Arcs Sortants de 'cn' en faisant attention
	// à la classe de la Relation selon que c'est une relation ISA_OR_ISA
	// ou une relation ISFOLOW_BY
	// Par exemple, au début, on pointe sur DECLARATION, qui peut être
	// DECLARATION ->est-un VARIABLE
	// DECLARATION ->est-un FUNCTION ..etc
	// Mais on aussi des relations de type ISFOLOW_BY avec:
	// DECLARATION est_suivi_par TYPE (avec TYPE peut être un 'int'
	// TYPE peut être un 'float', TYPE peut être un 'char' ...)

	// Rappel: l'élément syntaxique courrant est contenu dans le membre
	// 'Phrase' de l'objet this.
	// La présente méthode doit aussi mettre à jour les position ligne/élément
	// dans le texte source.
	// Initialement on pointe sur la 1ère ligne, élément n° zéro du source:

	////////////////////////////////////////////////
	TList			*Arout	=	(TList *)cn->ArcOut;
	long			a;
	TGraphNode		*ndi;
	TGraphArc		*ari;
	TLong			*typnode, *typarc;
	short			codret;
	// Parcours à la recherche du bon "MétaGraphe"
	for (a = 0; a < Arout->Cardinal(); a++){
		ari		=	(TGraphArc *)Arout->GotObj(a);
		ndi		=	ari->ToNode;
		typnode	=	(TLong *)(ndi->props);
		typarc	=	(TLong *)(ari->props);

		// Remarque: qu'est-ce qui permet de distinguer un MétaNode
		// TYPE d'un node 'int' ?
		// La différence est qu'un méta-node doit avoir des dérivées
		// donc des successeurs ?

		if (typnode->data == META_NODEP){
			// Pour les héritages ISA_OR_ISA, on essayera récursivement
			// chaque possibilités

			// Il existe une exception dans le traitement des META_NODEP:
			// lorsque l'on a la clé NOM qui peut être un nom de variable,
			// de function de paramètre ou de nom de type, on accepte
			// l'identificateur quelque soit la valeur de la chaîne
			// sc->contenu

			// On vérifie quand même que sc->contenu est
			// une variable donc un Id (ISA_IDEN)
			if 	(
				  ((!stricmp(ndi->NmNode, "NOM")) && (sc->type == ISA_IDEN)) ||
				  ((!stricmp(ndi->NmNode, "CONST_SCALAIRE")) && (sc->type == ISA_CONS))
				)
			{
				// Accepter singifie, passer au statement suivant
				if (codret = SetNextSem2(l, c, sc) != OK){
					// Soit FIN: fin du source
					// Soit ENDSTAEM: fin de l'instruction (donc OK)
					return codret;
				}
				// Il faut repartir mais de ndi
				if (NeedNextStat2(ndi, l, c, sc) != YES){
					return NO;
				}
				//return CANCE;
				return YES;
			}
			if (NeedNextStat2(ndi, l, c, sc) != YES){
				return NO;
			}
			continue;
		}else{
			// on a un type de Node qui est soit ISFOLOW_BY
			// ou alors qui est inconnu

			if (typarc && IS_FOLOW_BY){
				// Conparaison de l'élément syntaxique courant à
				// l'élément grammatical:
				if (!stricmp(sc->contenu, ndi->NmNode)){
					// l'élément syntaxique et gramatical sont identiques
					// Il faut continuer le parcour du graphe grammatical en
					// avancant l'élément lexical sur la postition suivante.
					// Note: il faudrait aussi "marquer" le chemin pour ensuite
					// pouvoir reparcourir la phrase et la compiler une fois
					// terminée (fin d'instruction)
					if (codret = SetNextSem2(l, c, sc)){
						return codret;
					}
					// Il faut repartir mais de ndi
					if (NeedNextStat2(ndi, l, c, sc) != YES){
						return NO;
					}
					// return CANCE;
					return YES;
				}else{
					continue;
				}
			}
			// Regarder si l'élément sémantique courant 'si' est valide
			// Pour cela on parcoure les Arcs sortants de l'arbre Syntaxique
			// et non méta, et on cherche si l'elt courant 'si' peut être
			// le successeur légal
		}
	}


	// Le parcours du graphe décisionnel, déterminera si on a besoin
	// ou non d'un élément syntaxique suivant pour finir correctement
	// l'analyse

	// Au passage, l'instruction est compilée, si on tombe sur
	// la fin d'une instruction

	// Le Graphe Syntaxique 


	// Par défaut le process "veut" des statements
	return	YES;
}
//////////////////////////////////////////////////////////////////////////////
// VERSION qui ne "dépile" PAS en remontant
// Je crois que l'on ne doit pas dépiler ce que l'on a déjà analysé
//////////////////////////////////////////////////////////////////////////////
short TProcess :: NeedNextStat(TGraphNode *cn)
{
	TList			*Arout	=	(TList *)cn->ArcOut;
	long			a;
	TGraphNode		*ndi;
	TGraphArc		*ari;
	TLong			*typnode, *typarc;
	short			codret;
	// Parcours à la recherche du bon "MétaGraphe"
	for (a = 0; a < Arout->Cardinal(); a++){
		ari		=	(TGraphArc *)Arout->GotObj(a);
		ndi		=	ari->ToNode;
		typnode	=	(TLong *)(ndi->props);
		typarc	=	(TLong *)(ari->props);

		if (typnode->data == META_NODEP){
			// On vérifie quand même que si->contenu est
			// une variable donc un Id (ISA_IDEN)
			if 	(
				  ((!stricmp(ndi->NmNode, "NOM")) && (si->type == ISA_IDEN)) ||
				  ((!stricmp(ndi->NmNode, "CONST_SCALAIRE")) && (si->type == ISA_CONS))
				)
			{
				// Ajout du Node "significatif" à la chaîne de
				// compilation
				// chaine->Append(ndi, NULL);
				// Accepter singifie, passer au statement suivant
				if (codret = SetNextSem() != OK){
					// Soit FIN: fin du source
					// Soit ENDSTAEM: fin de l'instruction (donc OK)
					return codret;
				}
				// Il faut repartir mais de ndi
				if (NeedNextStat(ndi) != YES){
					return NO;
				}
				//return CANCE;
				return YES;
			}
			if (NeedNextStat(ndi) != YES){
				return NO;
			}
			continue;
		}else{
			if (typarc && IS_FOLOW_BY){
				if (!stricmp(si->contenu, ndi->NmNode)){
					// Ajout du Node "significatif" à la chaîne de
					// compilation
					chaine->Append(cn, NULL);

					// Ajout du Node "significatif" à la chaîne de
					// compilation
					chaine->Append(ndi, NULL);
					if (codret = SetNextSem()){
						return codret;
					}
					if ((!strcmp(ndi->NmNode, BLOCK_BEGIN)) || (!strcmp(ndi->NmNode, BLOCK_END))){
						return FIN;
					}
					// Il faut repartir mais de ndi
					if (NeedNextStat(ndi) != YES){
						return NO;
					}
					// return CANCE;
					return YES;
				}else{
					continue;
				}
			}
		}
	}
	return	YES;
}
//////////////////////////////////////////////////////////////////////////////
// Avance d'un élément sémantique dans le code source.						//
// Retourne:																//
// - OK																		//
// - KO  (norrmalement pas)													//
// - FIN (fin du code).														//
//////////////////////////////////////////////////////////////////////////////
short TProcess :: SetNextSem2(long& l, long& c, TSemantic*& sc)
{
	TList		*Source	=	Phrase;
	short		codret	= OK;
	// Positionner si:
	if (!si){
		i	=	i	=	0;
	}else{
		TList		*Ligne	=	(TList *)Source->GotObj(l);
		if (c < Ligne->Cardinal()-1){
			c++;
		}else{
			c	=	0;
			if (l < Source->Cardinal()-1){
				l++;
				codret =  ENDSTAEM;
			}else{
				return FIN;
			}
		}
	}
	TList	*Ligne	=	(TList *)Source->GotObj(l);
	sc		= si	=	(TSemantic *)Ligne->GotObj(c);
	return codret;
}
//////////////////////////////////////////////////////////////////////////////
short TProcess :: SetNextSem()
{
	TList		*Source	=	Phrase;
	short		codret	= OK;
	// Positionner si:
	if (!si){
		i	=	i	=	0;
	}else{
		TList		*Ligne	=	(TList *)Source->GotObj(i);
		if (j < Ligne->Cardinal()-1){
			j++;
		}else{
			j	=	0;
			if (i < Source->Cardinal()-1){
				i++;
				codret =  ENDSTAEM;
			}else{
				return FIN;
			}
		}
	}
	TList	*Ligne	=	(TList *)Source->GotObj(i);
	si				=	(TSemantic *)Ligne->GotObj(j);
	return codret;
}

//////////////////////////////////////////////////////////////////////////////
// fonction qui renvoie le mot suivant ainsi que son type dans le source.	//
// courant.																	//
//																			//
// A partir de la chaîne src, la fonction extrait un élément syntaxique		//
// élémentaire.																//
// En fonction de ce mot, on trouvera dans les Arbres le type d'élmément.	//
// En sortie on aura l'adresse du Noeud du TGBTree où l'on a trouvé cet		//
// élément ou bien l'adresse du Noeud créé si c'est une nouvelle variable.	//
//																			//
// Exemple <<char *unchar="une chaîne">> renverra le mot "char" et son Node	//
// dans l'arbre des types.													//
//																			//
// La fonction renvoie:														//
// - AMBIGUOUS: ambiguïté=erreur.											//
// - NOTFOUND : non identifié=erreur.										//
// - OK       : ok, on a identifié l'élément syntaxique de base. Dans ce	//
//              cas, on récupère l'adresse du Node du TGBTree correspondant.//
// - ENDSTAEM : Ok mais c'est la fin de la phrase.							//
//																			//
// Dans le cas ou la fonction renvoie OK, les adresses des paramètres en	//
// entrée sont mises à jour de la façon suivante:							//
//																			//
// - La référence '&type' est renseignée avec une des valeurs suivantes qui	//
//   permet exactement de savoiur dans quel Dictionnaire aller chercher		//
//   l'élément:																//
//		ISA_WORD	1			c'est un mot réservé						//
//		ISA_TYPE	2			c'est un type de donnée						//
//		ISA_FUNC	4			c'est une fonction/procédure				//
//		ISA_BOPE	8			c'est un opérateur Binaire					//
//		ISA_UOPE	16			c'est un opérateur Unaire					//
//		ISA_VARS	32			c'est une variable							//
//		ISA_IDEN	64			c'est un identificateur même si on ne 		//
//								connait pas encore de quel type				//
//		ISA_PONC	128			c'est un Ponctuateur						//
//		ISA_SEPA	256			c'est un Séparateur							//
//		ISA_CONS	512			c'est un Séparateur							//
//																			//
// - Le pointeur 'reft' est reseigné avec l'adresse de l'arbre binaire de	//
//   recherche (Dictionnaire AVL), contenant tous les éléments du type:		//
//   'type'. Bien que l'on puisse déduire cette adresse de la seule			//
//   information 'type', cela permet d'aller plus vite et de ne pas avoir	//
//   à faire une autre fonction qui en fonction de 'type' va trouver l'arbre//
//																			//
// - 'src': addresse d'un char* qui renvoie la chaîne à traiter à l'étape	//
//   suivante. Ainsi, on progresse dans la phrase, mot par mot.				//
//																			//
//																			//
// Remarque au sujet des éléments sémentaiques de base:						//
// ---------------------------------------------------						//
// On part de la constatation que la chaîne 'charunchar' qui visiblement est//
// un identificateur, commence par les caractères 'char'.					//
// Or, il ne faut pas que la fonction extrait le mot 'char' car elle		//
// confonderait avec un type dde variable.									//
// Pour éviter ce problème il y a plusieurs solutions envisageables:		//
// - Soit on commence par la recherche d'identificateurs, pour ne pas		//
//   confondre mais ce n'est pas très propre.								//
// - Le mieux est de recherche le séparateur suivant:						//
//   cela peut être:														//
//   - un ou plusieurs espaces ' '											//
//   - une virgule (quique pas dans l'exemple précis car on écrit pas		//
//     'char,' normalement), un tabulation, etc... ou toute ponctuation,	//
//     opérateurs...														//
//																			//
// Remarque sur l'algorithme utilisé:										//
// ---------------------------------										//
// On ne privilégie aucun type d'élément sémantique: le premier élément		//
// sémantique trouvé est renvoyé.											//
//////////////////////////////////////////////////////////////////////////////
int TProcess :: GetNextStat(char ** src, TKeyObj*& newstmt, int& type)
{
	char		*pc,	*ps,	*savps,	mot[250];
	TGenTree	*reft;
	TKeyObj		*tko;
	short		Retour = KO;

	ps			=	*src;
	// Initialiser newstmt et type qui sont des références de retour
	newstmt		=	NULL;
	type		=	0;
	// Autres inits:
	tko			=	NULL;

	// Supprimer les éventuels délimiteurs avant le début de la chaîne
	// si par exemple on commence par cela en début de ligne:
	while ((*ps == ' ') || (*ps == '\t') || (*ps == '\n')) ps++;
	pc			=	ps;

	while (*pc){
		if ( (*ps) && strchr(ConstBeginning, *ps) ){
			// - Une constante qq en soit le type
			ps++;
			while ((*ps) && strchr(ConstBeginning, *ps)) ps++;
			// On pointe sur fin+1 de chaîne de constante qq en soit le type.

			// Pour les constantes caractères c'est un peu particulier car
			// lorsque l'on rencontre " tous les caractères deviennent valides jusqu'à
			// la " finale.
			// Plus tard, on verra comment gérer les constantes chaînes sur plusieurs
			// lignes ou bien avec caractères spéciaux.

			// Chaînes
			if (*pc == '"'){
				while ((*ps) && (*ps!='\n') && (*ps!='"')) ps++;
				// Dans ce cas on ne prend pas le symbole "
				// Mais on ne dénature pas pc pour qu'on continue
				// a avoir le 1er caractère en ConstBeginning pour la
				// suite de l'algo
				strncpy(mot, pc, ps-pc+1);
				mot[ps-pc+1] = '\0';
				ps++;	// sauter le " final en prévision du tour suivant

				// On prépare le type pour ne pas rechercher un
				// identificateur qui existerait et aurait le même nom
				// que la valeur de la constante.
				// exemple:
				// - constante chaîne= "x"
				// - variable existante= x
				// Il y aurait confusion lors de la recherche dans les
				// arbres
				//
				// Le problème est qu'il faut quand même rechercher dans les
				// dictionnaires si c'est une constante que l'on a déjà
				// rencontré, mais qu'il ne faut pas confondre avec un nom
				// de variable.
				// Le mieux alors est peut être de garder les "" autour des
				// constantes chaînes, les '' autour des constantes char
				// quant aux constantes chiffres elles ne posent pas de
				// problème car elles ne peuvent rentrer en conflit avec
				// les noms de variables.
				type	=	ISA_STR;
			}else
			// Char
			if (*pc == '\''){
				while ((*ps) && (*ps!='\n') && (*ps!='\'')) ps++;
				// Dans ce cas on ne prend pas le symbole '
				// Mais on ne dénature pas pc pour qu'on continue
				// a avoir le 1er caractère en ConstBeginning pour la
				// suite de l'algo
				strncpy(mot, pc, ps-pc+1);
				mot[ps-pc+1] = '\0';
				ps++;	// sauter le ' final en prévision du tour suivant
				// Eviter la confusion
				type	=	ISA_CHA;
			}else{
				strncpy(mot, pc, ps-pc);
				mot[ps-pc] = '\0';

				// ICI la confusion ne risquerait pas de se produire, car
				// aucun identificateur ne peut commencer comme un chiffre
				type	=	ISA_NUM;
			}
			// ConstBeginnig="1234567890.\"'"
			// A priori on a à faire à un constante puyisque une variable ou
			// identificateur ne peut pas commencer par un numérique, ni un point...
			// La confirmation est plus loin dans la fonction
		}else
		if ( (*ps) && strchr(CharIdentifier, *ps) ){
			// C'est le début de ce qui pourrait être:
			// - Un mot réservé
			// - Un nom de variable, fonction, type utilisateur
			ps++;
			while ((*ps) && strchr(CharIdentifier, *ps)) ps++;
			// On pointe sur fin+1 du nom de var, const, fonct,
			// ou de mot réservé, nom de type ...etc...
			strncpy(mot, pc, ps-pc);
			mot[ps-pc] = '\0';
			// A priori il doit s'agir d'un Identificateur:
			// La confirmation est plus loin dans la fonction
		}else
		if ( (*ps) && strchr(CharPonctuation, *ps) ){
			int lngmot = 1;
			// On a à faire avec un des caractères:<<;:}{][>>
			savps	=	ps;
			// Solution retenue, et multicaractères la plus efficace
			// est la suivante:
			// Tant que le caractère appartient à l'ensemble des séparateurs ou
			// opérateurs multicaractères, on essaye de trouver l'élément avec
			// le caractère suivant en plus jusqu'à ce que l'on échoue.
			while ((*ps) && strchr(CharPonctuation, *ps)){
				// récupérer le mot de ponctuation:
				strncpy(mot, savps, ps-savps+1);
				mot[ps-savps+1] = '\0';
				// Recherche avec les 'n' premiers caractères
				// Variables temporaires:
				int			typeT = 0;
				TGenTree	*reftT;
				TKeyObj		*tki;
				tki	=	WhatObject(mot, typeT, &reftT);
				if (tki){
					// On a trouvé le mot courant, on doit essayer le mot
					// suivant càd avec en + le caractère suivant si il
					// est toujours du même type:
					// Si un opérateur + long fonctionne, c'est forcément
					// lui qu'il faut retenir.
					tko		=	tki;
					type	=	typeT;
					reft	=	reftT;
					ps++;
					lngmot	=	ps-savps;
				}else{
					// Soit l'opérateur, ponctuation existe MAIS il faut
					// encore lire un ou plusieurs caractères pour arriver
					// à l'identifier, donc on continue
					lngmot	=	ps-savps;
					break;
				}
			}
			mot[lngmot] = '\0';
			// ICI on est sorti. Si on a trouvé la chaîne multicaractères
			// correspondante, on a tko qui est non NULL et qui a pour 'mot'
			// la plus longue séquence de caractères successifs trouvés
			// dans les AVL.
			// Remettre ps au caractère suivant la fin du VRAI élément
			if (savps){
				ps		=	savps+lngmot;
				// D'abord retirer les éventuels caractères de séparation
				// non compris par l'anlayze: si jammais on en ajoute d'autres
				// on utilisera aussi un strchr(...) au lieu d'un OU
				while ((*ps == ' ') || (*ps == '\t') || (*ps == '\n')) ps++;
				*src	=	ps;		// mettre à jour le pointeur en sortie
				newstmt	=	AddKnownSemantics(type, tko, reft, mot);
				return	OK;
			}
		}else if ( (*ps) && strchr(StatementEnding, *ps) ){
			// Recherche d'un Statement Ending: ";\n\13"
			// Là encore, on pourrait par exemple, dans les languages tels
			// que PASCAL que END est un mot terminant un bloc et donc un
			// statement block 'sauf si on considère que l'on est obligés
			// de mettre un ";" après le "END" pour faire "END;"

			// Enlever les espaces et les \n de fin de ligne
			ps = STrim(ps, ps, "\n");
			ps++;
			while ((*ps) && strchr(StatementEnding, *ps)){
				ps++;
			}
			// récupérer le mot de ponctuation:
			strncpy(mot, pc, ps-pc);
			mot[ps-pc] = '\0';
			Retour	=	ENDSTAEM;
		}

		//////////////////////////////////////////////////////////////////////
		// Recherche dans les dictionnaires du PROCESS:						//
		// Cette recherche est unique et commune à toute la méthode.		//
		// On récupère:														//
		// - Le TKeyObj*, feuille de l'AVL contenant l'objet 'mot'			//
		// - Le type d'élément sémantique (voir commentaires en début		//
		//   de fonction)													//
		// - L'adresse de l'arbre AVL dans lequel a été trouvé le mot		//
		// Remarque: on appelle la recherche que si tko n'a pas encore été	//
		// identifié. Car en effet, dans le cas des opérateurs multi		//
		// caractères, on a déjà peut être trouvé la clé.					//
		//////////////////////////////////////////////////////////////////////
		if (!tko) tko	=	WhatObject(mot, type, &reft);

		if (tko && !type){
			// On a trouvé l'objet mais dans plusieurs DICOs
			// Générer une erreur (could not resolve ...)
			// Trouver des indicateurs mieux que OK ou KO
			Retour	=	AMBIGUOUS;
		}
		if (!tko){
			// On a pas pu identifier l'objet:
			// Donc cela ne peut pas être un type de variable,un opérateur...
			// car sinon on aurait trouvé dans des arbres AVL.
			// Dans l'exemple 'charunchar', l'élément n'est pas trouvé et ne
			// peut donc être qu'un ID de variable, un constante en tout cas
			// un élément non prédéfini (nom de fonction ...)

			// Il est vrai que selon la position dans l'arbre Syntaxique
			// cela peut être ou non une erreur. Mais ce n'est pas
			// maintenant que l'on va faire le contrôle.

			// Ajouter le nom de la variable à l'arbre des variables,
			// même si on n'en renseigne pas le type dès maintenant:
			// On recherche quand même si l'ID existe déjà (a déjà été rencontré)

			// Note: on a déjà vérifié l'existence de constantes déjà référencées
			// puisque si elles avaient été présentes  denas un des arbres AVL, on
			// l'aurait trouvé dans WhatObject( ), simplement dans le DICO des
			// constantes, puisque l'on teste déjà 'ConstBeginning en début de boucle
			// Donc si on est ici, c'est soit une constante nouvelle, soit un
			// Identificateur nouveau

			// Notons que par contre, on a extrait le mot exact de la constante
			// ou de l'identifiant.
			// Remraque: on doit commencer par essayer la constante, car c'est le
			// 1er caractère qui est déterminant
			if (strchr(ConstBeginning, *pc)){
				// Cela ne peut pas être un identificateur de variable, mais
				// cela peut être une constante quel qu'en soit le type:
				newstmt	=	AddUnKnownConst(type, mot);
				Retour	= OK;
			}else
			if (strchr(CharIdentifier, *pc)){
				// Cela peut être un identificateur de variable:
				newstmt	=	AddUnKnownIdent(type, mot);
				Retour	= OK;
			}
		}
		if (tko && type){
			// L'objet est identifié et son type avec que ce soit:
			// - une constante
			// - Une variable
			// - Une fonction
			// - Un mot réservé
			// - Un séparateur, opérateur ...
			// L'élément sémantique est ok et répertorié.
			newstmt	=	AddKnownSemantics(type, tko, reft, mot);
			// Si on a pas déjà trouvé la fin du statement on positionne à OK
			if (Retour != ENDSTAEM) Retour = OK;
		}
		if ((Retour == OK) ||(Retour == ENDSTAEM)){
			// Ok on a fini et on à compris de quel élément sémantique il
			// s'agit, on a donc toutes les informations nécessaires à part
			// celle qui seront remplies après l'analyse des types des
			// constantes (CAST=transtypage) que l'on ne pourra définir
			// qu'à l'analyse syntaxique, gràce à des règles de converstion
			// de données
			while ((*ps == ' ') || (*ps == '\t') || (*ps == '\n')) ps++;
			*src	=	ps;
			// La seule information dont a besoin l'appelant pour l'instant
			// est:	
			// 1- Les code Retour qui permet d'indiquer à l'analyse si on arrive
			// - En fin d'instruction (de phrase), ou bien si l'on doit continuer
			//   à cumuler des éléments syntaxiques dans la même phrase.
			// - C'est important car chaque phrase représente en fait une
			//   instruction dont l'arbre syntaxique est décrit dans le MétaLangage
			//   ce qui permet de savoir sur quel arbre de Synaxe on doit appliquer
			//   le parcour qui est sûr d'arriver à une erreur (signalée), ou à une
			//   solution comprise par la machine.
			// 2-Le début suivant de la chaîne à continuer d'analyser (en phin de
			//   mot sémantique, ou de phrase instruction (on peut être amené ou
			//   non à faire une nouvelle lecture du source). C'est la chaîne src
			// 3-L'adresse du TKeyNode Sémentaique récupéré et déjà ajouté à la
			//   phrase courante: c'est le parmaètre newstmt
			return Retour;
		}

		// Si on arrive ICI, c'est que on n'a pas trouvé:
		// - ni un élément répertorié qq soit son type
		// - ni un nouvel ID de variable ou fonction
		// - ni un nouvel ID de Constante
		// Par contre, on peut encore avoir des opérateurs, des séparateurs,
		// des ponctuations etc ... car ce sont des caractères n'appartenant
		// pas à l'ensemble 'CharIdentifier'. Donc on va devoir refaire une
		// analyse de la chaîne pc, en recherchant les caractères spéciaux:

		// On repart du caractère de début de mot:
		ps	=	pc;

		if ((*ps) && strchr(StatementEnding, *ps)){
			// Enlever les espaces et les \n de fin de ligne
			ps = STrim(ps, ps, "\n");
			ps++;
			while ((*ps) && strchr(StatementEnding, *ps)){
				// Suite du nom de variable ou du mot réservé
				ps++;
			}
			// récupérer le mot de ponctuation:
			strncpy(mot, pc, ps-pc);
			mot[ps-pc] = '\0';
			Retour	=	ENDSTAEM;
		}

		if ((*ps) && strchr(CharPonctuation, *ps)){
			ps++;
// ?????????????????????????? on passe par là ??? jamais
			// Pour l'instant on ne fait pas de while car sinon '][' est
			// considéré comme un tout ce qui ne va pas !!!
			// ou bien alors il faut faire une recherche dans l'arbre
			// à chaque tour pour se rendre compte que [ est une ponct
			// mais que ][ ne l'est pas. Cela soulève le problème
			// des opérateur et ponctuations multi-caractère et surtout
			// dans le cas où ils seraient dans le même arbre avec un sous
			// ensemble de l'un dans l'autre exemple: '->' et '>'
			// Donc à étudier.
			while (0){ //((*ps) && strchr(Ponctuation, *ps)){
				// Suite du nom de variable ou du mot réservé
				ps++;
			}
			// récupérer le mot de ponctuation:
			strncpy(mot, pc, ps-pc);
			mot[ps-pc] = '\0';
			// Rechercher la ponctuation
			tko	=	WhatObject(mot, type, &reft);
			// Renseigner l'élément sémantique de la phrase
			*newstmt	=	tko;
			while ((*ps == ' ') || (*ps == '\t') || (*ps == '\n')) ps++;
			*src		=	ps;		// mettre à jour le pointeur en sortie
			TSemantic	*elt = new TSemantic(type, tko, reft, mot);
			Phrase->Append(elt, NULL);
			return OK;
		}

		// Arrivés à ce stade le pointeur courant 'ps' pointe après l'élément
		// syntaxique que l'on vient d'analyser, donc sur le 1er caractère du
		// séparateur ou délimiteur suivant:
		if (*pc == ' '){
			while ((*ps == ' ') || (*ps == '\t') || (*ps == '\n')){
				ps++;
			}
		}
		pc++;
	}
	// Par défaut NOT FOUND
	return	NOTFOUND;
}
//////////////////////////////////////////////////////////////////////////////
// Destruction d'un statement "unitaire" ou "individuel".					//
//////////////////////////////////////////////////////////////////////////////
TStmtI :: ~TStmtI()
{
	if (SyntaxTree)	delete SyntaxTree;	// Arbre syntaxique "précompilé"
}
//////////////////////////////////////////////////////////////////////////////
// Construction d'un statement "unitaire" ou "individuel".					//
// Il faut noter que l'arbre syntaxique est défini au cours de la			//
// compilation.																//
//////////////////////////////////////////////////////////////////////////////
TStmtI :: TStmtI()
{
	SyntaxTree	=	new TGraphe;		// Création Arbre syntaxique vide
}
//////////////////////////////////////////////////////////////////////////////
// Destruction d'un statement "bloc" ou "multiple".							//
//////////////////////////////////////////////////////////////////////////////
TStmtM :: ~TStmtM()
{
	if (Stmts)	delete Stmts;	// Arbre syntaxique "précompilé"
}
//////////////////////////////////////////////////////////////////////////////
// Construction d'un statement "bloc" ou "multiple".						//
// Il faut noter que la liste des statements unitaires sera remplie au cours//
// de la compilation du code source en pseudo-code.							//
//////////////////////////////////////////////////////////////////////////////
TStmtM :: TStmtM()
{
	Stmts	=	new TList();		// Création liste d'instructions unitaires
}
//////////////////////////////////////////////////////////////////////////////
// Virtuelle d'exécution d'une instruction unitaire.						//
// On exécue l'arbre syntaxique	précompilé.									//
//////////////////////////////////////////////////////////////////////////////
short TStmtI :: Execute(void *params)
{
	short ret = OK;
	// Le graphe syntaxique est exécuté, ce qui provoque l'évaluation,
	// (càd l'exécution) de l'instruction unitaire, si complexe soit
	// elle.

	// Attention: pour l'instant il n'existe aucune méthode Execute,
	// spécifique aux graphe. C'est donc TContenu::Execute qui est
	// appelé et qui pour l'instant ne fait rien
	ret = SyntaxTree->Execute(params);

	if (ret){
		// Gestion des erreurs du process, debuggage ...
	}
	ret = KO;
	return ret;
}
//////////////////////////////////////////////////////////////////////////////
// Virtuelle d'exécution d'un bloc: on exécute chaque instruction unitaire	//
// dans l'ordre.															//
//////////////////////////////////////////////////////////////////////////////
short TStmtM :: Execute(void *params)
{
	long  i, n = Stmts->Cardinal();
	short ret = OK;
	// Chaque statement est exécuté avec code retour
	for (i = 0; i < n; i++){
		ret	=	(*Stmts)[i].Execute(params);
		if (ret){
			// Gestion des erreurs du process, debuggage...
			break;
		}
	}
	return ret;
}
//////////////////////////////////////////////////////////////////////////////
// Construction d'un objet de classe TGrammaire.							//
//////////////////////////////////////////////////////////////////////////////
TGrammaire :: TGrammaire(char *fichier)
{
	Graphs	=	new TList;			// Liste d'arbres partiels
	Datas	=	new TList;			// Données d'état transitoire

	// Création du 1er Graphe
	TGraphe* Graph		=	new TGraphe();
	// Ajout à la liste des graphes
	Graphs->Append(new TAtom(Graph));
	
	// racine de l'arbre
	racine	=	new TGraphNode("RACINE", Graph->DicoNodesI, Graph->DicoNodesN);
	// Par défaut, on considère que les graphes définissant le langage sont orientés
	// Cela signifie que si l'on veut aller d'un Node fils vers le Node père, on doit
	// définir un 2nd arc.
	Graph->Oriented = 1;
	// Après la racine, on ne peut que faire des déclarations
	TGraphNode *declar	=	new TGraphNode("DECLARATION", Graph->DicoNodesI, Graph->DicoNodesN);
	TGraphArc *a1 = Graph->AddArc(racine, declar, "Racine->Declare");
	// Par contre après une déclaration, on peut avoir d'autres déclarations
	// donc boucler.
//	TGraphArc *a2 = Graph->AddArc(declar, declar, "Declare->Declare");

	// Node état courant (au début la racine)
	status	=	declar;
	
	// Ajouter les arcs et nodes aux listes globales du Graphe.
	// Remarque: à terme il serait souhaitable que lorsque l'on fait appel
	// à la méthode 'TGraphe::AddArc(...)', les nodeset arcs concernés soient
	// ajoutés automatiquement aux listes globales du graphe ce qui n'est pas
	// le cas à l'heure actuelle, où l'on est obligés de spécifier en les
	// ajoutant aux listes globales, que les nodes et les arcs intervenant
	// dans la séquence, appartiennent bien au Graphe !!!!!
//	Graph->Arcs->Append(a1, a2, NULL);
	Graph->Arcs->Append(a1, NULL);

	Graph->Nodes->Append(racine, declar, NULL);
	// ---------------- Suite du chargement de la grammaire ---------------	//
	// Pour la suite de la grammaire, un fichier de méta-langages est lu:
	// le format du fichier de définition de la grammaire est du genre:
	//
	// :SYMBOLE				définition d'un Node méta élément du langage
	// SYMBOLE.SUIVANT		définition d'un Arc du méta langage signifie:
	//						"après SYMBOLE on peut trouver SUIVANT"
	// :SYMBOLE:AUSSI		définition d'un héritage. "SYMBOLE" peut être
	//						un "AUSSI"
	// :SYMBOLE:AUSS2		ou alors "SYMBOLE" peut être un "AUSS2"
	// --------------------------------------------------------------------	//
	// Appel à la méthode de chargement de la grammaire à partir d'un fichier
	// de définition du méta langage.
	if (fichier) Load(fichier);
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Destruction d'un objet de classe TGrammaire.								//
//////////////////////////////////////////////////////////////////////////////
TGrammaire :: ~TGrammaire()
{
	if (Graphs)	delete Graphs;
	if (Datas)	delete Datas;
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Vérification de la cohérence de la liste des arcs sortants de Ndp et		//
// descente éventuelle des liaisons Ndf.									//
// La fonction est récursive au cas où le problème de cohérence se répercute//
// sur les niveaux inférieurs, bien que cela ne risque pas trop d'arriver.	//
//////////////////////////////////////////////////////////////////////////////
short TGrammaire :: VerifArcs(TGraphNode	*Ndp, TGraphNode	*Ndf, short typeA, char *nom1, char *nom2, TGraphe *Graph)
{
	char		nmarc[250];
	TGraphArc	*arc;

	// Parcour des arcs sortant de Ndp pour voir si tous les arcs
	// sortant sont de type:
	// IS_FOLOW_BY:ou IS_A_OR_ISA
	TList			*Arout	=	(TList *)Ndp->ArcOut;
	long			i, n;
	TGraphNode		*ndi;
	TGraphArc		*ari;
	TLong			*typarc;
	// Parcours à la recherche du bon "MétaGraphe"
	n	=	Arout->Cardinal();

	for (i = 0; i < n; i++){
		ari		=	(TGraphArc *)Arout->GotObj(i);
		ndi		=	ari->ToNode;
		typarc	=	(TLong *)(ari->props);
		if (typarc->data == IS_A_OR_ISA){
			// Normalement si un des arcs sortants est de ce type
			// il doivent tous l'être.
			// On doit alors créer un Arc sortant en dessous de ndi
			// vers Ndf de type typeA soit IS_FOLOW_BY
			sprintf(nmarc, "%s->%s", ndi->NmNode, nom2);
			Graph->Arcs->Append((arc =Graph->AddArc(ndi, Ndf, nmarc)), NULL);
			arc->props	=	new TLong(typeA);
		}else{
			// Si l'arc sortant n'est pas de classe IS_A_OR_ISA
			// on part du principe qu'ils sont tous du type
			// IS_FOLOW_BY
			// et dans ce cas on crée un seul arc sous le node Ndp
			// puis on break et sort
			n	=	0;
			break;
		}
	}
	if (!n){
		// Si on arrive là c'est que l'on a aucun arc sortant. Par convention on
		// DOIT définir les arcs de type IS_A_OR_ISA avant les arcs de type
		// IS_FLLOW_BY
		sprintf(nmarc, "%s->%s", nom1, nom2);
		Graph->Arcs->Append((arc =Graph->AddArc(Ndp, Ndf, nmarc)), NULL);
		arc->props	=	new TLong(typeA);
	}

	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// Cette fonction effectue les tâches suivantes:							//
// - Recherche des Nodes nommés  'nom1' et 'nom2' dasn le DICO des noms de	//
//   Nodes du graphe														//
// - Si les Nodes sont non trouvés on les crée avec comme attributs			//
//   'typeR1' (pour le pères), 'typeR2' (pour le fils).						//
// - Si 2 Nodes sont passés en paramètres (donc nom2!=NULL), on crée aussi	//
//   un ARC orienté (pour l'instant), reliant père (nom1) et fils (nom2).	//
//																			//
// Si tout se passe bien on retourne OK, sinon on retourne KO.				//
//																			//
// Les relations codables sont:												//
// - Une simple déclaration :NOM1. C'est une déclaration TypeR=DECLARE.		//
// - Une relation: :NOM1:NOM2 (nom2 dérive de nom1 ou encore "Est Un..")	//
//   typeR = ISA_OR_ISA.													//
// - Une relation: NOIM1.NOM2 (après nom1 il peut y avoir un nom2).			//
//   typeR :																//
// Si on sait que l'on a 2 MétaNodes, par exemple :XX:YY, on a en entrée	//
// typeNode=DECLARE_LB (caractéristique du node=Méta) et type2=META_META	//
// liaison = META vers META													//
// Si on a qu'un élément de type :XX, on sait que c'est un MétaNode, mais	//
// on ne créara pas d'arc descendant (donc type2=UNDEF)						//
// Si on n'a au contraire que des Nodes de sucession: XX.YY, on ne peut		//
// pas savoir si ce sont des Méta Nodes ou pas tant que l'on ne les a pas	//
// recehrché: après si l'on a trouvé les 2 Nodes on sait s'ils sont Méta ou	//
// non et on peut en déduire les attributs des Arcs sortants.				//
// Par conte, si l'on met XX.YY avant d'avoir défini le(s) symbole(s) XX et	//
// YY, on ne suara pas si l'on a à faire avec des métaNodes ou non, ni en	//
// déduire les attributs des arcs sortants.									//
// QUE faire ?																//
// Le + simple pour l'instant est de fixer la contrainte que l'on ne peut	//
// pas référencer un MétaNode cité dans une relation XX.YY, sans l'avoir	//
// déjà déclaré par l'instruction :XX (sinon il sera compris comme un Node	//
// "Simple".																//
// On peut aussi, mais c'est + compliqué, lorsquye l'on trouve une			//
// définition :XX, mettre à jour son type à Métak, puis modifier tous ses	//
// descendants pour que ses Arcs sortants voient leur classe modifiée en	//
// METE_META, ou META_NORM selon la classe du Node fils.					//
//																			//
//////////////////////////////////////////////////////////////////////////////
short TGrammaire :: AddRelation(char *nom1, char *nom2, short typeND, short typeNF, short typeA)
{
	TString		*s;
	TGraphe		*Graph;
	TGraphNode	*Ndp	=	NULL;	// Node père
	TGraphNode	*Ndf	=	NULL;	// Node fils
	TKeyObj		*op, *of;
	long		dat1, dat2;
	char		nmarc[250];

	// On retire avant et après les espaces \n et \t que l'on 
	// rencontre pour chaque identifiant.
	if (nom1) nom1 = XTrim(nom1, nom1, "\n \t");
	if (nom2) nom2 = XTrim(nom2, nom2, "\n \t");
	// On recherche dans le DICO le nom 'nom1'
	s		=	new TString(nom1);
	// Remarque: pour l'instant on utilise que l'élément n° 0
	// de la liste des graphes syntaxiques de la liste 'TProcess::Graphs'
	Graph	=	(TGraphe *)Graphs->GotObj(0);
	// Recerche dans l'arbre des Nodes du Graphe de celui possédant
	// la clé (le nom'nom1')
	op		=	Graph->DicoNodesN->GetWhere(s);
	if (!op){
		// Le Node n'existe pas dans le dictionnaire
		Ndp	=	new TGraphNode(
			nom1, 
			Graph->DicoNodesI, Graph->DicoNodesN, NULL,
			new TLong(typeND));
		// Ajout dans liste des nodes du graphe
		Graph->Nodes->Append(Ndp, NULL);
	}else{
		// Le Node existe déjà dans le dictionnaire
		// l'adresse du Node est stockée en 1er attribut de la "feuille"
		// 'op', donc en 1er élément de de liste
		Ndp	=	(TGraphNode *)(&((*op->LstData)[0][0]));
		if (Ndp->props){
			dat1	=	((TLong *)Ndp->props)->data;
			// Si le Node n'est pas déjà Méta, on le met si bien entendu
			// TypeN vaut META_NODEP
			if ((dat1!= META_NODEP) && (typeND != UDEF_NODEP)) {
				((TLong *)Ndp->props)->data	=	typeND;
				// Remise à jour de dat1
			}
		}else{
			Ndp->props			=	new TLong(typeND);
		}
	}
	//////////////////////////////////////////////////////////////////////////
	// Ici, on doit vérifier si dat1 est toujours la même valeur de			//
	// propriété qu'avant, car en effet, on a vu que le type du Node		//
	// était  susceptible de changer au fur et à mesure que l'on analyse	//
	// le texte du MétaGraphe. Et si ce n'est pas le cas (le type change),	//
	// tous les arcs sortants doivent aussi changer de type					//
	//////////////////////////////////////////////////////////////////////////
	dat1	=	((TLong *)Ndp->props)->data;
	// Donc si changement, parcoure des arcs sortants de Ndf

	// Ajouter le nouveau fils 'nom2' au Node père Ndp
	if (nom2){
		// Rechercher si 'nom2' (fils) existe dans le DICO
		s	=	new TString(nom2);
		of	=	Graph->DicoNodesN->GetWhere(s);
		if (!of){
			// Le Node n'existe pas dans le dictionnaire
			Ndf	=	new TGraphNode(
				nom2, 
				Graph->DicoNodesI, Graph->DicoNodesN, NULL,
				new TLong(typeNF));
			// Ajout dans la Liste des Nodes du Graphe
			Graph->Nodes->Append(Ndf, NULL);
		}else{
			// Récupérer le Node, puis la propriété 'props' contenant
			// simplement le type du NODE
			Ndf	=	(TGraphNode *)of->GetAttrib(0,0);
			if (Ndf->props){
				// Si cette propriété existe déjà, on la force avec
				// la nouvelle valeur passé en paramètre SI:
				// elle est d'une valeur plus haute dans la hiérarchie
				// des Nodes:
				// Un META node ne doit pas redevenir un simple NODE
				// Sinon on laisse le Node comme il est.
				dat2	=	((TLong *)Ndf->props)->data;
				// Remarque: pour le type du Node de fin on se sert encore des attributs
				// du node de départ, à l'aide de l'attribut de l'arc typeA
				if ((dat2 != META_NODEF) && (typeNF != UDEF_NODEF)){
					// Modif
					// remarque: il est possible si l'on a trouvé :XXX
					// avant tout, que l'on ait mis META_NODEP dans la propriété
					// du node, et puis ensuiote, on trouve :YYY:XXX et du coup
					// XXX est en node final et non de départ (et vice versa)
					// En fait, ce qui peut être le Node Gauchae (ou P=pere) à
					// un momment donné, peut très bien devenir F=fils dans une
					// liaison plus tard.
					((TLong *)Ndf->props)->data	=	typeNF;
				}
			}else{
				// Pas de propriétés bine que Node existe (il n'y a que les
				// appels en début de création de l'objet qui peuvent être
				// dans ce cas: dfonc normalement on ne devrait pas passer par là!
				Ndf->props			=	new TLong(typeNF);
			}
		}
		// Remise à jour de dat2
		// ici, on doit vérifier si dat2 est toujours la même valeur qu'avant et si ce
		// n'est pas le cas tous les arcs sortants doivent changer de type
		// (seulement si dat2 existait déjà et a changé)
		// A FAIRE...
		dat2	=	((TLong *)Ndf->props)->data;
		// Donc si changement, parcoure des arcs sortants de Ndf

		//////////////////////////////////////////////////////////////////////
		// Pour l'instant on crée un Arc à Sens unique:						//
		// On ne le crée que si l'on a 'nom2' c'est à dire un 2nd Node		//
		//////////////////////////////////////////////////////////////////////
		TGraphArc *arc;
		// 2: Recherche de Ndf sur les Nodes sortants de Ndp:
		// Il faut rechercher si l'ARC existe ou non puis mettre à jour
		// Son attribut:
		// Soit on parcourre la liste des arcs sortants de Ndp pour voir
		// Si 'Ndf' existe déjà, soit on se sert du dictionnaire des Id
		// ou des noms d'arcs (qui sont créés/gérés automatiquement par
		// les appels à AddArc(...)).
		// Sachant que l'indexation par ID du TGenTree des Arcs est par
		// opposition à son nom, fixé par le programmeur, une séquence
		// interne sous forme de long.

		// On par du principe qu'il est plus court de chercher dans la
		// liste arcs sortants (+ petite à priori que l'arbre de
		// l'ensemble des Arcs)
		// D'ailleurs, on remarque au passage que les Arcs sortant ou
		// Entrants dans les Graphes sont gérés sous forme de TList, mais
		// qu'on aurait aussi bien pu les gérer sous forme d'arbre AVL ou
		// autre pour le cas où un graphe présetnerait la caractéristique
		// d'avoir de nombreux Arcs Entrants et/ou Sortants pour chaque
		// Node: cela accélérerait la recherche mais consommerait un
		// peu plus d'espace.

		// La fonction GetObjWhere de la classe TList semble tout à fait
		// correspondre à nos besoins en terme de recherche:
		// Le newa = olda = ... est fait exprès
		TRecip	*sp;
		sp	=	Ndf->EstFilsDe(Ndp->ArcOut);
		if (sp){
			arc =(TGraphArc *)(sp->fils);
			// On a déjà un arc, il faut simplement savoir ce que on va
			// y mettre comme attribut 'props'=typeA
			// On se contente de modifier 'props' existant
			if (arc->props){
				((TLong *)arc->props)->data	=	typeA;
			}else{
				arc->props	=	new TLong(typeA);
			}
		}else{
			// Règle de construction de la grammaire:
			// - Si X est un MétaNode
			// - Si X possède n fils X->Y,  X->Z .. et Y, Z sont des MétaNodes
			//   ayant pour type d'arc X-> de type ISA_OR_ISA
			// - Si par ailleurs, l'arc que l'on est en train de créer est de type
			//   IS_FOLOW_BY (cet arce est noté X->F)
			// - Alors la règle de substitution veut que pour chaque fils Y,Z...
			//   de X, on crée un arc Y->F, Z->F ... de même type (IS_FOLOW_BY)
			//
			// Cela signifie simplement que pour un niveau donné de l'arbre
			// on ne mélange pas les Nodes dons les arces sont de type
			// ISA_OR_ISA (substitutions) et les arcs de type succession).
			// En effet, si un niveau est "substitution", il faut que les
			// successeurs (IS_FOLOW_BY) soient connectés à chaque interprétation
			// (donc chasque elt substituable) du niveau.
			//
			// Cela revient donc à "descendre" une relation de type IS_FOLOW_BY
			// au niveau du dessous.
			// De plus, si il arrivait que une fois les n arcs créés au niveau
			// inférieur, on ait déplacé le problème au niveau du dessous
			// parceque sous un des nodes sortants de X, il y avait un liste
			// d'alternatives, il faudrait alors aussi créer d'autres arcs
			// encore au niveau inférieur et ainsi de suite
			//
			// Génération un nom pour l'arc ainsi créé:
			if ( (typeA & IS_A_OR_ISA)){
				sprintf(nmarc, "%s:%s", nom1, nom2);
				// On crée l'arc, mais aussi l'attribut 'props'
				Graph->Arcs->Append((arc =Graph->AddArc(Ndp, Ndf, nmarc)), NULL);
				arc->props	=	new TLong(typeA);
			}else{
				// arc de type IS_FOLOW_BY:
				// On appelle une fonction qui vérifie l'homogeneité
				// de la liste des arcs sortants de Ndp
				// et qui crée le nouvel Arc et descend au besoin
				// le Node Ndf pour assurer la cohérence
				VerifArcs(Ndp, Ndf, typeA, nom1, nom2, Graph);
			}
		}
		
	}
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// Chargement du graphe de la Grammaire.									//
//																			//
// Le chargement de la grammaire s'effectue à partir d'un fichier de		//
// définition des règles du Langage ou "MétaLangage".						//
// La syntaxe de ce fichier est à la fois:									//
// - très simple:															//
//   Il n'y a que 3 type d'instructions.									//
//   1: déclarations de symboles. On déclare uun symbole en tapant le texte	//
//      ":SYMBOLE" (avec ':' avant le nom du symbole). Cela signifie que	//
//      l'on crée simplement un Node de symbole qui servira dans l'analyse	//
//      du code source.														//
//   2: déclarations de relations entre symboles. Cette première relation	//
//      sera nommée "... peut être Un ..." et permet de définir une			//
//      hiérarchie d'héritage entre symboles. Plusieurs déclarations		//
//      permettent de définir des relations du type:						//
//      SYMBOLE1 peut être soit un:											//
//        SYMBOLE2     ou bien un											//
//        SYMBOLE3     ou bien un											//
//        SYMBOLE4															//
//      La syntaxe d'une telle relations est :SYMBOLE1:SYMBOLE2, puis		//
//      :SYBOLE1:SYBOLE3, etc ...											//
//																			//
//   3: déclarations de relations entre symboles. Cette seconde relation	//
//      sera nommée: "Après Un ... Il peut y avoir Un ...".					//
//      C'est une relation de "précédence", qui permet de vérifier quels	//
//      sont les sous-graphes qui sont légaux au sens de la grammaire.		//
//      exemple: lors des déclarations de variables, on commence par un type//
//      de données prédéfini ou utilisateur. Après le nom du type, on peut	//
//      avoir:																//
//      - le nom de la variable (ex: 'char toto;')							//
//      - Une étoile définissant alors un pointeur (ex: 'char *toto;')		//
//      - un début d'array subscript '['	etc ...							//
//      La syntaxe de cette relation sera:									//
//      TYPVAR.NOMVAR	après le nom d'un type on peut avoir un nom de var	//
//      TYPVAR.*		après un type on peut avoir '*' (pointeur).			//
//		NOMVAR.[		après un non de var, on peut avoir array subscript [//
//      ... etc ...															//
//																			//
// - très rigide: il n'y a quasiement aucun contrôle. On retire simplement	//
//   les espaces, pour qu'ils ne figurent pas dans les noms des symboles.	//
//   Attention: on ne gère même pas les tablulations et autres carctères	//
//   spéciaux ce qui signifie qu'il faut mettre des espaces et non des		//
//   tabulations (on améliorera peut être cela plus tard mais il faut noter	//
//   que ce méta langage n'est pas destiné à un usage fréquent).			//
//																			//
// - On peut quand même mettre des lignes entiè-res en commentaires, pour	//
//   peu que la ligne commence par le caractère '-', peu importe le nombre	//
//   de "------".															//
//																			//
// La fonction retourne:													//
// - OK: la méta syntaxe est bonne.											//
// - KO: la méta déclaration du langage est mauvaise.						//
//////////////////////////////////////////////////////////////////////////////
short TGrammaire :: Load(char *fichier)
{
	TFichier	*ftst	=	new TFichier(fichier, TRUE, "r", 50, 1);
	char		st1[500], *st2, *ps, *pc, nom1[100], nom2[100];

	while (st2 = ftst->Fgets(st1, 400)){
		
		// 1: recherche d'un commentaire ou d'une chaîne vide:
		//    ce n'est pas une erreur, on continue...

		// Une chaîne vide ?
		st2	=LTrim(st1, st1);
		if (st1[0]=='\n') continue;
		// Un Commentaire ?
		if (strchr(st2, '-')) continue;

		// 2: recherche d'une relation à base de ":A" ou ":A:B"
		pc = ps = NULL;
		pc = strchr(st2, ':');
		if (pc) ps	=	strchr(pc+1, ':');
		if (pc && ps){
			// Extraction de 'nom1'
			strncpy(nom1, pc+1, ps-pc);
			nom1[ps-pc-1] = '\0';
			// Extraction de 'nom2':
			short	n1	=	strlen(st2)-2;
			char	*px	=	&st2[n1];
			short	n2	=	px - ps;
			strncpy(nom2, ps+1, n2);
			nom2[n2]	=	'\0';
			pc = nom1;
			ps = nom2;
		}else if (pc){
			// Simple déclaration de méta-symbole:
			ps = &st2[strlen(st2)-2];
			strncpy(nom1, pc+1, ps-pc);
			nom1[ps-pc] = '\0';
			pc = nom1;
			ps = NULL;
		}
		// Mise en place de relation ou déclaration du méta-symbole
		if (pc || ps){
			if (pc && !ps){
				// Ajouter META comme node suivi d'une relation
				// META->ICONNU par défaut
				AddRelation(pc, ps, META_NODEP, UDEF_NODEF, IS_A_OR_ISA);
			}else if (pc && ps){
				// Ajouter META comme node suivi d'une relation
				// META->SIMPLE par défaut
				AddRelation(pc, ps, META_NODEP, SMPL_NODEF, IS_A_OR_ISA);
			}
			continue;
		}

		// 3: recherche d'une relation à base de "A.B"
		pc = strchr(st2, '.');
		if (pc) ps = strchr(pc+1, '\n');
		if (pc && ps){
			// Extraction de 'nom1'
			strncpy(nom1, st2, pc-st2);
			nom1[pc-st2] = '\0';
			// Extraction de 'nom2':
			pc++;
			strncpy(nom2, pc, ps-pc);
			nom2[ps-pc]	=	'\0';
			if (strlen(nom2) == 0) return KO;	// pas de 'nom2'
			pc = nom1;
			ps = nom2;
		}else if (pc){
			// Si on a pc (donc un point) mais pas de \n, erreur
			return KO;
		}
		// Codage de la relation
		if (pc || ps){
			// On en sait pas encore si il faut qualifier des relations
			// META vers META ou simples ....d'où UNDEF
			// qui sera précisé dans AddRelation en fontion de l'exsitance
			// des differents Nodes passés en Paramètres
			// Les Nodes seront SIMPLE_NODE sauf si on découvre qu'ils sont déjà
			// DECLARE_LB
			if (pc && !ps){
				// Ajouter META comme node suivi d'une relation
				// META.ICONNU par défaut
				AddRelation(pc, ps, SMPL_NODEP, UDEF_NODEF, IS_FOLOW_BY);
			}else if (pc && ps){
				// Ajouter META comme node suivi d'une relation
				// META.META par défaut
				AddRelation(pc, ps, SMPL_NODEP, SMPL_NODEF, IS_FOLOW_BY);
			}
			continue;
		}else{
			return KO;
		}
	}
	delete ftst;	// libérer fichier
	return OK;		// Sortie
}

//////////////////////////////////////////////////////////////////////////////
//																			//
// Fonction de test de la première étape dans l'analyse syntaxique du texte	//
// d'un programme. Les étapes principales sont les suivantes:				//
//																			//
// On parcoure le texte:													//
// - On remplace tous les caractères '\n', '\t', et les multiples caractères//
//   ' ' ou '\n' '\t' par un espace unique.									//
// - Chaque ligne de texte est stockée dans une des lignes de la liste ou du//
//   tableau représentant le texte, afin d'avoir un accès indexé du code	//
//   source pour les fonctionalistes de DEBUG.								//
// - dès que l'on rencontre un caractère qui fait partie de l'ensemble des	//
//   caractères pouvant faire partie des noms de variables, fonctions...	//
//   On vérifie quand même que cela ne commence pas par un caractère		//
//   numérique, car aucun identificateur ne doit commencer par des 0,1,2...	//
//   (dans ce cas il peut s'agir de constantes).							//
//   On récupère alors les caractères, TANT QUE ce sont de caractères de	//
//   l'ensemble des caractères d'identificateurs.							//
//   * Jusqu'à ce qu'on rencontre un caractère d'un autre type, à savoir un	//
//   séparateur, ' ', '\n', '\t', ou bien ':', ':', '.', '-', etc...		//
//   * On recherche dans les listes, si ce nom est répertorié dans la liste	//
//     des types de données prédéfinies ("int", "float", "double", ...) ou	//
//     bien de types utilisateurs, ainsi que dans la liste des mots réservés//
//     car dans de cas, il peut s'agir d'une								//
//     déclaration de variable et la chaîne et alors non pas le nom d'une	//
//     variable, mais le type qui précède la déclaration de variables.		//
//   * Ainsi, on sait que l'on a extrait le nom:							//
//     - d'une variable,													//
//     - d'une fonction,													//
//     - d'une classe, ...etc ...											//
//   * Ou bien, dans la cas contraire, à un type prédéfini, une classe, un	//
//     mot réservé. Remarque: par contre on ne cherche pas dans la liste des//
//     opérateurs car les caractères servant aux opérateurs, ne peuvent pas	//
//     être composés de caractères "normaux". Contrairement aux noms de		//
//     variables et mots réservés, il n'y a pas d'intrersection entre les 2	//
//     ensembles de caractères.												//
//																			//
// - A chaque fois que l'on trouve un nom de variable, on doit pouvoir la	//
//   trouver dans le dictionnaire, puisque la déclaration se fait toujours	//
//   avant l'utilisation. On y accède alors par le dictionnaire des			//
//   indexé par les noms.													//
//   Pour les fonctions, et comme ne C traditiooenl, on doit aussi avoir	//
//   forcément déjà rencontré le corps (ou la déclaration des fonctions.	//
//   On remplace dans le "pseudo-code", le nom d'identificateur par la		//
//   chaîne ¤ABCD, où '¤' est le préfixe signifiant "identificateur", et	//
//   'ABCD' étant l'adresse en héxadécimal du pointeur d'objet de			//
//   pseudo-code associé (addrsse de la var ou fonction dans le DICO).		//
//																			//
// - Lorsque l'on détecte un opérateur, on le remplace par le symbole £XXXX	//
//   où XXXX est l'adresse du schéma générique syntaxique de l'opérateur.	//
//   cela permet de coder les opérateur comme les variables sur 5 caractères//
//   et d'accéder directement à l'adresse de l'objet arbre élémentaire		//
//   syntaxique, comme on accède directement à l'adresse de la variable.	//
//   tous les opérateur sont stockés sur 3 caractèr							//
// - Lorsque l'on rencontre un nom de type de données, c'est parceque il	//
//   suit une liste de noms de variables, avec éventuellement, des			//
//   initialisations. On a alors aussi un modèle syntaxique des décalrations//
//   de variables, qui permet de contrôller les erreurs à la compilation.	//
//																			//
//   Exemple de schéma:														//
//   1: nom de type.														//
//     1.1: doit être suivi d'un séparateur (espace, tabul ...)				//
//     1.2: puis suivi de [1 ... n] sous arbres:							//
//        [1.2.0  une éventuelle "*" (pointeur)]							//
//        1.2.1  nom de variable.											//
//           Suivi d'un liste de [0 à n] sous-arbres:						//
//           [1.2.1.0 suivi d'un "[" (tableau)								//
//            1.2.1.1 suivi alors d'une constante, puis d'un "]"			//
//           [1.2.1.1 suivi en option d'un signe '='						//
//            1.2.1.2 suivi d'une constante									//
//            La conctante est elle même un arbre logique qui répète la		//
//            structure des tableaux si il existe. Elle doit aussi respecter//
//            le type élémentaire trouvé en début de déclaration à savoir:	//
//            "eeeee" si un char ou char*, un numérique si int, float,double//
//           ]																//
//        1.2.2  suivi d'une virgule.										//
//        1.2.3  ou bien d'un ";" (fin de liste)							//
//
//   Lors de l'analyse, la détermination du type viendra crééer un pointeur	//
//   d'objet TObj* dérivé correspondant, sous le nom dans le dictionnaire	//
//   des variables, le nom servant de clé d'accès. Si une initialisation de	//
//   constante est faite, le TObj dérivé prendra cette constante.			//
//																			//
// - Ensuite, on doit crééer une liste prédéfinie des comportements			//
//   syntaxiques de chaque opérateurs, contrairement aux fonctions dont le	//
//   comportemant ne peut être défini que lorsque l'on rencontre le corps	//
//   de la fonction.														//
//   L'arbre syntaxique élémentaire est représetné de la façon suivante:	//
//   * Le Node "central" représente l'opérateur (qu'il soit binaire ou		//
//     unaire), ou bien la fonction.										//
//     Ce node central symbolise un traitement.								//
//   * Les Node entrants et allant vers le Node central, sont les opérandes.//
//     Pour un opérateur binaire par exemple, on a 2 nodes entrants			//
//     représentant chacun des 2 operandes.									//
//   * Le node Sortant représente le résultat de l'opérateur ou de la		//
//     fonction.															//
//   * Lorsqu'il s'agit d'un fonction utilisateur, les arguments ou			//
//     opérandes sont les nodes entrants classés de gauche à droite et on ne//
//     connait leur nombre qu'une fois le code compilé.						//
//   * Par contre, le schéma des opérateurs binaires est toujours le même et//
//     il en va de même pour les opérateurs unaires.						//
//////////////////////////////////////////////////////////////////////////////
short AnalyzeString(char *fic)
{
	TFichier	*ftst	=	new TFichier(fic, TRUE, "r", 50, 1);
	char		*st2, st1[401];
	TProcess	*Main;
	TKeyObj		*tko	= NULL;
	int			type;
	int			Retour = KO;

	// Création d'un process principal
	Main	=	new TProcess;

	// Boucle de lecture par ligne jusqqu'au \n
	while (st2 = ftst->Fgets(st1, 400)){

		// Etape 1: remplacer tous les '\t' ,  ' ', et '\n'
		// par un ' ' unique: voir si on le fait ou non car
		// on peut aussi se débrouiller à sauter les caractères
		// indésirables.

		// besoin d'un élément syntaxique suivant ?
		// (initialelement: toujours vrai) !
		Retour = Main->GetNextStat(&st2, tko, type);
		while ((Retour == OK) || (Retour == ENDSTAEM)) {
			if (Retour == ENDSTAEM){
				// Fin de prhase sémentaique unitaire
				// La 'phrase' est finie: on en ajoute une seconde
				// pour préparer la suite avec ou sans lecture
				Main->Phrase->Append(new TList());
				Main->line++;
			}else{
				// Mot sémantique
				int avoir = 0;
			}
			Retour = Main->GetNextStat(&st2, tko, type);
		};
	}
	// C'EST PLUTOT à la fonction récursive NeedNextStat qu'i incombre
	// de positionner sur l'élément sémantique ou la phrase suivante!!!
	Main->i = Main->j = 0;
	Main->SetNextSem();

	// Normalement ne doit pas supprimer les éléments physiquement
	// vide juste la liste
	if (Main->chaine) delete Main->chaine;
	Main->chaine	=	new TList();

	TGraphNode		*ndi;
	long			c;
	long			n;

	while (Main->NeedNextStat(Main->Gram->status) != FIN){
		n	=	Main->chaine->Cardinal();
		for (c = 0; c < n; c++){
			ndi	=	(TGraphNode *)Main->chaine->GotObj(c);
		}
		if (Main->chaine) delete Main->chaine;
		Main->chaine	=	new TList();
	}
	delete ftst;
	return OK;
}
