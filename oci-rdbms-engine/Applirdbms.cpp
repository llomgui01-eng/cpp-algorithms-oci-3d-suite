#include "stdafx.h"
#include <string.h>

#ifndef APPLIRDBMS
	#include "applirdbms.h"
#endif

//////////////////////////////////////////////////////////////////////////////
// Requêtes Système, DBA, et Variables Globales Utiles au Module			//
// Ce fichier HEADER ne possédera que des variables static/globales et non	//
// Modifiables, ce qui permettra éventuellement de mettre la librairie en	//
// Multi-Threaded DLL".														//
//////////////////////////////////////////////////////////////////////////////
#include "allreqs.h"
#include "specif.h"	// Header spécifique pour les tests à supprimer + tard


//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TConnection :: TConnection() 
{
	state = DISCONNECTED;  
	memset(&lda,0,sizeof(Lda_Def));
	memset(hda,0, HDA_SIZE); 

	memset(Server,0,sizeof(Server));
	memset(Base,0,sizeof(Base));
	memset(User,0,sizeof(User));
	memset(Pwd,0,sizeof(Pwd));
}

//////////////////////////////////////////////////////////////////////////////
// Constructeur de la classe Cconnection.									//
//////////////////////////////////////////////////////////////////////////////
TConnection::~TConnection() 
{
	refapp	=	NULL;
	if (state == CONNECTED){
		if (disconnect()){
			display_error(
				__FILE__, __LINE__,
				"Try to disconnect an non connected 'CConection' object");
		}
	}
} 
//////////////////////////////////////////////////////////////////////////////
// Cryptage du mot de passe.												//
//////////////////////////////////////////////////////////////////////////////
char *TConnection::EnCrypt(char *pwd)
{
	char *c = pwd;
	while (c && (*c)!='\0') *c++='*';
	return pwd;
}
//////////////////////////////////////////////////////////////////////////////
// Connection à une BASE de DONNEE ORACLE quelconque.						//
//////////////////////////////////////////////////////////////////////////////
sword TConnection::Connect(TObjRDBMS *appli, char *username, char *password, char *descriptor)
{
  sword status; 
  if (state == CONNECTED){
	  // Objet déjà connecté:
	  return (CONERR_ALRCON);
  }
  // Pointeur de référence sur l'objet application possédant la connection:
  refapp	=	appli;
  if ((status =     olog(&lda, hda, (text *)username, -1,
                     (text *)password, -1, (text *)descriptor, -1,
                     OCI_LM_DEF)) == 0){
    // Connection réussie
    state = CONNECTED;
	strcpy(User, (char *)username);
	strcpy(Pwd,  EnCrypt((char *)password));
	if (descriptor) strcpy(Base, (char *)descriptor);
    printf("Connected to ORACLE as %s\n", username);
  }
  return (status);
} 
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
sword TConnection::disconnect()
{
  sword status; 
  if (state == DISCONNECTED){
    // Non connecté
    return (CONERR_NOTCON);
  } 
  if ((status = ologof(&lda)) == OK){
	  // LOG OUT et COMMIT: OK
    state = DISCONNECTED;
  } 
  return (status);
} 
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void TConnection::display_error(char *file, int line, char *txt) const
{
	// Erreur Applicative:
	refapp->SetErr(
		"Application Error:File:%s Line:%d (AppError in C func:%s)\n",
		file, line, txt);
	if (lda.rc != 0){
		// Mais aussi erreur ORACLE/OCI
		sword n;
		text msg[512]; 
		n = oerhms((cda_def *)&lda, lda.rc, msg, (sword) sizeof(msg));
		refapp->SetErr("\n-- ORACLE error (TConnection class)--\n\n%s\n", msg);
		if (lda.fc > 0){
			refapp->SetErr(
				"Processing OCI function number:%d (%s)\n",
				lda.fc,					// N° de la fonction en Erreur
				oci_func_tab[lda.fc]);	// Nom de la fonction en Erreur
		}
		refapp->ErrCode		=	lda.rc;
		refapp->ErrLevel	=	ERRO;
		refapp->ErrType		=	OCI;
	}
} 


//////////////////////////////////////////////////////////////////////////////
// Méthodes de la classe CURSOR
//////////////////////////////////////////////////////////////////////////////
TCursor :: TCursor(char *stmt) 
{
	state = CLOSED;
	conn = (TConnection *)0;
	deflst	=	new TList();
	bndlst	=	new TList();
	bnolst	=	new TList();
	MaxBuf	=	NBuf	=	CurBuf	=	0;
	// Reférence à l'éventuelle structure de Lecture:
	reflec	=	NULL;
	// Reférence à l'éventuelle structure d'infos générales
	refgen	=	NULL;
	if (stmt){
		requ	=	(char *)calloc(strlen(stmt)+1, sizeof(char));
		strcpy(requ, stmt);
	}
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TCursor::~TCursor()
{
	if (state == OPENED){
		if (close()) display_error(__FILE__, __LINE__, "Error closing Cursor in ~TCursor");
	}
	if (deflst){
		delete(deflst);
		deflst = NULL;
	}
	if (bndlst){
		delete(bndlst);
		bndlst = NULL;
	}
	if (bnolst){
		delete(bnolst);
		bnolst = NULL;
	}
	if (requ) free(requ);
} 
//////////////////////////////////////////////////////////////////////////////
// Si le curseur n'a pas déjà le status "OPENED",
// - On l'ouvre
// - On positionne son status à "OPENED"
// - On sauvegarde la référence à sa connexion
//////////////////////////////////////////////////////////////////////////////
sword TCursor::open(TConnection *conn_param)
{
  sword status; 
  if (state == OPENED){
    // Curseur déjà ouvert
	 return (CURERR_ALROPN);
  } 
  if ((status = oopen(&cda, &conn_param->lda, (text *)0, -1, -1, 
                      (text *)0, -1)) == OK){
    // Ouverture ok, le status devient OPENED
    state = OPENED;
	// On sauve la référence à la connection
    conn = conn_param;
	// On initialise la ligne courrante du tampon d'accès aux données du curseur
	// à la 1ère ligne
	CurBuf	=	0;
  } 
  return (status);
} 
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
sword TCursor::close()
{
	sword status; 
	if (state == CLOSED){
    // Curseur non ouvert
    return (CURERR_NOTOPN);
  } 
  if ((status = oclose(&cda)) == 0){
    // Fermeture ok
    state = CLOSED;
    conn = (TConnection *)0;
  } 
  return (status);
} 
//////////////////////////////////////////////////////////////////////////////
// La fonction suivante permet de montrer l'endroit de l'erreur dans la		//
// requête.																	//
// En effet, c'est souvent difficile dans les requêtes très longues et avec	//
// parfois des caractères spéciaux comme les tabulations, de voir où se		//
// situe l'erreur.															//
// Ici, on procède de la facon suivante:									//
// On affiche la chîne de la requête, telle qu'elle est, en gardant les		//
// tabulations, espaces et retour chariots qui sevent à présenter le texte,	//
// ainsi, lorsque l'on affichera la requête elle gardera sa présentation	//
// lisible. Mais, à l'endroit de l'erreur, on insèrera un saut de ligne, et //
// on mettra une étoile ou un autre symbole, sous le caractère offset de	//
// l'erreur.																//
//////////////////////////////////////////////////////////////////////////////
char *TCursor :: FormatErr() const
{
	int		i	=	0, j = 0, k = 0;
	char	*pc,	*tmp, *pt, *pv;
	char	*deblign;

	tmp		=	(char *)calloc(STBIG, sizeof(char));
	pt		=	tmp;
	pc		=	requ;
	deblign	=	requ;	// debut de la ligne courante
	while (*pc){
		// lorsque l'on rencontre un retour chariot, on remet le compteur
		// de position de colonne de l'erreur à 0
		if (*pc == '\n'){
			j		=	0;
			deblign	=	pc+1;
		}else{
			j++;
		}
		if (i != cda.peo){
			// Si on est pas encore arrivé à l'offset de l'erreur,
			// on copie simplement le caractère de la chaîne de requête
			// vers la chaîne de formatage de l'erreur et on incrémente
			// les positions dans les 2 chaînes.
			*pt++	=	*pc++;
			i++;
		}else{
			// On arrive à la position de l'erreur (offset).
			// On va rechercher la fin de la ligne courante "\n" ou la
			// fin de la chaîne '\0' pour y insérer un saut de ligne
			// qui permettra d'insérer une ligne blanche avec juste
			// l'indicateur soulignant l'erreur.
			// Pour la ligne blanche d'insertion, on repart du début
			// de la ligne courrante, d'où l'intérêt de sauvegarder la
			// position de début de ligne lorsqu'elle se présente
			pv	=	pc;
			k = 0;
			// Finir quand même la ligne et insérer un suat de ligne
			// avant de reprendre la ligne blanche de marquage de l'erreur
			while ((*pv != '\n') && (*pv != '\0')){
				*pt++ = *pv++;
			}
			*pt++	=	'\n';
			pv		=	deblign;
			// On repart du début et pour chaque caractère blanc ou
			// tablulation de la ligne de la requête, on recopie le
			// même caractère. Ainsi, si on a des tabulations dans la
			// requête, on les reconduira dans la chaîne de soulignement,
			// ce qui assurera que la flêche se retrouvera bien à l'affichage
			// sous le caractère en erreur.
			// Par contre, lorsqu'il s'agit d'autre caractères, on les
			// remplace par des espaces, sauf à l'endroit de l'erreur
			// (offset), où l'on met un caractère spécial permettant de
			// mettre en évidence l'erreur.
			while ((*pv != '\n') && (*pv != '\0')){
				if (k == j-1){
					// On est à la colonne de la ligne courrante où l'offset
					// (erreur) a eu lieu: on met le caractère spécial.
					*pt =	'*';/*'^¤!#×ƒ¿«»____¦+¥ +-ÎÏ_Ì_¯¯¯¯*¯­±_¶§÷°·*/
				}else{
					// On est sur une autre colonne de la ligne d'erreur,
					// - Si on a affaire à ' ' ou '\t', on recopie ' ' ou
					// '\t'.
					// - Sinon, on remplace tout autre caractère par ' '
					if ((*pv!= '\t') && (*pv!= ' ')){
						*pt = '=';
					}else{
						*pt = *pv;
					}
				}
				// On incrémente les pointeurs, ainsi que le n° de colonne
				// sur la ligne courante de l'erreur.
				pt++;
				pv++;
				if (k > j) i++;
				k++;
			}
			// Le pointeur de caractère courant dans la requête reprend au
			// caractère suivant le dernier de la ligne en erreur
			pc = pv;
		}
	}
	*pt++=';'; *pt = '\n';
	return tmp;
}
//////////////////////////////////////////////////////////////////////////////
// Affichage complet en cas d'erreur sur une opération concernant un objet	//
// de classe TCursor.														//
// Les informations suivantes sont affichées:								//
// - Message Applicatif de l'erreur, passé par le programmeur et permettant	//
// de situer le contexte où elle a eu lieu (txt).							//
// - Message de l'erreur renvoyée par ORACLE (msg).							//
// - n° et libéllé du type de fonction OCI (obndrv, oparse ...)				//
// - n° et libéllé de l'opération SQL qu'elle soit DML, DDL ou autre ayant	//
//   provoqué l'erreur.														//
//////////////////////////////////////////////////////////////////////////////
void TCursor::display_error(char *file, int line, char *txt) const
{
	// Erreur Applicative:
	refgen->SetErr(
		"Application Error:File:%s Line:%d (AppError in C func:%s)\n",
		file, line, txt);
	if (cda.rc != 0){
		// Mais aussi erreur ORACLE/OCI
		sword n;
		text msg[STBIG]; 
		n = oerhms(&conn->lda, cda.rc, msg, (sword) sizeof(msg));
		refgen->SetErr("\n-- ORACLE error (TCursor class) --\n\n%s\n", msg);
		if (cda.fc > 0){
			if (cda.fc != OPARSE){
				// On a passé l'étape de compilation, on a donc accès
				// aux informations détaillées de la requête
				refgen->SetErr(
					"Processing OCI function(n°%d)='%s' on opération(n°%d)='%s'\n",
					cda.fc,					// N° de type fonction en Erreur
					oci_func_tab[cda.fc],	// Nom de type fonction en Erreur
					cda.ft,					// N° de fonction en Erreur
					oci_all_func[cda.ft]	// Nom de fonction en erreur
				);
			}else{
				// On peut tout aficher, sauf les informations liées
				// à l'après compilation de la requête qui a échouée
				refgen->SetErr(
					"Processing OCI function(n°%d)='%s' on offset:%d\n...%s\n",
					cda.fc,					// n° type de fonction en Erreur
					oci_func_tab[cda.fc],	// Nom type de fonction en Erreur
					cda.peo					// Parse error offset
				);
				char *tmp	=	FormatErr();
				refgen->SetErr(
					// Affichage de l'offset de l'erreur avec flêche sous
					// l'offset de l'erreur.
					tmp
				);
				free(tmp);
			}
		}
		refgen->ErrCode		=	cda.rc;
		refgen->ErrLevel	=	ERRO;
		refgen->ErrType		=	OCI;
	}	
} 
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
sword TCursor::parse(const text *stmt)
{
	return (oparse(&cda, (text *)stmt, (sb4)-1, DEFER_PARSE, (ub4) VERSION_7));
}





//////////////////////////////////////////////////////////////////////////////
// bind an input variable
//////////////////////////////////////////////////////////////////////////////
sword TCursor::bind_by_position(
					sword sqlvnum, ub1 *progvar, 
					sword progvarlen, sword datatype, 
					sword scale, sb2 *indicator)
{
	return (obndrn(	&cda, sqlvnum, progvar, progvarlen,
					datatype, scale, indicator, (text *)0, 
					-1, -1));
}
//////////////////////////////////////////////////////////////////////////////
// define an output variable
//////////////////////////////////////////////////////////////////////////////
sword TCursor::define_by_position(
					sword position, ub1 *buf,
					sword bufl, sword datatype, 
					sword scale, sb2 *indicator, 
					ub2 *rlen, ub2 *rcode)
{
	return (odefin(	&cda, position, buf, bufl, datatype,
					scale, indicator,
                    (text *)0, -1, -1, rlen, rcode));
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
sword TCursor::describe(
				sword position, sb4 *dbsize, sb2 *dbtype, 
				sb1 *cbuf, sb4 *cbufl, sb4 *dsize, sb2 *prec,
				sb2 *scale, sb2 *nullok)
{
	return (odescr(&cda, position, dbsize, dbtype, cbuf, cbufl, dsize,  prec, scale, nullok));
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
sword TCursor::execute()
{
	return (oexec(&cda));
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
sword TCursor::fetch()
{
	return (ofetch(&cda));
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
sword TCursor::get_error_code() const
{
	return (cda.rc);
}
 
//////////////////////////////////////////////////////////////////////////////
// Fonction inépendante (non membres de classes)
//////////////////////////////////////////////////////////////////////////////
void err_report(FILE *file, text *errmsg, sword func_code)
{
    fprintf(file, "\n-- ORACLE error--\n\n%s\n", errmsg);
    if (func_code > 0)
        fprintf(file, "Processing OCI function %s\n",
            oci_func_tab[func_code]);
} 
//////////////////////////////////////////////////////////////////////////////
// Fonction inépendante (non membres de classes)
//////////////////////////////////////////////////////////////////////////////
void myfflush()
{
  eb1 buf[50];
 
  fgets((char *) buf, 50, stdin);
}


int LectureTableau(TConnection *conn);
int EcritureTableau(TConnection *conn);
int EcritureLigne(TConnection *conn);
int UpdateTableau(TConnection *conn);
int TSTInsUpdArray(TConnection *conn);
int TSTLitRequ(TConnection *conn);
int TSTLitRequ2(TConnection *conn);
int TSTMultiRequ(TObjRDBMS	*pGen);

//////////////////////////////////////////////////////////////////////////////
//  PROGRAMME PRINCIPAL
//////////////////////////////////////////////////////////////////////////////
#if 0
int toto_main(TObjRDBMS	*DBapp)
{
	// Connection
	if (DBapp->Connect(username, password, descript)){
      return(EXIT_FAILURE);
    }

	// Créer un curseur associé:
// ££	TCursor *cur = new TCursor();
	// Ajouter le curseur qui sera associé à la connection et défini
	// comme curseur par défaut:
// ££	DBapp->AddCursor(cur);


//	TSTInsUpdArray(DBapp->CurCon());

//	DBapp->CurCur()->LitIntoRequ();
//	TSTLitRequ(DBapp->CurCon());
//	TSTLitRequ2(DBapp->CurCon());

// Marche à remettre	DBapp->UtiSQLLoader("C:\\MSDEV\\PROJECTS\\PROCDVPT\\BIZARRE2.CTL", "SCOTT", "TIGER", "ORCL", 4);
	
// Marche à remettre	Test6(DBapp);

	Test_Synchro(DBapp);
	//TSTMultiRequ(DBapp); /*!!!*/

	//DBapp->CurCur()->UpdateRequ();


//	LectureTableau(DBapp->CurCon());

	//EcritureTableau(DBapp->CurCon());
	//EcritureLigne(DBapp->CurCon());

	return 0;
} 
#endif
  


/************************************************************************/
/* AXSQL_BNDRV															*/
/* Bind par nom															*/
/*																		*/
/* Rem: le 8ième paramêtre de type sb2*, contient l'adresse du tableau	*/
/* d'indicateurs: celui-ci a la signification suivante:					*/
/* - en entrée: pour les INSERTS, ou les UPDATES, si la valeur est		*/
/*   négative, la valeur de mise à jour ou d'insertion sera NULLE.		*/
/* - Lors des SELECT, si la valeur est inférieure à zéro, c'est que		*/
/*   l'on a fetché un NULL (sinon on a fetché une valeur non NULLE).	*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK									*/
/*																		*/
/************************************************************************/
int	TCursor :: bndrv(char *nomvar, void *buf, int lbuf, int typ, sb2* indic)
{
	// Verification buffer
	if ( !buf){
		display_error(__FILE__, __LINE__, "Error 'bndrv' Buf is NULL");
		return KO;
	}
	// Appel ORACLE
	if ( obndrv(
		&cda,
		(text *)nomvar,
		(sword)-1,
		(ub1 *)buf,
		(sword)lbuf, 
		(sword)typ,
		(sword)-1,
		indic,
		(text *)NULL,
		(sword)-1, 
		(sword)-1)){
		// Génération de l'erreur
		display_error(__FILE__, __LINE__, "Error calling 'obndrv'");
		return KO;
	}
	return OK;
}

/************************************************************************/
/* AXSQ2_VABNDRV														*/
/* Definition de bind variables par noms								*/
/*																		*/
/* Effectue des appels multiples à BNDRV, car la fonction possède un	*/
/* nombre variable de paramètres.										*/
/*																		*/
/* Retourne : 0	si OK, code d'erreur AXSQL sinon						*/
/*																		*/
/* Appel : 																*/
/*	int        axsq2_vabndrv( pcur, 									*/
/*				  nomvar1, buf1, lbuf1, typ1, 							*/
/*                                ..., NULL)							*/
/*	TCursor		*pcur;		curseur externe								*/
/*      																*/
/*	char		*nomvar1;	nom de variable								*/
/*	char		*buf1;		buffer variable								*/
/*	int			lbuf1;		longueur variable							*/
/*	int			typ1;		type variable								*/
/*	sb2			*indic;		pointeur ou tableau indicateurs (ou NULL)	*/
/*	...																	*/
/*	NULL			pour terminer liste parametres						*/
/*																		*/
/************************************************************************/
int  TCursor :: vabndrv(TCursor *pcur, ...)
{
	va_list	argcou;
	char	*nomvar;	/* Nom de variable					*/
	char	*buf;		/* Pointeur buffer defin			*/
	int		bufl;		/* Taille du buffer defin			*/
	int		type;		/* Type du buffer de donnees		*/
	int		retcode;	/* Code de retour AXSQL				*/
	sb2		*indic;		// pointeur ou tableau d'indicateurs (ou NULL)
	
	// Recherche curseur externe
	if ( !pcur){
		// Génération de l'erreur
		refgen->SetErr(
			"File:%s line:%d Erreur vabndrv:pCur=NULL\n",
			__FILE__, __LINE__);
		return KO;
	}
	// Debut arguments
    va_start( argcou, pcur);
	// Tant que nom de variable defini
	while( nomvar = va_arg( argcou, char *)){
		buf		=	va_arg( argcou, char *);
		bufl	=	va_arg( argcou, int);
		type	=	va_arg( argcou, int);
		indic	=	va_arg( argcou, sb2 *);
		if( retcode = bndrv(nomvar, buf, bufl, type, indic )){
			while( va_arg( argcou, char *));
			va_end( argcou);
			return( retcode);
		}
    }
	// Fin arguments
	va_end( argcou);
	return OK;
}


/************************************************************************/
/* AXSQL_BNDRN															*/
/* Bind numerique														*/
/*																		*/
/* Rem: le 8ième paramêtre de type sb2*, contient l'adresse du tableau	*/
/* d'indicateurs: celui-ci a la signification suivante:					*/
/* - en entrée: pour les INSERTS, ou les UPDATES, si la valeur est		*/
/*   négative, la valeur de mise à jour ou d'insertion sera NULLE.		*/
/* - Lors des SELECT, si la valeur est inférieure à zéro, c'est que		*/
/*   l'on a fetché un NULL (sinon on a fetché une valeur non NULLE).	*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK									*/
/*																		*/
/************************************************************************/
int TCursor:: bndrn(int numvar, void *buf, int lbuf, int typ, sb2* indic)
{
	// Verification buffer
	if ( !buf){
		refgen->SetErr(
			"File:%s line:%d Erreur bndrn (buf=NULL)\n",
			__FILE__, __LINE__);
		return KO;
	}
	// Cas des int sous dos
	if ( typ == INT_TYPE && lbuf == 2) typ = INT_TYPE;
	// Cas ORACLE
	if (obndrn(
		&cda,
		(sword)numvar,
		(ub1 *)buf,
		(sword)lbuf,
		(sword)typ, 
		(sword)-1,
		indic,
		(text *)NULL,
		(sword)-1,
		(sword)-1)){
		// Génération de l'erreur
		refgen->SetErr(
			"File:%s line:%d Erreur obndrn(%d) code:%d OCI:%s\n",
			__FILE__, __LINE__, numvar, cda.rc, oci_all_func[cda.fc]);
		return KO;
	}
	return OK;
}

/************************************************************************/
/* AXSQ2_VABNDRN														*/
/* Definition de bind variables par numero								*/
/*																		*/
/* Retourne : 0	si OK, code d'erreur AXSQL sinon						*/
/*																		*/
/* Appel : 																*/
/*	int        axsq2_vabndrn( pcur, 									*/
/*				  buf1, lbuf1, typ1, 									*/
/*                                ..., NULL)							*/
/*      AXSQL_CUR *pcur;	curseur externe								*/
/*      																*/
/*	char      *buf1;	buffer variable									*/
/*      int	   lbuf1;	longueur variable								*/
/*      int	   typ1;        type variable								*/
/*	...																	*/
/*	NULL			pour terminer liste parametres						*/
/*																		*/
/************************************************************************/
int TCursor :: vabndrn(TCursor *pcur, ...)
{
	va_list	argcou;
	char	*buf;		/* Pointeur buffer defin			*/
	int		bufl;		/* Taille du buffer defin			*/
	int		type;		/* Type du buffer de donnees		*/
	int		retcode;	/* Code de retour AXSQL				*/
	int		numvar = 1;	/* Numero de variable				*/
	
	// Recherche curseur externe
	if ( !pcur){
		// Génération de l'erreur
		refgen->SetErr(
			"File:%s line:%d Erreur vabndrv:pCur=NULL\n",
			__FILE__, __LINE__);
		return KO;
	}
	va_start( argcou, pcur);
	// Tant que buffer de variable defini
	while( (buf =  va_arg( argcou, char *))){    
		bufl   =  va_arg( argcou, int);
		type   =  va_arg( argcou, int);
		if( retcode = bndrn(numvar++, buf, bufl, type )){
			while( va_arg( argcou, char *));
			va_end( argcou);
			return( retcode);
		}
	}
	// Fin arguments
	va_end( argcou);
	return( 0);
}


/************************************************************************/
/* AXSQL_DEFIN															*/
/* Definition buffers de lecture										*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK									*/
/*																		*/
/************************************************************************/
int TCursor :: defin(int numvar, void *buf, int lbuf, int typ, sb2 *indic, ub2 *rlen, ub2 *rcode)
{
	// Verification buffer
	if ( !buf){
		refgen->SetErr(
			"File:%s line:%d Erreur defin (buf=NULL)\n",
			__FILE__, __LINE__);
		return KO;
	}
	// Appel ORACLE
	if (odefin(
		&cda,
		(sword)numvar,
		(ub1 *)buf,
		(sword)lbuf,
		(sword)typ, 
		(sword)-1,
		indic,
		(text *)NULL,
		(sword)-1,
		(sword)-1, 
		rlen,
		rcode)){
		// Génération de l'erreur
		refgen->SetErr(
			"File:%s line:%d Erreur odefin(%d) code:%d OCI:%s\n",
			__FILE__, __LINE__, numvar, cda.rc, oci_all_func[cda.ft]);
		return KO;
	}
	return OK;
}


/************************************************************************/
/* AXSQL_DEFIN2															*/
/* Definition buffers de lecture avec variables indicatrices			*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK									*/
/*																		*/
/************************************************************************/
int TConnection :: defin2(TCursor *cur, int numvar, void *buf, 
                        int lbuf, int typ, short *indp)
{
	// Verification curseur
	if ( !cur){
		// Génération de l'erreur
		refapp->SetErr(
			"File:%s line:%d Erreur defin2:cur=NULL\n",
			__FILE__, __LINE__);
		return KO;
	}

	// Verification buffer
	if ( !buf){
		refapp->SetErr(
			"File:%s line:%d Erreur defin2 (buf=NULL)\n",
			__FILE__, __LINE__);
		return KO;
	}
	// Appel ORACLE
	if ( odefin(
		cur->GetCda(),
		(sword)numvar,
		(ub1 *)buf,
		(sword)lbuf,
		(sword)typ, 
		(sword)-1,
		(sb2 *)indp, (text *)NULL, (sword)-1, (sword)-1, 
		(ub2 *)NULL, (ub2 *)NULL)){
		// Génération de l'erreur
		refapp->SetErr(
			"File:%s line:%d Erreur defin2(n°%d) code:%d OCI:%s\n",
			__FILE__, __LINE__, numvar, lda.rc, lda.fc);
		return KO;
	}
	return OK;
}


/************************************************************************/
/* AXSQ2_VADEFIN														*/
/* Definition de buffers FETCH											*/
/*																		*/
/* Retourne : 0	si OK, code d'erreur AXSQL sinon						*/
/*																		*/
/* Appel : 																*/
/*	int        axsq2_vadefin( pcur, 									*/
/*				  buf1, lbuf1, typ1, 									*/
/*                                ..., NULL)							*/
/*  TCursor		*pcur;	curseur externe									*/
/*      																*/
/*	char		*buf1;	buffer 											*/
/*	int			lbuf1;	longueur buffer									*/
/*	int			typ1;	type buffer										*/
/*	sb2			*indic;	pointeur ou tableau d'indicateurs				*/
/*	...																	*/
/*	NULL			pour terminer liste parametres						*/
/*																		*/
/************************************************************************/
int TCursor :: vadefin(TCursor *pcur, ...)
{
	va_list	argcou;
	char	*buf;		/* Pointeur buffer defin			*/
	int		bufl;		/* Taille du buffer defin			*/
	int		type;		/* Type du buffer de donnees		*/
	int		retcode;	/* Code de retour AXSQL				*/
	int		numvar = 1;	/* Numero de variable				*/
	sb2		*indic;
	
	// Recherche curseur externe
	if ( !pcur){
		// Génération de l'erreur
		refgen->SetErr(
			"File:%s line:%d Erreur vadefin:pCur=NULL\n",
			__FILE__, __LINE__);
		return KO;
	}
	// Debut arguments
    va_start( argcou, pcur);
	// Tant que buffer de variable defini
	while( (buf =  va_arg( argcou, char *))){    
		bufl	=	va_arg( argcou, int);
		type	=	va_arg( argcou, int);
		indic	=	va_arg( argcou, sb2 *);
		if( retcode = defin(numvar++, buf, bufl, type, indic)){
			while( va_arg( argcou, char *));
			va_end( argcou);
			return( retcode);
        }
    }
	// Fin arguments
	va_end( argcou);
	return OK;
}

/************************************************************************/
/* AXSQL_CLOSE															*/
/* Fermeture d'un curseur												*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK									*/
/*																		*/
/************************************************************************/
int TConnection :: Cclose(TCursor *cur)
{
	// Verification curseur
	if ( !cur) return KO;			// Erreur mais pas de message
	// Fermeture curseur
	if ( cur->close()) return KO;	// Erreur mais pas de message
	return OK;
}

/************************************************************************/
/* AXSQ2_CLCUR															*/
/* Fermeture curseur interne si le curseur externe n'est pas defini		*/
/*																		*/
/* Retourne : 0	si OK, code d'erreur AXSQL sinon						*/
/*																		*/
/************************************************************************/
int TConnection :: Cclcur(TCursor *excur, TCursor *incur)
{
	int retcode = OK;		/* Code de retour			*/
	/* Si curseur externe non fourni */
	if ( !excur){
		/* Fermeture du curseur interne */
		retcode = Cclose( incur);
    }
	return( retcode);
}


/************************************************************************/
/* AXSQL_OPEN															*/
/* Ouverture d'un curseur												*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK									*/
/*																		*/
/************************************************************************/
int TConnection :: Cnxopen( TCursor *cur)
{
	if (state == DISCONNECTED){
		// Génération de l'erreur
		refapp->SetErr(
			"File:%s line:%d Erreur Cnxopen:non connecté!\n",
			__FILE__, __LINE__);
		return KO;
	}

	if ( !cur){
		// Génération de l'erreur
		refapp->SetErr(
			"File:%s line:%d Erreur Cnxopen:cur=NULL\n",
			__FILE__, __LINE__);
		return KO;
	}
	
	if (cur->IsOpened()){
		// Si le curseur est déjà ouvert, le fermer et le ré-ouvrir
		// avec la bonne connexion:
		Cclose(cur);
	}
	// Faire pointer le curseur sur la connexion demandée:
	cur->SetCnx(this);
	// Ouvrir le curseur avec cette connexion:
	if ( oopen(
		cur->GetCda(),
		&lda,
		(text *)NULL,
		(sword)-1,
		(sword)-1, 
        (text *)NULL,
		(sword)-1)){
		// Génération de l'erreur
		refapp->SetErr(
			"File:%s line:%d Erreur Cnxopen code:%d OCI:%s\n",
			__FILE__, __LINE__, lda.rc, lda.fc);
		return KO;
	}
	return OK;
}


/************************************************************************/
/* AXSQ2_OPEN															*/
/* Ouverture curseur si necessaire 										*/
/*																		*/
/* Retourne : pointeur curseur si OK									*/
/*            NULL sinon												*/
/*																		*/
/************************************************************************/
TCursor* TConnection :: Cnx2open(TCursor *excur, TCursor *incur)
{
	/* Si curseur externe fourni, l'utiliser */
	if ( excur){
		// Ouvrir le curseur si nécessaire
		Cnxopen(excur);
		return( excur);
	}
	/* Sinon, ouvrir le curseur interne */
	if ( Cnxopen( incur)){
		return( NULL);
    }
	return( incur);
}

//////////////////////////////////////////////////////////////////////////////
// CPARSE																	//
// Compilation d'une requete (avec bufferisation réseau)					//
// Retourne : Code d'erreur= KO ou OK=0										//
//																			//
// Remarque: le message d'erreur n'est pas à même d'afficher le type de		//
// commande SQL (INSERT, UPDATE, TRUCATE ...) qui a échoué tant que l'on a	//
// pas pu "parser" (compiler) la requête.									//
// Ici, on doit donc se contenter d'afficher le type d'ordre OCI (oparse en	//
// l'occurence), et éventuellement le texte de la requête ainsi que le		//
// message ORACLE.															//
//																			//
//////////////////////////////////////////////////////////////////////////////
int TCursor :: Cparse(char *req, int delflg)
{
	// Verification requete
	if ( !req){
		refgen->SetErr(
			"File:%s line:%d Erreur Cparse req=NULL\n",
			__FILE__, __LINE__);
		return KO;
	}
	// Cas ORACLE
	if ( oparse( &cda, (text *)req, (sb4)-1, (sword)delflg, (ub4)1)){
		// Génération de l'erreur
		display_error(__FILE__, __LINE__, "Erreur Cparse");
		return KO;
	}else{
		return OK;
	}
}
//////////////////////////////////////////////////////////////////////////////
// Fonction SQL3: Compilation d'une requete									//
// Retourne : KO=1 si problème et OK sinon.									//
// Equivalent à parse( cur, req, 0)											//
//																			//
// On peut soit compiler une requête "externe" 'req', même si l'on a		//
// pas encore renseigné le membre 'requ' de TCursor, ou bien encore,		//
// si l'on ne passe pas le paramêtre 'req', compiler la requête	qui			//
// doit alors être renseignée (TCursor->requ) au préalable.					//
//////////////////////////////////////////////////////////////////////////
int TCursor :: sql3(char *req)
{
	// Traitement de l'erreur dans la fonction Cparse
	if (req){
		// Compilation de la requête "paramêtre"
		return(Cparse(req, (sword)0));
	}else if (requ){
		// Compilation de la requête "membre"
		return(Cparse(requ, (sword)0));
	}else{
		// Grave !
		return KO;
	}
}


/************************************************************************/
/* AXSQL_EXEC															*/
/* Execution d'une requete												*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK									*/
/*																		*/
/************************************************************************/
int TConnection :: Cnxexec(TCursor *cur)
{
	// Verification curseur
	if (!cur){
		display_error(__FILE__, __LINE__, " CnxExec: TCursor is NULL");
		return KO;	// Erreur
	}
	// Cas ORACLE
	if ( oexec(cur->GetCda())){
		if( cur->GetCda()->rc != (ub2)1405){
			// Génération de l'erreur
			display_error(__FILE__, __LINE__, "Error oexec call");
			return KO;
		}
    }
	return OK;
}

/************************************************************************/
/* AXSQ2_EXEREQ															*/
/* Traitement complet d'une requete autre que SELECT et sans bind		*/
/*																		*/
/* Retourne : 0	si OK, code d'erreur AXSQL sinon						*/
/*																		*/
/************************************************************************/
int TConnection :: exereq(TCursor *excur, char *req)
{
	TCursor incur;		/* Curseur de la requete			*/
	TCursor	*pcur;		/* Pointeur curseur utilise			*/
	int        retcode;	/* Code de retour AXSQL				*/

	// Ouverture du curseur
	if ( !(pcur = Cnx2open(excur, &incur))){
		return KO;
    }
	// Compilation de la requete
	if ( retcode = pcur->Cparse(req, 1)){
		Cclcur( excur, pcur);
		return( retcode);
    }
	// Execution de la requete
	if ( retcode = Cnxexec( pcur)){
		Cclcur( excur, pcur);
		return( retcode);
    }
	// Fermeture curseur
	if ( retcode = Cclcur( excur, pcur)){
		return( retcode);
    }
	return OK;
}

/************************************************************************/
/* AXSQ2_VAEXRQ															*/
/* Traitement complet d'une requete autre que SELECT avec bind 			*/
/* variables nommees													*/
/*																		*/
/* Retourne : 0	si OK, code d'erreur AXSQL sinon						*/
/*																		*/
/* Appel : 																*/
/*	int        axsq2_vaexrq( lda, cur, req, 							*/
/*				 nomvar1, buf1, lbuf1, typ1, 							*/
/*                               ..., NULL)								*/
/*	TCursor		*cur;		curseur externe ou NULL						*/
/*	char		*req;		req a executer								*/
/*      																*/
/*	char		*nomvar1;	nom de variable								*/
/*	char		*buf1;		buffer variable								*/
/*	int			lbuf1;		longueur variable							*/
/*	int			typ1;		type variable								*/
/*	sb2			*indic1;	tableau d'indicateurs (ou NULL)				*/
/*	...																	*/
/*	NULL			pour terminer liste parametres						*/
/*																		*/
/************************************************************************/
int TConnection :: vaexrq(TCursor *excur, char *req, ...)
{
	va_list		argcou;
	TCursor		incur;		// Curseur interne
	TCursor*	pcur;		// Pointeur curseur utilise
	char		*nomvar;	// Nom de variable
	char		*buf;		// Pointeur buffer defin
	int			bufl;		// Taille du buffer defin
	int			type;		// Type du buffer de donnees
	int			retcode;	// Code de retour
	sb2			*indic;

	// Verifie connexion
	if (state != CONNECTED) return KO;

	// Verifie requete
	if ( !req) return KO;
	
	// Debut arguments
    va_start( argcou, req);

	// Ouverture du curseur
	if ( !(pcur = Cnx2open(excur, &incur))){
		va_end( argcou);
		return KO;
    }
	// Compilation de la requete
	if ( retcode = pcur->Cparse(req, 1)){
		va_end( argcou);
		Cclcur( excur, pcur);
		return( retcode);
    }
	// Tant que nom de variable defini
	while( (nomvar = va_arg( argcou, char *))){
		buf		=	va_arg( argcou, char *);
		bufl	=	va_arg( argcou, int);
		type	=	va_arg( argcou, int);
		indic	=	va_arg( argcou, sb2 *);
		if( retcode = pcur->bndrv(nomvar, buf, bufl, type, indic )){
			va_end( argcou);
			Cclcur( excur, pcur);
			return( retcode);
        }
    }
	// Fin arguments
	va_end( argcou);
	// Execution de la requete
	if ( retcode = Cnxexec( pcur)){
		Cclcur( excur, pcur);
		return( retcode);
    }
	// Fermeture curseur
	if ( retcode = Cclcur( excur, pcur)){
		return( retcode);
    }
	return OK;
}



/************************************************************************/
/* AXSQ2_VAEXRQ2														*/
/* Traitement complet d'une requete pour execution de procedures de 	*/
/* package ORACLE et ou SQL (inclu la definition de tableaux)			*/
/*																		*/
/* Retourne : 0	si OK, code d'erreur AXSQL sinon						*/
/*																		*/
/* Appel : 																*/
/*	int axsq2_vaexrq2( lda, cur, req, 									*/
/*		          nomvar1, buf1, lbuf1, typ1, maxsiz, cursiz 			*/
/*                        ..., NULL)									*/
/*	TCursor		*cur;		curseur externe ou NULL						*/
/*	char		*req;		req a executer								*/
/*      																*/
/*	char		*nomvar1;	nom de variable								*/
/*	char		*buf1;		buffer variable								*/
/*	int			lbuf1;		longueur variable							*/
/*	int			typ1;		type variable								*/
/*	sb2			*indic1;	indicateurs	(ou null)						*/
/*	ub2			*alen1;		longueurs IN/OUT(ou null)					*/
/*	ub2			*arcode1;	Codes erreur colonne(ou null)				*/
/*	long		maxsiz1;		nombre elt max du tableau				*/
/*	long		*cursiz1;	nombre elt valides du tableau				*/
/*	...																	*/
/*	NULL			pour terminer liste parametres						*/
/*																		*/
/************************************************************************/
int TConnection :: vaexrq2(TCursor *excur, char *req, ...)
{
	va_list	   argcou;
	TCursor		incur;	/* Curseur interne								*/
	TCursor		*pcur;	/* Pointeur curseur utilise						*/
	char		*nomvar;/* Nom de variable								*/
	char		*buf;	/* Pointeur buffer defin						*/
	int			bufl;	/* Taille du buffer defin						*/
	int			type;	/* Type du buffer de donnees					*/
	sb2			*indic;
	ub2			*alen;
	ub2			*arcode;
	long		maxsiz;	/* Nb max elt du tableau (0 si scalaire)		*/
	long		*cursiz;/* Nb elt valides du tableau (NULL si scalaire)	*/
	int			retcode;/* Code de retour AXSQL							*/
	
	// Verifie LDA et curseur
	if (state != CONNECTED){
		display_error(__FILE__, __LINE__, " vaexrq2: Not Connected");
		return KO;
	}
	// Verifie requete
	if ( !req){
		display_error(__FILE__, __LINE__, " vaexrq2: No query text");
		return KO;
	}
	// Debut arguments
    va_start( argcou, req);

	// Ouverture du curseur
	if ( !(pcur = Cnx2open(excur, &incur))){
		va_end( argcou);
		return KO;
    }
    // Compilation de la requete
	if ( retcode = pcur->Cparse(req, 1)){
		va_end( argcou);
		Cclcur( excur, pcur);
		return( retcode);
    }

	// Tant que nom de variable defini
	while( (nomvar = va_arg( argcou, char *))){
		buf		=	va_arg( argcou, char *);
		bufl	=	va_arg( argcou, int);
		type	=	va_arg( argcou, int);
		indic	=	va_arg( argcou, sb2*);
		alen	=	va_arg( argcou, ub2*);
		arcode	=	va_arg( argcou, ub2*);
		maxsiz =  va_arg( argcou, long);
		cursiz =  va_arg( argcou, long *);
		if( retcode = pcur->bndra(nomvar, buf, bufl, type, indic, alen, arcode, maxsiz, cursiz )){
			va_end( argcou);
			Cclcur( excur, pcur);
			return( retcode);
        }
    }
	// Fin arguments
	va_end( argcou);
	// Execution de la requete
	if ( retcode = Cnxexec( pcur)){
		display_error(__FILE__, __LINE__, "Error Cnxexec call");
		Cclcur( excur, pcur);
		return( retcode);
    }
	// Fermeture curseur
	if ( retcode = Cclcur( excur, pcur)){
		return( retcode);
    }
	return OK;
}


//////////////////////////////////////////////////////////////////////////////
// BNDRA: pour "Bind ASCII"													//
// Bind par noms pour tables PL/SQL											//
//																			//
// Retourne : Code d'erreur KO (1) ou OK (0)								//
//																			//
//////////////////////////////////////////////////////////////////////////////
int TCursor :: bndra(char *nomvar, void *buf, int lbuf, 
					 int typ, sb2 *indic , ub2 *alen, ub2 *arcode, long  maxsiz, long *cursiz)
{
	// Verification du buffer Erreur si NULL
	if (!buf) return KO;
	// Appel ORACLE à la fonction de Bind par nom
	if ( obndra(
		 GetCda(),
		 (text *)nomvar,	// Nom de bind (y compris le ":")
		 (sword)-1,			// Taille du nom de bind, -1 si \0 en fin
		 (ub1 *)buf,		// Adresse du tableau IN ou OUT selon requête
		 (sword)lbuf,		// Taille d'un élément du tableau
		 (sword)typ,		// Type ORACLE de la donnée/colonne
		 (sword)-1,			// Scale
		 indic,				// Tableau des indicateurs NULL/NOT NULL
		 alen,				// IN: Tableau des longueur de chaque élément
							// OUT:Taille réélle des éléments insérés/updatés
		 arcode,			// En retour: tableau des codes erreur de la colonne
							// Ces codes peuvent êtres variés (dépassement de capacité...)
							// voir coradbms.h ligne 44
		 (ub4)maxsiz,		// Pour PL-SQL nombre maxi d'éléments du tableau (0 pour SQL)
		 (ub4 *)cursiz,		// Pour PL-SQL: si IN: nombre d'éléments à traiter réélement
							// et OUT: nombre en retour des éléments réélement traités (0 pour SQL)
		 (text *)NULL,		// fmt	inutilisé en C
		 (sword)-1,			// fmtl	inutilisé en C
		 (sword)-1))		// fmtt	inutilisé en C
	{
		refgen->SetErr(
			"File:%s line:%d BNDRA:\n",
			__FILE__, __LINE__);
		return KO; /* ( axsql_srverr( cur->axlda, cur->cur.rc)); Erreur */
	}else{
		return OK;
	}
}
//////////////////////////////////////////////////////////////////////////////
// EXN																		//
// Execution d'une requete en tableau de 'n' éléments en commençant à la	//
// ligne n° 'offset'.														//
//																			//
// Valeur de retour:														//
// - Pour une requête de type SELECT, renvoie toujours zéro car ce n'est	//
//   pas l'exécution qui provoque la récupération des données, c'est le		//
//   1er FETCH (fen).														//
//																			//
// - Pour les autres requêtes de type UPDATE, INSERT, ou bien DELETE, on	//
//   récupère rééllement le nombre de lignes traitées dès cette étape.		//
//																			//
// - Si la fonction échoue, on renvoie un nombre de lignes négatif.			//
//////////////////////////////////////////////////////////////////////////////
int TConnection :: exn(TCursor *cur, int nr, int offset)
{
	// Verification curseur
	if ( !cur) return -1;	// Erreur
	// Cas ORACLE
	if ( oexn( cur->GetCda(), (sword)nr, (sword)offset)){
		// Génération de l'erreur
		refapp->SetErr(
			"File:%s line:%d Erreur oexec code:%d OCI:%s\n",
			__FILE__, __LINE__, lda.rc, lda.fc);
		return -1;
	}
	// Retourne le nombre de rows proceceed.
	return( (int)cur->GetCda()->rpc);
}
//////////////////////////////////////////////////////////////////////////
// Commiter les données:
//////////////////////////////////////////////////////////////////////////
int TConnection :: Commit()
{
	if (ocom(&lda)){
		// Génération de l'erreur
		refapp->SetErr(
			"File:%s line:%d Erreur COMMIT code:%d OCI:%s\n",
			__FILE__, __LINE__, lda.rc, lda.fc);
		return KO;
	}
	return OK;
}


/************************************************************************/
/* AXSQL_FEN															*/
/* Lecture resultat d'une requete dans tableaux							*/
/*																		*/
/* Retourne : Nombre de lignes lues : >0 => OK							*/
/*            			       0 => Fin du fetch						*/
/*	                              <0 => Oppose code d'erreur			*/
/*																		*/
/************************************************************************/
int TConnection :: fen( TCursor *cur, int nr)
{
	int rdone;			/* Nombre de lignes deja lues		*/
	/* Verification curseur */
	if ( !cur) return -1;	// Erreur
	/* Cas ORACLE */
	rdone = (int)cur->GetCda()->rpc;
	if ( ofen( cur->GetCda(), (sword)nr)){
		if ( cur->GetCda()->rc != (ub2)1403 && cur->GetCda()->rc != (ub2)1405)
			return -1; /*( - axsql_srverr( cur->axlda, cur->cur.rc)); Erreur */
    }
	return( (int)cur->GetCda()->rpc - rdone);
}


//////////////////////////////////////////////////////////////////////////
// Création d'un objet de description d'une colonne ORACLE, ou encore d'un
// élément de SELCT de requête.
// Ce type d'objet est indispensable aux requêtes dynamiques.
// Le pramètre supplémentaire nl=1 représente l'espace alloué pour le
// buffer, ou encore le nombre maximum de lignes qui pourront être
// "fetchées" d'une seule fois.
//
//////////////////////////////////////////////////////////////////////////
TTypCol :: TTypCol(	sb4 pdbsize, sb4 extsize, sb2 pdbtype, sb2 exttype, char *pcbuf,
					sb4 pcbufl,  sb4 pdsize,  sb2 pprec,   sb2 pscale,
					sb2 pnullok, int nl)
{
	dbsize	=	pdbsize;
	exsize	=	extsize;

	dbtype	=	pdbtype;			// Type en BD
	extype	=	exttype;

	dsize = pdsize;
	// Allocation et copie nom colonne
	cbuf	=	(char *)calloc(pcbufl+1, sizeof(char));
	strncpy(cbuf, pcbuf, pcbufl);
	// Buffer de stockage des données
	if (nl>0){
		dbbuf	=	(char *)calloc(nl, exsize);
		indic	=	(sb2 *)calloc(nl, sizeof(sb2));
		rlen	=	(ub2 *)calloc(nl, sizeof(ub2));
		rcode	=	(ub2 *)calloc(nl, sizeof(ub2));
	}else{
		dbbuf	=	NULL;
		indic	=	NULL;
		rlen	=	NULL;
		rcode	=	NULL;
	}
	cbufl	=	pcbufl;			// Taille nom colonne
	prec = pprec;
	scale = pscale;
	nullok = pnullok;
	return;
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
TTypCol :: TTypCol( )
{
	dbsize	=	0;			// Taille en BD
	dbtype	=	0;			// Type en BD
	cbuf	=	NULL;		// Nom colonne
	dbbuf	=	NULL;		// Buffer contenu
	indic	=	NULL;
	rlen	=	NULL;
	rcode	=	NULL;
	cbufl	=	0;			// Taille nom colonne
	return;
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
TTypCol :: ~TTypCol ( )
{
	if (cbuf) free(cbuf);
	if (dbbuf) free(dbbuf);
	if (indic) free(indic);
	if (rlen) free(rlen);
	if (rcode) free(rcode);
	return;
}

/************************************************************************/
/* AXSQL_DSC															*/
/* Description d'une colonne											*/
/*																		*/
/* Retourne : Code d'erreur ou 0 si OK ou -1 si plus de donnees			*/
/*																		*/
/************************************************************************/
int TCursor :: dsc(int pos, sb4 *dbsize, sb2 *dbtype,
				   char *cbuf, sb4 *cbufl, sb4 *dsize,
				   sb2 *prec, sb2 *scale, sb2 *nullok)

{
	if ( odescr(
		GetCda(),		// Cda ORACLE
		(sword)pos,		// position de la variable dans la SELECT list (la première est la n°1)
		dbsize,			// maximum size (dbsize)
		dbtype,			// internal datatype code (dbtype)
		(sb1 *)cbuf,	// buffer de nom de colonne (rempli en retour)
		cbufl,			// longueur du buffer de nom de colonne (rempli en retour)
		dsize,			// maximum display size (dsize)
		prec,			// precision of numeric items (prec)
		scale,			// scale of numerics (scale)
		nullok)){		// whether null values are permitted in the column (nullok)
		if ( GetCda()->rc == (ub2)1007) return( -1);
		else return 1; // ( axsql_srverr( cur->axlda, cur->cur.rc)); Erreur
    }
	return( 0);
}
/************************************************************************/
/* AXSQA_SQL3															*/
/*																		*/
/* - Compilation d'une requete											*/
/* - Obtention de la description de la "SELECT LIST"					*/
/* - BIND de la "SELECT LIST" (SELECT ligne à ligne).					*/
/*																		*/
/* REM: les buffer de recupération du SELECT sont des chaînes de		*/
/* caractères quelque soit le type de la colonne ORACLE.				*/
/*																		*/
/* Retourne : 0 si OK													*/
/*            Code d'erreur sinon										*/
/*																		*/
/* Cette fonction est dédiée aux requêtes dynamiques, pour lesquelles	*/
/* on ne sait pas à l'avance combien de colonnes vont être sélectionnées*/
/* ni quels seront leurs nom,types et longueur.							*/
/* Elle obtient une liste d'objets descriptifs de type TTypCol, qui,	*/
/* outre les caractéristiques type, nom colonne, longueur nom colonne,	*/
/* longueur donnée de la colonne, contient aussi un pointeur de buffer	*/
/* qui servira à la réception des données sélectionnées.				*/
/* La description des colonnes de la "SELECT LIST", ainsi que les		*/
/* buffers des binds sont stockés dans des maillons de liste chaînée.	*/
/* On a un maillon par élément selectionné dans la requête.				*/
/************************************************************************/
int TCursor :: sqasql3(char *req)
{
	int		retcode;		/* Code retour AXSQL			*/
	int		i;				/* Compteur						*/
	char	nomcol[256];	/* Nom colonne courante			*/
	sb4		dbsize;		// Taille en interne en BD ORACLE
	sb2		dbtype;		// Type en BD
	sb4		cbufl;		// Taille nom colonne
	sb4		dsize;		// Maximum display size
	sb2		prec;		// precision of numeric items
	sb2		scale;		// scale of numerics
	sb2		nullok;		// whether null values are permitted in the column

	
	/* Si pas connecte */
	if (conn->state != CONNECTED){
		display_error(__FILE__, __LINE__, "Error SqaSql3 not connected");
		return KO;
	}
	/* Compilation de la requete */
	if ( retcode = sql3(req)){
		display_error(__FILE__, __LINE__, "Error Sql3 call");
		return( retcode);
	}
	/* Recherche et declaration des valeurs retournees */
	if (deflst){
		delete deflst;
	}
	deflst = new TList();
	for( i=1; ; i++){ 
		/* Lecture type ieme resultat */

		// Penser à initialiser cbufl avant appel à odescr
		cbufl = 250;
		// init carsi on essaye de recuperer les 3 derniers champ=>access violation
		if ( retcode = dsc(i, &dbsize, &dbtype, nomcol, &cbufl, &dsize,  &prec, &scale, &nullok)){
			// On a fini la liste de SELECT
			break;
		}
		TTypCol* tcol	=	new TTypCol(dbsize, dbsize, dbtype, dbtype, nomcol, cbufl, dsize, prec, scale, nullok);
		deflst->Append(new TAtom(tcol));
		/* Declaration du nouveau buffer */
		if ( retcode = defin(i, tcol->dbbuf, tcol->dbsize, (int)STRING_TYPE, tcol->indic)){
			delete(deflst);
			deflst = NULL;
			return( retcode);
		}
	}
	short fin = 0;
	if (execute()){
		display_error(__FILE__, __LINE__, "Error SqaSql3 call");
		return(EXIT_FAILURE);
	}
	while (!fin){
		// Essai de lecture FETCH des données préparées
		// Ce code est destiné à être séparé et extrait de la présente foonction
		// (on l'extériorisera)
		// REM: le FETCH ne fonctionne pas lorsque la donnée sélectionnée renvoie NUL
		// Il faut donc soit intégrer un NVL(colonne,valeur) à la requête, soit trouver
		// une autre solution (si existe) pour que les valeurs NUL ne fassent pas
		// échouer le FETCH.
		if (fetch()){
			if (get_error_code() != NO_DATA_FOUND){
				display_error(__FILE__, __LINE__, "Error Fetch");
				return(EXIT_FAILURE);
			}else{
				printf("\nFIN FETCH (plus de données!\n");
				break;
			}
		}else{
			TTypCol* tci;
			for (i = 0; i < deflst->Cardinal(); i++){
				tci	=	(TTypCol *)deflst->GotObj(i);
			}
		}
	}
	return OK;
}

/************************************************************************/
/* Fonction analysant la requête et récupérant la liste des binds		*/
/* variables, ainsi que leur nom. Ces binds variables sont alors mises	*/
/* en liste, comme pour les SELECT list (sauf que la ce snt des			*/
/* INPUTs BINDs contrairement aux SELECTs LISTs qui sont des OUTPUT BIND*/
/*																		*/
/* Celles-ci peuvent être gérées en ARRAY de n éléments.				*/
/* Rem: on ne peut générer ces binds que sous forme de chaînes,			*/
/* contrairement aux SELECT LIST ou l'on pourrait en faisant un effort	*/
/* gràce au desc(), on peut récupérer le type.							*/
/*																		*/
/*																		*/
/* Bien entendu les INPUTs BINDs devront être renseignées avant			*/
/* exécution.															*/
/* De plus, il faudra aussi savoir distinguer les OUTPUT BINDs de la	*/
/* CLAUSE INTO.															*/
/************************************************************************/
int TCursor :: sqbsqlNA(char *req, int nl)
{
	sword	i,		in_literal,	n;
	char	*cp,	*ph;
	int		retcode;
	
	if (!req) return -1;
	// Libérer si existe la liste des INPUT BINDs du curseur:
	if (bndlst) delete bndlst;
	bndlst	=	new TList();
	// Find and bind input variables for placeholders.
	for (i = 0, in_literal = FALSE, cp = req; *cp; cp++){
		if (*cp == '\'') in_literal = ~in_literal;
		if (*cp == ':' && !in_literal){
			for (ph = ++cp, n = 0; *cp && (isalnum(*cp) || *cp == '_') && n < MAX_SQL_IDENTIFIER; cp++, n++);
			*cp = '\0';
			fprintf(stdout, "Enter value for %s:", ph);
			//gets((char *) &bind_values[i][0]);
			// Do the bind, using obndrv().
			// Création d'un maillon d'input BIND variable:
			sb4 dbsize	=	11;

			TBindVar* tbnd	=	new TBindVar(dbsize, STRING_TYPE, ph-1, nl);
			bndlst->Append(new TAtom(tbnd));

			// Remarque (cf doc OCI): obndrv() ne peut pas servir pour des BINDs
			// variables en TABLEAU et ceci au moins dans la clause where des requêtes
			// de type SELECT. Ceci fait que dans la présente fonction, si l'on fait obrnrv()
			// à l'exécution, seul le 1er élément du tableau est pris en compte dans la clause
			// WHERE, et du coup, FETCH ne renvoie qu'une ligne (au +).
			// Alors qu lorsque le obndrv() est utilisé dans un INSERT par tableau dans la clause
			// VALUES, cela fonctionne et ce sont bien de multiples valeurs qui sont insérées
			// (voir fonction exemple EcritureTableau()).
			// Du coup, ici, on va utiliser obndra(), sauf si l'on voulait que le WHERE ne soit piloté
			// que par un scalaire simple.

			// Comme c'est une BIND v IN, renseigner le nombre d'elts du tableau:
			tbnd->cursiz = nl;
			if( retcode = bndra(
				tbnd->nombind,
				tbnd->dbbuf,
				dbsize,
				STRING_TYPE,
				/*tbnd->indic, tbnd->alen, tbnd->arcode,*/
				NULL,NULL,NULL,
				nl, &tbnd->cursiz )){
				display_error(__FILE__, __LINE__, "Error sqbsqlNA");
				return(EXIT_FAILURE);
			}
			i++;
		} // fin if (*cp == ...)
	} // fin for ()
	return OK;
}
/************************************************************************/
/* Pareil que fonction précédent MAIS avec bndrv et non brndra.			*/
/************************************************************************/
int TCursor :: sqbsqlNV(char *req, int nl)
{
	sword	i,		in_literal,	n;
	char	*cp,	*ph;
	int		retcode;
	
	if (!req) return -1;
	// Libérer si existe la liste des INPUT BINDs du curseur:
	if (bndlst) delete bndlst;
	bndlst	=	new TList();
	// Find and bind input variables for placeholders.
	for (i = 0, in_literal = FALSE, cp = req; *cp; cp++){
		if (*cp == '\'') in_literal = ~in_literal;
		if (*cp == ':' && !in_literal){
			for (ph = ++cp, n = 0; *cp && (isalnum(*cp) || *cp == '_') && n < MAX_SQL_IDENTIFIER; cp++, n++);
			*cp = '\0';
			fprintf(stdout, "Enter value for %s:", ph);
			//gets((char *) &bind_values[i][0]);
			// Do the bind, using obndrv().
			// Création d'un maillon d'input BIND variable:
			sb4 dbsize	=	11;

			TBindVar* tbnd	=	new TBindVar(dbsize, STRING_TYPE, ph-1, nl);
			bndlst->Append(new TAtom(tbnd));

			// Remarque (cf doc OCI): obndrv() ne peut pas servir pour des BINDs
			// variables en TABLEAU et ceci au moins dans la clause where des requêtes
			// de type SELECT. Ceci fait que dans la présente fonction, si l'on fait obrnrv()
			// à l'exécution, seul le 1er élément du tableau est pris en compte dans la clause
			// WHERE, et du coup, FETCH ne renvoie qu'une ligne (au +).
			// Alors qu lorsque le obndrv() est utilisé dans un INSERT par tableau dans la clause
			// VALUES, cela fonctionne et ce sont bien de multiples valeurs qui sont insérées
			// (voir fonction exemple EcritureTableau()).
			// Du coup, ici, on va utiliser obndra(), sauf si l'on voulait que le WHERE ne soit piloté
			// que par un scalaire simple.

			// Comme c'est une BIND v IN, renseigner le nombre d'elts du tableau:
			tbnd->cursiz = nl;
			if (retcode = bndrv(
				tbnd->nombind,
				tbnd->dbbuf,
				dbsize,
				STRING_TYPE/*VARCHAR2_TYPE*/,
				tbnd->indic)){
				display_error(__FILE__, __LINE__);
				return(EXIT_FAILURE);
			}
			i++;
		} // fin if (*cp == ...)
	} // fin for ()
	return 0;	// Ok
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur des Objets de classe TBindVar:								//
// Cette classe sert aux "Bind Variables" d'écriture, donc dans des clauses	//
// INSET  ou UPDATE.														//
// Les informations contenues dans ces objets peuvent être soit:			//
// - Des informations à insérer , donc dans la partie						//
//   INSERT INTO table(col1, col2 ...) VALUES (:bind1, :bind2, ...)			//
//																			//
// - Des informations à updater, donc dans la partie						//
//   UPDATE table SET col1=:bind1, col2=:bind2, ...							//
//																			//
// - Ou bien les informations de la clause WHERE que ce soit dans une		//
//   requête d'INSERT ou d'UPDATE; WHERE col1=:bind1 AND col2=:bind2 ...	//
//																			//
// Dans le constructeur on initialise les buffers suivants sans les remplir://
// - Buffer de données														//
// - Buffer des longueurs													//
// - Buffer d'indicateurs													//
// - Buffer des Return Code													//
//////////////////////////////////////////////////////////////////////////////
TBindVar :: TBindVar(sb4 pdbsize, sb2 pdbtype, char *pnombind, int nl, short AutoM)
{
	// Taille interne en BD. Rem: on rajoute 1 pour le \n
	dbsize	=	pdbsize;
	dbtype	=	pdbtype;			// Type en BD (toujours une chaîne)

	// Buffer de stockage des données
	dbbuf	=	(char *)calloc(nl, dbsize);
	alen	=	(ub2 *)malloc(nl*sizeof(ub2));
	// Renseigner la longueur de la bind variable pour les BINDs IN
	int i;
	for (i=0; i < nl; i++){
		alen[i]	=	(ub2)dbsize;
	}
	nombind	=	(char *)calloc(strlen(pnombind)+1, 1);
	strcpy(nombind, pnombind);
	indic	=	(sb2 *)calloc(nl, sizeof(sb2));
	arcode	=	(ub2 *)calloc(nl, sizeof(ub2));
	cursiz	=	nl;
	Auto	=	AutoM;
	return;
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
TBindVar :: TBindVar( )
{
	dbsize	=	0;			// Taille en BD
	dbtype	=	0;			// Type en BD
	dbbuf	=	NULL;		// Buffer contenu
	indic	=	NULL;
	alen	=	NULL;
	arcode	=	NULL;
	nombind	=	NULL;
	cursiz	=	0;
	return;
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
TBindVar :: ~TBindVar ( )
{
	if (dbbuf) free(dbbuf);
	if (nombind) free(nombind);
	if (indic) free(indic);
	if (alen) free(alen);
	if (arcode) free(arcode);
	return;
}
/************************************************************************/
/* Execution d'une Requête BLOC PL avec BIND dans un INTO clause.		*/
/************************************************************************/
int TCursor :: LitIntoRequ()
{
	char   req[400];
	int retcode, n;

	char	ename[4*11];
	strcpy(ename, "bidon");

	/* Fabrication requete */
	sprintf(req, "BEGIN Select ENAME INTO :ena FROM EMP; END;");
//	sprintf(req, "BEGIN Select ENAME FROM EMP WHERE ENAME=:ena; END;");

/*text *cp = (text *)"\
CREATE OR REPLACE PACKAGE update_parts AS\n\
TYPE tb_ena IS TABLE OF VARCHAR2(10)\n\
INDEX BY BINARY_INTEGER;\n\
PROCEDURE add_parts (\n\
ena OUT tb_ena);\n\
END update_parts;";

text *cb = (text *) "\
CREATE OR REPLACE PACKAGE BODY update_parts AS\n\
PROCEDURE add_parts (ena OUT tb_ena, n IN int) is\n\
i int;\n\
BEGIN\n\
FOR i IN 1..n LOOP\n\
SELECT ENAME INTO ena(i) FROM EMP;\n\
END LOOP;\n\
END add_parts;\n\
END update_parts;";

text *pl_sql_block = (text *) "\
BEGIN\n\
update_parts.add_parts(:ena, 4);\n\
END;";

char ena[4*11];

if (retcode=oparse(&cda, cp, -1, 0, 2)){
	display_error(stderr);
	return( retcode);
}

if (retcode=oexec(&cda)){
	display_error(stderr);
	return( retcode);
}
if (retcode=oparse(&cda, cb, -1, 0, 2)){
	display_error(stderr);
	return( retcode);
}
if (retcode=oexec(&cda)){
	display_error(stderr);
	return( retcode);
}

if (retcode=oparse(&cda, pl_sql_block, -1, 0, 2)){
	display_error(stderr);
	return( retcode);
}

unsigned long num_cs;
if (retcode= obndra(&cda, (text *) ":ena", -1, (ub1 *) ena,
(sword)11, 1= VARCHAR, -1, num_indp
num_alen, num_rc, (ub4) 4, &num_cs,
(text *) 0, -1, -1)){
	display_error(stderr);
	return( retcode);
}
if (oexec(&cda)){
	display_error(stderr);
	return( retcode);
} */


	n	=	4;

	/* Compilation de la requete car si on appelle pas sqasqlN() elle n'est pas compilée*/
	if ( retcode = sql3(req)){
		display_error(__FILE__, __LINE__);
		return( retcode);
	}

	// Nouveau (à tester): recupération des binds inputs:
	retcode = sqbsqlNA(req, n);

	if (!retcode){
		// Exécution et lecture résultats:
		short l;
		//if (execute()){
		if (retcode = conn->exn(this, n, 0)){
			display_error(__FILE__, __LINE__);
			return(EXIT_FAILURE);
		}
		// Lecture en tableau:
		TTypCol* tci;
		short	i;
		do{
			// FETCH par paquets de n maximum:
			retcode = conn->fen(this, n);
			if (!retcode){
				fprintf(stdout, "Fin du FETCH!\n");
			}else if (retcode>0){
				// Pour chaque ligne du tableau:
				for (l=0; l<retcode; l++){
					// Pour chaque colonne de la "SELECT LIST"
					for (i = 0; i < deflst->Cardinal(); i++){
						tci	=	(TTypCol *)deflst->GotObj(i);
						// Faire ce qu l'on a à faire avec l'objet sélectionné
						// Par exemple on affiche la chaîne du champ courrant:
						fprintf(stdout, "Valeur champ n°:%d=%s\n", i, ((char *)tci->dbbuf)+(l*tci->dbsize));
						switch (tci->rcode[l]){
							case SUCCESS:
								fprintf(stdout, "Valeur fetchée=>OK !");
							break;
							case NULLFET:
								fprintf(stdout, "Valeur fetchée=NULL !");
							break;
							case TRUNCAT:
								fprintf(stdout, "Valeur fetchée TRONQUEE !");
							break;
							case OVERFLO:
								fprintf(stdout, "Valeur fetchée OVERFLOW !");
							break;
								fprintf(stdout, "Valeur fetchée (autres erreurs) !");
							default:
							break;
						}
					}
				}
			}else{
				// Retcode < 0 => Erreur:
				display_error(__FILE__, __LINE__);
				return(EXIT_FAILURE);
			}
		}while ( retcode == n);
	}
	return retcode;
}


/************************************************************************/
/* MARCHE IMPECT.														*/
/************************************************************************/
int LectureTableau(TConnection *conn)
{
	#define MAXFET 5
	TCursor	*cur;
	char   req[400];
	int    retcode, i;
	long   empno[MAXFET];
	char   ename[MAXFET*11];
	char   job[MAXFET*10];
	long   mgr[MAXFET];

  /* Fabrication requete */
  sprintf(req, "Select EMPNO,ENAME,JOB,NVL(MGR,-1) FROM EMP");

  cur = new TCursor();
  cur->open(conn);

  /* compilation de la requete */
  if( retcode = cur->sql3(req)) return retcode;

  // Definition des variables de retours:
  // le NULL après le type signifie que l'on a pas d'indicateurs.
  // Cela signifie que si une colonne retourne NULL, on aura une erreur ORACLE
  retcode = cur->vadefin(cur, 
          (char *)empno, (int)sizeof(long),   (int)INT_TYPE, NULL,
		          ename, (int)11,             (int)STRING_TYPE,  NULL,
		          job,   (int)10,             (int)STRING_TYPE,  NULL,
          (char *)mgr,   (int)sizeof(long),   (int)INT_TYPE, NULL, NULL);
  if (retcode) return retcode;

  /* Execution de la requete: */
  retcode = conn->Cnxexec(cur);
  if (retcode) return retcode;

  /* Lecture en tableau: */
  do{
    retcode = conn->fen(cur, MAXFET);
    for (i=0; i<retcode; i++){
		// Affichage des données FETCHEES
		printf("empno=%d, ename=%s job=%s, mgr=%d\n", empno[i], ename + i*11, job + i*10, mgr[i]);
    }
  }while ( retcode == MAXFET);
  return( 0);
}


/************************************************************************/
/* Test d'écriture d'une simple ligne:									*/
/* Fait appel à la fonction vaexrq(), qui effectue le travail complet	*/
/* à savoir:															*/
/* - Ouverture du curseur.												*/
/* - Compilation de la requête.											*/
/* - Exécution de la requête.											*/
/************************************************************************/
int EcritureLigne(TConnection *conn)
{
	#define MAXFET 5
	TCursor	*cur;
	char   req[400];
	int    retcode;
	long   empno[MAXFET]={123, 124, 125, 126, 127};
	char   ename[MAXFET][11]={"TOTO1","TITI2","TOTO3","TITI4","TUTU5"};
	
	// Fabrication requete:
	sprintf(req, "Insert INTO EMP(EMPNO,ENAME) values(:bind1, :bind2)");
	// Création du curseur:
	cur = new TCursor();
	// ouverture curseur, compilation et exécution
	retcode = conn->vaexrq(cur, req,
		"bind1", empno, sizeof(long),	(int)INT_TYPE, NULL,
		"bind2", ename, 11,				(int)STRING_TYPE,  NULL, NULL);

	// En théorie, vaexrq() ne supporte pas les tableaux: donc
	// une seule ligne des binds variables aura été écrite.
	// EN EFFET !!!
	// bien que l'on ait des tableaux comme bind variables, on a qu'1 ligne
	// d'écrite !!!!
	if (retcode) cur->display_error(__FILE__, __LINE__);
	// Détruire le curseur créé:
	delete cur;
	return( retcode);
}

//////////////////////////////////////////////////////////////////////////////
//
// Retourne : 0	si OK, code d'erreur sinon
//
//
// EcritureTableau:
// Test de l'écriture dans une table par tableaux (ARRAY)
// Exemple d'utilisation des fonctions:
// - vaexrq()
// - exn()
//
// La fonction teste en plus, l'accès par indices à l'insertion des tableaux.
// MARCHE IMPEC !!!!
//////////////////////////////////////////////////////////////////////////////
int EcritureTableau(TConnection *conn)
{
	#define MAXFET 5
	TCursor	*cur;
	char   req[400];
	int    retcode;
	long   empno[MAXFET]={123, 124, 125, 126, 127};
	char   ename[MAXFET][11]={"TOTO1","TITI2","TOTO3","TITI4","TUTU5"};
	
	// Fabrication requete:
	sprintf(req, "Insert INTO EMP(EMPNO,ENAME) values(:bind1, :bind2)");
	// Création du curseur:
	cur = new TCursor();
	// Ouverture du curseur
	cur->open(conn);
	// compilation de la requete:
	if( retcode = cur->sql3(req)) return retcode;
	// Bind des variables d'insertion
	cur->vabndrv(
		cur,				// Curseur
		"bind1",			// Nom bind variable 1
		empno,				// Buffer bind variable 1
		sizeof(long),		// Longueur unitaire bind variable 1
		(int)INT_TYPE,	// Type bind variable 1
		NULL,				// Indicateur(s) bind variable 1
		"bind2",			// Nom bind variable 2
		ename,				// Buffer bind variable 2
		11,					// Longueur unitaire bind variable 2
		(int)STRING_TYPE,		// ..etc
		NULL,
		NULL				// Terminateur
	);
	if (retcode){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}
	// Exécution de la requête en tableaux par paquets de 2 lignes:
	// Les valeurs sucessives sont les suivantes:
	// 0->2 (2 lignes insérées)
	// 2->4 (2 lignes insérées)
	// 4->5 (1 lignes insérées)
	// DONC, en fait le 1er paramêtre est le n° de la première ligne (ne partant de 0)
	// Le second paramètre est n+1 où n est le dernier rang en partant de 0 à insérer
	sword		lastlign	=	2;
	sword		firstlig	=	0;
	while ((retcode = conn->exn(cur, lastlign, firstlig)) == 2){
		// Rem: retourne le nombre de lignes insérées et non une erreur:
		// Le tableau commence à l'indice n° (voir troisième paramètre=0)
		// Le paramètre n°2 est le nombre d'éléments à prendre en compte
		if (retcode < 0){
			cur->display_error(__FILE__, __LINE__);
			return retcode;
		}
		firstlig+=retcode;
		lastlign+=retcode;
		if (lastlign > MAXFET-1) lastlign=MAXFET;
	}
	if (retcode < 0){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}
	return 0;	// ok
}
//////////////////////////////////////////////////////////////////////////////
// MARCHE IMPEC !!!
//////////////////////////////////////////////////////////////////////////////
int UpdateTableau(TConnection *conn)
{
	#define MAXFET 5
	TCursor	*cur;
	char   req[400];
	int    retcode;
	long   empno[MAXFET]={123, 124, 125, 126, 127};
	char   ename[MAXFET][11]={"TOTX1","TITX2","TOTX3","TITX4","TUTX5"};
	
	// Fabrication requete:
	sprintf(req, "Update EMP SET ENAME=:bind2 WHERE EMPNO=:bind1");
	// Création du curseur:
	cur = new TCursor();
	// Ouverture du curseur
	cur->open(conn);
	// compilation de la requete:
	retcode = cur->sql3(req);
	if (retcode){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}

	// Bind des variables d'insertion
	cur->vabndrv(
		cur,				// Curseur
		"bind1",			// Nom bind variable 1
		empno,				// Buffer bind variable 1
		sizeof(long),		// Longueur unitaire bind variable 1
		(int)INT_TYPE,	// Type bind variable 1
		NULL,				// Indicateur(s) bind variable 1
		"bind2",			// Nom bind variable 2
		ename,				// Buffer bind variable 2
		11,					// Longueur unitaire bind variable 2
		(int)STRING_TYPE,		// ..etc
		NULL,
		NULL				// Terminateur
	);
	if (retcode){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}
	// Exécution de la requête en tableaux par paquets de 2 lignes:
	// Les valeurs sucessives sont les suivantes:
	// 0->2 (2 lignes insérées)
	// 2->4 (2 lignes insérées)
	// 4->5 (1 lignes insérées)
	// DONC, en fait le 1er paramêtre est le n° de la première ligne (ne partant de 0)
	// Le second paramètre est n+1 où n est le dernier rang en partant de 0 à insérer
	sword		lastlign	=	2;
	sword		firstlig	=	0;
	while ((retcode = conn->exn(cur, lastlign, firstlig)) == 2){
		// Rem: retourne le nombre de lignes insérées et non une erreur:
		// Le tableau commence à l'indice n° (voir troisième paramètre=0)
		// Le paramètre n°2 est le nombre d'éléments à prendre en compte
		if (retcode < 0){
			cur->display_error(__FILE__, __LINE__);
			return retcode;
		}
		firstlig+=retcode;
		lastlign+=retcode;
		if (lastlign > MAXFET-1) lastlign=MAXFET;
	}
	if (retcode < 0){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}
	return 0;	// ok
}

/************************************************************************/
int TCursor :: UpdateRequ()
{
	char   req[400];
	int retcode, n;

	/* Fabrication requete */
	sprintf(req, "BEGIN UPDATE EMP SET ENAME=:addnam WHERE ENAME=:ena; END;");
//	sprintf(req, "UPDATE EMP SET ENAME=:addnam");

	/* Compilation de la requete car si on appelle pas sqasqlN() elle n'est pas compilée*/
	if ( retcode = sql3(req)){
		display_error(__FILE__, __LINE__);
		return( retcode);
	}

	n	=	4;
	// Compilation et Recupération et BIND de la SELECT LIST:
	retcode = sqbsqlNA(req, n);		// Lecture par paquet de 4 lignes
	if (retcode){
		display_error(__FILE__, __LINE__);
		return retcode;
	}

	if (!retcode){
		// Exécution et lecture résultats:
		short l;
		if (retcode = conn->exn(this, n, 0)){
			display_error(__FILE__, __LINE__);
			return(EXIT_FAILURE);
		}
//		if (execute()){
//			display_error(stderr);
//			return(EXIT_FAILURE);
//		}
		// Lecture en tableau:
		TTypCol* tci;
		short	i;
		do{
			// FETCH par paquets de n maximum:
			retcode = conn->fen(this, n);
			if (!retcode){
				fprintf(stdout, "Fin du FETCH!\n");
			}else if (retcode>0){
				// Pour chaque ligne du tableau:
				for (l=0; l<retcode; l++){
					// Pour chaque colonne de la "SELECT LIST"
					for (i = 0; i < deflst->Cardinal(); i++){
						tci	=	(TTypCol *)deflst->GotObj(i);
						// Faire ce qu l'on a à faire avec l'objet sélectionné
						// Par exemple on affiche la chaîne du champ courrant:
						fprintf(stdout, "Valeur champ n°:%d=%s\n", i, ((char *)(tci->dbbuf))+(l*tci->dbsize));
						switch (tci->rcode[l]){
							case SUCCESS:
								fprintf(stdout, "Valeur fetchée=>OK !");
							break;
							case NULLFET:
								fprintf(stdout, "Valeur fetchée=NULL !");
							break;
							case TRUNCAT:
								fprintf(stdout, "Valeur fetchée TRONQUEE !");
							break;
							case OVERFLO:
								fprintf(stdout, "Valeur fetchée OVERFLOW !");
							break;
								fprintf(stdout, "Valeur fetchée (autres erreurs) !");
							default:
							break;
						}
					}
				}
			}else{
				// Retcode < 0 => Erreur:
				display_error(__FILE__, __LINE__);
				return(EXIT_FAILURE);
			}
		}while ( retcode == n);
	}
	return retcode;
}



//////////////////////////////////////////////////////////////////////////////
// On passe les arguments suivants:
// - Le texte de la requête générique comportant de 0 à n binds IN
// - Une liste chaînée de TBindVar correspondant aux bind IN de la requête
//
// La fonction effectue les tâches suivantes:
// - Ouverture du curseur si nécessaire
// - Compilation de la requête si nécessaire
// - Si on est à la première exécution, appel de la fonction GenBindsIN(), qui
//   extrait toutes les binds variables du texte de la requête, puis recherche
//   pour chacune d'entre-elles si elle existe bine dans la liste fournie en
//   entrée. Si elle n'existe pas=> Erreur. Si elle existe, on bind à l'aide
//   de bndrv().
//////////////////////////////////////////////////////////////////////////////
int TSTInsUpdArray(TConnection *conn)
{
	#define MAXFET 5
	char   req[400];
	int    retcode;
//	long   empno[MAXFET]={123, 124, 125, 126, 127};
//	char   ename[MAXFET][11]={"TOTA1","TITB2","TOTC3","TITD4","TUTE5"};
	long   empno[MAXFET]={123, 128, 130, 125, 132};
	char   ename[MAXFET][11]={"BOBO1","BIBI2","BABA3","BEBE4","BUBU5"};

	// Création du curseur
	TCursor *cur = new TCursor();
	// Ouverture
	retcode = cur->open(conn);
	if (retcode < 0){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}

// £££
	// Fabrication requete:
//	sprintf(req, "Update EMP SET ENAME=:bind2 WHERE EMPNO=:bind1");
	sprintf(req, "INSERT INTO EMP(EMPNO, ENAME) VALUES(:bind1,:bind2)");

	// compilation de la requete:
	retcode = cur->sql3(req);
	if (retcode){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}

	// Verification du type de requête compilée

	// taille du tableau:
	int	nl	=	5;
	int	nk	=	2;
	short retry = 1;

	int	i;

	// 1: A FAIRE une seule fois par requête:
	// Création de la liste des BINDs IN:
	if (cur->bndlst) delete cur->bndlst;
	cur->bndlst	=	new TList();
	TList	*bndlst	=	cur->bndlst;

	// Créer l'élément de bind n°1:
	TBindVar* tbnd1	=	new TBindVar(sizeof(long), INT_TYPE, "bind1", nl);
	bndlst->Append(new TAtom(tbnd1));
	// Créer l'élément de bind n°2:
	TBindVar *tbnd2	=	new TBindVar(11, STRING_TYPE, "bind2", nl);
	bndlst->Append(new TAtom(tbnd2));

	// Appel de la fonction générique de BINDs IN:
	retcode = cur->GenBindsIN(req, nl);
	if (retcode > 0){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}else if (retcode < 0){
		fprintf(stdout, "Erreur liste de BINDs en entrée ne correspond pas à celles de la requête!\n");
	}
	

	// 2: REMPLISSAGE des buffers: A FAIRE autant de fois que nécessaire:
	// Remplir le buffer de la bind n°1:
	long	*vtbnd1	=	(long *)tbnd1->dbbuf;
	for (i=0; i<nl; i++){
		vtbnd1[i]	=	empno[i];
	}
	// Remplir le buffer de la bind n°2:
	char	*vtbnd2	=	(char *)tbnd2->dbbuf;
	for (i=0; i<nl; i++){
		strcpy(vtbnd2+i*11, ename[i]);
	}
	
	short fin = 0;
	short commit = 1;
	while (!fin){
		// Exécuter la requête
		retcode = cur->InsUpdArray(nl, nk, retry, commit);
		// Re-remplir les buffers en lisant un fichier ou autre, aavant de re-appeler
		// la fonction InsUpdArray
		fin = 1;
	}
	// Dstruction du curseur:
	delete cur;
	return 0; // ok
}

//////////////////////////////////////////////////////////////////////////////
// Toute requête autre que SELECT, en SQL pur (pas en PL) et ne comportant que
// des binds variables IN, en tableaux.
//
// Permet tout types de requête du genre:
// -UPDATE EMP SET ENAME=:bind2 WHERE EMPNO=:bind1;
// -INSERT INTO EMP(EMPNO, ENAME) VALUES(:bind1,:bind2);
//
// où :bind1 et :bind2 sont des tableaux, et avec un nombre qq de binds variables
//
// La fonction est appellé répétitivement après avoir initialisé la liste chaînée
// des BINDs IN et compilé la reuête.
//
// - On exécute gràce à la fonction exn(), par paquets de nk lignes où
//   nk<=nl nl étant la taille des tableau de bind.
// - Le paramêtre short retry précise si il faut ou non lors d'un INSERT ou UPDATE,
// reprendre à la ligne suivante de la première ligne rejettée, ou bien arrêter le
// traitement. Si il vaut 1, on poursuit jusqu'à la fin du tableau en rejettant
// Les mauvaises lignes.
// - Le paramêtre commit si égal à 1 effectue un commit à chaque bloc de nk lignes
//   (<=nk) si il vaut 2 à chaque fin correcte de fonction (<=nl lignes)
//   si il vaut 0, on ne commite rien, c'est à l'utilisateur de commiter ou rollbacker
//////////////////////////////////////////////////////////////////////////////
int TCursor :: InsUpdArray(int nl, int nk, short retry, short commit)
{
	// Exécution de la requête en tableaux par paquets de 2 lignes:
	// Les valeurs sucessives sont les suivantes:
	// 0->2 (2 lignes insérées)
	// 2->4 (2 lignes insérées)
	// 4->5 (1 lignes insérées)
	// DONC, en fait le 1er paramêtre est le n° de la première ligne (ne partant de 0)
	// Le second paramètre est n+1 où n est le dernier rang en partant de 0 à insérer
	int    retcode;
	sword		lastlign	=	nk;
	sword		firstlig	=	0;
	short fin = 0;

	if (!nl){
		// Le nombre de lignes à écrire est zéro: dans ce cas on sort
		// sans erreur, mais on ne continue pas, car tenter d'écrire
		// zéro lignes dans le buffer OCI provoque une erreur.
		return OK;
	}
	// Boucle d'écriture des nl lignes par paquets de nk avec ou sans
	// reprise sur erreur:
	while (!fin){
		retcode = conn->exn(this, lastlign, firstlig);
		// Rem: retourne le nombre de lignes insérées et non une erreur:
		// Le tableau commence à l'indice n° (voir troisième paramètre=0)
		// Le paramètre n°2 est le nombre d'éléments à prendre en compte

		// Si 'commit==1': Committer le bloc ou morceau de bloc qq soit
		// le nombre de lignes insérées correctement:
		if (commit == 1){
			if (conn->Commit() != OK){
				display_error(__FILE__, __LINE__, "InsUpdArray Error Commit");
				return KO;
			}
		}

		if (retcode < 0){
			// La cela peut être une erreur: duplicate key..contrainte pour un INSERT
			// Donc là, il y a un choix à faire:
			// En effet, pour un insert ou un update, firstlig+retcode, si < lastlign-1,
			// est l'indice dans le tableau de nl lignes qui est la première ligne des
			// nk lignes traitées en erreur.
			// - On peut vouloir continuer l'insertion, ou l'update sur les lignes restantes
			// et ne pas faire de rollback sur l'ensemble des lignes du tableau, comme on peut
			// vouloir tout annuler (c'est une question de choix)
			// On pourra mettre un paramêtre supplémentaire pour en décider.
			if (!retry){
				display_error(__FILE__, __LINE__, "InsUpdArray Error And no retry mode");
				return KO;
			}else{
				// Emmettre un message d'erreur concernant la ligne rejettée:
				display_error(__FILE__, __LINE__, "InsUpdArray Line Cancelled but continue");
				fprintf(stdout, "Anomalie: ligne n°:%d en erreur\n", firstlig+cda.rpc);

				// En fait FAIRE une fonction pour DUMPer les données rejettées
				// dans le fichier d'anomalies:

				// On poursuit à la ligne suivante de la première ligne en erreur:
				// Dans ce cas on ne peut pas prendre retcode, car il est à -1
				// on prend dans ce cas cda->rc qui contient le nombre de lignes traitées
				// correctement.
				firstlig = firstlig+cda.rpc+1;
				// On laisse lastlign inchangé sauf si première ligne plantée=dernière à traiter
				// auquel cas on passe au groupe suivant:
				if (firstlig >= lastlign){
					lastlign+=nk;
					if (lastlign > nl-1) lastlign=nl;
				}
				// s'assurer de la sortie si erreurs répétées:
				if (firstlig >= nl - 1){
					break;
				}else{
					continue;
				}
			}
		}
		if (lastlign == nl){
			// On a traité tout le tableau don on a fini:
			fin = 1;
		}
		firstlig	=	lastlign;
		lastlign+=nk;
		if (lastlign > nl-1) lastlign=nl;
	}
	// Sortie en erreur: il n'y a pas eu de commit sauf si 'commit=='1'
	// C'est alors à l'utilisateur d'appeler explicitement conn->Commit();
	if (retcode < 0){
		display_error(__FILE__, __LINE__, "InsUpdArray Error End of While loop");
		return KO;
	}
	// Si 'commit=2': Commiter uniquement lorsque l'ensemble de la fonction est OK
	if (commit == 2){
		if (conn->Commit() != OK){
			display_error(__FILE__, __LINE__, "InsUpdArray Error Commit");
			return KO;
		}
	}
	return OK;
}

/************************************************************************/
/* Dans le cas de cette fonction, la liste des binds variables IN doit	*/
/* avoir été définie avant. Cette fonction sert dans le cas où l'on		*/
/* rempli soit même les tableaux de données IN, et où elle ne sont pas	*/
/* liées automatiquement à une source de lecture en entrée.				*/
/************************************************************************/
int TCursor :: GenBindsIN(char *req, int nl)
{
	sword	i;
	sword	in_literal;
	sword	n;
	char	*cp;
	char	*ph;
	int		retcode;
	
	if (!req) return -1;
	// retrouver toutes les binds variables dans la requête:
	for (i = 0, in_literal = FALSE, cp = req; *cp; cp++){
		if (*cp == '\'') in_literal = ~in_literal;
		if (*cp == ':' && !in_literal){
			for (ph = ++cp, n = 0; *cp && (isalnum(*cp) || *cp == '_') && n < MAX_SQL_IDENTIFIER; cp++, n++);
			*cp = '\0';
			fprintf(stdout, "Enter value for %s:", ph);

			// Recherche de la BIND de nom ph dans la liste des binds fournie:
			TContenant *Ak;
			int	na, k, trouv=0;
			TBindVar* tbnd;
			na = bndlst->Cardinal();
			for (k=0; k < na; k++){
				Ak	=	bndlst->GotAt(k);
				tbnd	=	(TBindVar *)Ak->GetFils();
				if (strcmp(tbnd->nombind, ph) == 0){
					// Trouvé
					trouv = 1;
					break;
				}
			}
			if (!trouv){
				// Erreur car chaque bind de la requête doit avoir sa donnée d'entrée:
				return -1;
			}

			// Remarque (cf doc OCI): obndrv() ne peut pas servir pour des BINDs
			// variables en TABLEAU et ceci au moins dans la clause where des requêtes
			// de type SELECT. Ceci fait que dans la présente fonction, si l'on fait obrnrv()
			// à l'exécution, seul le 1er élément du tableau est pris en compte dans la clause
			// WHERE, et du coup, FETCH ne renvoie qu'une ligne (au +).
			// Alors qu lorsque le obndrv() est utilisé dans un INSERT par tableau dans la clause
			// VALUES, ou dans la clause WHERE d'un UPDATE,cela fonctionne et ce sont bien de
			// multiples valeurs qui sont insérées (voir fonction exemple EcritureTableau()).
			if (retcode = bndrv(
				tbnd->nombind,
				tbnd->dbbuf,
				tbnd->dbsize,
				tbnd->dbtype,
				tbnd->indic)){
					display_error(__FILE__, __LINE__);
					return(EXIT_FAILURE);
			}
			i++;
		}
	}
	return 0;	// Ok
}

/************************************************************************/
/* TEST de la fonction générique de SELECT, sans BINDs IN.				*/
/* Permet d'exécuter tout type de requête SELECT ... avec un nombre qq	*/
/* d'éléments de SELECT inconnus à l'avance, mais sans BINDs variables	*/
/* en input, et sans supporter les instruction PL-SQL (SELECT INTO...)	*/
/************************************************************************/
int TSTLitRequ(TConnection *conn)
{
	char   req[400];
	int    retcode;

	// Création du curseur
	TCursor *cur = new TCursor();
	// Ouverture
	retcode = cur->open(conn);
	if (retcode < 0){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}

	// Fabrication requete
	// MARCHE mais ena n'est pas prise en tableau
//	sprintf(req, "Select EMPNO,ENAME,JOB,NVL(MGR,-1) FROM EMP WHERE ENAME=:ena");
//	sprintf(req, "Select EMPNO,ENAME,JOB,NVL(MGR,-1) FROM EMP");
//	sprintf(req, "Select EMPNO,ENAME,JOB,NVL(MGR,-1),HIREDATE,SAL FROM EMP");
//	sprintf(req, "Select * FROM EMP");
	sprintf(req, "Select EMPNO,ENAME,JOB FROM EMP WHERE SAL BETWEEN :s1  AND :s2");

	// FECTH par paquets de 4 lignes:
	int n = 4;

	// Compilation
	retcode = cur->sql3(req);
	if (retcode){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}


	
	// AJOUT d'un test qui fonctionne: la valeur du salaire est comprise entre 100 et 1000
	// soit entre :s1 et :s2

	// 1: A FAIRE une seule fois par requête:
	// Création de la liste des BINDs IN:
	if (cur->bndlst) delete cur->bndlst;
	cur->bndlst	=	new TList();
	TList	*bndlst	=	cur->bndlst;

	// Créer l'élément de bind n°1:
	TBindVar* tbnd1	=	new TBindVar(23, STRING_TYPE, "s1", 1);
	bndlst->Append(new TAtom(tbnd1));
	// Créer l'élément de bind n°2:
	TBindVar *tbnd2	=	new TBindVar(23, STRING_TYPE, "s2", 1);
	bndlst->Append(new TAtom(tbnd2));

	// Appel de la fonction générique de BINDs IN:
	retcode = cur->GenBindsIN(req, 1);
	if (retcode > 0){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}else if (retcode < 0){
		fprintf(stdout, "Erreur liste de BINDs en entrée ne correspond pas à celles de la requête!\n");
	}
	

	// 2: REMPLISSAGE des buffers: A FAIRE autant de fois que nécessaire:
	// Remplir le buffer de la bind n°1:
	char	*vtbnd1	=	(char *)tbnd1->dbbuf;
	strcpy(vtbnd1, "100");
	// Remplir le buffer de la bind n°2:
	char	*vtbnd2	=	(char *)tbnd2->dbbuf;
	strcpy(vtbnd2, "1000");

	
	// Recupération et BIND de la SELECT LIST:
	// Lecture par paquet de 4 lignes
	retcode = cur->prepare_select_list(n);
	if (retcode){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}
	retcode = cur->LitRequ(n);

	return 0;
}

/************************************************************************/
/************************************************************************/
int TSTLitRequ2(TConnection *conn)
{
	char   req[400];
	int    retcode;
	// Création du curseur
	TCursor *cur = new TCursor();
	// Ouverture du curseur
	retcode = cur->open(conn);
	if (retcode < 0){
		cur->display_error(__FILE__, __LINE__);
		return retcode;
	}
	// Création de la requête
	sprintf(req, "Select EMPNO,ENAME,JOB FROM EMP");
	// Fixation de la taille du buffer de lecture
	int n = 4;
	// Compilation, obtention de la SELECT LIST et bind, execution de la requete
	cur->OpenCursor(n);
	// Tant que données à exploiter: fetch dans le buffer et/ou remplis à nouveau le buffer
	while ((retcode = cur->FetchLine(n)) == OK){
		cur->FetchData();
	}
	return 0;
}
//////////////////////////////////////////////////////////////////////////////
// Fonction OpenCursor: effectue les tâches suivantes:						//
//																			//
// Bien qu'elle se nomme OpenCursor, la fonction concerne un curseur déjà	//
// ouvert au sens OCI. Cependant elle finit d'initialiser le curseur qui	//
// sera alors prêt à l'emploi.												//
//																			//
// - Préparation de la SELECT LIST											//
// - Exécution la requête, ce qui pour une requête de selection, permet 	//
//   d'être prêt au 1er FETCH (que ce soit simple ligne ou multi-lignes).	//
//																			//
// Ensuite, on pourra appeller succesivement les fonctions FETCH qui soit	//
// fera l'extraction d'une ligne déjà lue dans le buffer, soit effectuera	//
// un nouvel accès au serveur ORACLE, pour rapatrier une ou plusieurs		//
// lignes (fetch d'un paquet).												//
//////////////////////////////////////////////////////////////////////////////
int TCursor :: OpenCursor(int n)
{
	int    retcode;
	// Recupération et BIND de la SELECT LIST:par paquet de n lignes
	if ( (retcode = prepare_select_list(n)) != OK){
		refgen->SetErr(
			"File:%s line:%d Erreur OpenCursor()\n", __FILE__, __LINE__);
		return retcode;
	}
	MaxBuf	=	n;
	NBuf	=	CurBuf	=	0;
	// Pour le code retour de la fonction 'exn':
	// Si la requête est un SELECT, retcode sera 0 (ok)
	// Si la requête est un INSERT/IPDATE/DELETE, retcode
	// vaudra le nombre de lignes traitées
	if (cda.ft == OCI_SELECT){
		// On ne fait pas d'exn() maintenant pour les requêtes
		// autres que SELECT, car sinon, on insererait, delaterait...
		// les lignes maintenant, alors que pour les structures
		// d'écriture on ne veut pas commencer à écrire à la
		// création de l'objet mais + tard.
		if ((retcode = conn->exn(this, n, 0)) < 0){
			return KO;
		}
	}
	return OK;
}
/************************************************************************/
/* LECTURE d'un TAMPON de fetch comme si c'était du ligne à ligne.		*/
/* Après charque FetchLine, il suffira d'adresser l'élément de buffer n°*/
/* CurBuf de chaque colonne (deflst) pour récupérer les données			*/
/* buffeurisées ou fraichement fetchées.								*/
/*																		*/
/* La fonction renvoie:													*/
/* - KO	:	Erreur.														*/
/* - FIN:	Fin de curseur (pas donnée à lire).							*/
/* - BLK:	ok, un bloc a té lu.										*/
/* - NXT:	ok, le compteur de ligne courante a été incrémenté pour		*/
/*			donner accès à la ligne disponible suivante. Cela permet en	*/
/*			outre d'informer l'éventuel objet "descendant" TLectB, de	*/
/*			la nature de la lecture, pour qu'il puisse suivre et gérer	*/
/*			les compteurs généraux NbLine et CurLine, spécifiques aux	*/
/*			objets TLectG dérivés.										*/
/************************************************************************/
int TCursor :: FetchLine(int n)
{
	int retcode;

	if (CurBuf >= NBuf - 1){
		if ((NBuf) && (NBuf < n)){
			// On doit fetcher de nouvelles données, mais
			// la dernière fois que l'on a fait un FETCH, on a pas
			// réussi à récupérer le nombre de lignes souhaité =>
			// On est donc en fin.
			// On tente pas alors de fetcher à nouveau car cela génèrerait
			// une erreur OCI
			return FIN;
		}
		// La ligne courrante du buffer repasse à 0
		CurBuf	=	0;
		// On est à la fin du buffer, on fait une nouvelle lecture
		// de bloc:
		retcode = conn->fen(this, n);
		if (!retcode){
			// Fin du curseur
			NBuf	=	0;
			return	FIN;
		}else if (retcode > 0){
			// informer de l'acquisition d'un BLOC de NBuf lignes
			NBuf	=	retcode;
			return BLK;
		}else{
			// retcode < 0 Erreur
			display_error(__FILE__, __LINE__, "Error FetchLine call");
			return KO;
		}
	}else{
		// Informer que l'on accède à la ligne suivante par simple
		// incrémentation du compteur dans le buffer.
		CurBuf++;
		return NXT;
	}
}

/************************************************************************/
/* Fonction de test de lecture d'une ligne FETCHEE.						*/
/* Chaque colonne de la ligne est listée.								*/
/* C'est juste une fonction de TEST qui est amenée à être remplacée		*/
/* par des fonctions plus spécialisées.									*/
/************************************************************************/
int TCursor :: FetchData()
{
	int i;
	TTypCol *tci;
	for (i = 0; i < deflst->Cardinal(); i++){
		tci	=	(TTypCol *)deflst->GotObj(i);
		// Faire ce qu l'on a à faire avec l'objet sélectionné
		// Par exemple on affiche la chaîne du champ courrant:
		switch (tci->extype){
				case STRING_TYPE:
					fprintf(stdout,
						"Valeur champ n°:%d=%s\n", i, ((char *)tci->dbbuf)+(CurBuf*tci->dbsize));
				break;
				case INT_TYPE:
					fprintf(stdout,
						"Valeur champ n°:%d=%ld\n", i, ((long *)tci->dbbuf)+(CurBuf*tci->dbsize));
				break;
				case FLOAT_TYPE:
					fprintf(stdout,
						"Valeur champ n°:%d=%lf\n", i, ((double *)tci->dbbuf)+(CurBuf*tci->dbsize));
				break;
				case DATE_TYPE:
					fprintf(stdout,
						"Valeur champ n°:%d=%s\n", i, ((char *)tci->dbbuf)+(CurBuf*tci->dbsize));
				break;
				default:
					fprintf(stdout,
						"Valeur champ n°:%d=%s\n", i, ((char *)tci->dbbuf)+(CurBuf*tci->dbsize));
				break;
			}
			switch (tci->rcode[CurBuf]){
				case SUCCESS:
					fprintf(stdout, "Valeur fetchée=>OK !");
				break;
				case NULLFET:
					fprintf(stdout, "Valeur fetchée=NULL !");
				break;
				case TRUNCAT:
					fprintf(stdout, "Valeur fetchée TRONQUEE !");
				break;
				case OVERFLO:
					fprintf(stdout, "Valeur fetchée OVERFLOW !");
				break;
					fprintf(stdout, "Valeur fetchée (autres erreurs) !");
				default:
				break;
			}
	}
	return 0;
}


/************************************************************************/
/* Execution d'une Requête générique de SELECT.							*/
/* Avec SELECT LIST DESCRIPTOR.											*/
/************************************************************************/
int TCursor :: LitRequ(int n)
{
	int retcode;
	
	// Exécution et lecture résultats:
	short l;
	if (execute()){
		display_error(__FILE__, __LINE__);
		return(EXIT_FAILURE);
	}
	// Lecture en tableau:
	TTypCol* tci;
	short	i;
	do{
		// FETCH par paquets de n maximum:
		retcode = conn->fen(this, n);
		if (!retcode){
			fprintf(stdout, "Fin du FETCH!\n");
		}else if (retcode>0){
			// Pour chaque ligne du tableau:
			for (l=0; l<retcode; l++){
				// Pour chaque colonne de la "SELECT LIST"
				for (i = 0; i < deflst->Cardinal(); i++){
					tci	=	(TTypCol *)deflst->GotObj(i);
					// Faire ce qu l'on a à faire avec l'objet sélectionné
					// Par exemple on affiche la chaîne du champ courrant:
					switch (tci->extype){
						case STRING_TYPE:
							fprintf(stdout,
								"Valeur champ n°:%d=%s\n", i, ((char *)tci->dbbuf)+(l*tci->dbsize));
						break;
						case INT_TYPE:
							fprintf(stdout,
								"Valeur champ n°:%d=%ld\n", i, ((long *)tci->dbbuf)+(l*tci->dbsize));
						break;
						case FLOAT_TYPE:
							fprintf(stdout,
								"Valeur champ n°:%d=%lf\n", i, ((double *)tci->dbbuf)+(l*tci->dbsize));
						break;
						case DATE_TYPE:
							fprintf(stdout,
								"Valeur champ n°:%d=%s\n", i, ((char *)tci->dbbuf)+(l*tci->dbsize));
						break;
						default:
							fprintf(stdout,
								"Valeur champ n°:%d=%s\n", i, ((char *)tci->dbbuf)+(l*tci->dbsize));
						break;
					}
					switch (tci->rcode[l]){
						case SUCCESS:
							fprintf(stdout, "Valeur fetchée=>OK !");
						break;
						case NULLFET:
							fprintf(stdout, "Valeur fetchée=NULL !");
						break;
						case TRUNCAT:
							fprintf(stdout, "Valeur fetchée TRONQUEE !");
						break;
						case OVERFLO:
							fprintf(stdout, "Valeur fetchée OVERFLOW !");
						break;
							fprintf(stdout, "Valeur fetchée (autres erreurs) !");
						default:
						break;
					}
				}
			}
		}else{
			// Retcode < 0 => Erreur:
			display_error(__FILE__, __LINE__);
			return(EXIT_FAILURE);
		}
	}while ( retcode == n);
	return retcode;
}
//////////////////////////////////////////////////////////////////////////////
// Fonction identique à sqasql3(), mais permet d'effectuer des FETCHS		//
// bufferisés par ARRAY.													//
//																			//
// - Compilation d'une requete												//
// - Obtention de la description de la "SELECT LIST"						//
// - BIND de la "SELECT LIST" (SELECT ARRAY buffer).						//
//																			//
// REM: les buffer de recupération du SELECT sont des chaînes de			//
//																			//
// caractères quelque soit le type de la colonne ORACLE.					//
// Retourne : 0 si OK														//
//            Code d'erreur sinon											//
//																			//
// La différence d'avec la fonction sqasql3() est que l'on passe un			//
// paramêtre supplémentaire: n qui représente le nombre d'éléments du		//
// tableau de FETCH. Chaque maillon de la "SELECT LIST" possède alors un	//
// buffer de n éléments à FETCHER.											//
//																			//
// Les données sont toutes converties en "null terminated string"			//
//																			//
//////////////////////////////////////////////////////////////////////////////
int TCursor :: sqasqlN(int n)
{
	int		retcode;		// Code retour AXSQL
	int		i;				// Compteur
	char	nomcol[256];	// Nom colonne courante
	sb4		dbsize;			// Taille en interne en BD ORACLE
	sb2		dbtype;			// Type en BD
	sb4		cbufl;			// Taille nom colonne
	sb4		dsize;			// Maximum display size
	sb2		prec;			// precision of numeric items
	sb2		scale;			// scale of numerics
	sb2		nullok;			// whether null values are permitted in the column
	
	sql_function = cda.ft;
	// On vérifie que la requête est un select
	if (sql_function != FT_SELECT) return KO;
	// Recherche et declaration des valeurs retournees
	if (deflst) delete deflst;
	deflst = new TList();
	for( i=1; ; i++){ 
		// Penser à initialiser cbufl avant appel à odescr
		cbufl = 250;
		// Lecture type ieme resultat
		if ( retcode = dsc(i, &dbsize, &dbtype, nomcol, &cbufl, &dsize, &prec, &scale, &nullok)){
			// On a fini la liste de SELECT
			break;
		}
		// Création d'un objet de "SELECT LIST" avec un buffer de n éléments:
		TTypCol* tcol	=	new TTypCol(
			dbsize + 1,
			dbsize + 1,
			dbtype,
			dbtype,
			nomcol,
			cbufl,
			dsize,
			prec,
			scale,
			nullok,
			n);
		deflst->Append(new TAtom(tcol));
		// Declaration du nouveau buffer sous forme de chaîne de caractères
		if ( retcode = defin(
					i,				// n° de variable
					tcol->dbbuf,	// buffer de recupération des données
					tcol->dbsize,	// taille élémentaire de la donnée
					STRING_TYPE,	// type de la donnée
					tcol->indic,	// tabl indic (eviter erreur NULL FETCHED)
					tcol->rlen,		// tabl longueurs données origine (ORACLE)
					tcol->rcode		// code retour fecth pour cette col/ligne
					)){
			delete(deflst);
			deflst = NULL;
			return( retcode);
		}
	}
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// prepare_select_list: cette fonction effectue les tâches suivantes:		//
//																			//
// - Verifie que l'on a bien affaire à une requête de type SELECT. Dans le	//
//   cas contraire, on ne génère pas d'erreur, mais on sort tout simplement	//
//   de la fonction sans rien faire.										//
// - On détruit la liste 'deflst', membre de la classe TCursor, si elle		//
//   existe et on la recrée à vide en vue de son remplissage.				//
// - Ensuite, on effectue une boucle, tant qu'il y a un élément de SELECT	//
//   à récupérer, par des appels successifs à la fonction OCI 'dsc'.		//
// - Pour chaque colonne ou expression du SELECT, la fonction OCI:'dsc'		//
//   renvoie toutes les informations sur le champ, à savoir: son type, sa	//
//   taille, son nom, si le champ peut être NULL, etc...					//
//   Ceci permet de transformer le type ORACLE en type (C), puis de préparer//
//   un élément de classe 'TTypCol' par élément du SELECT.					//
// - Chaque TTypCol est alors ajouté à la liste 'deflst', et le lien entre	//
//   l'adresse du buffer ORACLE et l'adresse du buffer de reception dans	//
//   TTypCol est effectué gràce à la fonction OCI 'defin'.					//
//   Cette fonction OCI permet de lier nos buffers à l'addresse de reception//
//   des lignes ORACLE.														//
//																			//
// La dernière étape consiste à créer le tableau UTI_TYPI, de structure		//
// compatible avec celle utilisée pour la lecture des fichiers.				//
// Ainsi, lorsque l'on effectuera les FETCH, on transferera l'adresse des	//
// données lues dans le buffer nommé lect->Data[chp] (une adresse par		//
// champ du select, ou bien du fichier lorsqu'il s'agit de lire dans un		//
// fichier).																//
//																			//
// Remarque:																//
// La fonction peut être utilisée dans le cadre de l'utilisation d'un objet	//
// de classe TLectB, ou bien simplement dans le cadre de l'utilisation d'un	//
// simple objet de classe TCursor indépendant (dans ce cas TCursor->reflec	//
// sera NULL).																//
//																			//
// Idem fonction précédente, sauf que les données sont raptriées en type	//
// "externe", c'est à dire en un type C, compatible (long,float, char*)		//
// dans le pointeur void *dbbuf de la description de la colonne.			//
// (DONC, voire ultériueurement à SUPPRIMER l'autre fonction)				//
//////////////////////////////////////////////////////////////////////////////
int TCursor :: prepare_select_list(int n)
{
	int			retcode;
	int			i;
	char		nomcol[MAX_SQL_IDENTIFIER+1];
	sb4			dbsize;		// Taille en interne en BD ORACLE
	sb2			dbtype;		// Type en BD
	sb2			extype;		// Type externe ou (C)
	sb4			exsize;		// taille externe (C)
	sb4			cbufl;		// Taille nom colonne
	sb4			dsize;		// Maximum display size
	sb2			prec;		// precision of numeric items
	sb2			scale;		// scale of numerics
	sb2			nullok;		// whether null values are permitted in the column
	TTypCol*	tcol;

	sql_function = cda.ft;
	// On vérifie que la requête est un SELECT:
	if (sql_function != FT_SELECT){
		// Pas d'erreur car on crée les structures d'écriture avec le même
		// constructeur que les structures de lecture=>sortie et OK
		return OK;
	}
	// Recherche et déclaration des valeurs retournees:
	if (deflst) delete deflst;
	deflst = new TList();
	for( i=1; ; i++){ 
		// Penser à initialiser cbufl avant appel à odescr
		cbufl = MAX_SQL_IDENTIFIER;
		// Lecture type ieme resultat par l'appel à la fonction dsc (DESC).
		// Le premier ITEM selectionné est le n°1:
		if ( retcode = dsc(i, &dbsize, &dbtype, nomcol, &cbufl, &dsize, &prec, &scale, &nullok)){
			// On a fini de récupérer la liste de SELECT
			break;
		}
		switch (dbtype){	// internal datatype qu'on converti en external (C)
			case ORACHAR :
				// Pas de conversion de longueur sauf peut être si TO_CHAR (pas sûr:à voir)
				// A FAIRE: $$$ !! il semblerait que le type STRING (type 5)
				// soit + facile à gérer et adapté que le type 1 ORACHAR
				// (a voir)
				extype	=	ORA_STR;
				exsize	=	dbsize + 1;
			break;

            case ORALONG :
            case ORANUMB :	// NUMBER(précision,scale)
				// Autre remarque sur le type NUMBER ORACLE:
				// Il faut faire très attention, car le type de données
				// ORACLE NUMBER, peut non seulement dépasser la capacité du
				// type 'long' en (C), mais il peut aussi dépasser la capacité
				// des types flottants du (C), y compris du type 'double'.
				// Lorsque le chiffre NUMBER risque d'être trop grand
				// (voir les paramètres scale et precision), il faut alors
				// traiter les NUMBER oracle qui font 22 bytes de long,
				// comme des chaînes de caractères de 23 de long (avec le
				// '\0' terminateur). Dans ce cas, on est sûr de ne rien
				// perdre, alors qu'avec un 'double', on risque de perdre
				// en précision voire plus si les chiffres sont atronomiques
				//
                // Si type est NUMBER simplement, precision et scale = 0
                if (prec == 0) prec = 40;
                if ((scale > 0) || (prec + scale >= 10)){
					// Comme un long ne permet d'aller que jusqu' à
					// 2 ou 4 Milliard selon qu'il est signé ou non,
					// cela fait 10 digits. Pour être sûrs de ne pas dépasser
					// la capacité de la variable (C), au delà de 9 digits, on
					// utilisera un double.
					// Ou bien encore, si il y a des virgules => double.
                    exsize	=	sizeof(double);
					extype	=	ORA_FLO;
				}else{
					// Il n'y a pas de virgule et on est en dessous du
					// milliard (9 digits)=> on prend un long
                    exsize	=	sizeof(long);
					extype	=	ORA_INT;
				}
			break;
			// Tous les autres types particuliers sont convertis en chaîne
			// de caractères avec la taille interne+1
            case ORALRAW :
            case ORACRAW :
            case ORADATE :
            case ORAROWI :
                    exsize	=	dbsize+1;
					extype	=	ORA_STR;
			break;
			// En théorie on ne devrait jamais passer par le default:
			default:
				extype	=	dbtype	=	STRING_TYPE;
				exsize	=	dbsize	=	dbsize+sizeof(sb2);
				refgen->SetErr(
					"File:%s line:%d Type ORACLE non converti\n",
					__FILE__, __LINE__);
			break;

		}
		// Création d'un maillon de "SELECT LIST" avec un buffer de n éléments:
		tcol	=	new TTypCol(dbsize, exsize, dbtype, extype, nomcol, cbufl, dsize, prec, scale, nullok, n);
		deflst->Append(new TAtom(tcol));
		// Definition du nouveau buffer en liaison avec la TTypCol
		// fraichement créée:
		if ( retcode = defin(
					i,				// n° de variable
					tcol->dbbuf,	// buffer de recupération des données
					tcol->exsize,	// taille élémentaire de la donnée
					tcol->extype,	// type de la donnée
					tcol->indic,	// tableau d'indicateur (pour eviter erreur NULL FETCHED)
					tcol->rlen,		// tableau des longueurs des données d'origine (ORACLE)
					tcol->rcode		// code retour du fecth pour cette colonne/ligne
					)){
			delete(deflst);
			deflst = NULL;
			refgen->SetErr(
				"File:%s line:%d Erreur prepare_select_list\n", __FILE__, __LINE__);
			return KO;
		}
	}	// Fin du for ;; de scanning des champs du SELECT

	// Maintenant que l'on a défini la liste des SELECT, on va créer
	// Le tableau de UTI_TYPI, descriptif des champs et compatible
	// avec la description des structures de fichiers:
	int j;
	UTI_TYPI	*tpi;
	if (reflec){
		reflec->Nchp	=	reflec->NfmtI	=	(short)deflst->Cardinal();
		reflec->FmtI	=	(UTI_TYPI *)calloc(reflec->Nchp, sizeof(UTI_TYPI));
		// Renseignement du tableau de structures TYPI:
		for (j = 0; j < reflec->Nchp; j++){
			tcol		=	(TTypCol *)deflst->GotObj(j);
			tpi			=	&reflec->FmtI[j];
			tpi->Type	=	tcol->extype;
			tpi->Lng	=	(short)tcol->exsize;
			tpi->Name	=	(char *)calloc(tcol->cbufl + 1, sizeof(char));
			strcpy(tpi->Name, tcol->cbuf);
		}
		// Allocation du tableau de pointeurs sur les pseudo-structures:
		reflec->Data	=	(void **)calloc(reflec->Nchp, sizeof(void *));
		// Puis, pour chaque pseudo structure du buffer, on alloue
		// les pointeurs NULL pour chaque champ:
		// Mise à NULL des pointeur qui seront initialisés + tard
		for (j = 0; j < reflec->Nchp; j++){
			reflec->Data[j]	=	NULL;
		}
	}
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// Strcutre de Lecture/Ecriture ou bien Fichier.							//
//																			//
// Classe Générique d'objets de lecture. Cette classe est commune à l'accès	//
// par Fichier, ou bien à une base de Données ORACLE par la couche OCI et	//
// SQL*NET.																	//
//																			//
// Constructeur d'un Objet générique de Lecture/Ecriture.					//
// - ppGen:    pointeur sur l'objet général d'information de classe			//
//             TObjRDBMS.													//
// - nbuf:     nombre de lignes de "bufferisation".							//
// - LectName: Nom et Id de la structure de Lecture/Ecriture.				//
//////////////////////////////////////////////////////////////////////////////
TLectG :: TLectG(TObjRDBMS *ppGen, long nbuf, char *LectName)
{
	TypeLecture =	NODEF;
	pGen		=	ppGen;
	FirstTme	=	0;
	Nchp		=	0;
	NfmtI		=	0;
	NfmtO		=	0;
	NWarnErr	=	0;
	LWarnErr	=	0;
	FmtI		=	NULL;
	FmtO		=	NULL;
	nglu		=	0;
	Data		=	NULL;
	SDat		=	NULL;
	memset(LastSD, 0, sizeof(LastSD));
	Bad	=	Dis	=	NULL;

	NbLine		=	CurLine	=	0;
	poslect		=	(short)ppGen->TbLect->Cardinal();
	status		=	OK;		// On met le status par défaut à OK
	/* Nom Symbolique de la structure de lecture:		*/
	if (strcmp(LectName, "none")){
		strcpy(ReqName, LectName);
	}else{
		/* Nom par défaut de la structure de lecture:	*/
		sprintf(ReqName, "ReqName%0.2ld", poslect);
	}
	TreeCond	=	NULL;
	WHEN		=	NULL;	// ou StdWhen
	CTLLink		=	NULL;
	nfilters	=	0;
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur d'un Objet Lecture/Ecriture dans un Fichier, de façon		//
// "Normalisée".															//
// C'est cette version du constructeur qui est la plus utilisée, car elle	//
// utilise un fichier déjà ouvert, ce qui est plus pratique.				//
//																			//
// En entrée:																//
// - fic:      pointeur sur le nom du fichier de Lectures/Ecritures. 		//
// - ppGen:    pointeur sur un Objet de classe TObjRDBMS, qui possède toutes//
//             les informations générales du module.						//
// - pNfmtI:   paramètre contenant le nombre de champs définis dans fichier	//
//             et à lire.													//
// - pNchp:    paramètre contenant le nombre de champs à maintenir.			//
//             En général ce nombre est le même que NfmtI, sauf si l'on veut//
//             gérer des champs "calculés" et non "lus" en plus des NfmtI	//
//             champs qui eux sont extraits du fichier. Cela peut être utile//
//             dans certains cas. Comme les champs sont gérés sous forme de	//
//             pointeurs void* et qu'il faut les allouer et les libérer, on	//
//             doit connaître leur nombre (donc pNchp>=pNfmtI).				//
// - NlHead:   Nombre de lignes d'entête du fichier: c'est le nombre de		//
//             lignes que l'on veut "sauter", avant de commencer			//
//             l'extraction des données. Ce nombre peut être 0 ou plus.		//
// - LectName: Nom symbolique de l'objet de Lecture/Ecriture. Ce nom sert	//
//             d'identificateur et doit donc être unique au sein de la liste//
//             des objets de Lecture/Ecriture référencés par un objet de	//
//             classe TObjRDBMS.											//
// - ficmode:  Mode d'ouverture du fichier. Par défaut le mode d'ouverture	//
//             est "Lecture", donc "r" pour "read". Si l'on a affaire à		//
//             un fichier, dans lequel on voudra écrire (donc une structure	//
//             de lecture/écriture TLectF mais utilisée en écriture, que	//
//             l'on a pas encore utilsé pas jusqu'à maintenant), on pourra	//
//             passer le mode "w+" pour Append, ou bien encore "w" ou "rw".	//
//             En tout cas, si l'on veut un autre mode que "r", on est		//
//             obligé de préciser le mode.									//
// - option:   C'est un entier qui est une combinaison de valeur BITS ayant	//
//             chacun une signification particulière.						//
//             On a par exemple: IGNORECASE, DELSPACEND, DELSPACBEG...		//
//             Ces indicateurs permettent de savoir comment on gère les		//
//             comparaisons de chaînes de caractères...						//
// - pFmtO:    tableau de formattage des données en écriture.				//
//             Pour l'instant on ne gère pas encore l'écriture dans les		//
//             fichiers (on ne la gère que pour la DB).						//
// - pNfmtO:   Nombre de champs en sortie c'est à dire lorsque l'on écrit	//
//             dans un fichier.												//
//////////////////////////////////////////////////////////////////////////////
TLectF :: TLectF(
			char			*fic,
			TObjRDBMS		*ppGen,
			short			pNfmtI,
			short			pNchp,
			UTI_TYPI		*pFmtI,
			long			pNlHead,
			char			*LectName,
			char			*ficmode,
			short			option,
			UTI_TYPO		*pFmtO,
			short			pNfmtO			
			) : TLectG(ppGen, 1, LectName), TFichier(fic, TRUE, ficmode)
{
	SeekPos			=	0;
	pGen			=	ppGen;
	// Ajout à la liste générale des Objets d'accès au SGBD et/ou fichier
	// en Lecture/Ecriture de l'objet de lecture courrant
	pGen->TbLect->Append(new TAtom(this));
	TypeLecture		=	FICHI;
	NfmtI			=	pNfmtI;
	NfmtO			=	pNfmtO;
	Nchp			=	pNchp;
	NWarnErr		=	WARNON;
	LWarnErr		=	WARNON;
	Option			=	option;
	NlHead			=	pNlHead;
	tampon			=	(char *)calloc(STBIG, sizeof(char));
	buffer			=	(char *)calloc(STBIG, sizeof(char));
	// Copier des tableaux d'entrée FmtI et de ortie FmtO vers des zones de
	// mémoire dynamique. Cela permet de modifier et de retravailler cette
	// zone en cours de programme, contrairement à des zones statiques.
	// En plus, cela présente l'avantage d'avoir un comportement commun
	// avec le tableau équivalent dans les structures d'accès par SGBD, qui
	// sont par définition dynamiques car générées à l'aide de la requête.
	FmtI	=	FmtICopy(FmtI, pFmtI, pNfmtI);
	FmtO	=	FmtOCopy(FmtO, pFmtO, pNfmtO);
	// Allocation des tableaux de pointeurs sur pseudos-structures et mise à NULL
	// de tous les "sous-pointeurs"
	// Remarque: on n'alloue que le pointeur tableau de "pseudo-structures" Data
	// car le tableau SDat est réservé aux cas de synchro/ruptures
	// Pour les classes de Lecture/Ecriture de fichiers, on a le droit d'intialiser
	// ces pointeurs ICI, car on connait déjà le nombre de champs à lire, contrairement
	// au cas des requêtes dynamiques SELECT, où l'on ne connait le nombre de champs
	// qu'une fois arrivé à la fonction de préparation de la "select list".
	long	j;
	Data		=	(void **)calloc(Nchp, sizeof(void *));
	// Mise à NULL des pointeur qui seront initialisés + tard
	for (j = 0; j < Nchp; j++){
		Data[j]	=	NULL;
	}
	// Lecture de la premiere ligne:
	// En effet, selon le type de lecture la taille des lectures buffer diffère:
	if (hFichier){
		// Si on est dans le cas lecture fichier:
		if (!fgets(tampon, STBIG-1, hFichier)){
			fprintf(stdout, "\nErreur ouverture fichier !!!!\n");
			return;	// Erreur
		}
		NlHead--;
		// Sauter les lignes d'entête
		while (NlHead){
			fgets(tampon, STBIG-1, hFichier);
			NlHead--;
		}
	}else{
		// Erreur METTRE une codification dans constructeur
		pGen->ErrCode	=	KO;
	}
	return;	// OK
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur d'une source de lecture SGBD avec bufferisation.			//
// - conn:    pointeur sur l'objet de connexion de classe TConnection, qui	//
//            doit déjà avoir été initialisé (donc créé et connecté).		//
// - ppGen:   pointeur sur l'objet d'informations générales servant en		//
//            entrée ET en sortie.											//
// - DynStmt: texte de la requête à exécuter. Celle-ci peut être un SELECT,	//
//            un INSERT, un UPDATE, ...										//
// - RqName:  nom symbolique de l'objet de Lecture/Ecriture et servant d'Id	//
//            ce en quoi il doit être unique au sein de la liste des objets	//
//            de Lecture/Ecriture de l'objet TObjRDBMS.						//
// - n:       nombre de lignes du Buffer de Lecture/Ecriture. Celui-ci		//
//            détermine le nombre de lignes qui seront FETCHEES ou bien		//
//            écrites en une fois dans ORACLE.								//
//																			//
// Puisque la classe TLectB dérive à la fois de TCursor et de TLectG, on	//
// appele respectivement les 2 constructeurs de ces classes d'objets.		//
//																			//
// Remarque d'ordre général:												//
// C++ appele les constructeurs non pas dans l'ordre défini ICI, mais dans	//
// l'ordre défini dans le fichier HEADER de déclaration de la classe TLectB	//
// à savoir, d'abord TLectG, puis ensuite TCursor, alors qu'ici on fait		//
// référence à ces 2 constructeurs, mais dans l'ordre opposé.				//
//////////////////////////////////////////////////////////////////////////////
TLectB :: TLectB(
				 TConnection	*conn,
				 TObjRDBMS		*ppGen,
				 char			*DynStmt,
				 char			*RqName,
				 int			n
				 ) : TCursor(DynStmt) , TLectG(ppGen, n, RqName)
{
	int		retcode;
	// Ajout à la liste générale des Objets d'accès au SGBD (Lecture/Ecriture)
	// de l'objet de lecture courrant
	pGen->TbLect->Append(new TAtom(this));
	if (!conn){
		pGen->SetErr(
			"File:%s line:%d Erreur constructeur TLectB: connection NULLE\n",
			__FILE__, __LINE__);
		return; // Erreur
	}
	if (conn->GetState() == DISCONNECTED){
		pGen->SetErr(
			"File:%s line:%d Erreur constructeur TLectB: connection OFF\n",
			__FILE__, __LINE__);
		return; // Erreur
	}
	TypeLecture	=	FETCH;	// Type de lecture
	Nchp		=	0;		// nbr chps tot (avec chp calculés)
	NWarnErr	=	WARNERR;// indicateur de warnings/erreurs
	LWarnErr	=	WARNERR;
	// Ouverture du curseur en OCI, le curseur est ouvert simplement
	// avant d'être utilisé et avant même que la requête soit compilée
	// Mettons que cela correspond à l'allocate que l'on fait dans PRO*C
	retcode = open(conn);
	if (retcode < 0){
		display_error(__FILE__, __LINE__, "Error construct TLectB: Open");
		return;	// Erreur
	}
	MaxBuf	=	n;
	// - Ajout du curseur à la liste générale et
	// - Compilation de la requête et
	// - Génération des binds variables IN et/ou OUT:
	if ((retcode = NewCursor(this)) != OK){
		// Remarque: si il y a une erreur elle est déjà traquée dans les
		// sous-fonctions.
		return;		// Erreur
	}
	// - Prépare la liste de selection,
	// - Exécute la requête.
	if ((retcode = OpenCursor(n)) != OK){
		return;		// Erreur
	}
	return;		// OK
}
//////////////////////////////////////////////////////////////////////////////
// Destructeur des objets de classe TLectG.									//
// On libère les différents objets créés et communs aux classes dérivées,	//
// à savoir TLectB et TLectF.												//
//////////////////////////////////////////////////////////////////////////////
TLectG :: ~TLectG()
{
	short	i, j;
	// Ici on se contente de libérer le tableau de pointeurs:
	if (Data){
		for (i = 0; i < Nchp; i++){
			if (Data[i]){
				if (TypeLecture != FETCH) free(Data[i]);
				Data[i] = NULL;
			}
		}
		free(Data);
		Data	=	NULL;
	}
	// Libération des structures pointeurs de Formats
	FmtIODel( );
	// Pour le SDat, on le libère que ce soit fichier ou SGBD, du momment
	// qu'il est géré (donc non null). Ce pointeur, il faut le rappeler,
	// sert aux comparaisons entre al ligne courante et la ligne précédement
	// lue. C'est ce qui permet notamment de détecter les ruptures et au
	// besoin de différentier les ruptures par rapport à l'apparition d'un
	// évènement lorsque l'on gère des évènements de synchro par exemple.
	// (il y a rupture par rapport à la dernière ligne qui vérifiait la
	// condition courante et non par rapport à la dernière ligne lue
	// "tout court")
	if (SDat){
		short	neS;
		if (pGen->refsync){
			// Si il y a une référence de synchro, le nombre de lignes
			// précédentes gérées est le nombre d'évènements de synchro:
			neS	=	pGen->refsync->NEvts;
		}else{
			// Le nombre de lignes précédentes gérées est 1:
			neS	=	1;
		}
		for (i = 0; i < neS; i++){
			if (SDat[i]){
				for (j = 0; j < Nchp; j++){
					if (SDat[i][j]){
						free(SDat[i][j]);
						SDat[i][j]	=	NULL;
					}
				}
				free(SDat[i]);
				SDat[i] = NULL;
			}
		}
		free(SDat);
		SDat	=	NULL;
	}
}
//////////////////////////////////////////////////////////////////////////////
// Allocation et copie des informations de format d'entree fournies en		//
// paramètre.																//
// En entrée:																//
// - to		: Adresse du tableau dans lequel on veut copier FmtI.			//
//            Si cette addresse est != NULL, on considère que l'on a déjà	//
//            fait l'allocation du tableau ou bien que c'est un tableau		//
//            static et il ne nous reste plus qu'à [libérer]+copier les		//
//            éléments depuis 'FmtI' vers 'to'. Cela permet par exemple de	//
//            copier FmtI dans un tableau STATIQUE.							//
//            PAR CONTRE, si to==NULL, on alloura la mémoire avant de copier//
//            les éléments.													//
// - FmtI	: Tableau de Format dont on veut obtenir une Copie.				//
// - n		: Nombre d'éléments du tableau source:							//
// En sortie:																//
// Puisque l'on ne passe pas un UTI_TYPI** mais un pointeur simple, une		//
// fois alloué, il faut récupérer le pointeur alloué en sortie.				//
// C'est donc l'adresse du tableau alloué dynamiquement que l'on renvoie,	//
// ou bien l'adresse du tableau STATIQUE prééxistant (dans ce cas on aura	//
// pas besoin de la valeur de retour puisque on la connait avant l'appel à	//
// la présente fonction.													//
// De même, en ENTREE, 'to' ne sert à rien lorsque l'on alloue dynamiquement//
// le tableau à l'interieur de la fonction (on peut alors passer NULL.		//
//																			//
// ATTENTION:																//
// Si 'to' est static, il doit posséder assez d'éléments pour y faire tenir //
// 'n' éléments descripteurs de format, sous peine de plantage grave.		//
//////////////////////////////////////////////////////////////////////////////
UTI_TYPI *FmtICopy(UTI_TYPI *to, UTI_TYPI *FmtI, short n)
{
	short	i;
	if (!to){
		// On alloue, puisque on a pas décrit la structure destination:
		to	=	(UTI_TYPI *)calloc(n, sizeof(UTI_TYPI));
	}
	// Pour chaque champ en entrée
	for (i = 0; i < n; i++){
		// Nom du champ/colonne:
		if (FmtI[i].Name){
			// Libération:
			if (to[i].Name) free(to[i].Name);
			// Allocation:
			to[i].Name	=	(char *)calloc(strlen(FmtI[i].Name) +1, (size_t)sizeof(char));
			// Copie:
			strcpy(to[i].Name, FmtI[i].Name);
		}else{
			// Copie NULL:
			to[i].Name = NULL;
		}
		// Chaîne séparatrice d'après champ.
		// Peut être NULL dans le cas de fichiers sans séparateurs
		// (ou au - après ce champ), MAIS est toujours NULL lorsqu'il s'agit
		// d'une colonne SGBD.
		if (FmtI[i].Sep){
			// Libération:
			if (to[i].Sep) free(to[i].Sep);
			// Allocation:
			to[i].Sep	=	(char *)calloc(strlen(FmtI[i].Sep) +1, (size_t)sizeof(char));
			// Copie:
			strcpy(to[i].Sep, FmtI[i].Sep);
		}else{
			// Copie NULL:
			to[i].Sep = NULL;
		}
		// Chaîne d'Expression SQL (valabe lors des LOADERS et assimilés)
		if (FmtI[i].SQLExpr){
			// Libération:
			if (to[i].SQLExpr) free(to[i].SQLExpr);
			// Allocation:
			to[i].SQLExpr	=	(char *)calloc(strlen(FmtI[i].SQLExpr) +1, (size_t)sizeof(char));
			// Copie:
			strcpy(to[i].SQLExpr, FmtI[i].SQLExpr);
		}else{
			// Copie NULL:
			to[i].SQLExpr = NULL;
		}
		to[i].Type		=	FmtI[i].Type;	// Copie du type de donnée
		to[i].Lng		=	FmtI[i].Lng;	// Copie de la longueur champ/colonne
		to[i].Suiv		=	FmtI[i].Suiv;	// Copie de l'indice du suivant (réorg ordre de sortie:inutilisé pour l'instant)
		to[i].Convert	=	FmtI[i].Convert;// Copie de l'& de la méthode de conversion
		to[i].posI		=	FmtI[i].posI;
		to[i].poslect	=	FmtI[i].poslect;
	}
	return to;
}
//////////////////////////////////////////////////////////////////////////////
// Même fonction que la fonction ci-dessus: FmtICopy, mais, dans le cas		//
// présent, il s'agit de la copie de structures de sortie et non d'entrée.	//
// Sinon, pour la description du fonctionnement et des paramètres, se		//
// référer à la description de la fonction FmtICopy.						//
//////////////////////////////////////////////////////////////////////////////
UTI_TYPO *FmtOCopy(UTI_TYPO *to, UTI_TYPO *FmtO, short n)
{
	short	i;
	if (!to){
		// On alloue, puisque on a pas décrit la structure destination:
		to	=	(UTI_TYPO *)calloc(n, sizeof(UTI_TYPO));
	}
	// Pour chaque champ en entrée
	for (i = 0; i < n; i++){
		// Nom du champ/colonne:
		if (FmtO[i].Name){
			// Libération:
			if (to[i].Name) free(to[i].Name);
			// Allocation:
			to[i].Name	=	(char *)calloc(strlen(FmtO[i].Name) +1, (size_t)sizeof(char));
			// Copie:
			strcpy(to[i].Name, FmtO[i].Name);
		}else{
			// Copie NULL:
			to[i].Name = NULL;
		}
		// Chaîne séparatrice d'après champ.
		// Peut être NULL dans le cas de fichiers sans séparateurs
		// (ou au - après ce champ), MAIS est toujours NULL lorsqu'il s'agit
		// d'une colonne SGBD.
		if (FmtO[i].Sep){
			// Libération:
			if (to[i].Sep) free(to[i].Sep);
			// Allocation:
			to[i].Sep	=	(char *)calloc(strlen(FmtO[i].Sep) +1, (size_t)sizeof(char));
			// Copie:
			strcpy(to[i].Sep, FmtO[i].Sep);
		}else{
			// Copie NULL:
			to[i].Sep = NULL;
		}
		to[i].Type		=	FmtO[i].Type;	// Copie du type de donnée
		to[i].Lng		=	FmtO[i].Lng;	// Copie de la longueur champ/colonne
		to[i].Prec		=	FmtO[i].Prec;	// Copie de l'indice du suivant (réorg ordre de sortie:inutilisé pour l'instant)
		to[i].Affich	=	FmtO[i].Affich;	// Copie de l'& de la méthode de conversion
		to[i].posO		=	FmtO[i].posO;
		to[i].poslect	=	FmtO[i].poslect;
	}
	return to;
}
//////////////////////////////////////////////////////////////////////////////
// Constructeur par défaut d'un objet de classe TLectF.						//
// n'est jamais appelé tel quel et est donc présent uniquement par nécessité//
// d'avoir un constructeur par défaut.										//
//////////////////////////////////////////////////////////////////////////////
TLectF :: TLectF()
{
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Destruction d'une structure de formats en entrée.						//
// On ne la met pas comme membre de TLectG, car d'autres objets peuvent		//
// posséder des structures semblables à détruire.							//
//////////////////////////////////////////////////////////////////////////////
void FmtIDel(UTI_TYPI *fmt, short n)
{
	short	i;
	if (!fmt) return;
	// Delete des structure, des champs en entrée
	for (i = 0; i < n; i++){
		if (fmt[i].Name){
			free(fmt[i].Name);
			fmt[i].Name	=	NULL;
		}
		if (fmt[i].Sep){
			free(fmt[i].Sep);
			fmt[i].Sep	=	NULL;
		}
		if (fmt[i].SQLExpr){
			free(fmt[i].SQLExpr);
			fmt[i].SQLExpr	=	NULL;
		}
	}
	free (fmt);
}
//////////////////////////////////////////////////////////////////////////////
// Destruction d'une structure de formats de sortie.						//
// On ne la met pas comme membre de TLectG, car d'autres objets peuvent		//
// posséder des structures semblables à détruire, notamment par exemple,	//
// lorsque l'on gère un objet possédant à la fois une liste et un tableau	//
// de format, qui permet d'effectuer des recherches et comparaisons			//
// standardes. En effet, le type des pointeurs étant void*, les comparaisons//
// standardes et automatiques sont faites gràce au tableau de formats.		//
//////////////////////////////////////////////////////////////////////////////
void FmtODel(UTI_TYPO *fmt, short n)
{
	short	i;
	if (!fmt) return;
	// Delete des structure, des champs en sortie
	// Libération des structure d'OUTPUT:
	for (i = 0; i < n; i++){
		if (fmt[i].Name){
			free(fmt[i].Name);
			fmt[i].Name	=	NULL;
		}
		if (fmt[i].Sep){
			free(fmt[i].Sep);
			fmt[i].Sep	=	NULL;
		}
	}
	free (fmt);
}
//////////////////////////////////////////////////////////////////////////////
// Destruction des listes de Formats d'entrée / sortie.						//
// Pourra être utltérieurement mise en Objets C++, bien que ce ne soit		//
// pas indispensable.														//
//////////////////////////////////////////////////////////////////////////////
void TLectG :: FmtIODel( )
{
	// Delete des structure, des champs en entrée
	FmtIDel(FmtI, NfmtI);
	FmtI = NULL;
	// Delete des structure, des champs en sortie
	FmtODel(FmtO, NfmtO);
	FmtO = NULL;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TMemTable* TConnection :: LoadTable(short mode, char *req)
{
	return NULL;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TMemTable* TConnection :: LoadFichi(short mode, char *fic)
{
	return NULL;
}
//////////////////////////////////////////////////////////////////////////////
// La fonction suivante recherche si il existe ou non un champ dont le nom	//
// est 'nomchp'.															//
// Si celui-ci est trouvé, la définition du champ (nom, type, taille...)	//
// est renvoyée.															//
// Dans le cas contraire, la valeur NULL est renvoyée.						//
//////////////////////////////////////////////////////////////////////////////
struct TYPI	* TLectG :: GetFieldDef(char *nomchp, short *pos)
{
	int	i;
	for (i = 0; i < Nchp; i++){
		if (!stricmp(FmtI[i].Name, nomchp)){
			// Le champ est trouvé dans les champs de 'this'
			*pos	=	i;
			return(&FmtI[i]);
		}
	}
	return NULL;
}
//////////////////////////////////////////////////////////////////////////////
// Copie des données contenues dnas la ligne de données courrante, qu'elle	//
// soit d'origine DB ou Fichier vers un nouvel espace alloué sur le tas.	//
// En effet TLectG::Data est un void** contenant l'adresse de donées		//
// allouées dynamiquement sur le tas et en provenance des buffers de		//
// lecture. Aussi, à chaque nouvelle lecture, les pointeurs changent.		//
// Donc, si on veut créer une liste ou un tableau des lignes lues, il faut	//
// copier physiquement les infos contenues dans ce void**, d'autant plus	//
// que des données ne peuvent appartenir à la liste en création (elles		//
// appartienent à l'objet de lecture qui se charge d'ailleurs de libérer	//
// les zones occupées en temps nécessaire.									//
//																			//
// Cette version de la fonction conserve cependant le format void** avec	//
// lequel il est nécessaire d'accéder au tableau de définition des formats	//
// FmtI, afin de pouvoir lire les données de façon satisfaisante.			//
//																			//
// Une autre version, sera consacrée à la copie de la ligne, MAIS en		//
// transformant celle-ci en un container d'éléments de classe TContenu		//
// dérivés. Ceci fera que l'on aura des lignes tout à fait lisibles en		//
// dehors de tout tableau de définition des formats, et que l'on pourra		//
// utiliser les diverses fonctions de comparaison virtuelles sur les champs	//
// individuels de chaque ligne.												//
//////////////////////////////////////////////////////////////////////////////
void** TLectG :: CopyDAT()
{
	int		i, j;
	void	**rdat	=	(void **)calloc(Nchp, sizeof(void *));

	for (i = 0; i < Nchp; i++){
		switch (FmtI[i].Type){
			case ORA_STR:
				rdat[i]	=	(char *)calloc( strlen((char *)Data[i]) + 1, sizeof(char));
				strcpy((char *)rdat[i], (char *)Data[i]);
			break;
			case ORA_INT:
				rdat[i]	=	(long *)calloc(1, sizeof(long));
				*((long *)rdat[i])	=	*((long *)Data[i]);
			break;
			case ORA_FLO:
				rdat[i]	=	(double *)calloc(1, sizeof(double));
				*((double *)rdat[i])	=	*((double *)Data[i]);
			break;
			default:
				pGen->SetErr("File:%s line:%d Type inconnu\n", __FILE__, __LINE__);
				for (j = 0; j < j; j++){
					if (rdat[j]){
						free(rdat[j]);
						rdat[j]	=	NULL;
					}
				}
				free(rdat);
				rdat	=	NULL;
				return rdat;
			break;
		}
	}
	return rdat;
}
//////////////////////////////////////////////////////////////////////////////
// Autre version de méthode de copie d'une ligne lue dnas un objet de classe//
// TLectG.																	//
// Celle-ci renvoie la ligne sous forme de TArrO, rempli avec des TReel,	//
// des TLong ainsi que des TString.											//
//////////////////////////////////////////////////////////////////////////////
TLineObj* TLectG :: CopyOBJ()
{
	int			i;
	TLineObj	*linAr	=	new TLineObj(Nchp);
	TContenu	*coli;
	TString		colS;
	TLong		colL;
	TReel		colR;

	for (i = 0; i < Nchp; i++){
		switch (FmtI[i].Type){
			case ORA_STR:
				colS	=	TString((char *)Data[i]);
				coli	=	&colS;
			break;
			case ORA_INT:
				colL	=	TLong(*((long *)Data[i]));
				coli	=	&colL;
			break;
			case ORA_FLO:
				colR	=	TReel(*((double *)Data[i]));
				coli	=	&colR;
			break;
			default:
				pGen->SetErr("File:%s line:%d Type inconnu\n", __FILE__, __LINE__);
				delete linAr;
				return NULL;
			break;
		}
		(*linAr)[i] = *coli;
	}
	return linAr;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TMemTable :: TMemTable(short mode, CString nomtable){
	LstAVL		=	new TList();
	LstLig		=	new TList();
	name		=	nomtable;
	reflec		=	NULL;
	TbFieldsPos	=	NULL;
	Mode		=	mode;
	Idx			=	NULL;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TMemTable :: ~TMemTable(){
	if (LstAVL) delete LstAVL;
	if (LstLig) delete LstLig;
	if (Idx) delete Idx;
	free(TbFieldsPos);
}
//////////////////////////////////////////////////////////////////////////////
// Méthode de chargement d'une table mémoire que ce soit à partir d'un		//
// fichier ou à partir d'un SELECT.											//
// L'objet de lecture 'this' est déjà créé et initialisé. Il ne reste plus	//
// qu'à extraire les données et à les mettre dans la liste destinée à cet	//
// effet et contenue dans l'objet 'TMemTable'.								//
//																			//
// Paramètres:																//
// - Mode: le mode de chargement peut être une des 2 constantes suivantes:	//
//         * MEMVOID  : les lignes de la table mémoire sont chargée au		//
//           format "natif" à savoir que chaque ligne est composée de		//
//           void**.														//
//         * MEMOBJE  : les lignes sont sous forme de TArrO contenant des	//
//           colonnes étant des TReel, TLong ou TString.					//
// - chp1: suivent un nombre variable de chaînes de caractères 'chpi' qui	//
//         sont les noms des champs (colonnes) sur lesquelles on va crééer	//
//         un index sous forme d'arbre AVL, qui permettron d'accélerer les	//
//         recherches avec des critères dans la table mémoire.				//
//         A terme, en effet, on pourra effectuer des requêtes dans les		//
//         tables mémoire, et même on pourra envisager de faire dériver		//
//         TMemTable de TLectG, pour permettre de gérer l'accès à celles-ci	//
//         comme s'il s'agissait de tables ORACLE, et donc d'effectuer des	//
//         lectures séquentielles, des synchros et surtout des ruptures.	//
//  La liste des paramètres variables doit se terminer par NULL pour être	//
//  sûr de s'arrêter ua dernier paramètre.									//
//																			//
//																			//
// Il n'y a aucun paramêtre, car la connexion est déjà crée, l'objet de		//
// lecture fichier ou SGBD l'est déjà (donc la requête existe et le curseur	//
// est déjà ouvert).														//
// Il ne reste plus qu'à lire les lignes de données.						//
//																			//
// Voir Aussi la version TConnexion::LoadTable qui elle doit passer le		//
// texte de la requête et créer l'objet de lecture avant de lire les lignes//
//////////////////////////////////////////////////////////////////////////////
#define MAX_CHPS		30
TMemTable* TLectG :: LoadTable(short mode, char *chp1, ...)
{
	va_list Marker;

	// A partir de l'objet de lecture qu'il soit DB ou Fichier et de sa connexion,
	// effctuer le chargement:
	// Remarque: si 'this' fonctionne à base de fichier, il n'est pas nécessaire
	// de passer le parmaètre 'req'
	short		Retour;
	TMemTable	*mt	=	new TMemTable(mode, "Nom Table Mémoire");
	TContenu	*line;
	TLineVoid	*linV;
	TLineObj	*linO;

	va_start (Marker, chp1);
	// Lecture des nsrc sources et fonctions associées:
	short		i		=	0;
	UTI_TYPI	*typi;
	char		*chpi = chp1;
	TGBTree		*avli;
	mt->TbFieldsPos	=	(short *)calloc(MAX_CHPS, sizeof(short));
	while (1){
		if (chpi){
			// Recherche du champs dans FmtI, de nom='chpi'
			typi	=	GetFieldDef(chpi, &mt->TbFieldsPos[i++]);

			if (!typi){
				// Générer une Erreur
				pGen->SetErr("File:%s line:%d champ:%s\n", __FILE__, __LINE__, chpi);
			}else{
				// Initialiser un Arbre AVL vide avec le bon type de clé
				// correspondant au type du champ.
				// Puis ajouter cet arbre à la liste des index mémoire
				// Associés à la table mémoire.
				// Le type a bien été identifié. créer l'arbre:
				avli	=	new TGBTree();
				mt->LstAVL->Append(avli,NULL);
			}
		}else{
			// Fin => Break;
			break;
		}
		// Il faut tenter de lire une chaîne de caractères (char *)
		// représentant le nom du champ à indéxer.
		chpi	=	va_arg(Marker, char*);
	}
	va_end(Marker);
	// Début du code de lecture/acquisition des lignes de la table mémoire
	long		nb		=	mt->LstAVL->Cardinal();
	TLong		*l;
	TReel		*r;
	TString		*s;
	short		ichp;
	TContenu	*cli;
	TKeyObj		*TkO;

	mt->reflec	=	this;
	pGen->Trace(3, "Chargement table mémoire:%s...\n", mt->name);
	/* On crée une structure de lecture FETCH:			*/
	while ((Retour = FetchOrRead( )) == OK){
		if (mode == MEMVOID){
			// Mode void**
			line	=	linV	=	new TLineVoid(Nchp, CopyDAT());
		}else{
			// Mode TArrO (donc TLineObj), avec des colonnes objets
			line	=	linO	=	CopyOBJ();
		}
		// Ajout de la ligne à la liste générale des lignes de la
		// table mémoire:
		mt->LstLig->Append(line, NULL);
		// Ajouter la ligne dans chaque arbre AVL avec la valeur de
		// son champ de clé correspondant:
		for (i = 0; i < nb; i++){
			// Arbre AVL n° i sur le champ ?
			avli		=	(TGBTree *)mt->LstAVL->GotObj(i);
			// Récupérer la définition du champ de l'arbre n° i
			ichp	=	mt->TbFieldsPos[i];
			typi	=	&FmtI[ichp];
			switch (typi->Type){
				case ORA_STR:
					// AVL indéxé sur un objet de classe TString
					cli	=	s	=	new TString((char *)Data[ichp]);
				break;
				case ORA_INT:
					// AVL indéxé sur un objet de classe TLong
					cli	=	l	=	new TLong(*((long *)Data[ichp]));
				break;
				case ORA_FLO:
					// AVL indéxé sur un objet de classe TReel
					cli	=	r	=	new TReel(*((double *)Data[ichp]));
				break;
				default:
					pGen->SetErr("File:%s line:%d Type inconnu\n", __FILE__, __LINE__);
					return NULL;
				break;
			}
			// Création de l'objet de classe TKeyObj dont la valeur de clé
			// vient d'être créee.
			TList	*Atts	=	new TList();
			Atts->Append(line, NULL);
			TkO				=	new TKeyObj(cli, Atts);
			avli->InsKey(TkO);
		}
	}
	pGen->Trace(3,"Chargement table mémoire:%s...ok...\n", mt->name);
	// Retourner l'adresse de la table mémoire créée et renseignée
	return mt;
}

//////////////////////////////////////////////////////////////////////////////
// Renvoie l'addresse d'un ligne dans le cadre des tris externes.			//
// La méthode est virtuelle car dans le cas d'une ligne SGBD, l'adresse de	//
// la ligne est un ROWID stockée sous forme de chaîne.						//
// Alors que dans le cas d'un fichier l'adresse est un offset sous forme de	//
// long.																	//
//////////////////////////////////////////////////////////////////////////////
TContenu* TLectB :: GetLineAddr()
{
	return new TString(RowId);
}
//////////////////////////////////////////////////////////////////////////////
// Renvoie l'addresse d'un ligne dans le cadre des tris externes.			//
// La méthode est virtuelle car dans le cas d'une ligne SGBD, l'adresse de	//
// la ligne est un ROWID stockée sous forme de chaîne.						//
// Alors que dans le cas d'un fichier l'adresse est un offset sous forme de	//
// long.																	//
//////////////////////////////////////////////////////////////////////////////
TContenu* TLectF :: GetLineAddr()
{
	return new TLong(SeekPos);
}
//////////////////////////////////////////////////////////////////////////////
//																			//
// Cette fonction copie la liste des champs dont la position est contenue	//
// dans le tableau paramètre en entrée:'tbKeyPos', dans un container de		//
// classe TArrO, sous forme d'objets de classe TContenu dérivé.				//
// Ensuite, un objet de classe TKeyObj est créé avec comme valeur de clé	//
// d'indexation, ce TArrO (qui est une clé composite), et comme valeur		//
// attribut, l'adresse de la ligne récupérée lors de la lecture (soit		//
// l'adresse de la ligne fichier: offset de fichier soit le RowID ORACLE de	//
// la ligne de la table).													//
// Cette foction sert dans le cadre des "tris externes", où il s'agit de	//
// classer les lignes du fichier à trier (ou les lignes de la table) selon	//
// une liste de champs (avec pour chacun une option croissante ASC ou		//
// décroissante DESC), qui forment une clé composite.						//
// Une fois les monotonies créées sur support(s) disque, on les				//
// interclassera tout en écrivant dans un fichier de sortie (resp un tables)//
// les lignes correspondant aux adresses contenues dans l'objet de classe	//
// TKeyObj.																	//
//																			//
//////////////////////////////////////////////////////////////////////////////
TKeyObj* TLectG :: CopyKeys(short *tbKeyPos, short nkeys, short *tbs)
{
	int				i;
	TCompositeKey	*tck;
	TKeyObj			*tko;
	TContenu	*coli;
	TString		colS;
	TLong		colL;
	TReel		colR;
	TArrO		*linAr	=	new TArrO(nkeys);

	for (i = 0; i < nkeys; i++){
		switch (FmtI[tbKeyPos[i]].Type){
			case ORA_STR:
				colS	=	TString((char *)Data[tbKeyPos[i]]);
				coli	=	&colS;
			break;
			case ORA_INT:
				colL	=	TLong(*((long *)Data[tbKeyPos[i]]));
				coli	=	&colL;
			break;
			case ORA_FLO:
				colR	=	TReel(*((double *)Data[tbKeyPos[i]]));
				coli	=	&colR;
			break;
			default:
				pGen->SetErr("File:%s line:%d Type inconnu\n", __FILE__, __LINE__);
				delete linAr;
				return NULL;
			break;
		}
		(*linAr)[i] = *coli;
	}

	// ATTENTION !!!! ce serait mieux peut être de mettre TCompositeKey->tbsens
	// en STATIC de classe, car sinon, pour chaque occurence de la classe,
	// on recopie toujours le même tableau de sens de TRI !!!
	short	*tbsens	=	(short *)calloc(nkeys, sizeof(short));
	memcpy(tbsens, tbs, nkeys);
	tck	=	new TCompositeKey(linAr, tbsens);
	TList	*atts	=	new TList();
	atts->Append(GetLineAddr(), NULL);
	tko	=	new TKeyObj(tck, atts);
	return tko;
}

//////////////////////////////////////////////////////////////////////////////
// Lit une ligne au format 'Objet' en ne retenant comme champs que les		//
// les champs cités en paramètres variables, ainsi que la position du		//
// pointeur de fichier correspondant à la ligne ('SeekPos' pour les fichiers//
// et 'RowId' pour les Tables).												//
// Cette ligne "Objet" permettra les tris externes qu'ils soient de fichiers//
// ou de tables.															//
// Pour chaque ligne lue, on crée un objet de classe TKeyObj, donc la valeur//
// de l'attribut lsatt est l'adresse de la ligne.							//
// Quant à la valeur de la clé, c'est un objet de classe TCompositeKey,		//
// contenant les valeurs des champs passés en liste de paramètres variables	//
// A chaque lecture, on appelle la méthode CopyKeys(), qui récupère			//
// uniquement les champs voulus dans la ligne lue, ainsi que l'adresse de	//
// la ligne et renvoie le tout dans un objet de classe TKeyObj prêt à être	//
// stocké à la fois dans un TGBTree, et dans une TList.						//
//																			//
// Pour le tri externe, on aura l'algorithme suivant:						//
// - tous d'abor, on lira 'n' objet de classe TkeyObj, comprenant l'adresse	//
//   de la ligne correspondante, ainsi que le TCompositeKey.				//
//   Ces n objet seront stockés à la fois dans une TList, ainsi que dans un	//
//   tas AVL.																//
// - Ensuite, on fera une boucle qui à chaque tours extraira l'élément le +//
//   petit de l'AVL pour le stocker sur un des 'SUPPORTS': on sort alors	//
//   cet élément à la fois de l'AVL et de la liste.							//
//   Puis on lira l'élément suivant: Si il est plus petit que le minimum	//
//   de la monotonie, c'est un élément marqué. Cela signifie qu'on l'insère	//
//   dans la TList, mais pas dans l'AVL. Sinon, on l'insère à la fois dans	//
//   TList et dans l'AVL.													//
//   Ensuite, on sort à nouveau le + petit élément de l'AVL pour le mettre	//
//   dans la monotonie courrante sur le SUPPORT.							//
// - Si à un momment quelconque, l'AVL est vide, c'est que l'on va passer à	//
//   la monotonie suivante. Dans ce cas on appel à nouveau la fonction		//
//   ci dessous, pour lire à nouveau 'n' éléments pour commencer la nouvelle//
//   monotonie. et ainsi de suite.											//
// - La dernière étape sera de relire toutes les monotonie sur les			//
//   différents SUPPORTS pour les interclasser, et finir le TRI (et donc	//
//   écrire dans le fichier ou la table destination en se servant des		//
//   adresses des lignes contenues dans le(s) fichiers temporaires.			//
//////////////////////////////////////////////////////////////////////////////
#define MAXFIELD	20
short TLectG :: ReadSortO(TKeyObj *MinMonoto, TMemTable **mtb, long nmax, char *chp1, short s1, ...)
{
	va_list Marker;
	short		Retour;
	TMemTable	*mt;
	TKeyObj		*keyline;
	short	TbSens[MAXFIELD];
	short		i = 0;
	UTI_TYPI	*typi;
	char		*chpi = chp1;


	va_start (Marker, chp1);
	// Si la table mémoire n'a pas déjà été initialisée, on la crée
	// sinon on utilisera la table mémoire existante que l'on ne vide
	// pas de ses éléments déjà présents. On a pas besoin non plus de
	// reéxaminer la liste des paramètres variables, noms et sens de
	// tri, puisque ces variables sont déjà renseignées:
	if (!*mtb){
		*mtb	=	mt	=	new TMemTable(MEMOBJE, "Nom Table Mémoire");

		// Lecture des nsrc sources et fonctions associées:
		mt->TbFieldsPos	=	(short *)calloc(MAX_CHPS, sizeof(short));
		while (1){
			if (chpi){
				// Recherche du champs dans FmtI, de nom='chpi'
				typi	=	GetFieldDef(chpi, &mt->TbFieldsPos[i]);

				if (!typi){
					// Générer une Erreur
					pGen->SetErr("File:%s line:%d champ:%s\n", __FILE__, __LINE__, chpi);
				}
				TbSens[i++]	=	va_arg(Marker, short);
			}else{
				// Fin => Break;
				break;
			}
			// Il faut tenter de lire une chaîne de caractères (char *)
			// représentant le nom du champ à indéxer.
			chpi	=	va_arg(Marker, char*);
		}
		mt->reflec	=	this;
		mt->Idx		=	new TGBTree();
	}else{
		mt	=	*mtb;
		TContenu	*ct = &((*mt->LstLig)[0]);
		TKeyObj		*tko= (TKeyObj *)ct;
		i	=	(short)tko->ValKey->Cardinal();	// normalement: nombre champs
		// Remarque: on peut aussi récupérer le nombre de colonnes de la
		// TCompositeKey si l'on suavegardait comme membre de la classe
		// l'information nombre de clés de la clé.
	}
	va_end(Marker);
	short	nkeys	=	i;
	pGen->Trace(3, "Chargement ligne Objet:%s...\n", mt->name);

	long	nlines	=	0;
	/* On crée une structure de lecture FETCH:			*/
	while (((Retour = FetchOrRead( )) == OK) && (nlines < nmax)){
		nlines++;
		keyline	=	CopyKeys(mt->TbFieldsPos, nkeys, TbSens);
		// Ajout de la ligne des clés composites à la liste générale des
		// lignes de la table mémoire:
		mt->LstLig->Append(keyline, NULL);
		// Par contre, la ligne et sa clé composite ne sont écrites dans
		// le TAS AVL, uniquement si 'keyline' > 'MinMonoto'
		if ((!MinMonoto) || (keyline > MinMonoto)){
			// On ajoute 'keyline' à l'AVL
			mt->Idx->InsKey(keyline);
		}else{
			// On ajoute PAS 'keyline' à l'AVL: ainsi cet élément sera
			// marqué
		}
	}
	return Retour;
}
//////////////////////////////////////////////////////////////////////////////
// Recherche d'une ou plusieurs lignes dans une TABLE MEMOIRE:				//
// Les caractéristiques peuvent être passées sous plusieurs formes, ce qui	//
// explique qu'il y ait 2 prototypes différents:							//
// Le présent prototype prend les parmaètres suivants;						//
// - 'nchp'   : nombre de champs servant à la recherche, suivi de 'nchp'	//
//   couples ('chpi', 'vali')												//
// - 'chp1'   : nom du 1er champ dont la valeur doit correspondre à 'val1'	//
//   qui est le 1er paramètre variable suivant 'chp1'.						//
// - Ensuite on a une liste de couples (nom de champ, valeur de champ).		//
//																			//
// Une ligne de la table mémoire est retenue (puis retournée dans la liste	//
// en retour de fonction), si et seulement si elle vérifie à la fois toutes	//
// les conditions, à savoir:												//
// chp1=val1 AND chp2=val2 AND ... chpnchp=valnchp.							//
// Si le paramètre OR est vrai, la condition est la même en remplaçant les	//
// AND par des OR.															//
//																			//
// Remarque: comme cette fonction est limité en terme de conditions			//
// possibles un second prototype sera proposé, où l'on pourra donner en		//
// toutes lettres l'expression littérale de la condition avec des			//
// parenthèses par exemple:													//
// " (chp1 = 2) OR ((chp3=chp1) AND (chp4>=chp6)) AND (chp4>=4) ...)"		//
// On procédera dans ce dernier cas à une véritable analyse syntaxique en	//
// s'inspirant de la fonction SyntaxeAnalyze qui existe déjà dans la		//
// librairie.																//
//////////////////////////////////////////////////////////////////////////////
TList* TMemTable :: FindLine(short OR, int nchp, char *chp1, ...)
{
	va_list Marker;
	UTI_TYPI	*typi;
	char		*chpi	=	chp1;
	long		*li;
	double		*di;
	char		*ci;
	short		*tbpos;
	void		**adpos;

	tbpos	=	(short *)calloc(MAX_CHPS, sizeof(short));
	adpos	=	(void **)calloc(MAX_CHPS, sizeof(void *));

	va_start (Marker, chp1);
	// Lecture des nsrc sources et fonctions associées:
	short		i		=	0;
	while (1){
		// Il faut tenter de lire une donnée dont le type dépend
		// du type trouvé pour ce nom de champ.
		typi	=	reflec->GetFieldDef(chpi, &tbpos[i]);
		if (!typi){
			reflec->pGen->SetErr("File:%s line:%d Champ:%s inconnu\n", __FILE__, __LINE__, chpi);
			free(tbpos);
			free(adpos);
			return NULL;
		}
		switch (typi->Type){
			case ORA_STR:
				adpos[i++]	=	ci	=	va_arg(Marker, char*);
			break;
			case ORA_INT:
				adpos[i++]	=	li	=	(long*)va_arg(Marker, void*);
			break;
			case ORA_FLO:
				adpos[i++]	=	di	=	(double*)va_arg(Marker, void*);
			break;
			default:
				reflec->pGen->SetErr("File:%s line:%d Type inconnu pour le champ:%s\n", __FILE__, __LINE__, chpi);
				free(tbpos);
				free(adpos);
				return NULL;
			break;
		}
		chpi	=	va_arg(Marker, char*);
		// Dernier champ donc fin
		if ((i>=nchp) || (!chpi)) break;
	}
	va_end(Marker);
	// retourner la liste de lignes verifiant les conditions. à ce stade
	// la variable 'i' possède le nombre de champs paramètres participant
	// à l'évaluation de la condition.
	// D'abord, initialiser une liste de lines vide
	TList		*lsverified	=	new TList();
	long		l,		// Compteur de ligne courrante
				nb;		// Nombre Total de lignes dans la table mémoire
	// Récupérer le nombre de lignes de la table mémoire:
	nb	=	LstLig->Cardinal();
	TContenu	*line = NULL;			// Ligne générique
	TLineVoid	*linV = NULL;			// Ligne de type 'void**'
	TLineObj	*linO = NULL;			// Ligne typée d'objets
	char		**Dat;
	short		p;
	for (l = 0; l < nb; l++){
		line	=	LstLig->GotObj(l);
		if (Mode == MEMVOID){
			// Le mode de création et de consultation des lignes de la
			// table mémoire est en 'void**'
			Dat		=	(char **)((TLineVoid *)line)->data;
		}else{
			// Le mode de création et de consultation des lignes de la
			// table mémoire crée des lignes sous forme de 'TArrO' d'objets
			// 'typés' de classe TContenu dérivé.
			Dat		=	NULL;
			linO	=	(TLineObj *)line;
		}
		// Verifier pour charque champ que la valeur de la ligne correspond
		// à la valeur constante (du paramètre)
		short	found	=	0;
		for (p = 0; p < i; p++){
			// Type
			typi	=	&reflec->FmtI[tbpos[p]];
			switch (typi->Type){
				case ORA_STR:
					ci	=	(char *)(adpos[p]);
					char	*cj;
					if (Dat) cj	=	(char *)(Dat[tbpos[p]]);

					if  ( (Dat  && stricmp(cj, ci))  ||
						  (linO && ((*linO)[p] != ci))   ){
						// Chaînes différentes:
						// - Si on est en mode 'AND', la ligne n'est pas
						//   retenue et on essayera la ligne suivante
						// - Si on est en mode 'OR', on continue jusqu'au
						//   dernier test (dernière valeur à évaluer)
						if (!OR){
							p	=	i;
							break;
						}
					}else{
						if (OR){
							found	=	p	=	i;
							break;
						}else{
							found++;
						}
					}
				break;
				case ORA_INT:
					li	=	(long *)(adpos[p]);
					long	*lj;
					if (Dat) lj	=	(long *)(Dat[tbpos[p]]);

					if ( (Dat  && (*lj != *li))  ||
						 (linO && ((*linO)[p] != *li))  ) {
						// Entiers longs différents:
						// - Si on est en mode 'AND', la ligne n'est pas
						//   retenue et on essayera la ligne suivante
						// - Si on est en mode 'OR', on continue jusqu'au
						//   dernier test (dernière valeur à évaluer)
						if (!OR){
							p	=	i;
							break;
						}
					}else{
						if (OR){
							found	=	p	=	i;
							break;
						}else{
							found++;
						}
					}
				break;
				case ORA_FLO:
					di	=	(double *)(adpos[p]);
					double	*dj;
					if (Dat) dj	=	(double *)(Dat[tbpos[p]]);

					if ( (Dat  && (*dj != *di))  ||
						 (linO && ((*linO)[p] != *di))  ) {
						// Float doubles différents:
						// - Si on est en mode 'AND', la ligne n'est pas
						//   retenue et on essayera la ligne suivante
						// - Si on est en mode 'OR', on continue jusqu'au
						//   dernier test (dernière valeur à évaluer)
						if (!OR){
							p	=	i;
							break;
						}
					}else{
						if (OR){
							found	=	p	=	i;
							break;
						}else{
							found++;
						}
					}
				break;
				default:
					// Normalement on ne passe jamias par ici, puisque
					// on a déjà testé cette erreur lors de l'analyse des
					// paramètres variables en entrée de la fonction.
					reflec->pGen->SetErr("File:%s line:%d Type inconnu\n", __FILE__, __LINE__);
					free(tbpos);
					free(adpos);
					return NULL;
				break;
			}
		}
		if (found < i){
			// Toutes les conditions ne sont pas verifiées=>ligne suivante
			continue;
		}else{
			// Ajouter la ligne à l'ensemble des lignes vérifiant les
			// conditions
			lsverified->Append(line, NULL);
		}
	}
	// Libérer la mémoire temporaire:
	free(tbpos);
	free(adpos);
	// Retourner la liste des lignes vérifiant les conditions demandées
	// La liste de retour peut contenir de 0 à 'nb' lignes.
	return lsverified;
};

//////////////////////////////////////////////////////////////////////////////
// Destructeur de la classe d'objets de lecture sour forme de fichiers.		//
//////////////////////////////////////////////////////////////////////////////
TLectF :: ~TLectF()
{ 
	// Dans le cas des fichiers, on se doit de libérer le tableau des
	// "pseudos-structures", car en effet, contrairement au requêtes où
	// chaque ligne de buffer pointe sur les adresses des tampons OCI,
	// ici on a bien alloué des pointeurs. Par contre en ce qui concerne
	// le tableau principal Data, il est libérer dans le destructeur de
	// TLectG.
	short	j;
	if (Data){
		for (j = 0; j < Nchp; j++){
			if (Data[j]){
				free(Data[j]);
				Data[j]	=	NULL;
			}
		}
		free(Data);
		Data = NULL;
	}
	// remarque: La libération des SDat est faite dans TLectG::~TLectG
	// Fermer le fichier, si celui-ci n'est pas géré sous forme de tableau
	// général des fichiers comme c'était le cas pour SF
	// ou sinon fermer le fichier ICI
	// Remarque: La destruction du "TFichier" (inclus dans la classe TLectF),
	// provoque aussi la fermeture de ce dernier.
	if (tampon) free(tampon);
	if (buffer) free(buffer);
}
//////////////////////////////////////////////////////////////////////////
// Fonction "virtuelle" de lecture de fichiers.							//
//////////////////////////////////////////////////////////////////////////
int TLectF :: FetchOrRead()
{
	int retcode;
	retcode = ReadLine();
	// Retourner OK, FIN ou KO selon le résultat de la lecture
	return retcode;
}
//////////////////////////////////////////////////////////////////////////
// Constructeur de la classe d'objets de lecture sous forme SGBD.		//
//////////////////////////////////////////////////////////////////////////
TLectB :: TLectB(){
	// ^^ memset(requ, 0, sizeof(requ));
	cnx			=	0;
}
//////////////////////////////////////////////////////////////////////////////
//																			//
// Effectue le lien entre la requête et les Binds Variables IN (qui doivent	//
// être déduites ou bien renseignées).										//
// Si BndLst possède déjà des éléments, c'est que l'on a créé une liste de	//
// Binds et que l'on souhaite simplement verifier que la liste correspond à	//
// des place-holders présents dans la requête, et faire le lien.			//
// Le renseignement des valeurs dans les binds devra alors être fait par	//
// programme ou par saisie.													//
// Au contraire, si la liste bndlst est vide, on va tenter de retrouver des	//
// sources de lectures contenant des champs correspondant aux noms des		//
// place-holders dans la requête.On établit ainsi le lien avec les données	//
// de la source. Dans ce cas, il s'agit d'une gestion automatique du		//
// transfert des données de la source vers la destination.					//
//																			//
// On laisse la possibilité que la liste bndlst ne soit pas vide mais		//
// contienne juste une partie des binds à établir. Dans ce cas, les éléments//
// présents dans la liste sont juste contrôlés pour s'assurer qu'il y a bien//
// un place-holder correspondant dans la requête et on les lie (BNDRA) au	//
// buffer de l'élément de la liste (à charge au programme de renseigner les	//
// valeurs avant l'exécution de la requête). Pour les autres éléments		//
// place-holders de la requête qui sont absents de la liste initiale, on	//
// recherchera au contraire, une source à laquelle lier les données en		//
// entrée de façon automatique. Dans ce cas, le buffer de la bind variable	//
// "déduite" pointera sur le buffer de "select list" du champ ad-hoc de la	//
// source de lecture.														//
//																			//
//////////////////////////////////////////////////////////////////////////////
int TCursor :: set_bind_variables(int nl, char	*rq)
{
	sword	i,		in_literal,	n;
	char	*cp,	*ph;
	char	*TbHold[MAX_PLACE_HOLDERS];
	int		retcode;
	
	if (!rq){
		display_error(__FILE__, __LINE__, "Error set_bind_variables query is NULL");
		return -1;
	}
	// On ne libère pas bndlst:
	// les éléments qui y sont déjà présents doivent correspondrent
	// à des éléments INPUT de la requête déjà préparés et renseignés par
	// programme:
	// Par contre, pour le reste des placeholders de la requête,
	// on tente de les associer automatiquement avec une source de données
	// externe (requête ou lecture de fichiers)

	// 1: Recherche de tous les "placeholders" de la requête
	// REM: ICI toutes BINDS IN seront typées
	for (i = 0, in_literal = FALSE, cp = rq; *cp; cp++){
		if (*cp == '\'') in_literal = ~in_literal;
		if (*cp == ':' && !in_literal){
			// On a bien à faire à un place-holder de bind-variable:
			for (ph = ++cp, n = 0; *cp && (isalnum(*cp) || ((*cp == '_')||(*cp == '#'))) && n < MAX_SQL_IDENTIFIER; cp++, n++);
			*cp = '\0';
			// ICI, le pointeur ph, pointe sur le nom de place-holder
			// juste après le ':'
			TbHold[i++]	=	ph;
		} // fin if (*cp == ...)
	} // fin for ()

	// Re-parcour de la liste des place-holders après dimensionnement
	// du tableau FmtO:
	reflec->NfmtO	=	i;
	if (reflec->NfmtO){
		reflec->FmtO	=	(UTI_TYPO *)calloc(reflec->NfmtO, sizeof(UTI_TYPO));
	}else{
		reflec->FmtO	=	NULL;
	}

	for (i = 0; i < reflec->NfmtO; i++){
		// Recherche de la BIND de nom TbHold[i] dans la liste des binds
		// fournies et pré-renseignées:
		TContenant *Ak;
		int	na, k, trouv=0;
		TBindVar* tbnd;
		na = bndlst->Cardinal();
		for (k=0; k < na; k++){
			Ak	=	bndlst->GotAt(k);
			tbnd	=	(TBindVar *)Ak->GetFils();
			if (!stricmp(tbnd->nombind, TbHold[i])){
				// Trouvé et donc géré non automatique au programmeur de
				// renseigner cette bind non issue d'une source. De plus,
				// celle-ci est déjà "typée" et possède déjà son buffer,
				// qu'il soit ou non déjà rempli.
				trouv = 1;
				// Faire le BNDRA...
				tbnd->cursiz = nl;
				if( retcode = bndra(
					tbnd->nombind,
					tbnd->dbbuf,
					tbnd->dbsize,
					tbnd->dbtype,
					tbnd->indic, tbnd->alen, tbnd->arcode,
					//NULL,NULL,NULL,
					nl, &tbnd->cursiz )){
					display_error(__FILE__, __LINE__);
					return(EXIT_FAILURE);
					// £££
				}
				break;
			}
		}
		// La Bind Variable n'est pas une Bind pré-renseignée:
		// on va donjc tenter de l'associer à une source externe
		if (!trouv){
			// Recherche une source de lecture ayant la forme:
			// ':Lect#Colonne' où:
			// - 'Lect' est le nom d'une source de lecture (fichier ou SGBD) existante
			// - 'Colonne' est le nom d'un des champs de cette source
			short		LngLname, LngBname;
			char		LectName[50];
			char		*pl	=	strchr(TbHold[i], '#');
			if (pl){
				// Il existe un préfixe de Source de Lecture:
				LngLname	=	pl	-	TbHold[i];
				strncpy(LectName, TbHold[i], LngLname);
				// Nom de structure de Lecture:
				LectName[LngLname]	=	'\0';
				// Extraction du reste de la bind var:
				LngBname	=	strlen(TbHold[i])	-	LngLname - 1;
				pl++;	// On pointe après #
			}else{
				// Dans le cas où l'on a pas de #, on recherche la 1ère source
				// de lecture possédant un champs de ce nom:
				// MAIS attention !!, un nom de champ peut figurer dans plusieurs
				// sources d'où un risque d'ambiguïté et d'erreur non signalée !!
				// il vaut donc mieux toujours renseigner le nom de la structure
				// source.
				pl	=	TbHold[i];
				LngBname	=	strlen(TbHold[i]);
				strcpy(LectName, "");
			}
			// En sortie, pl pointe sur le début du véritable
			// nom de la bind variable c'est à dire après le '#'
			// On crée alors un nouvel objet de classe TBindVar
			// que l'on ajoute dans la liste:

			// Allouer place pour le nom du champs de Bind Variable:
			reflec->FmtO[i].Name	=	(char *)calloc(LngBname + 1, 1);
			strncpy(reflec->FmtO[i].Name, pl, LngBname);
			// Appel à la fonction d'identification de la source et si elle
			// existe, renseigner les liens entre la BindVar qui servira dans
			// l'écriture des données et la source correspondante.
			// Ces infos permettront au momment de l'écriture, de transférer
			// les données du tampon source vers le tampon d'écriture
			// Si la source n'est pas identifiée, la fonction renvoie une erreur
			if (reflec->pGen->ConfigBindVar(&reflec->FmtO[i], LectName) == KO){
				return KO;
			}
			tbnd	=	new TBindVar(reflec->FmtO[i].Lng, reflec->FmtO[i].Type, TbHold[i]-1, nl, TRUE);
			bndlst->Append(new TAtom(tbnd));
			// Renseigner la taille du Buffer pour cette Bind:
			// Remarque: comme on le refait avant l'écriture (voir CopyDatToBind)
			// ce n'est peut être pas nécessaire:
			tbnd->cursiz = nl;
			// Faire le BNDRA...
			if (retcode = bndrv(
				tbnd->nombind,
				tbnd->dbbuf,
				tbnd->dbsize,
				tbnd->dbtype,
				tbnd->indic)){
					display_error(__FILE__, __LINE__, "Erreur bndrv");
					return(EXIT_FAILURE);
			}
			// Remarque BNDRA fonctionne MAIS après cela plante à l'écriture
			// Je ne sais pas pourquoi !!
			// Pour l'instant on met un BNDRV (à voir)

/*			if( retcode = bndra(
				tbnd->nombind,
				tbnd->dbbuf,
				tbnd->dbsize,
				tbnd->dbtype,
				tbnd->indic, tbnd->alen, tbnd->arcode,
				//NULL,NULL,NULL,
				nl, &tbnd->cursiz )){
				display_error(__FILE__, __LINE__, "Erreur bndra");
				return(EXIT_FAILURE);
			}*/
		}
	}
	return OK;	// Ok
}
//////////////////////////////////////////////////////////////////////////////
// Fonction permettant d'exécuter la requète stockée dans la structure de	//
// lecture/écriture. Cette fonction est plutôt dédiée aux UPDATE et INSERTS	//
// pour lesquels c'est l'ouverture du CURSEUR qui fait l'exécution réélle de//
// la requète. En effet, pour ce type de requètes, après le OPEN, les		//
// données sont insérées ou updatées, et il n'est nul besoin de faire des	//
// fetch après.																//
//////////////////////////////////////////////////////////////////////////////
short TLectB :: LectWriteLine()
{
	return(InsUpdArray(NBuf, NBuf, 1, 1));
}
//////////////////////////////////////////////////////////////////////////////
// Copie des données des "binds variables" de la ligne "source", dans le	//
// tampon d'écriture du curseur de la la structure d'écriture (this).		//
//																			//
// Le système de filtre permet de ne pas tenir compte de la dernière ligne	//
// lue. En effet, à la lecture du fichier (fonction ReadLine), si une		//
// condition qui peut être complexe a été définie pour ne pas tenir compte	//
// de certaines lignes, alors le pointeur de fonction WHEN, pointe sur une	//
// méthode (en général StdWhen), qui renvoie YES si la ligne courante doit	//
// être retenue, et NO dans le cas contraire.								//
//																			//
// Pour cela, à l'initialisation de la structure de lecture, on "pose" un	//
// certain nombre de filtres de "niveau fichier", gràce à la fonction		//
// 'FilterFile'. Cette dernière "compile" la condition complexe pour en		//
// faire un arbre syntaxique, dont l'évaluation sur la ligne de fichier est	//
// faite à chaque lecture de ligne.											//
// Le résultat de l'évaluation pour la dernière ligne lue est alors stocké	//
// dans le membre 'TreeCond->Verified', qui peut être alors testé pour		//
// savoir si l'on garde la ligne (donc si on l'écrit) ou bien si on la saute//
// (dans ce cas on ne l'écrit pas): c'est ce que fait la fonction StdWhen	//
// qui est la valeur par défaut du membre WHEN (lorsqu'elle est non NULLE).	//
// Le membre WHEN retourne YES si la donnée doit être loadée et NO sinon.	//
//																			//
// Rem: le fait de sauter une ligne n'empèche pas que le compteur de lignes	//
// lues dans le fichier est bien exact et qu'il tient compte des lignes		//
// "sautées".																//
//																			//
// Par ailleurs, la présente fonction peut très bien combiner plusieurs		//
// sources de données différentes. En effet, chaque Bind Variable à écrire	//
// est liée à une ou plusieurs zone de buffer de SELECT, ou de fichiers qui	//
// peuvent être dans des sources différentes. Il n'est nul besoin que toutes//
// les données à écrire soient toutes liées à la même source en entrée.		//
// Les données "Sources" sont copiées physiquement dans les tampons des		//
// binds variables en sortie. Ce n'est donc pas juste une pointeur qui est	//
// renseigné. Cela présente plusieurs avantages:							//
// - D'une part, on ne pourrait pas mettre de filtres en place si l'on		//
//   faisait juste pointer le buffer d'écriture sur la même adresse que le	//
//   buffer de lecture (à écrire) car dans ce cas les lignes filtrées		//
//   seraient référencées au même titre que les autres, à moins de gérer un	//
//   tableau d'indicateurs spécifiques pour définir quelle ligne du buffer	//
//   devrait être filtrée (et du coup on aurait un problème puisque			//
//   l'écriture se fait par paquets).										//
// - D'autre part, la copie physique permet d'effectuer des modification si	//
//   on en a besoin, sans toucher aux données sources qui peuvent alors		//
//   être utilisées ailleurs sans être dénaturées.							//
// - Enfin, la copie physique n'est que de la copie de mémoire vive, ce qui	//
//   est très peu coûteux en terme de temps d'exécution.					//
//////////////////////////////////////////////////////////////////////////////
short TLectB :: CopyDatToBind(short evnS)
{
	TCursor		*curto	=	(TCursor *)pGen->Commands->GotObj(cnx);
	TCursor		*curfrom;
	TLectG		*from;
	void		*dati;
	short	i;
	// Si on veut pouvoir mettre un filtre comme pour les LOADER,
	// càd une clause WHEN qui détermine le chargement ou non de la
	// ligne correspondante, il suffit d'appeler un pointeur de
	// fonction qui testera la clause WHEN. si on doit garder la
	// ligne, on renverra VRAI et  FAUX sinon.
	if ( (WHEN) && ((*WHEN)(this, evnS) == NO)) return NO;
	// Ajouter la ligne Curline de from dans to sans écrire:
	// On ajoute tous les champs
	for (i = 0; i < NfmtO; i++){
		// Récupérer l'adresse de la structure "source", corespondant
		// au champ n°i.
		// Puis gràce au champ 'posO', on connait le n° dans la structure
		// source du champ qui va servir à alimenter le champ n°i en sortie
		from	=	(TLectG *)((TLectF *)pGen->TbLect->GotObj(FmtO[i].poslect));
		// Adresse de la donnée BindVar source:
		if (evnS >= 0){
			// La donnée à copier est SDat et non la ligne courante
			// c'est la même bind, mais pas la même addresse.
			// Il s'agit notamment du cas ou l'on gère les ruptures
			dati	=	from->SDat[evnS][FmtO[i].posO];
		}else{
			// Cas sans ruptures et donc sans "décalage de lecture".
			// On copiera bien depuis la ligne courrante:
			dati	=	from->Data[FmtO[i].posO];
		}
		// Récupérer l'adresse de la Bind destination
		TBindVar* tbndto = (TBindVar *)bndlst->GotObj(i);
		if (dati){
			// Copier le contenu de from[posO] dans to				*/
			memcpy(tbndto->dbbuf +	CurBuf * FmtO[i].Lng, dati, FmtO[i].Lng);
		}else{
			// La source est Nulle. Cela signifie en générale qu'elle est
			// issue d'un SELECT où la valeur vaut NUL dans ORACLE.
			// Dans ce cas, on annulle juste les octets correspondants et
			// normalement dans ce cas d'idicateur de NULL est positionné
			// dans la structure source (pour cette ligne).
			// En ce qui concerne la donnée insérée dans ORACLE, elle sera
			// à NULL.
			memset(	tbndto->dbbuf +	CurBuf * FmtO[i].Lng, 0, FmtO[i].Lng);
		}
		tbndto->alen[CurBuf]	=	FmtO[i].Lng;
		tbndto->cursiz			=	CurBuf+1;
		// Renseignement des indicateurs de NULLITE des buffers à écrire:
		if (from->TypeLecture == FETCH){
			curfrom	=	(TCursor *)pGen->Commands->GotObj(((TLectB *)from)->cnx);
			curfrom	=	(TCursor *)from;
			// Les 2 lignes suivantes ont remplacées par la récupération d'un TTypCol*
			// dans la liste deflst au lieu d'un TBindVar dans la liste bndlst car
			// à l'heure actuelle bndlst ne sert qu'à stocker les binds var pour les
			// requêtes d'écriture et non de lecture.
			// De plus il faudra à terme changer tous les bndlst et les remplacer par
			// des bnolst, puisque on a prévu:
			// - bndlst pour les binds var de type SELECT .. into :tableau2, :tableau2
			// - sellst pour les données récupérées de la partie SELECT ...
			// - bnolst pour les INSERT INTO ..values (:tableau1, :tableau2...)
			//
			// OR ICI, on n'est pas sûrs d'avoir une bndlst pour récupérer les
			// indicateurs de lecture car on a pas forcément de clause INTO
			// par contre on est sûrs d'avoir un deflst, car on a forcément
			// une partie SELECT ...

			// TBindVar* tbndfrom;
			// tbndfrom = (TBindVar *)curfrom->bndlst->GotObj(i);
			TTypCol *tbndfrom;
			tbndfrom = (TTypCol *)curfrom->deflst->GotObj(FmtO[i].posO);

			// Idem avec les indicateurs:
			if (evnS < 0){
				tbndto->indic[CurBuf]	=	tbndfrom->indic[((TLectB *)from)->CurBuf];
			}else{
				// Si on c'est SDat, l'indicateur de nullité ne peut*/
				// être déduit que du pointeur.						*/
				tbndto->indic[CurBuf]	=	(dati)? 0:-1;
			}
		}else{
			/* Pas de NULL pour les lectures de fichier:			*/
			tbndto->indic[CurBuf]	=	0;
		}
	}
	return YES;
}
//////////////////////////////////////////////////////////////////////////////
short TLectF :: UtiWrite(short evnS, short status)
{
	// Ecrire dans un fichier (à voir plus tard)
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// Méthode d'écriture dans la base:											//
// Celle-ci effectue les tâches suivantes:									//
// - Si le Buffer est plein, on le vide en appelant la fonction d'écriture	//
//   effective qui écrit physiquement dans la base de données.				//
//																			//
// - Si le Buffer n'est pas plein, on effectue une écriture "mémoire" des	//
//   données dans le buffer destiné à cet effet, et on incrémente le nombre	//
//   de lignes disponibles et présetnes pour l'écriture.					//
//																			//
// - Si le buffer n'est pas plein, mais que le status est positionné sur	//
//   FIN (fin des données sources), alors, on vide le buffer en l'écrivant	//
//   physiquement dans la base.												//
//////////////////////////////////////////////////////////////////////////////
short TLectB :: UtiWrite(short evnS, short status)
{
	// Transférer les données de l1 dans le buffer de l2 si le buffer n'est
	// pas plein, et, sinon, le vider en écrivant les données:
	if (CurBuf < MaxBuf){
		if (status == FIN){
			// Le buffer n'est pas plein, mais le status des données source
			// est positionné à FIN (on a donc plus de données à venir).
			// Dans ce cas on vide le Buffer quand même en l'écrivant.
			if (evnS >= 0){
				// Si il s'agit de l'écriture de ruptures, on a 1 coup de
				// retard, on écrit dernière ligne avant de vider le buffer
				if (CopyDatToBind(evnS) == YES){
					NBuf++;
					CurBuf++;
				}
			}
			// Pas de nouvelle ligne à ajouter au buffer=> le vider en ecrivant
			if (LectWriteLine() == KO) return KO;
			// Remise à zéro des compteurs:
			NBuf	=	0;
			CurBuf	=	0;
			return FIN;
		}else{
			// Ajouter la ligne CurLine de from dans to sans écrire:
			// On ajoute tous les champs
			if (CopyDatToBind(evnS) == YES){
				NBuf++;
				CurBuf++;
			}
		}
	}else{
		// Le buffer est plein: le vider en écrivant physiquement
		if (LectWriteLine() == KO) return KO;
		// Remise à zéro des compteurs:
		NBuf	=	0;
		CurBuf	=	0;
		// Ajouter la ligne CurLine de from dans to sans écrire:
		// On ajoute tous les champs
		// On ajoute cette ligne que si le status d'entrée n'est pas FIN
		// c'est à dire qu'il y a une ligne disponible. En effet, le
		// buffer plein et la fin de la source peuvent coïncider.
		// Par contre, pour, les ruptures, on doit copier le SDAt même
		// lorsque status=FIN.
		if ((status == OK) || (evnS >= 0)){
			if (CopyDatToBind(evnS) == YES){
				NBuf++;
				CurBuf++;
			}
		}
		// Dans le cas des ruptures, si le buffer est plein et que la
		// source indique FIN, on vide le buffer, MAIS il reste un SDat
		// à écrire. Comme on ne repassera lus ICI, on doit l'écrire
		// en vidant le buffer:
		// En effet, au contraire de la séquence habituelle d'écriture
		// ou on arrive dans cette présente fonction que si FetchOrRead
		// a retourné OK (et qu'il reste donc au - 1 ligne à copier),
		// Les ruptures peuvent appeller la présente fonction avec FIN
		if ((evnS >= 0) && (status == FIN)){
			// Ecriture
			if (LectWriteLine() == KO) return KO;
		}
	}
	return	OK;
}
//////////////////////////////////////////////////////////////////////////////
// Cette fonction effectue les tâches suivantes:							//
//																			//
// - Ajout du curseur à la liste générale des curseurs.						//
// - Copie du texte de la requête si ce dernier n'a pas été renseigné à la	//
//   construction.															//
// - Compilation de la requête.												//
// - Renseignement de l'indice du curseur dans cette liste pour que la		//
//   structure de lecture le connaisse										//
// - Construction des informations de binds variables.						//
//																			//
// Remarque: on est pas obligé de passer le paramêtre 'req' si l'on a créé	//
// le TCursor avec une requête au moment de la création.					//
//////////////////////////////////////////////////////////////////////////////
int TCursor :: NewCursor(TLectB *l, char *req)
{
	reflec	=	l;
	refgen	=	l->pGen;
	// Ajout du curseur à la liste globale:
	refgen->AddCursor(this);

	// Sauvegarde de la requête au niveau de l'objet Curseur: on ne le fait
	// que si le curseur n'a pas été créé déjà avec une requête définie car
	// le constructeur de TCursor permet d'initialiser ou non la requête à
	// la construction.
	if (req && (!requ)){
		requ	=	(char *)calloc(strlen(req)+1, sizeof(char));
		strcpy(requ, req);
	}
	// Compilation de la requête.
	// C'est typiquement ICI qu'il faut initialiser les compteurs
	// généraux du Curseur car rien n'a déjà été exécuté ou fetché
	int retcode;
	NBuf	=	CurBuf	=	0;
	if ((retcode = sql3()) != OK){
		// le détail de l'erreur a déjà été affiché dans le PARSE
		refgen->SetErr("File:%s line:%d Erreur OpenCursor\n", __FILE__, __LINE__);
		return retcode;
	}
	// On maintien le n° de position du curseur dans la liste globale mais
	// cela ne semble pas indispensable car on a déjà un pCur dans la
	// structure de lecture TLectB.
	l->cnx	= refgen->Commands->Cardinal()-1;
	set_bind_variables(MaxBuf, requ);
	return OK;
}
/************************************************************************/
TLectB :: ~TLectB()
{
	close();
}
//////////////////////////////////////////////////////////////////////////////
// Dans le cadre des ruptures, on gère à la fois la lecture courante et
// précédente.
// Donc dans le cas des lectures par FETCH, on recopie la lecture du champ
// n°i dans la structure précédente
//////////////////////////////////////////////////////////////////////////////
short TLectB :: CopyDatToPrev(short i, short evn)
{
	short		type;
	long		lng;
	void		**dat;

	type	=	FmtI[i].Type;
	lng		=	FmtI[i].Lng;
	// pseudo-structure de la ligne courante du buffer:
	dat		=	&SDat[evn][i];

	// Mais on vérifie que la source n'est pas NULLE
	// car elle peut l'être si la donnée ORACLE l'est
	if (!Data[i]){
		*dat	=	NULL;
		return OK;
	}
	// Mise à jour de la taille réservée pour la copie des données.		*/
	// Et reservation de l'espace nécessaire:							*/
	if ( ((*dat) = calloc(lng, (size_t)1)) == NULL){
		pGen->SetErr(
			"File:%s line:%d Erreur d'allocation mémoire\n",
			__FILE__, __LINE__);
		return KO;
	}
	//: Copie de la donnée:
	memcpy(*dat, Data[i], lng);
	// Maintenant SDat est à jour:
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
int	TLectF :: InitStruc(short evn)
{
	short i;

    // On initialise et libère la mémoire que dans le cas oû ce n'est
    // pas la 1ere fois.
    // Lorsque l'on passe ici en lecture en fichier, on a NbLigne
    // différent de zéro qu'à partir du second passage.
    if (NbLine){
		// Initialisation des pointeurs membres:
		for (i = 0; i < NfmtI; i++){
   			// Libérer la mémoire allouée lors de dernière lecture:
			// mais uniquement parceque l'on est en mode FICHIER
			// car en effet lorsque l'on est en mode FETCH, les ptr
			// ->Data[i] pointent juste sur les tampons de stockage des
			// données lues dans ORACLE qui eux sont désalloués en fin de
			// programme.

			// Remarque: en ce qui concerne SDat, et contrairement à Data
			// qui est Bufferisé sous forme d'un tableau de pointeurs de
			// Maxbuf éléments, SDat est un tableau de pointeurs sur des
			// "pseudo-structures", comme pour Dat, sauf qu'il ne possède
			// que de 1 à Nevts éléments, c'est à dire autant d'éléments
			// qu'il y a d'évènements de SYNCHRONISATION dont il faut
			// surveiller la survenance.
			// En effet, lorsque l'on va gérer les Synchronisations en
			// association avec les ruptures, il est nécessaire de gérer un
			// tableau de SDat, oû, du fait que l'on ne compare pas forcément
			// l'élément précédent (juste avant) et l'élément courant, pour
			// savoir si il y a rupture ou non, MAIS l'élément courant quand
			// la SYNCHRO est vérifiée, avec l'élément précdent tel qu'il
			// était la dernière fois que ce même évènement de synchro était
			// verifié. En d'autres termes, cela reveint à dire que si l'on
			// fait une jointure avec ruptures (GROUP BY), on ne comptabilise
			// que les cas où la jointure se produit.
			// Dans le cas simple, où il n'y a aucune synchro, on a un seul
			// élément au tableau, et on passe toujours 0 en paramètre evn.
			if ((SDat) && (SDat[evn])){
				// On gère des ruptures donc à la fois des Data et des SDat:
				// Libérer le champ du SDat correspondant car les SDat sont
				// copiés physiquement au momment du transfert de la ligne
				// courante vers la ligne précédente (avant la lecture
				// suivante).
				if (SDat[evn][i]) free(SDat[evn][i]);

				// Pour les fichiers, Sdat hérite de Data, puis Data sera
				// réalloué par la lecture suivante:
				SDat[evn][i]	=	Data[i];
				// Initialiser le champ de Data  à NULL qui sera réalloué à
				// la lecture suivante:
				Data[i]	=	NULL;
			}else{
				// Pas de SDat=>Cas habituel sans ruptures:
				if (Data[i]) free(Data[i]);
				Data[i]	=	NULL;
			}
		}
		// L'indicateur qui dit si la structure de sauvegarde a déjà été
		// renseignée pour cet évènement de synchro (ou normal avec evn==0)
		// passe à VRAI:
		LastSD[evn]	=	1;
	}
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
int	TLectB :: InitStruc(short evn)
{
	short i;
   
    // On initialise et libere la memoire que dans le cas ou ce n'est
    // pas la 1ere fois
    // Lorsque l'on passe ici depuis fetch on a necessairement le nb
    // ligne different de 0, et pour la lecture en fichier, uniquement
    // a partir de la seconde fois.
    if (NbLine){
		// Initialisation des pointeurs membres:
		for (i = 0; i < NfmtI; i++){

			if ((SDat) && (SDat[evn])){
				// On gère des ruptures donc 2 structures:
				if (SDat[evn][i]) free(SDat[evn][i]);

				// Pour le cas Fetch, il faut simplement copier structure:
				// Data dans la structure SDat, la structure Data pointe
				// toujours sur SelectDP qui lui ne sera libéré qu'en fin
				// de programme.
				if (CopyDatToPrev(i, evn)){
					pGen->SetErr(
							"File:%s line:%d Erreur d'allocation mémoire\n",
							__FILE__, __LINE__);
					return KO;
				}
			}else{
				Data[i]	=	NULL;
			}
		}
		// L'indicateur qui dit si la structure de sauvegarde a déjà été
		// renseignée auparavant pour cet evnt de synchro passe à VRAI:
		LastSD[evn]	=	1;
	}
	return OK;
}
/****************************************************************************/
/* Mise à jour des ruptures:												*/
/****************************************************************************/
short	TLectG :: ComputeRupt(short evnS)
{
	long	r, e, nok;
	char	*p, *c;
	long	*vlngc,	*vlngp;
	double	*vdblc,	*vdblp;
	short	ruptor;

	/* Si on a pas initialisé de rupture on sort: ce n'est pas une erreur	*/
	/* mais on ne continue pas:												*/
	if ((!SDat) || (!SDat[evnS])) return 1;
	/* Mise à jour de l'état des flags en comparant l'ancienne et la		*/
	/* nouvelle structure, pour chaque champ composant la rupture:			*/
	for (r = 0; r < NRupt; r++){
		/* Pour chaque champ, sauvegardé de rupture, comparer ancien/nouveau*/
		p	=	(char *)(SDat[evnS][OrdeRupt[r]]);
		c	=	(char *)(Data[OrdeRupt[r]]);
		if (status == FIN){
			/* Si on est en fin de source, on force à ON pour déclencher	*/
			/* la dernière rupture:											*/
			TbRupt[r]	=	RUPTON;
		}else if (p && c){
			/* On ne peut comparer les 2 que s'il sont non NULL:			*/
			/* Et on fait une comparaison typée pour gérer tous les cas:	*/
			switch(FmtI[OrdeRupt[r]].Type){
				case ORA_INT:
					vlngc	=	(long*)c;
					vlngp	=	(long*)p;
					if ((*vlngc) != (*vlngp)){
						TbRupt[r]	=	RUPTON;
					}else{
						TbRupt[r]	=	RUPTOF;
					}
					break;
				case ORA_FLO:
					vdblc	=	(double*)c;
					vdblp	=	(double*)p;
					if ((*vdblc) != (*vdblp)){
						TbRupt[r]	=	RUPTON;
					}else{
						TbRupt[r]	=	RUPTOF;
					}
					break;
				case ORA_STR:
					if (strcmp(p, c)){
						TbRupt[r]	=	RUPTON;
					}else{
						TbRupt[r]	=	RUPTOF;
					}
					break;
				default:
					break;
			}
		}else{
			// Pas de précédent ou pas de courant (ou pas les 2)
			// Dans les 2 cas que ce soit le précédant ou le courant, cela peut
			// être du au fait que la colonne ORACLE est NULLE.
			// Pour la ligne courrante c'est même forcément le cas, càd que si
			// l'élément courant est NULL <=> la colonne ORACLE a renvoyé NULL
			// Dans le cas ou le précédent est NULL, on a deux possibilités:
			// Soit elle est NULLE car la structure SDat n'a jamais été
			// initialisée, auquel cas il n'y a pas de rupture, car on ne
			// commence jamais par une rupture.
			// Soit la structure SDat a déjà été initialisée, et alors c'est la
			// colonne ORACLE précédente qui était NULLE: auquel cas, si
			// l'élément courant est NON NULL, on considère qu'il y a rupture.
			// C'est le tableau d'indicateurs LastSD[] qui nous indique si la
			// structure SDat est sensée avoir déjà été remplie ou non.
			// Dans l'autre cas où ce serait c qui est NULL et p non NULL, on
			// considère qu'il y a rupture si LastSD est renseigné. En effet,
			// les NULL arrivant en fin dans l'ORDER BY, si l'on veut que la
			// dernière rupture soit déclenchée dans ce cas, il faut qu'il y
			// ait rupture.
			// En conclusion: si p ou c, ou p et c sont NULL, il y a rupture si
			// LastSD est = à 1.
			//
			// Rem: se peut-il que l'on ait ni p ni c alors que LastSD vaut 1 ?
			// Reponse: cela doit être possible si le paramêtrage de la synchro
			// fait que NULL est synchronisé à NULL.
			// Mais dans ce cas, si le dernier groupe est déterminé par une clé à
			// NULL, ce sera le status == FIN qui déclenchera l'enregistrement
			// de la rupture.
			if ((c || p) && (LastSD[evnS])) {
				TbRupt[r]	=	RUPTON;
			}else{
				TbRupt[r]	=	RUPTOF;
			}
		}
	}
	/* A la fin on a un tableau avec que des RUPTOF si rien n'a	bougé, et au -	*/
	/* un RUPTON si qq chose a bougé.											*/
	/* pour chaque évènement de rupture, on verifie si le masque est vérifié:	*/
	/* le code spécifique RUPTOR, codé dans le masque déclencheur, fait que si	*/
	/* l'un au - des champs a le bon masque, l'action est déclenchée.			*/
	for (e = 0; e < Nevnt; e++){
		nok		=	0;
		ruptor	=	0;
		for (r = 0; r < NRupt; r++){
			if (MaskRupt[e][r] == TbRupt[r]){
				nok++;
			}else if ((MaskRupt[e][r] == RUPTOR) && (TbRupt[r] == RUPTON)){
				nok = NRupt;
				ruptor	=	1;
				break;
			}
		}
		if (nok == NRupt){
			/* Déclencher l'évènement de rupture, codé à l'initialisation:	*/
			if ((*(EvnRupt[e]))(this, evnS) != OK) return KO;
			/* On ne sort pas de la boucle sauf si on a codé un ruptor:	*/
			/* Ainsi on continue à tester les évènements suivants qui	*/
			/* dans ce cas doivent être complémentaires les uns des		*/
			/* autres.													*/
			if (ruptor){
				break;	/* signifie qu'on est passé par ruptor	*/
			}
		}
	}
	return	OK;
}

//////////////////////////////////////////////////////////////////////////////
// Récupération des données fetchées dans les tampons de Binds SELECT, par	//
// pointage des membres de la pseudo structure sur l'adresse des Tampons de	//
// Binds.																	//
//////////////////////////////////////////////////////////////////////////////
int TLectB :: LectFetchLine()
{
	int		i;
	ub2		isnul;
	TList	*sellst;
	long	nsel;
	short	lng;
	TTypCol	*tpc;

	if (status != OK) return status;
	/* ---------------------------------------------------------------------*/
	/* Boucle de récupération des données:									*/
	/* à chaque tour, on récupère NBuf lignes de la requète					*/
	/* En sortie on a un tableau de MaxBuf (ou -) structures				*/
	/* de pointeurs struct[j]												*/
	/* ---------------------------------------------------------------------*/
	sellst	=	deflst;
	nsel	=	deflst->Cardinal();

	for (i = 0; i < NfmtI; i++){
		lng		=	FmtI[i].Lng;
		tpc	=	(TTypCol *)sellst->GotObj(i);
		isnul	=	ub2(tpc->rcode[CurBuf] == NULLFET);
		if (isnul){
			// NULL value Selected:	on met le pointeur à NULL:
			// attention à l'utilisation
			Data[i]	=	NULL;
		}else{
			// On associe l'adresse du membre de la pseudo structure de
			// la ligne correspondante à l'adresse du buffer Bind
			Data[i]	=	tpc->dbbuf + CurBuf * lng;
		}
		// Si on a précisé une transformation supplémentaire pour le champ
		// (un genre de règle de gestion), on l'applique.
		// ATTENTION: dans le cas SGBD, les règles convert ne doivent pas
		// faire de réallocation de mémoire. On continue d'adresser la mémoire
		// tampon des Binds même si l'on transforme la valeur à l'aide d'une
		// règle de gestion: on ne peut donc pas utiliser StdConvChar() ou
		// autre... Ou on doit en écrite une version spécifique.
		if (FmtI[i].Convert)(*FmtI[i].Convert)(this, i);
	}
	return status;
}

//////////////////////////////////////////////////////////////////////////
//																		//
// Version SGBD de la lecture de données.								//
//																		//
//////////////////////////////////////////////////////////////////////////
int TLectB :: FetchOrRead()
{
	short		e;
	int			CodRet;


	/* Décider si il faut extraire une ligne du buffer dejà prète			*/
	/* ou bien, recharger le buffer:										*/

	/* Liberation des champs avant allocation et copie dans champs précédent*/
	/* (avant FETCH).														*/
	/* Le problème, si une SYNCHRO est utilisée, c'est que on va ne vouloir	*/
	/* Copier les infos dans SDat, que si la synchro est vraie. Il en va de	*/
	/* même pour les évènements de ruptures qui ne devront être lancés que	*/
	/* si la synchro etait vraie au tour précédent							*/
	/* En plus cela se complique car on peut avoir plusieurs évènements à	*/
	/* surveiller (SYNCHRO et SYNCINF par exemple)							*/
	/* et dans ce cas, il faut générer un SDat différent par evènement de	*/
	/* Synchro à surveiller:												*/
	/* Le mieux est peut être que ce soit le programme qui gère dans ce cas	*/
	/* les ruptures dans els évènements de synchro.							*/
	if (!pGen->refsync){
		if (InitStruc(0) != OK) return KO;
	}else{
		for (e = 0; e < pGen->refsync->NEvts; e++){
			if (pGen->refsync->EvState[e]){
				/* l'evènement de synchro e est vérifié=> transférer dans	*/
				/* SDat lié à l'évènement:									*/
				if (InitStruc(e) != OK) return KO;
			}
		}
	}

	// Lecture des MaxBuf éléments si possible:
	// L'objet TCursor maintient les informations CurBuf, NBuf, MaxBuf
	// Celle-ci permettent à l'objet TLectG de maintenir ses infos
	// NbLine, CurLine
	CodRet	=	FetchLine(MaxBuf);
	// remarque: Par défaut, TLectG::status est à OK
	switch (CodRet){
		case	NXT:
			// Le Curseur a récupéré une "ligne mémoire" disponible par
			// l'incrémentation de 'CurBuf'
		break;

		case	BLK:
			// Un nouveau bloc de données de NBuf lignes (Nbuf ]0..MaxBuf])
			// a pu être lu dans la base.
			NbLine += NBuf;
		break;

		case	FIN:
			// On a atteint la fin "normale" du Curseur, on n'a donc lu aucune
			// ligne supplémentaire
			status = FIN;
		break;

		case	KO:
		default:
			// KO = Erreur
			status = KO;
			pGen->SetErr("%s:%d Erreur TLectB::FetchOrRead (FetchLine)\n",
				__FILE__, __LINE__);
		break;
	}

	if (status == OK) LectFetchLine();

	// Calculer les ruptures liées à la structure courrante, ou bien à chacun
	// des évènements de synchro:
	if (!pGen->refsync){
		ComputeRupt(0);
	}
	if (status == OK) CurLine++;

	#ifdef UTI_DBG
		fprintf(stdout, "\rNbLine=%0.8ld\tCurLine=%0.8ld", NbLine, CurLine);
	#endif
	return status;
}

/****************************************************************************/
/* Comparaison de 2 variables issues de sources de lectures quelconques, ou	*/
/* d'une source quelconque et d'une constante, pour determiner si une		*/
/* condition d'une règle de gestion/filtre est vérifiée.					*/
/****************************************************************************/
double CmpFields(TObjRDBMS *pGen, When *ni)
{
	UTI_TYPO	*var, *val;
	TLectG		*lv, *lt;
	long		*li, *lj;
	char		*ci, *cj;
	double		*di, *dj;
	char		v1[200], v2[200];
	double		rescmp;

	val	=	&ni->TstVar;
	var	=	&ni->PosVar;

	lv	=	(TLectG *)((TLectF*)(pGen->TbLect->GotObj(var->poslect)));
	if (val->Name){
		/* Il y a un nom dans la valeur de test: cela signifie		*/
		/* que l'on va comparer le contenu de 2 variables:			*/
		lt	=	(TLectG *)((TLectF*)(pGen->TbLect->GotObj(val->poslect)));

		switch (val->Type){
			case ORA_STR:
				cj	=	(char *)(lt->Data[var->posO]);
				strcpy(v2, cj);
			break;
			case ORA_INT:
				lj	=	(long *)(lt->Data[var->posO]);
				sprintf(v2, "%ld", *lj);
			break;
			case ORA_FLO:
				dj	=	(double *)(lt->Data[var->posO]);
				sprintf(v2, "%lf", *dj);
			break;
			default:
			break;
		}
		/* On va comparer TstVar à une valeur constante ni->ValTst	*/
		switch (var->Type){
			case ORA_STR:
				ci	=	(char *)(lv->Data[var->posO]);
				strcpy(v1, ci);
			break;
			case ORA_INT:
				li	=	(long *)(lv->Data[var->posO]);
				sprintf(v1, "%ld", *li);
			break;
			case ORA_FLO:
				di	=	(double *)(lv->Data[var->posO]);
				sprintf(v1, "%lf", *di);
			break;
			default:
				/* ATTENTION: les types doivent être identifiés !!	*/
			break;
		}
		/* Remarque: A VERIFIER que la comparaison de chaîne		*/
		/* représentant des chiffres à virgule fonctionne !!!		*/
		rescmp	=	stricmp(v1, v2);
	}else{
		/* On va comparer TstVar à une valeur constante ni->ValTst	*/
		switch (var->Type){
			case ORA_STR:
				ci	=	(char *)(lv->Data[var->posO]);
				rescmp	=	stricmp(ci, ni->ValTst);
			break;
			case ORA_INT:
				li	=	(long *)(lv->Data[var->posO]);
				rescmp	=	*li - atol(ni->ValTst);
			break;
			case ORA_FLO:
				di	=	(double *)(lv->Data[var->posO]);
				rescmp	=	*di - atof(ni->ValTst);
			break;
			default:
				/* ATTENTION: les types doivent être identifiés !!	*/
			break;
		}
	}
	return rescmp;
}

/****************************************************************************/
/* Parcourre l'arbre SYNTAXIQUE TreeCond, et vérifie si la chaîne tampon	*/
/* présente les conditions de l'arbre. Renvoie VRAI (1) si l'abre est		*/
/* évalué à VRAI et FAUX (0) sinon.											*/
/* L'évaluation est optimisée: c'est à dire que si on a un AND et que le 1er*/
/* terme est faux, l'évaluation est égale à FAUX et on arrête. De même si on*/
/* OR et que le 1er terme est évalué à VRAI on arrête et le resultat (tout	*/
/* du moins intermédiaire) est renvoyé à VRAI.								*/
/****************************************************************************/
short ConditionTree(TObjRDBMS *pGen, char *tampon, When *TreeCond)
{
	When	*ni = TreeCond;
	short	sHB = BAS, sGD = GAUCHE;
	char	*tst, *pc;
	int		nochp;
	double	rescmp;

	if (!ni){
		/* on a pas de clause WHEN, on prend toutes les lignes=> on	*/
		/* retourne toujours VRAI									*/
		return 1;
	}

	while (ni){
		if (sGD == GAUCHE){
			if (sHB == BAS){
				if (ni->filg){
					ni	=	ni->filg;
				}else{
					switch (TreeCond->TypPos){
						case NOSEPARATOR:
							/* Retrouver valeur dans tampon par position	*/
							/* de caractère:								*/
							rescmp = strncmp(
								&tampon[ni->PosTst-1],
								ni->ValTst,
								strlen(ni->ValTst));
						break;
						case CHSEPARATOR:
							/* Retrouver champ n°PosTst dans chaîne par		*/
							/* position avec le séparateur (en partant de 1)*/
							tst	=	tampon;
							nochp	=	1;
							while (((*tst) != '\0')&&((*tst)!='\n')){
								if (nochp == ni->PosTst){
									/* On a atteint le champ à comparer avec la	*/
									/* valeur TEST contenue dans la feuille:	*/
									rescmp = strncmp(tst, ni->ValTst, strlen(ni->ValTst));
									break;
								}
								if (pc = strstr(tst, TreeCond->Sep)){
									tst = pc + strlen(TreeCond->Sep);
									nochp++;
								}else{
									/* Séparateur inexistant:					*/
									/* Donc comparaison fausse:					*/
									rescmp = 0;
									break;
								}
							}
						break;
						case FIELDSNAMES:
							/* Retrouver la valeur à comparer par le nom du	*/
							/* champ que l'on doit comparer à la constante	*/
							/* ou bien à un second champ:					*/
							/* Ce mode ne peut fonctionner que si l'on a lu	*/
							/* et renseigné complètement la structure, et ne*/
							/* concerne pas les LOADER, ou la chaîne est	*/
							/* Analysée, AVANT d'avoir rempli la structure,	*/
							/* du fait de l'hétérogénité des différentes	*/
							/* lignes et de leur structure.					*/

							/* Dans le cas FIELDSNAMES, on a 2 sous-cas:	*/
							/* Soit on compare une variable à une constante	*/
							/* Soit on compare 2 membres de structures:		*/
							/* On comparera dans la RG, un champs:			*/
							/* - avec un champ, si TstVar->Name != NULL et	*/
							/* - avec la constante sinon:					*/
							rescmp = CmpFields(pGen, ni);
						break;
						default:
						break;
					}
					switch (ni->Operator){
						case  '>':
							ni->verified = (rescmp > 0);
						break;
						case  '<':
							ni->verified = (rescmp < 0);
						break;
						case  '=':
							ni->verified = (rescmp == 0);
						break;
						case  ']':
							ni->verified = (rescmp <= 0);
						break;
						case  '[':
							ni->verified = (rescmp >= 0);
						break;
						case  '!':
							ni->verified = (rescmp != 0);
						break;
						default :
						break;
					}
					/* Remonter l'évaluation de la feuille vers le père:	*/
					if (!ni->pere){
						/* L'arbre syntaxique n'est composé que de la racine*/
						/* et n'a donc qu'une expression et aucun opérateur	*/
						/* on retourne donc simplement l'expression.		*/
						break;
					}
					ni->pere->verified = ni->verified;
					/* Rem: il existe forcément un fils droit, si il existe	*/
					/* un père, car on a toujours soit un fils G et fils D	*/
					/* ou aucun fils.										*/
					if (
						((!strcmp(ni->pere->op, "OR")) && (ni->pere->verified)) ||
						((!strcmp(ni->pere->op, "AND")) && (!ni->pere->verified))
					   ){
						/* On a OR et verified OU NAD et not verified:		*/
						/* on bypass l'évaluation du fils droit niveau pere	*/
						ni	=	ni->pere;
						if ((ni->pere) && (ni->pere->filg != ni)){
							/* On doit quand même changer le sens:			*/
							sGD	=	DROITE;
						}
						sHB	=	HAUT;
					}else{
						ni = ni->pere->fild;
						/* Le sens devient DROITE:								*/
						sGD	=	DROITE;
					}
				}
			}else if (sHB == HAUT){
				/* On est dans la phase ascendante:							*/
				if (ni->pere){
					/* On remonte l'expression:								*/
					ni->pere->verified	=	ni->verified;
					/* Puis on evalue le sous arbre doite. Remarque: si		*/
					/* ni->pere->op est "OR" et que ni->pere->verified=VRAI	*/
					/* il est inutile d'évaluer le sous arbre droit, car	*/
					/* VRAI or XX est toujours VRAI.						*/
					/* Dans ce cas, on se contente de laisser les sens H/G	*/
					/* tels quels, et la remontée se poursuivra.			*/
					/*														*/
					/* De même, si l'opérateur du pere est AND et que		*/
					/* verified est FAUX, on sait que qq soit le sou arbre	*/
					/* Droit, FAUX et XX sera toujours FAUX.				*/
					/* Ceci permet d'optimiser sérieusement l'évaluation.	*/
					if (
						((!strcmp(ni->pere->op, "OR")) && (ni->pere->verified)) ||
						((!strcmp(ni->pere->op, "AND")) && (!ni->pere->verified))
					   ){
						/* On a OR et verified: on bypass l'évaluation:		*/
						ni	=	ni->pere;
						if ((ni->pere) && (ni->pere->filg != ni)){
							/* On doit quand même changer le sens:			*/
							sGD	=	DROITE;
						}
					}else{
						/* différent de OR=> obligé d'évaluer:				*/
						ni	=	ni->pere->fild;
						sHB	=	BAS;
						sGD	=	DROITE;
					}
				}else break;
			}
		}else if (sGD == DROITE){
			if (sHB == BAS){
				if (ni->filg){
					sGD	=	GAUCHE;	/* Rebascule dans sens profondeur gauche*/
					ni	=	ni->filg;
				}else{

					switch (TreeCond->TypPos){
						case NOSEPARATOR:
							/* Retrouver valeur dans tampon par position	*/
							/* de caractère:								*/
							rescmp = strncmp(
								&tampon[ni->PosTst-1],
								ni->ValTst,
								strlen(ni->ValTst));
						break;
						case CHSEPARATOR:
							/* Retrouver champ n°PosTst dans chaîne par		*/
							/* position avec le séparateur (en partant de 1)*/
							tst	=	tampon;
							nochp	=	1;
							while (((*tst) != '\0')&&((*tst)!='\n')){
								if (nochp == ni->PosTst){
									/* On a atteint le champ à comparer avec la	*/
									/* valeur TEST contenue dans la feuille:	*/
									rescmp = strncmp(tst, ni->ValTst, strlen(ni->ValTst));
									break;
								}
								if (pc = strstr(tst, TreeCond->Sep)){
									tst = pc + strlen(TreeCond->Sep);
									nochp++;
								}else{
									/* Séparateur inexistant:					*/
									/* Donc comparaison fausse:					*/
									rescmp = 0;
									break;
								}
							}
						break;
						case FIELDSNAMES:
							/* Retrouver la valeur à comparer par le nom du	*/
							/* champ que l'on doit comparer à la constante	*/
							/* ou bien à un second champ:					*/
							/* Ce mode ne peut fonctionner que si l'on a lu	*/
							/* et renseigné complètement la structure, et ne*/
							/* concerne pas les LOADER, ou la chaîne est	*/
							/* Analysée, AVANT d'avoir rempli la structure,	*/
							/* du fait de l'hétérogénité des différentes	*/
							/* lignes et de leur structure.					*/
							rescmp = CmpFields(pGen, ni);
						break;
						default:
						break;
					}
					switch (ni->Operator){
						case  '>':
							ni->verified = (rescmp > 0);
						break;
						case  '<':
							ni->verified = (rescmp < 0);
						break;
						case  '=':
							ni->verified = (rescmp == 0);
						break;
						case  ']':
							ni->verified = (rescmp <= 0);
						break;
						case  '[':
							ni->verified = (rescmp >= 0);
						break;
						case  '!':
							ni->verified = (rescmp != 0);
						break;
						default :
						break;
					}

					/* Remonter l'expression combinée avec celle du père	*/
					/* (qui a déjà forcément déjà étée renseignée par le	*/
					/* parcour en profondeur gauche.						*/
					if (!strcmp(ni->pere->op, "OR")){
						ni->pere->verified = ni->pere->verified || ni->verified;
					}else if (!strcmp(ni->pere->op, "AND")){
						ni->pere->verified = ni->pere->verified && ni->verified;
					}
					sHB	=	HAUT;	/* On reprend le parcour ascendant:			*/
					ni	=	ni->pere;
					/* Le père est-il un fils Gauche ou Droit du pèrepère?:		*/
					if (ni->pere){
						if (ni->pere->filg == ni){
							/* Le parcours ascendant se fera dans les règle du	*/
							/* parcour gauche, càd que l'indicateur verified	*/
							/* sera remonté tel quel de fils en père.			*/
							sGD	=	GAUCHE;
						}else{
							/* Le parcours ascendant se fera dans les règle du	*/
							/* parcour droite, càd que l'indicateur verified	*/
							/* sera remonté en combinaison avec la valeur		*/
							/* précédente du père et l'opérateur.				*/
							sGD	=	DROITE;
						}
					}else{
						break;
					}
				}
			}else if (sHB == HAUT){
				if (!strcmp(ni->pere->op, "OR")){
					ni->pere->verified = ni->pere->verified || ni->verified;
				}else if (!strcmp(ni->pere->op, "AND")){
					ni->pere->verified = ni->pere->verified && ni->verified;
				}
				ni	=	ni->pere;
				/* Le père est-il un fils Gauche ou Droit du pèrepère?:		*/
				if (ni->pere){
					if (ni->pere->filg == ni){
						/* Le parcours ascendant se fera dans les règle du	*/
						/* parcour gauche, càd que l'indicateur verified	*/
						/* sera remonté tel quel de fils en père.			*/
						sGD	=	GAUCHE;
					}else{
						/* Le parcours ascendant se fera dans les règle du	*/
						/* parcour droite, càd que l'indicateur verified	*/
						/* sera remonté en combinaison avec la valeur		*/
						/* précédente du père et l'opérateur.				*/
						sGD	=	DROITE;
					}
				}else{
					break;
				}
			}
		}
	}
	return TreeCond->verified;
}

/****************************************************************************/
/* CALLBACK commun de niveau ligne. Pour l'instant on rejette si au - 1		*/
/* condition est fausses.													*/
/* Remarque: contrairement à la fonction suivante, on réévalue la condition.*/
/****************************************************************************/
short	EvalLINE(TLectG *to, short evnS)
{
	short i;
	for (i = 0; i < to->nfilters; i++){
		if (to->Filtres[i]){
			// La Chaîne est sans importance ici, car c'est à l'aide
			// de champs individualisés et déjà lus que les comparaisons
			// nécessaires à l'évaluation de la véracité de la condition
			// est effectuée. C'est pourquoi est est vide.
			if (!ConditionTree(to->pGen, "chaine sans importance ici", to->Filtres[i])){
				return NO;
			}
		}
	}
	return YES; /* toutes les conditions associées sont vérifiée	*/
}
/****************************************************************************/
/* Idem, mais on a déjà passé EvalLINE, donc savoir si la condition est		*/
/* vraie ou fausse n'implique pas de raparcourrir l'abre Syntaxique.		*/
/****************************************************************************/
short	TestLINE(TLectG *to, short evnS)
{
	short i;
	for (i = 0; i < to->nfilters; i++){
		if (to->Filtres[i]){
			if (!to->Filtres[i]->verified){
				return NO;
			}
		}
	}
	return YES; /* toutes les conditions associées sont vérifiée	*/
}

//////////////////////////////////////////////////////////////////////////////
// Lectures des strucutres dans un flux de fichier.							//
// La lecture permet de récupérer de façon automatique dans une structure	//
// de pointeurs typés, les informations contenues dans le fichier.			//
// Elle permet d'autre part de gérer les lectures de formats:				//
// - Formats fixes:															//
// - Formats avec séparateurs multiples c'est à dire qui peuvent être		//
//   différents selon les champs et être même "multi-caractères", ou encore	//
//   combiner des zones sans séparateurs et des zones avec séparateurs.		//
// Par ailleurs, il sera possible ultérieurement de gérer ce que l'on nomme	//
// parfois des "occurs". Les "occurs" sont des répétitions de structures	//
// au sein d'une même ligne. On a alors, un entier qui donne le nombre de	//
// répétitions de la structure à lire, ce qui permet de savoir combien de	//
// fois il faut répéter l'opération de lecture. De plus les "occurs"		//
// pourront être emboîtées, ce qui permet de lire des fichiers "complexes"	//
// de façon très souple et puissante (par exemple des "occurs d'occurs").	//
// Par contre, on a pris le parti pris que chaque enregistrement (chaque	//
// structure soit située sur une même ligne. Ainsi, on ne doit pas avoir de	//
// \n au millieu d'une ligne représentant une structure.					//
// Du coup, si l'on veut traiter des informations dont certains champs sont	//
// des commentaires "multi-lignes", il faudra proicéder autrement.			//
// On va étudier si cela est faisable. Mais il est difficile de créer une	//
// fonction de lecture qui fasse tout à la fois. Il faut en effet choisir	//
// entre le fait, qu'il puisse y avoir des "fillers" non traités en fin de	//
// ligne et le fait de pouvoir avaoir des \n au milieu d'un champ.			//
// Cependant, il faut noter que les commentaires multilignes ne sont pas	//
// les bienvenus dans les tables ORACLE.									//
//////////////////////////////////////////////////////////////////////////////
int TLectF :: ReadLine()
{
	UTI_TYPI	*fti;
	char		*sep, *nam, *sn;
	short		lni, typ, nfmt;
    char		*p, *c, *u;
	short		reste, fin;
	size_t		nbcp;
	short		flagn, e;
	short		ichp, ifmt, isgroup, igrfmt, igrchp;
	

	// Remarque: on commence par lire la ligne avant de faire
	// InitStruc CAR, si la ligne doit être filtrée, elle ne doit
	// pas du tout compter (transparente) et ne doit pas remettre la
	// structure de pointeurs à NULL. Donc dans l'ordre on fait:
	// 1: lecture:
	// 2: Verifier la condition de filtrage de la ligne:
	// 3: Si la ligne est retenue, on fait le reste (initstruc...)
	// Après l'InitStruc, on teste si le status de lecture est à
	// FIN ou KO pour sortir et ne pas faire le reste.
	// Lecture de la ligne:
	if (!fgets(tampon, STBIG-1, hFichier)){
			if (!ferror(hFichier)){
				status	=	FIN;
			}else{
				status =  KO;
			}
	}
	// Sauvegarde du pointeur de fichier, ce qui est utile pour les tris
	// de fichiers dit "tris externes":
	SeekPos	=	ftell(hFichier);

	// SQLLoader et autres FILTRES de niveau "caractères de ligne":
	// On evalue la condition directement sur la chaîne de caractères, car on ne
	// sait pas encore si la ligne possède une structure qui va correspondre à
	// celle attendue par la definition FMT. C'est le cas par exemple des LOAD,
	// ou l'on peut avoir des lignes de plusieurs formats. Dans de tels cas, on
	// ne peut pas évaluer la condition après remplissage de la structure.
	// Dans ce cas, si la condition n'est pas vérifiée, non seulement, on ne lit
	// pas la structure, MAIS, on ne copie pas non plus dans SDat, et on ne
	// calcule pas les Ruptures (ce qui est normal). Dans ce cas de figure c'est
	// très simple car toutes les lignes à filtrer n'apparaissent, à aucun
	// momment, ni dans aucun calcul. Elle sont simplement filtrées.
	if (TreeCond){
			// La fonction suivante renvoie FAUX si l'arbre des conditions=FAUX
			// le champ TreeCond->Verified est automatiquement renseigné.
		if (!ConditionTree(pGen, tampon, TreeCond)){
				NbEnreg++;
				// On ne lit pas la ligne mais on Compute les ruptures SI on est
				// En FIN de fichier (cas particulier car FIN=> condition n'est
				// ni FAUSSE ni VRAIE, mais il faut computer les Rupt.
				if ((status == FIN) && (!pGen->refsync)) ComputeRupt(0);
				return status;
		}
	}
	// Liberation des champs avant allocation, mais aussi copie	
	// des donnée de la structure courante dans la précédente:
	if (!pGen->refsync){
		if (InitStruc(0) != OK) return KO;
	}else{
		for (e = 0; e < pGen->refsync->NEvts; e++){
			if (pGen->refsync->EvState[e]){
				// l'evènement de synchro e est vérifié=> transférer dans SDat
				// lié à l'évènement:
				if (InitStruc(e) != OK) return KO;
			}
		}
	}
	// Si la lecture ci-dessus est fin ou ko, on sort:
	if (status != OK){
		return status;
	}
	nfmt	=	NfmtI;
	ichp	=	0;		// indice du champs en cours de lecture
	ifmt	=	0;
	isgroup	=	0;
	igrfmt	=	0;
	igrchp	=	0;
	fin		=	0;
	p		=	tampon;		// tampon = Chaine de lecture
	c		=	buffer;		// buffer = Chaine de stockage
	flagn	=	0;
	// Boucle principale:
	while (!fin){
		reste = strlen(p);
		if ((reste) && (p[reste-1] == '\n')){
			// Indicateur pour savoir si la ligne se termine par un \n
			flagn	=	1;
			p[reste-1] = '\0';
		}
		fti	=	&FmtI[ifmt];
		sep	=	fti->Sep;
		lni	=	fti->Lng;
		nam	=	fti->Name;
		typ	=	fti->Type;
		if (typ == GROUP){
			igrfmt  = ifmt;
			igrchp	= ichp;
			isgroup = 1;
			nglu	= 0;
		}
		if (sep && strlen(sep)){
			u	=	strstr(p, sep);
		}else{
			u = NULL;
		}
		// On peut à priori récupérer un champ:
		if (u){
			// On a la place ou le délimiteur => ok quoi qu'il en soit
			if (u - p <= lni){
				nbcp	=	u - p;
			}else{
				nbcp	=	lni;
				switch (LWarnErr){
					case WARNERR:
						status	=	KO;
					case WARNON:
						/*STT_Erreur(pGen,
						"Attention:Champ:%s lng declarée:%d, lng effective:%d\nLe champ sera tronqué.\n",
						nam, lni, u - p);*/
						break;
					default:
						break;
				}
				// Si champ tronqué et WARNERR, on sort en erreur:
				if (status == KO) break;
			}
		}else{
			// Soit il y a la place de lire champ, soit on a affaire au
			// dernier champ.
			nbcp	=	(reste < lni) ? reste: lni;
		}
		Data[ichp]	=	c;
		strncpy((char *)Data[ichp], p, nbcp);
		c	+=	(nbcp + 1);
		p	+=	(nbcp + ((sep)? strlen(sep):0));
		sn	=	&((char *)Data[ichp])[nbcp];
		if (*(sn-1) == '\n') sn--;
		*sn = '\0';
		// Suppression éventuelle des espaces en fin et/ou début de chaîne
		// selon les options de lecture du fichier. Par contre, et
		// contrairement aux opérateurs de comparaison 'StdCmp', on ne
		// met pas en majuscule la chaîne de caractères ce qui veut dire
		// que l'option IGNORECASE n'est pas active ICI. La raison en est
		// simple: si l'on a une clause ...WHERE name=:F1#name, la colonne
		// name ORACLE peut très bien être en minuscule. Du coup, si l'on
		// met :F1#name en majuscules, c'est bien, mais cela ne suffirait
		// pas car il faudrait aussi modifier la requête pour y mettre un
		// UPPER(name)=:F1#name, et du coup, on peut très bien mettre
		// directement dans la requête un: ...WHERE UPPER(name)=UPPER(:F1#name)
		if (Option & DELSPACEND){
			RTrim((char *)Data[ichp], (char *)Data[ichp]);
		}
		if (Option & DELSPACBEG){
			LTrim((char *)Data[ichp], (char *)Data[ichp]);
		}
		// Appel de la fonction de conversion définie dans la structure de
		// formatage des données (dans le Header). C'est une genre de règle de
		// gestion "basique" où l'on peut si l'on veut effectuer des
		// transformations ou des contrôles du champ lu.
		// - exemple, si le champ "chaîne de caractères" représente une date,
		// on peut très bien contrôller qu'elle est correcte.
		// - Si c'est un nombre à virgule, on peut le diviser par 100 avant
		//   de le retourner.
		// - Enfin, on peut effectuer tout autre contrôle ou modification
		//   mettant en oeuvre les champs déjà lus de la structure cournte.
		// ATTENTION: les champs référencés dans la règle de gestion doivent
		// déjà avoir été lus!!! ils doivent donc être AVANT dans l'ordre des
		// pointeurs de la définition de la structure.
		// Si l'on veut effectuer une règle de gestion faisant référence à un
		// champ situé APRES le champ courant, on peut le faire mais alors
		// au niveau de la règle de gestion de "niveau ligne" effectuée/appelée
		// en fin de la présente fonction (uniquement si elle a été définie).
		if (FmtI[ifmt].Convert){
			(*FmtI[ifmt].Convert)(this, ichp);
		}else{
			// Convertion standarde: aucune règle de gestion spécifique
			// n'a été déclarée dans le Header. Dans ce cas, on appelle
			// la règle de conversion standarde qui dépend uniquement du
			// type de donnée à lire, et qui se contente de transformer
			// la chaîne de caractères en une donnée du bon type.
			switch(typ){
				case ORA_INT:
					StdConvLong(this, ichp);
				break;
				case ORA_STR:
					StdConvChar(this, ichp);
				break;
				case ORA_FLO:
					StdConvDouble(this, ichp);
				break;
				default:
					/*STT_Erreur(pGen, "File:%s Line:%d Erreur ReadLine fichier:%s\nType de champ inconnu:%s\n",
					__FILE__, __LINE__, pl->name, nam);*/
					status =  KO;
				break;
			}
		}
		if (status == KO) break;
		if ((isgroup) && (FmtI[ifmt+1].Type == ENDGR)){
			// Gestion des "OCCURS": pas encore au point !!
			// Un groupe est ouvert et on rencontre la fin de groupe
			nglu++;
			if (*((int *)Data[igrchp]) > nglu){
				// On repasse au premier champ du groupe
				ifmt = igrfmt+1;
				ichp++;
			}else{
				// On a lu le nombre de GROUP indique=> on passe au champ
				// suivant
				if (ifmt+1 < NfmtI-1){
					// Pour passer au pointeur de champ suivant dans la
					// structure on ne peut pas se contenter de faire
					// un ichp++, sauf si le groupe de repetition est
					// le dernier champ de fmt. En effet La structure
					// elle defini le nombre maximum de pointeurs,
					// alors que le fichier lui defini le nombre de
					// repetitions effectivement lues. C'est le champ
					// Suiv qui dans le cas des GROUP positionne
					// l'indice de reprise.
					ichp = FmtI[ifmt+1].Suiv ;
					ifmt+=2;	// Car on saute le marqueur de fin de groupe
					isgroup = 0;
				}else{
					// Sortie
					if (flagn) while (*p == ' ') p++;
					strcpy(tampon, p);
					break;	// Sortie boucle et return OK
				}
			}
		}else{
			// Cas normal: on est au milieu d'un groupe ou pas dans un
			// groupe du tout:
			if ((isgroup) &&  (*((int *)Data[igrchp]) <= nglu)){
				// On un groupe vide: sauter en fin de groupe
				while (FmtI[ifmt].Type!=ENDGR) ifmt++;
			}
			if (ifmt < nfmt - 1){
				// Il reste des champs à lire:
				ichp++;
				ifmt++;
			}else{
				if (flagn) while (*p == ' ') p++;
				strcpy(tampon, p);
				break;	// Sortie boucle et return OK
			}
		}
	}
	if (status == OK){
		// Incrémenter le compteur de lignes lues dans le fichier:
		NbEnreg++;
		#ifdef UTI_DBG
			fprintf(stdout, "\rNbLigne=%0.9ld", pl->NbLigne);
		#endif
		// Incrémenter le nombre de lignes lues dans la structure d'accès
		// de classe TLectF
		NbLine++;
	}
	// La ligne est lue: evaluer si elle doit être filtrée ou non:
	EvalLINE(this, 0);
	// On ne lancera la fonction suivante que si on ne gère pas de synchro:
	// Dans le cas des synchro c'est géré par la fonction Synchronize:
	// Calculer les ruptures liées à la structure courrante:
	// ou bien à chacun des évènements de synchro:
	if (!pGen->refsync){
		ComputeRupt(0);
	}
	return status;
}
/****************************************************************************/
/* Conversion Standard d'une donnee lue sous forme de chaine par un FETCH ou*/
/* par lecture dans un FILE* dans un champ "chaine de caractere" de la		*/
/* structure receptrice.													*/
/****************************************************************************/
short	StdConvChar(TLectG *l, short chp)
{
	char	**Dat	=	(char **)l->Data;	/* Adresse du champ	*/
	char	*c, *pc	=	Dat[chp];
	int		ln;
	/* Remarque: si la chaîne est vide, pour générer un NULL ORACLE	*/
	/* on initialise le champ à NULL.								*/
	ln	=	strlen(pc);
	if (ln){
		/* Allocation mémoire pour la chaine lue:					*/
		c = (char *)calloc(ln + 1, sizeof(char));
		/* Copie de la chaine:										*/
		strcpy(c, Dat[chp]);
		Dat[chp] = c;
	}else{
		Dat[chp] = NULL;
	}
	return OK;
}
/****************************************************************************/
/* Conversion Standard d'une donnee lue sous forme de chaine par un FETCH ou*/
/* par lecture dans un FILE* dans un champ "Entier" de la structure			*/
/* receptrice.																*/
/****************************************************************************/
short	StdConvInt(TLectG *l, short elt)
{
	int		**Dat = (int **)l->Data;	/* Adresse du champ	*/
	char	*pc	=	(char *)Dat[elt];
	int		ln;
	/* Remarque: si la chaîne est vide, pour générer un NULL ORACLE	*/
	/* on initialise le champ à NULL.								*/
	ln	=	strlen(pc);
	if (ln){
		/* Allocation mémoire pour l'entier:				*/
		int *i	=	(int *)calloc(1, sizeof(int));
		*i	=	atoi((char *)Dat[elt]);
		Dat[elt] = i;
	}else{
		Dat[elt] = NULL;
	}
	return OK;
}
/****************************************************************************/
short	StdConvLong(TLectG *l, short elt)
{
	long	**Dat = (long **)l->Data;	/* Adresse du champ	*/
	char	*pc	=	(char *)Dat[elt];
	int		ln;
	/* Remarque: si la chaîne est vide, pour générer un NULL ORACLE	*/
	/* on initialise le champ à NULL.								*/
	ln	=	strlen(pc);
	if (ln){
		/* Allocation mémoire pour l'entier:				*/
		long	*lo	=	(long *)calloc(1, sizeof(long));
		*lo	=	atol((char *)Dat[elt]);
		/* Copie de l'entier:								*/
		Dat[elt] = lo;
	}else{
		Dat[elt] = NULL;
	}
	return OK;
}
/****************************************************************************/
short	StdConvDouble(TLectG *l, short elt)
{
	double	**Dat = (double **)l->Data;	/* Adresse du champ	*/
	char	*pc	=	(char *)Dat[elt];
	int		ln;
	/* Remarque: si la chaîne est vide, pour générer un NULL ORACLE	*/
	/* on initialise le champ à NULL.								*/
	ln	=	strlen(pc);
	if (ln){
		/* Allocation mémoire pour l'entier:				*/
		double	*d	=	(double *)calloc(1, sizeof(double));
		*d	=	atof((char *)Dat[elt]);
		/* Copie du double:									*/
		Dat[elt] = d;
	}else{
		Dat[elt] = NULL;
	}
	return OK;
}
/****************************************************************************/
short	StdPrinChar(TLectG *l, FILE *ficout, short chp)
{
	short Retour = OK;
	UTI_TYPO	*FmtO = l->FmtO;
	char		format[50];
    char		*Dat;
    char		*pc="";
    
	/* Chaine a ecrire:	*/
	Dat = (char *)l->Data[chp];
	if (Dat == NULL) Dat=pc;
	
	/* Fabrication de la chaîne de formatage: %.2s |		*/
	sprintf(format, "%c.%ds%s", '%', FmtO[chp].Leng, FmtO[chp].Sep);
	/* Ecriture dans le fichier de sortie:				*/
	fprintf(ficout,	format, Dat);
	return Retour;
}
/****************************************************************************/
/* Conversion Standard d'une donnee lue sous forme de chaine par un FETCH ou*/
/* par lecture dans un FILE* dans un champ "Entier" de la structure			*/
/* receptrice.																*/
/****************************************************************************/
short	StdPrinInt(TLectG *l, FILE *ficout, short chp)
{
	short Retour = OK;
	UTI_TYPO	*FmtO = l->FmtO;
	char		format[50];
	int			*Dat;

	/* Entier a ecrire:						*/
	Dat = (int *)l->Data[chp];
	/* Fabrication de la chaîne de formatage: %0.2d |		*/
	sprintf(format, "%c%d.%dd%s", '%', FmtO[chp].Leng, FmtO[chp].Prec, FmtO[chp].Sep);
	/* Ecriture dans le fichier de sortie:				*/
	fprintf(ficout, format, *Dat);
	return Retour;
}
/****************************************************************************/
short	StdPrinLong(TLectG *l, FILE *ficout, short chp)
{
	short Retour = OK;
	UTI_TYPO	*FmtO = l->FmtO;
	char		format[50];
	long		*Dat;

	/* Entier a ecrire:						*/
	Dat = (long *)l->Data[chp];
	/* Fabrication de la chaîne de formatage: %0.2d |		*/
	sprintf(format, "%c%d.%dld%s", '%', FmtO[chp].Leng, FmtO[chp].Prec, FmtO[chp].Sep);
	/* Ecriture dans le fichier de sortie:				*/
	fprintf(ficout,	format, *Dat);
	return Retour;
}
/****************************************************************************/
short	StdPrinDouble(TLectG *l, FILE *ficout, short chp)
{
	short Retour = OK;
	UTI_TYPO	*FmtO = l->FmtO;
	char		format[50];
	double		*Dat;

	/* Entier a ecrire:						*/
	Dat = (double *)l->Data[chp];
	/* Fabrication de la chaîne de formatage: %0.2d |		*/
	sprintf(format, "%c%d.%dlf%s", '%', FmtO[chp].Leng, FmtO[chp].Prec, FmtO[chp].Sep);
	/* Ecriture dans le fichier de sortie:				*/
	fprintf(ficout,	format, *Dat);
	return Retour;
}
/****************************************************************************/
/* Rem: a remplacer ulterieurement en place de la version de sf07cuti		*/
/* en effet, pour l'instant on ne se sert que de la contrainte au + n		*/
/* caractères dans la chaine et on ne gere que des formats du type %.3s pour*/
/* les chaines. Il serait bien de pouvoir gerer les %[au-].[au+]s 			*/
/*																			*/
/* PAR CONTRE, si on remplace l'ancienne version de la presente, on doit	*/
/* penser pour tous les programmes existant sf08caut sf08ccom, faire en sorte*/
/* que le champ Prec ait la meme valeur que le champ Leng deja renseigne.	*/
/****************************************************************************/
short	PadPrinChar(TLectG *l, FILE *ficout, short chp)
{
	short Retour = OK;
	UTI_TYPO	*FmtO = l->FmtO;
	char		format[50];
    char		*Dat, *st="";
    
	/* Chaine a ecrire:	*/
	Dat = (char *)l->Data[chp];
	if (Dat == NULL) Dat=st;
	/* Fabrication de la chaîne de formatage: %.2s |		*/
	sprintf(format, "%c%d.%ds%s", '%', FmtO[chp].Prec, FmtO[chp].Leng, FmtO[chp].Sep);
	/* Ecriture dans le fichier de sortie:				*/
	fprintf(ficout,	format, Dat);
	return Retour;
}                            
/****************************************************************************/
short	PadPrinDouble(TLectG *l, FILE *ficout, short elt)
{
	double	*pDonnees  = (double *)l->Data[elt];
	fprintf(ficout, "%015.2f%s",
		*pDonnees, l->FmtO[elt].Sep);
				
	return OK;
}
#if 0
/************************************************************************/
/************************************************************************/
int TSTMultiRequ(TObjRDBMS	*pGen)
{
	TFic1	*f1;		// Variables tests pour suivre les données
	Tldb1	*s1;		// de façon lisible
	TLectG	*ldb1, *ldb2, *lfic;


	// On crée 2 structures de lecture FETCH et on regarde si on est à
	// même de fetcher 2 curseurs avec la même connection
	ldb1 = new TLectB(
		pGen->CurCon(),						// Connexion
		pGen,								// Infos Gen
		"SELECT ENAME, DEPTNO FROM EMP \
		ORDER BY deptno",					// Texte requête
		"RqEmp",							// Nom Source
		4									// Taille Buff
	);
	while (ldb1->FetchOrRead() == OK){
		s1	=	(Tldb1 *)ldb1->Data;
		
	};

	ldb2 = new TLectB(
		pGen->CurCon(),						// Connexion
		pGen,								// Infos Gen
		"SELECT * FROM DEPT \
		ORDER BY deptno",					// Texte requête
		"RqDept",							// Nom Source
		2									// Taille Buff
	);


	lfic = new TLectF(
		"C:\\MSDEV\\Projects\\OCIdvpt\\fictst.dat",
		pGen,								// Infos Gen
		4,									// Nb Chp In
		4,									// Nb Chps
		FmtIFic,							// Tableau Format
		1,									// Nb lignes Head
		"F1",								// Nom Source
		"r",
		DELSPACBEG|	// Options:	ignore ' '	AVANT
		DELSPACEND|	//			ignore ' '	APRES
		IGNORECASE	//			ignore		CASSE
	);

	char rq1[400];
	strcpy(rq1, "INSERT INTO DEPT2(DEPTNO,DNAME,LOC)VALUES(:F1#DEPTNO, :F1#DNAME, :F1#LOC)");
	TLectB *lins;
	lins = new TLectB(
		pGen->CurCon(),						// Connexion
		pGen,								// Infos Gen
		rq1,								// Texte requête
		"RqIns",							// Nom Source
		2									// Taille Buff
	);

/*	while (lfic->FetchOrRead() == OK){
		;
	}*/

	// TEST d'une SYNCHRO entre 2 objets de lecture
	// sur 1 seul champ: "deptno" en automatique
	short nsrc = 2, nchp = 2;

	TSynchro *sync	=	new TSynchro(
		pGen,
		nsrc,		// Nombre sources à synchroniser
		nchp,		// Nombres champs de clé de synchro
		DELSPACBEG|	// Options:	ignore ' '	AVANT
		DELSPACEND|	//			ignore ' '	APRES
		IGNORECASE,	//			ignore		CASSE
		lfic,
		ldb2,
		"deptno",
		"dname");

	// Nombre d'évènements à surveiller: ICI deux:
	// - Synchronisés
	// - 2nde source absente de 1ère (2 not exists in 1)
	sync->NEvts		=	2;

	// Tableau de NEvts éléments {(Evènements, Action)...}
	sync->Events	=	EVN;

	// Initialisation de la synchro
	sync->SyncInit();

	// Boucle de synchro
	while (sync->Synchronize() == OK){
		f1	=	(TFic1 *)lfic->Data;
	}
	// vider buffer
	lins->UtiWrite(-1, lfic->status);

	// Test lecture simultanée
	while (ldb1->FetchOrRead() == OK){
		//while (ldb2->FetchOrRead() == OK);
	}

	// Conclusion: on arrive bien à FETCHER 2 curseur avec la même
	// connexion
	// Il nous reste donc à écrire la fonction FetchData() et ReadLine
	// pour les remplissage de structures
	// En utilisant les FOMRATS FMTI qui pour l'instant sont NULLS.

	// Remarque:
	// Les objets de classe TLectB sont référencés 2 fois:
	// - 1 fois dans la liste des TCursor: 'pGen->commands'
	// - 1 fois dans la liste des TLectG : 'pGen->TbLect'
	// Les objets de classe TLectF ne sont référencés que 1 fois dans le
	// Container 'pGen->TbLect'
	// Ceci explique que lorsque l'on fait les deletes suivants, les objets ne sont
	// pas totalement supprimés et qu'il faut attendre la destruction de l'objet
	// Application TObjRDBMS, pour qu'en détruisant les containers, les objets
	// soient "réélement" détruits complètement.
	delete ldb1;
	delete ldb2;
	delete lfic;
	return 0;
}
//////////////////////////////////////////////////////////////////////////////
// Méthode de tri externe pour trier de gros fichiers (le plus souvent mais	//
// on peut trier aussi des tables).											//
//																			//
// Paramètres en entrée:													//
// - 'nsupport':  nombre de fichiers intermédiaires sur lesquels on est		//
//    susceptibles de stocker les monotonies intermédiaire. Les 'nsupports'	//
//    fichiers devraient dans l'idéal se situer sur des disques séparés et	//
//    parallèles afin d'optimiser le tri.									//
// - 'nmax'    : nombre maximum d'éléments lus en une fois initialement.	//
// - 'fluxout' : Objet de lecture/écriture qui dans le cas présent est un	//
//    objet d'écriture, qui servira à écrire le fichier trié "résultat" (ou	//
//    la table résultat dans le cas d'un tri SGBD).							//
//																			//
// L'algorithme fonctionne de la façon suivante:							//
// - On tente de lire 'nmax' lignes du fichier (table), gràce à la fonction	//
//   ReadSortO, qui lit les éléments de la clé composite ainsi que			//
//   l'adresse de la ligne (qui permet de l'identifier sans ambigïté). Ces	//
//   éléments sont triés dans un TAS, ce qui fait que pour trouver le plus	//
//   petit, il suffit de prendre le 1er figurant dans le tas.				//
// - Initialement, aucun de objets n'est marqué, ce qui fait qu'ils sont	//
//   tous candidats pour devenir le 1er élément de la monotonie à suivre.	//
// - A chaque "tour", on "sort" le + petit élément non marqué c'est à dire	//
//   figurant dans le TAS: en effet, lorsque un élément devient marqué, on	//
//   fait en sorte qu'il figure dans la liste générale des lignes chargées	//
//   en mémoire 'mtb->LstLig', mais pas dans le TAS AVL. Ainsi, on est sûrs	//
//   que le + petit élément non marqué est le + petit élément du TAS.		//
// - Ce plus petit élément est donc "sorti". "Sortir" signifie qu'on l'écrit//
//   * Dans la monotonie courrante si 'EltPrec' est non NULL (la monotonie	//
//     est entamée.															//
//   * Dans une monotonie nouvelle, que l'on créee au préalable (en			//
//     changeant au passage de support de façon cyclique), puis dans		//
//     laquelle on écrit cet élément à sortir.								//
//   * Puis on détruit cet élément à la fois de la liste générale mais aussi//
//     du TAS AVL.															//
// - Si il n'existe plus de + petit, cela signifie que tous les éléments	//
//   ont été marqués et sont donc sortis du TAS et dans ce cas la monotonie	//
//   en cours de construction se termine:									//
//   * On la ferme donc.													//
//   * On "démarque" tous les élément encore présent dans la liste, ce qui	//
//     revient à réinsérer la TList 'mtb->LstLig' dans le TAS.				//
// - A chaque tour:															//
//   après avoir sorti un élément, on lit un élément suivant:				//
//   On compare alors sa clé à l'élément de départ (le + petit) de la		//
//   monotonie en cours. Là on a 2 cas:										//
//   * l'élément lu est > au + petit de la monotonie: dans ce cas il ne		//
//     doit pas être marqué, ce qui signifie en d'autres termes que l'on	//
//     l'insère à la fois dans la liste LstLig et dans l'arbre AVL.			//
//   * l'élement lu est <= ua + petit de la monotonie. Dans ce cas, il doit	//
//     être marqué, ce qui signifie qu'on l'insère dans la liste générale	//
//     'LstLig', MAIS pas dans l'AVL.										//
//																			//
// Lorsqu'il n'y a plus d'éléments non marqués et que la lecture de			//
// l'élément suivant renvoie FIN. C'est alors que l'on est arrivé à la fin	//
// du fichier. Dans ce cas on clôt la dernière monotonie et on passera à la	//
// phase INTERCLASSEMENT de l'algorithme, dernière phase du tri externe.	//
//////////////////////////////////////////////////////////////////////////////
#define		SORTDIR		"C:\\MSDEV\\PROJECTS\\Souris2DBMS\\"
short TLectG :: ExternalSort(short nsupport, TLectG *fluxout, long nmax)
{
	TMemTable	*mtb = NULL;
	short	fin = 0;
	short	Retour;
	long	curlng = nmax;
	char	**Supports;
	FILE	**SupportF, *Fout;
	TKeyObj	*out	=	NULL;

	// La 1ère fois on tente de lire nmax éléments
	// Les 'nmax' lignes ont été lues et sont triées dans le TAS initial
	// représenté pas l'arbre binaire de recherche AVL 'mt->Idx'.
	// Ces lignes sont triées par rapport à DEPTNO ASC et DNAME DESC,
	// dont la clé est contenue dans un objet de classe TCompositeKey.
	Retour	= ReadSortO(out, &mtb, nmax, "DEPTNO", 1, "DNAME", 0, NULL);
	if (Retour == KO) return KO;
	// Récupérer la valeur du + petit pour initialiser MinMonoto:
	// Cette valeur, après la 1ère lecture des 'nmax' éléments, est simplement
	// la 1ère du TAS.
	TList	*LsNode	=	mtb->Idx->LsNode;
	long	navl	=	mtb->Idx->LsNode->Cardinal();
	// Si le TAS est vide c'est que le fichier est vide => on sort
	if (!navl) return Retour;


	// Allocation des noms de Supports:
	// Pour l'instant, on se sert que de noms de fichiers, mais par
	// la suite, on créera une méthode virtuelle qui permettra tantôt
	// de créer des Support "Fichiers", ou bien des Support "SGBD" selon
	// que l'on trie une source Curseur ou bien une source Fichier.
	// Cependant, il faut noter que si la possibilité existe, le tri de
	// tables ORACLE n'est pas vraiment intéressant, puisque ORACLE s'en
	// charge.
	Supports	=	(char **)calloc(nsupport, sizeof(char *));
	SupportF	=	(FILE **)calloc(nsupport, sizeof(FILE *));
	int		i;
	char	tampon[400];
	for (i = 0; i < nsupport; i++){
		// Génération automatique des fichiers temporaires de tri
		// au format SORTDIR\Fn01.tmp par exemple pour le fichier
		// temporaire de tri, support n°01
		sprintf(tampon, "%s%s%0.2d.tmp", SORTDIR, "Fn", i);
		Supports[i]	=	(char *)calloc(strlen(tampon)+1, sizeof(char));
		strcpy(Supports[i], tampon);
		SupportF[i]	=	fopen(Supports[i], "w");
	}
	// Ouverture du fichier de sortie pour le résultat du tri:
	// Là encore on ne gère que les fichiers pour l'instant
	// De plus le nom du fichier trié est arbitraire:
	sprintf(tampon, "%s%s.tri", SORTDIR, ReqName);
	Fout	=	fopen(tampon, "w");
	
	// On repositionne le nombre de lignes à lire dans la fonction ReadSortO
	// à 1 pour continuer en lisant les éléments un par un:
	curlng	=	1;
	short	cursup	=	0;	// n° du support courant, initialement à zéro
	long	nbc;


	while (!fin){
		// Choisir l'élément à sortir: c'est le + petit du TAS, donc
		// le 1er de la liste du TAS:
		out	=	(TKeyObj *)(((TAtom *)LsNode->GetFils())->fils);
		// "Sortir" l'élément, c'est l'écrire sur le support de la monotonie
		// courante, puis l'enlever à la fois de la liste globale 'LstLig'
		// et de l'arbre AVL:

		// 1: écriture sur le support courant SupportF[cursup]:

		if (cursup < nsupport-1){
			// On incrémente le n° de support
			cursup++;
		}else{
			// On repasse au support n° 0
		}

		// Lecture d'un nouvel élement pour remplacer celui que l'on vient
		// de sortir:
		Retour	= ReadSortO(out, &mtb, curlng, "DEPTNO", 1, "DNAME", 0, NULL);
		if (Retour != OK){
			// Si la fonction ReadSortO n'a pas réussi à lire un élément
			// suivant, c'est qu'on est arrivé à la fin du fichier (ou de
			// la table). Dans ce cas, on positionne le flag de fin à
			// VRAI, soit la valeur 1.
			fin	=	1;
		}
		mtb->Idx->DelKey(out->ValKey);
		// A vérifier si le delete 'out' va bien effacer à la fois
		// l'objet lui-même, mais aussi les références restante
		// c'est à dire les récipients (TAtom ou autres) des containers.

		// Remarque: l'effacement de 'out', efface bien le fils du TAtom
		// mais ne détruit pas le TAtom lui même en diminuant la liste
		// mère. Du coup, il faudrait efface le TAtom père de 'out' et
		// non 'out'. Cependant, il serait bon de voir pourquoi ce n'est
		// pas possible car lorsque l'on demande à détruire un TContenu
		// dérivé, et si il ne figure que dans un container (ou plutôt
		// que dans une cellule, la cellule devrait être détruite et
		// le container la possédant réduit !!??
		delete out;

		// Tester le nombre de clés non marquées, car si il n'y en a plus,
		// c'est que l'arbre est vide et que l'on est arrivés ne fin de
		// monotonie et on doit alors démarquer l'ensemble des éléments
		// de la liste globale:
		nbc	=	LsNode->Cardinal();
		if (!nbc){
			// Recharger le tas avec l'ensemble de la liste 'LstLig'
			for (i = 0; i < mtb->LstLig->Cardinal(); i++){
				mtb->Idx->InsKey((TKeyObj *)(&((*mtb->LstLig)[i])));
			}
		}
	}
	// Fermeture des Fichiers de supports
	for (i = 0; i < nsupport; i++){
		fclose(SupportF[i]);
		free(Supports[i]);
	}
	// Fermeture du fichier résultat:
	fclose(Fout);

	// Libération des tableaux de pointeurs:
	free(SupportF);
	free(Supports);
	delete mtb;
	return OK;
}

//////////////////////////////////////////////////////////////////////////////
// Test simple d'une Synchro entre:											//
// - Un fichier d'une part, ordonné sur le champ 'deptno'.					//
// - Un SELECT d'autre part sur la Table DEPT2 des départements (table test	//
//   de la base ORACLE ORCL), ordonné par 'deptno' qui est sa clé primaire.	//
//																			//
// En cas de Synchro, on effectue une mise à jour (UPDATE) dans la table	//
// DEPT2.																	//
// Dans le cas où la ligne est présetne dans le fichier MAIS pas dans la	//
// table, on fait un INSERT dans DEPT2.										//
//////////////////////////////////////////////////////////////////////////////
int Test_Synchro(TObjRDBMS	*pGen)
{
	TFic1	*f1;			// Variables tests pour suivre les données
	Tldb1	*s1;			// de façon lisible

	TLectG	*lins,
			*lupd,
			*ldbs,
			*lfic;


	// Ouverture du fichier de TEST pour verifier le fonctionnement
	// de la lecture Bufferisée de la classe TFichier.
	// Puis lecture répétée jusqu'à la fin du fichier.
	TFichier	*ftst	=	new TFichier("C:\\MSDEV\\Projects\\OCIdvpt\\fictst.dat", TRUE, "r", 50, 1);
	char		st1[500], *st2;
	while (st2 = ftst->Fgets(st1, 400)){
	}
	delete ftst;
	// Enlever ce bout de code précédent lorsque l'on sera sûrs du bon
	// fonctionnement de la lecture bufferisée

	
	// Création de la source DB Select pour chargement en Table Mémoire
	TLectB *ldbm = new TLectB(
		pGen->CurCon(),							// Connexion
		pGen,									// Infos Gen
		"SELECT * FROM DEPT2 ORDER BY deptno",	// Texte requête
		"RqDept",								// Nom Source
		2										// Taille Buff
	);
	TMemTable *mtb = ldbm->LoadTable(/*MEMVOID*/ MEMOBJE, "DEPTNO", "DNAME", NULL);
	TList *found =	mtb->FindLine(FALSE, 2, "deptno", 21, "DNAME", "DEPATEMENT 3.");
	delete found;
	found =	mtb->FindLine(TRUE,  2, "deptno", 21, "DNAME", "SALES");
	delete found;
	delete mtb;
	delete ldbm;

	// Création de la source DB Select de la synchro:
	ldbs = new TLectB(
		pGen->CurCon(),							// Connexion
		pGen,									// Infos Gen
		"SELECT * FROM DEPT2 ORDER BY deptno",	// Texte requête
		"RqDept",								// Nom Source
		2										// Taille Buff
	);
	if (pGen->GetErr()) return KO;

	// Création de la source FIC de la synchro:
	lfic = new TLectF(
		"C:\\MSDEV\\Projects\\OCIdvpt\\fictst.dat",
		pGen,									// Infos Gen
		4,										// Nb Chp In
		4,										// Nb Chps
		FmtIFic,								// Tableau Format
		1,										// Nb lignes Head
		"F1",									// Nom Source
		"r",
		DELSPACBEG|								// Options:	ignore ' '	AVANT
		DELSPACEND|								//			ignore ' '	APRES
		IGNORECASE								//			ignore		CASSE
	);
	if (pGen->GetErr()) return KO;


	// Test de lecture initiale de clés de tri externe par paquets de 2
	// avec tri sur DEPTNO (ASC) et DNAME (DESC)
	// Reste à écrire l'algorithme principal (enfin un bon bout est fait)
//	lfic->ExternalSort(3, (TLectG *)NULL, 2);

	// Remarque: il faut réinitialiser le fichier et le remettre au début
	// si l'on veut pourvoir le relire car il est en FIN après une 1ère
	// Test de chargement d'une table mémoire à l'aide d'un fichier et non
	// de la base:
	// On indexe sur 'deptno' et 'dname'
	// Puis on fait:
	// - une recherche avec deptno==21 ET dname==DEPATEMENT 3.
	// - une recerche avec deptno==21 OU dname==SALES
	mtb = lfic->LoadTable(/*MEMVOID*/ MEMOBJE, "DEPTNO", "DNAME", NULL);
	found =	mtb->FindLine(FALSE, 2, "deptno", 21, "DNAME", "DEPATEMENT 3.");
	delete found;
	found =	mtb->FindLine(TRUE,  2, "deptno", 21, "DNAME", "SALES");
	delete found;
	delete mtb;


	// Création de l'objet d'écriture INSERT:
	lins = new TLectB(
		pGen->CurCon(),							// Connexion
		pGen,									// Infos Gen
		"INSERT INTO DEPT2(DEPTNO,DNAME,LOC)VALUES(:F1#DEPTNO, :F1#DNAME, :F1#LOC)",
		"RqIns",								// Nom Source
		2										// Taille Buff
	);
	if (pGen->GetErr()) return KO;

	// Création de l'objet d'écriture UPDATE:
	lupd = new TLectB(
		pGen->CurCon(),							// Connexion
		pGen,									// Infos Gen
		"UPDATE DEPT2 SET LOC=:F1#LOC WHERE deptno=:F1#DEPTNO AND dname=:F1#DNAME",
		"RqUpd",								// Nom Source
		2										// Taille Buff
	);
	if (pGen->GetErr()) return KO;

	// Création objet SYNCHRO entre les objets lfic et ldbs et sur les champs
	// 'deptno', puis 'dname':
	short nsrc, nchp;
	TSynchro *sync	=	new TSynchro(
		pGen,
		nsrc = 2,			// Nombre sources à synchroniser
		nchp = 2,			// Nombres champs de clé de synchro
		DELSPACBEG|			// Options:	ignore ' '	AVANT
		DELSPACEND|			//			ignore ' '	APRES
		IGNORECASE,			//			ignore		CASSE
		lfic,
		ldbs,
		"deptno",
		"dname");
	if (pGen->GetErr()) return KO;

	// Nombre d'évènements à surveiller (ici 2):
	// - 1: les sources sont Synchronisés
	// - 2: la 1ère source (fichier) est absente de la 2nde (table)
	sync->NEvts		=	2;
	// Tableau de NEvts éléments {(Evènements, Action)...}
	sync->Events	=	EVN;
	// Initialisation de la synchro:
	sync->SyncInit();
	// Boucle de synchro:
	while (sync->Synchronize() == OK){
		f1	=	(TFic1  *)lfic->Data;
		s1	=	(Tldb1 *)ldbs->Data;
	}
	// vider buffers:
	lins->UtiWrite(-1, lfic->status);
	lupd->UtiWrite(-1, lfic->status);
	return OK;
}
//////////////////////////////////////////////////////////////////////////////
// CLASSE Application dédiée aux SGBD
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TObjRDBMS :: TObjRDBMS( )
{
	Connexis	=	new TList();
	Commands	=	new TList();
	TbLect		=	new	TList();
	ConCur		=	NULL;
	CurCsr		=	NULL;
	refsync		=	NULL;
}
//////////////////////////////////////////////////////////////////////////////
TObjRDBMS :: TObjRDBMS(TFichier *pLog, TFichier *pAno)
{
	Connexis	=	new TList();
	Commands	=	new TList();
	TbLect		=	new	TList();
	ConCur		=	NULL;
	CurCsr		=	NULL;
	refsync		=	NULL;
	Log			=	pLog;
	Ano			=	pAno;
	ErrCode		=	NONE;		// Pas d'erreur
	ErrLevel	=	NONE;
	ErrType		=	NONE;
}
//////////////////////////////////////////////////////////////////////////////
TObjRDBMS :: ~TObjRDBMS()
{
	if (refsync){
		delete refsync;
	}
	if (TbLect){
		// Efface les structures d'accès au SGBD lecture/écriture
		delete TbLect;
	}
	if (Commands){
		// Efface la liste des curseurs, ce qui effacera les curseurs eux-mêmes
		delete Commands;
	}
	if (Connexis){
		// Efface la liste des connexion, ce qui effacera les connections elles-mêmes
		delete Connexis;
	}
	Log->Write("\t\t\tCode Retour Objet ORACLE=%d\n", ErrCode);
}
//////////////////////////////////////////////////////////////////////////////
// Recherche la structure de lecture/écriture dont le nom (identifiant)		//
// correspond à 'lectname'.													//
// Si cette dernière est trouvée, on renvoie l'adresse de l'objet TLectG	//
// Dans le cas contraire on renvoie NULL.									//
//																			//
// Remarque: Objets de lecture/écriture, ainsi que les curseurs ou les		//
// connexions sont stockés dans des listes car à priori, on part du			//
// principe qu'il n'y en a pas beaucoup et que les recherches sont rapides.	//
// Cependant, il est envisageable, par la suite, et si l'on veut pouvoir	//
// gérer un grand nombre d'Objets TLectG dérivés au sein d'un même Objet	//
// TObjRDBMS, de gérer ces listes non sous forme de TList, mais sous forme	//
// d'arbres AVL ou encore d'arbres AB. On peut même, ce qui est une autre	//
// alternative, créer les Objets de classes TLectG dérivées comme étant des	//
// Objets Applicatif (TObjApp dérivés), qui seraient donc comme tous les	//
// objets TObjApp dérivés, gérés automatiquement avec un Arbre AVL indexé	//
// par Id numérique et par Id caractères (le nom).							//
// Dasn ce cas l'accès à un objet de classe TLectG dérivée serait			//
// instantané et ceci, même si il en existe un grand nombre.				//
//																			//
// Pour l'instant, on se contente de faire une recherche "linéaire" dans	//
// la TList: 'TbLect'.														//
//																			//
//////////////////////////////////////////////////////////////////////////////
TLectG	*TObjRDBMS :: FindLectG(char *lectname)
{
	TLectG		*li;
	TContenu	*ci;
	long	n	=	TbLect->Cardinal();
	long	i;

	for (i = 0; i < n; i++){
		ci	=	TbLect->GotObj(i);
		li	=	(TLectG *)((TLectF *)ci);
		if (li){
			if (!strcmp(li->ReqName, lectname)){
				return li;
			}
		}
	}
	return NULL;	// 'lectname' non trouvé dans la liste
}
#endif
//////////////////////////////////////////////////////////////////////////////
// Ajout d'une connexion "cnx" à la liste GLOBALE des connexions de l'application
// La connexion doit déjà être créée et initialisée.
// Celle-ci devient par ailleurs, la "connexion courante" ou "active"
//////////////////////////////////////////////////////////////////////////////
short TObjRDBMS :: AddCnx(TConnection *cnx)
{
	if (cnx){
		Connexis->Append(new TAtom(cnx));
		ConCur	=	cnx;
		return OK;
	}
	return KO;
}
//////////////////////////////////////////////////////////////////////////////
// Ajout d'un TCursor à la liste générale des Curseurs. Le curseur doit avoir
// été créé AVANT.
//////////////////////////////////////////////////////////////////////////////
short TObjRDBMS :: AddCursor(TCursor *cur)
{
	// Il faut que le curseur soit ouvert car sinon il n'a pas de
	// connexion associée. Si il n'est pas ouvert, on l'ouvre avec la
	// dernière connexion ouverte.
	if (cur){
		if (!cur->IsOpened()){
			// Curseur non ouvert => OUVERTURE en association avec la
			// Connexion "courrante" si toutefois il en existe une.
			if (ConCur){
				cur->open(ConCur);
			}else{
				return KO;
			}
		}
		// Ajout du curseur à la liste générale des curseurs de l'APPLI
		Commands->Append(new TAtom(cur));
		// Lier la connexion correspondante et le curseur
		// Si la connexion est déjà présente dans la liste,
		// on ne l'ajoute pas: le curseur se contentera de référer
		// une fois de plus une des connexions de la liste.
		// En effet, contrairement au module développé en PRO*C, ou
		// on a un lien Contexte/Connexion/Curseur obligatoire pour
		// chaque requète indépendante, en OCI, on peut plus facilement
		// envisager de multiples Curseurs associés à la même Connexion.
		// D'un point de vue "performances", si l'on raisonne dans le cadre
		// d'une APPLI MULTI-THREADED et d'une version d'ORACLE-SERVER de
		// type "PARALLEL SERVER", il peut être avantageux d'avoir une
		// tâche différente pour chaque Curseur, qui ainsi pourraient
		// "tourner" simultanéement, en attaquant des disques différents.
		// Cependant, le fait de pouvoir garder plusieurs Curseurs différents
		// actifs et liés à la même Connexion est un +.
		TConnection	*conn	=	cur->GetCnx();
		if (conn){
			TContenu*	cnxi	=	Connexis->GetObjWhere(conn);
			if (!cnxi){
				// Si la connexion du curseur n'est pas déjà dans la liste
				// générale des connexions par exemple car l'utilisateur a créé
				// la connexiuon et l'a lié au curseur sans s'occuper de rescencer
				// la connexion alors, on la répertorie
				Connexis->Append(new TAtom(conn));
			}
		}
		CurCsr	=	cur;
		return OK;
	}
	return KO;

}
//////////////////////////////////////////////////////////////////////////////
// Crée une nouvelle connexion et la défini comme connexion "courrante".
// Il faut l'associer à un curseur après si nécessaire.
//////////////////////////////////////////////////////////////////////////////
short TObjRDBMS :: Connect(char *username, char *password, char *descriptor)
{
	sword	status;
	TConnection	*conn	=	new TConnection();
	status	=	conn->Connect(this, username, password, descriptor);

	if (status){
      conn->display_error(__FILE__, __LINE__);
      return(EXIT_FAILURE);
    }
	// Créer une nouvelle entrée pour la nouvelle connexion:
	Connexis->Append(new TAtom(conn));
	ConCur	=	conn;
	return 0;	// Ok
}
//////////////////////////////////////////////////////////////////////////////
TConnection *TObjRDBMS :: CurCon()
{
	return ConCur;
}
//////////////////////////////////////////////////////////////////////////////
TCursor *TObjRDBMS :: CurCur()
{
	return CurCsr;
}


/****************************************************************************/
/*	Supprime tous les blanc et tabuls avant et après la chaîne.				*/
/****************************************************************************/
char	*All_Trim(char	*st)
{
	char	*p = &st[strlen(st)-1];
	char	tampon[1500];
	while ((*p==' ')||(*p=='\t')) p--;
	*(p+1) = '\0';
	p = st;
	while ((*p==' ')||(*p=='\t')) {p++;};
	strcpy(tampon,  p);
	strcpy(st, tampon);
	return st;
}
//////////////////////////////////////////////////////////////////////////////
//	Supprime tous les RC/tabuls avant pendant et après la chaîne.			//
//	Et les remplace par des blancs											//
//////////////////////////////////////////////////////////////////////////////
char	*Sup_TBRC(char	*st)
{
	char	*pc;
	char	*pb	=	All_Trim(st);

	pc	=	pb;
	while (*pc!='\0'){
		if ((*pc=='\n') || (*pc=='\t')){
			*pc	=	' ';
		}
		pc++;
	}
	return pb;
}
//////////////////////////////////////////////////////////////////////////////
//	Supprime tous les blanc et tabuls avant pendant et après la chaîne.		//
//////////////////////////////////////////////////////////////////////////////
char	*Sup_Trim(char	*st)
{
	char	*pc;
	char	*pb	=	All_Trim(st);

	pc	=	pb;
	while (*pc!='\0'){
		if ((*pc!=' ') && (*pc!='\t')){
			*pb	=	*pc;
			pb++;
		}
		pc++;
	}
	*pb	=	*pc;
	return pb;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
char	*Upper(char	*st)
{
	char	*pc	=	st;
	while (*pc!='\0'){
		*pc	=	toupper(*pc);
		pc++;
	}
	return st;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
char	*Lower(char	*st)
{
	char	*pc	=	st;
	while (*pc!='\0'){
		*pc	=	tolower(*pc);
		pc++;
	}
	return st;
}



/****************************************************************************/
/* Cette fonction prend en entrée une chaîne avec des parenthèses imbriquées*/
/* et renvoie en sortie deux pointeurs:										*/
/* pc2: pointeur sur la parenthèse ")" la plus imbriquée et la plus à droite*/
/*      si plusieurs ")" sont au même niveau.								*/
/* pc1: pointeur sur la parenthèse "(" la plus imbriquée et la plus à droite*/
/*      si plusieurs "(" sont au même niveau.								*/
/****************************************************************************/
void SearchPPParent(char *st, char **pc1, char **pc2)
{
	char	*pc	=	&st[strlen(st)-1];	/* Pointe sur dernier car significatif	*/
	char	*pl = pc+1;					/* Pointe initialement sur un \0		*/
	short	niveau	=	0;
	short	nivmax	=	0;
	*pc1	=	NULL;
	*pc2	=	NULL;
	/* On part de la fin:		*/
	while (pc >= st){
		if (*pc == ')'){
			if ((*pl == ')') || (niveau == 0)){
				/* On a une ) alors qu'on avait déjà une ) précédement. Donc	*/
				/* on passe au niveau d'imbrication suppérieur.					*/
				niveau++;
				if (niveau > nivmax){
					/* Si le niveau atteint est le + grand atteint jusque la, on*/
					/* stocke *pc2 qui est la marque de droite du bloc à		*/
					/* conserver.												*/
					nivmax = niveau;
					*pc2	=	pc;
					*pc1	=	NULL;
				}
			}else if (*pl == '('){
				/* La ) suit une (, on reste donc au même niveau mais on entame	*/
				/* une nouvelle imbriquation. Du coup si le niveau courrant est	*/
				/* le plus imbriqué jusqu'à présent, on considère cette ( comme	*/
				/* étant la marque de début du bloc le + imbriqué.				*/
				/* Le niveau maxi ne bouge pas, mais la marque de gauche est	*/
				/* posée.														*/
				if ((niveau == nivmax) && (!(*pc1))) *pc1	=	pl;
			}
			pl = pc;
		}else if (*pc == '('){
			/* On rencontre une fermeture de bloc:		*/
			if (*pl == ')'){
				/* Si la fois précédente oin avait eu une ouverture de bloc, on	*/
				/* reste au même niveau et on a delimité un bloc:				*/
				if ((niveau == nivmax) && (!(*pc1))) *pc1	=	pc;
			}else if (*pl == '('){
				/* On a une fermeture de bloc qui suit une autre fermeture de	*/
				/* bloc=> le niveau descend donc:								*/
				niveau--;
			}
			pl = pc;
		}
		pc--;
	}
	if (!(*pc1)) *pc1 = &st[0];
	if (!(*pc2)) *pc2 = &st[strlen(st)-1];

	/* Normalement, en sortie, on a *pc1 = marque de début du bloc le + imbriqué*/
	/* et *pc2 est la marque de fin de bloc le plus imbriqué:					*/
	/* Remarque: si le compteur de niveau est différent de 0 à la sortie, c'est	*/
	/* que les parenthèses ne sont pas appariées.								*/

}

//////////////////////////////////////////////////////////////////////////////
// IDSIZE est le nombre de caractères sur lesquels sont codés les Id des	//
// variables de l'arbre syntaxique. exemple: Id=01, 02..					//
// Si l'on veut pouvoir faire des tests plus profond, on pourrait coder		//
// les Id (qui sont des numériques stockés sur un nombre fixe de caractères,//
// exemple:'03', '02', '11' ...) sur 3 caractères ce qui permettrait jusqu	//
// à 999 variables intérmédiares de test.									//
// A priori, 2 suffisent.													//
//////////////////////////////////////////////////////////////////////////////
#define IDSIZE	2


//////////////////////////////////////////////////////////////////////////////
// Si le nom de la structure "Source" est défini:							//
// - recherche de la source corespondante, et mettre à jour poslect de la	//
//   BindVariable, ainsi que la position dans la structure source de cette	//
//   Bind.																	//
// Si aucun nom n'est défini, on recherche la 1ère Source possédant ce nom	//
// de champ, et c'est celle-ci qui devient la source.						//
// REMARQUE: cette fonction peut s'appliquer aussi bien à une variable de	//
// type UTI_TYPO, si on veut configurer une BindVariable d'écriture, que de	//
// type UTI_TYPI, si il s'agit de configurer une variable "caculée" qui se	//
// rapporte à une autre variable d'une autre source.						//
//////////////////////////////////////////////////////////////////////////////
int TObjRDBMS :: ConfigBindVar(UTI_TYPO *typo, char *LectName)
{
	short	src, i;
	TLectG	*pl;
	long	nlect	=	TbLect->Cardinal();

	for (src = 0; src < nlect; src++){
		// Le CAST suivant est un peu compliqué mais inévitable:
		// En effet, un TLectG ne peut pas être récupéré via un
		// TContenu*, car seuls les TLectF et TLectB sont des TContenu
		// dérivés. D'où le transtypage qui passe par un TLectF, que l'objet
		// soit ou non un TLectF (on aurait aussi bien pû mettre TLectB)
		pl	=	(TLectG *)((TLectF *)TbLect->GotObj(src));
		if  ((pl) && ((!stricmp(pl->ReqName, LectName)) || (!strlen(LectName)))
			){
			// On a identifié la source:
			// On recherche le champ de nom correspondant dans la source
			// Rem: si le nom de la source est vide, on s'arrête au 1er
			// champ de la 1ere source dont le nom correspond:
			// d'où le OR strlen(LectName)==0.
			for (i = 0; i < pl->Nchp; i++){
				if (!stricmp(typo->Name, pl->FmtI[i].Name)){
					// Le champ est trouvé dans la souce indiquée=> OK
					// On stocke alors les informations permettant d'accéder
					// au tampon des données "SOURCES"
					typo->posO		=	i;					// position du champ source
					typo->poslect	=	pl->poslect;		// position de l'objet source
					typo->Type		=	pl->FmtI[i].Type;	// type de la source
					// Calcul de la taille en octets du champ "source"
					// Comme la destination est sous forme de variables 'C', on modifie
					// la taille en fonction du type. En effet initialement, on a la
					// taille définie en caractères pour les fichiers, même s'il s'agit
					// de LONG ou de DOUBLE ...
					switch (typo->Type){
						case ORA_STR:
							// Remarque: lorsque l'on déclare la structure du fichier
							// en entrée, la taille de chaque champ .Lng NE DOIT PAS
							// TENIR COMPTE du \0. Dans ce cas on doit l'ajouter au
							// champ de sortie UNIQUEMENT pour les fichiers !!
							// En effet, pour les fichiers, si on a lecture sans
							// separateurs, il ne faut pas que la taille lue soit +1
							// Par contre pour les FETCH, on alloue un caractere de +
							// dans le buffer en prévision du \0
							if (pl->TypeLecture == FICHI){
								typo->Lng		=	pl->FmtI[i].Lng + 1;
							}else{
								typo->Lng		=	pl->FmtI[i].Lng;
							}
						break;
						case ORA_INT:
							typo->Lng		=	sizeof(long);
						break;
						case ORA_FLO:
							typo->Lng		=	sizeof(double);
						break;
						default:
							SetErr("File:%s line:%d Type inconnu\n", __FILE__, __LINE__);
							return KO;
						break;
					}
					return OK;
				}
			}
			// Non trouvé alors que la source indiquée existe=>Erreur:
			// Sauf si il n'y a pas de préfixe, auquel cas on ne sort pas
			// en erreur, mais on continue à la recherche dans les sources
			// suivantes
			// MAIS ATTENTION !, on pourrait tomber sur la mauvaise source
			if (strlen(LectName)){
				SetErr(
					"Erreur file:%s line:%d Bind(%s) non indentifiable dans source spécifiée(%s)\n",
					__FILE__, __LINE__,
					typo->Name,
					LectName);
				return KO;
			}
		}
		// On continue à la recherche du nonm de la source :
	}
	SetErr(
		"Erreur file:%s line:%d Bind(%s) non indentifiable dans aucune source\n",
		__FILE__, __LINE__,
		typo->Name);

	return KO;
}


//////////////////////////////////////////////////////////////////////////////
// Fonction d'analyse d'une chaîne quelquonque de condition vérifiant la	//
// SYNTAXE des fichier CTL (SQLLOADER).										//
// La chaîne est au format ( ( (x)='vv' OR (y)='zz') AND (() or ()) ... )	//
// On peut avoir n'importe quel niveau d'imbriquation.						//
// En entrée on a la chaîne. En sortie on a une arborescence syntaxique qui	//
// sera utilisée pour tester si la condition est vérifiée au momment de		//
// l'exécution, c'est à dire lorsque l'on sera en posséssion de la chaîne	//
// particulière.															//
//////////////////////////////////////////////////////////////////////////////
When *TObjRDBMS ::SyntaxAnalyze(char	*instruc, int line)
{
	char	*pc1=NULL,
			*pc2=NULL,
			*pc,
			*pb,
			*px,
			syntagme[100],
			tmp[20],
			*pop,
			op;
	When	*tbnode[50],
			*racine=NULL;

	short	nbnode	=	0,
			indice,
			i1,	i2;

	// Enlever tous les blancs de l'expression parenthèsée:
	Sup_Trim(instruc);
	// la mettre en majuscules
	Upper(instruc);

	while (1){
		// recherche de la sous-chaîne parenthèse la plus imbriquée
		// dans la chaîne d'entrée:
		SearchPPParent(instruc, &pc1, &pc2);
		strncpy(syntagme, pc1, pc2-pc1+1);
		syntagme[pc2-pc1+1] = '\0';
		// Rechercher les opérateurs et opérandes de l'élément syntaxique	//
		// élémentaire: on ne recherche d'abord en priorité que les			//
		// logiques qui sont pour l'instant limités à "AND", "OR".			//
		// Si on ne trouve aucun de ces signes c'est qu'on est à dans les	//
		// parenthèses. En effet, les positions élémentaire ou nom de champs//
		// sont toujours entourés de parenthèses.
		// Dans l'expression WHEN ((3)='5' AND (2)='3'), (3) représente le	//
		// cactère n° 3 de la ligne d'entrée du fichier.					//
		// dans ce cas on crée un node [(2) '3'] avec pour fils gauche/droite//
		// et père à NULL. Ensuite, on remplace le "(2)='3'" par un caractère//
		// spécial (Id n° 01) dans la chaîne, qui permet d'identifier		//
		// l'indice du node	.												//
		// On obtient donc WHEN ((3)='5' AND '01') ou '01' est l'ID			//
		// représentant l'expression										//
		if ( (pop = strstr(syntagme, "<="))  || (pop = strstr(syntagme, ">=")) ||
			 (pop = strstr(syntagme, "<>"))  || (pop = strstr(syntagme, ">"))  ||
			 (pop = strstr(syntagme, "<"))   || (pop = strstr(syntagme, "=")) ){
			// Dans ce cas, on a "n°='X'
			// à gauche du = c'est l'indice du node dans le tableau
			// à droite du = c'est le caractère de test.
			// Copier l'opérateur:
			// px est le début de l'opérateur dans la chaîne pc1
			if (strstr(syntagme, "<=")){
				// On remplace les opérateur de plusieurs caractères comme '>=' '<=' '<>'
				// par des mono-caractères ayant la même signification. ']' équivaut
				// à >=
				op = ']';
				px = strchr(pc1, '<');
				*px	=	'\0'; px++;
			}else
			if (strstr(syntagme, ">=")){
				op = '[';
				px = strchr(pc1, '>');
				*px	=	'\0'; px++;
			}else
			if (strstr(syntagme, "<>")){
				op = '!';
				px = strchr(pc1, '<');
				*px	=	'\0'; px++;
			}else
			if (strstr(syntagme, "=")){
				op = '=';
				px = strchr(pc1, '=');
				*px	=	'\0';
			}else
			if (strstr(syntagme, "<")){
				op = '<';
				px = strchr(pc1, '<');
				*px	=	'\0';
			}else
			if (strstr(syntagme, ">")){
				op = '>';
				px = strchr(pc1, '>');
				*px	=	'\0';
			}
			*pop	=	'\0';
			pc = pop - IDSIZE;
			indice	=	atoi(pc);
			tbnode[indice]->Operator = op;
			pc		=	strchr(pop+1, '\'');
			if (!pc){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return NULL;
			}
			pb		=	strchr(pc+1, '\'');
			if (!pb){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return NULL;
			}
			// Entre pc et pb on a la constante:
			*pb = '\0';
			strcpy(tbnode[indice]->ValTst, pc+1);
			// Maintenant, le Node élémentaire (feuille terminale) est
			// renseignée, ainsi que l'operateur qui servira à comparaison
			// On supprimpe alors la partie n°='X' de la chaine, pour ne
			// laisser que le n° Id de node.
			pb	=	px+ strlen(tbnode[indice]->ValTst) + 3;
			sprintf(instruc, "%s%s", instruc, pb);

			// Si valtst possède une référence :Lect#column, on renseigne la
			// 2nde structure (UTI_TYPO):
			if (pb = strchr(tbnode[indice]->ValTst, '#')){
				// Extraire le nom de la structure de lecture:
				tbnode[indice]->TstVar.Name = pb+1;
				*pb = '\0';
				if (ConfigBindVar(
					&tbnode[indice]->TstVar,
					tbnode[indice]->ValTst+1) == KO){
					return NULL;
				}
			}
		}else if (pop	=	strstr(syntagme, "OR")){
			// Le syntagme est du type (Id1ORId2)
			// Extraire Id1 et Id2:
			if (syntagme[0] == '(') pc = &syntagme[1]; else pc = syntagme;
			strncpy(tmp, pc, pop-pc);
			tmp[pop-pc] = '\0';
			i1	=	atoi(tmp);
			strncpy(tmp, pop+2, IDSIZE);
			tmp[IDSIZE] = '\0';
			i2	=	atoi(tmp);
			// Créer un node PERE dont le fils gauche est Id1 et le fils droit
			// est Id2
			tbnode[nbnode]	=	(When *)calloc(1, sizeof(When));
			tbnode[nbnode]->filg	=	tbnode[i1];
			tbnode[nbnode]->fild	=	tbnode[i2];
			tbnode[i2]->pere		=	tbnode[nbnode];
			tbnode[i1]->pere		=	tbnode[nbnode];
			// Supprimer entièrement le syntagme et remplacer par Id résultant
			if ((*pc1 == '(') && (*(pop+IDSIZE+2) == ')')){
				// On a (XXorYY) donc une expression entre parenthèses:
				// Les () devront disparaître après évaluation:
				*pc1 = '\0'; pop++;
			}else if (*pc1 == '('){
				// On a (XXorYYorZZ) donc +d'une expression entre parenthèses:
				// Les () ne devront PAS disparaître après évaluation, car au tour
				// suivant on devra retrouver le syntagme (XXorNN) avec NN résultat
				// de YYorZZ
				*(pc1+1) = '\0';
			}else{
				// On a XXorYY... donc pas de parenthèses:
				*pc1 = '\0';
			}
			sprintf(instruc, "%s%0.2d%s%s", instruc, nbnode, pop+IDSIZE+2, pc2+1);
			// Renseigner le type d'opération liant les 2 operandes:
			strcpy(tbnode[nbnode]->op, "OR");
			nbnode++;
		}else if (pop = strstr(syntagme, "AND")){
			// Le syntagme est du type (Id1ORId2)
			// Extraire Id1 et Id2:
			if (syntagme[0] == '(') pc = &syntagme[1]; else pc = syntagme;
			strncpy(tmp, pc, pop-pc);
			tmp[pop-pc] = '\0';
			i1	=	atoi(tmp);
			strncpy(tmp, pop+3,IDSIZE);
			tmp[IDSIZE] = '\0';
			i2	=	atoi(tmp);
			// Créer un node PERE dont le fils gauche est Id1 et le fils droit
			// est Id2:
			tbnode[nbnode]	=	(When *)calloc(1, sizeof(When));
			tbnode[nbnode]->filg	=	tbnode[i1];
			tbnode[nbnode]->fild	=	tbnode[i2];
			tbnode[i2]->pere		=	tbnode[nbnode];
			tbnode[i1]->pere		=	tbnode[nbnode];
			// Supprimer entièrement le syntagme et remplacer par indice nbnode
			if ((*pc1 == '(') && (*(pop+3+IDSIZE) == ')')){
				*pc1 = '\0'; pop++;
			}else if (*pc1 == '('){
				// On a (XXandYYandZZ) donc +d'une expression entre parenthèses:
				// Les () ne devront PAS disparaître après évaluation:
				*(pc1+1) = '\0';
			}else{
				// On a XXandYY... donc pas de parenthèses:
				*pc1 = '\0';
			}
			sprintf(instruc, "%s%0.2d%s%s", instruc, nbnode, pop+3+IDSIZE, pc2+1);
			// Renseigner le type d'opération liant les 2 operandes:
			strcpy(tbnode[nbnode]->op, "AND");
			nbnode++;
		}else{
			// On crée un objet de type When: Extraction du n° de caractère ou
			// nom de champ, soit, ce qui estentre les ().
			pb	=	strchr(syntagme, '(');
			pc	=	strchr(syntagme, ')');
			if ((!pc) || (!pb)){
				SetErr("Erreur CTL line:%d (ou) manquante\n", line);
				return NULL;
			}
			strncpy(tmp, pb+1, pc-pb-1);
			tmp[pc-pb-1] = '\0';
			tbnode[nbnode]	=	(When *)calloc(1, sizeof(When));

			if (px = strchr(pb+1, '#')){
				// On a pas l'indice de caractère de test ou le nom
				// d'un champ entre les (), mais une expression de
				// bind var du type :Name#Column.
				// On est dans ce cas pas dans le cadre d'un Loader
				// Mais d'un arbre syntaxique de condition pour une
				// règle de gestion.

				// Extraire le nom de la structure de lecture:
				*pc = '\0';
				strcpy(tbnode[nbnode]->NomChp, px+1);
				*px = '\0';
				tbnode[nbnode]->PosVar.Name = tbnode[nbnode]->NomChp;
				if (ConfigBindVar(&tbnode[nbnode]->PosVar, pb+2) == KO){
					return NULL;
				}
				// On comparera dans la RG, un champs:
				// - avec un champ, si TstVar->Name != NULL et
				// - avec la constante sinon:
				tbnode[nbnode]->TypPos	=	FIELDSNAMES;
			}else {
				// La tmp est le nom ou l'indice caractère du TEST:
				tbnode[nbnode]->PosTst	=	atoi(tmp);
			}
			// Remplacer la chaîne "(i)" par le n° de node:
			sprintf(tmp, "%0.2d", nbnode);
			*pc1	=	'\0';
			sprintf(instruc, "%s%s%s", instruc, tmp, pc2+1);
			// incrémenter le nombre de nodes:
			nbnode++;
		}
		if (strlen(instruc) == 2){
			racine	=	tbnode[nbnode-1];
			break;
		}
	}
	return racine;
}

//////////////////////////////////////////////////////////////////////////////
// Exemple de CALLBACK de WHEN CLAUSE.										//
// Cette fonction est le "Call-Back" par défaut pour les Filtres de niveau	//
// "Ligne de fichier".														//
// Par défaut, simplement, on regarde si l'évaluation de la condition		//
// définie (et compilée) dans l'arbre syntaxique TreeCond à l'aide de la	//
// dernière lecture de la ligne du fichier et VRAIE ou NON.					//
// Si l'évaluation est VRAIE, ou bien encore, si aucun arbre syntaxique		//
// n'est défini, c'est que l'on doit conserver cette ligne et en tenir		//
// compte. En d'autres termes, cela signifie que lors de l'écriture			//
// suivante, la donnée sera écrite.											//
// Dans le cas contraire, c'est à dire si l'arbre syntaxique est défini et	//
// que la dernière évaluation de la ligne du fichier a débouché sur FAUX,	//
// alors, à l'écriture de la donnée (dans la fonction CopyDatToBind), on	//
// sotira sans tenir compte de cette ligne qui sera ainsi "filtrée".		//
//																			//
// Si le programmeur désire mettre en place un système de filtre particulier//
// et différent du présetn méchanisme, il lui suffira de définir une autre	//
// fonction de "Call-Back", inspirée de la présente et avec le même			//
// prototype, qui retournera YES ou NO en fonction du désir de tenir compte	//
// ou non de la dernière ligne lue.											//
// Dans ce cas il devra, en plus de l'écriture d'une fonction de "Call-Back"//
// informer le système que le filtre est effectué par sa fonction et non pas//
// par le "Call-Back" par défaut. Pour cela, il suffit de modifier le membre//
// TLectG->WHEN et le faire pointer sur la nouvelle fonction de CallBack".	//
//////////////////////////////////////////////////////////////////////////////
short	StdWhen(TLectG *to, short evnS)
{
	// Si on a pas de racine d'expression logique de test
	// on doit toujours retenir la ligne:
	if (!to->CTLLink->TreeCond){
		return YES;
	}
	// SQLLoader:
	if (to->CTLLink->TreeCond->verified == 0){
		return NO;
	}
	return	YES;
}
//////////////////////////////////////////////////////////////////////////////
// Fonction effectuant un SQLLOader compatible avec celui d'ORACLE:			//
// L'avantage est que l'on pourra effectuer des chargements au sein du même	//
// exécutable, ce qui simplifiera grandement les programme car cela évitera	//
// de mettre les SQLLOAD dans les fichier de commandes .COM.				//
// Cela permetttra de n'avoir qu'un exécutable. De plus, si l'on veut faire	//
// en sorte de créer de nouvelles fonctionnalités au LOADER cela sera		//
// possible contrairement au LOADER ORACLE qui est figé.					//
// ENFIN, ce Loader est plus rapide que le LOADER ORACLE, sauf en mode		//
// "direct path". Il faudra se renseigner pour voir si le mode "direct path"//
// est accessible aux programmes OCI.										//
// L'avantage sera AUSSI que l'on pourra créer un mode de chargement APPEND //
// Véritable, c'est à dire qui ne remplace pas les lignes ni ne tronque la	//
// table, MAIS ajoute les lignes non existantes et met à jour les lignes	//
// existantes par rapport à la clé primaire.								//
//																			//
// De plus, pour optimiser la vitesse de chargement des loader, on pourra	//
// automatiquement créer une sauvegarde des indexes, et contraintes en début//
// de traitement, puis détruire les indexs, et en fin de traitement, on		//
// recréera les indexs précédement détruits.								//
//////////////////////////////////////////////////////////////////////////////
short TObjRDBMS ::UtiSQLLoader(char	*ficctl, char *user, char *passwd,char *base, int SzBuf)
{
	UTI_TYPI	tbt[MAXWHEN];	// Tableau de stockage temporaire des définition
								// des formats de champs de fichier en entrée
	short		CodRet[MAXWHEN];
	int			nfin, Retcode;
	char		tamp[300],
				infile[200],
				badfile[200],
				discardfile[200],
				typeload[200],
				tablename[200],
				Sep[10], nomcol[30],
				stpos1[150],
				stpos2[150];
	char		reqtypload[200];

	char		req[STBIG];
	int			j,
				nbwhen = 0,
				t;

	FILE		*Dis = NULL,
				*Bad = NULL,
				*Fctl = NULL;
	int			line	=	0;
	int			col		=	0;
	int			step	=	0;
	int			nbchp	=	0;
	int			TypPos	=	NOSEPARATOR;
	int			pos1, pos2;
	char		*pc, * pb;
	short		Retour	=	OK;
	When		*TreeCond = NULL;
	TLectF		*l1;
	TLectB		*wi;


	Trace(3, "LOADER: fichier CTL:%s\n", ficctl);
	strcpy(infile, "none");
	strcpy(discardfile, "none");
	strcpy(badfile, "none");
	strcpy(typeload, "INSERT");
	strcpy(Sep, "");

	// On crée la connexion demandée
	Connect(user, passwd, base);

	Fctl	=	fopen(ficctl, "r");
	if (!Fctl) return KO;
	
	while (fgets(tamp, 299, Fctl)){
		if (tamp[strlen(tamp)-1] == '\n') tamp[strlen(tamp)-1] = '\0';
		line++;
		// Mettre en majuscules:
		Upper(tamp);
		// 1: récupérer les infos INFILE,BADFILE,DISCARDFILE,REPLACE|TRUNCATE
		if (pc = strstr(tamp, "INFILE")){
			// INFILE: fichier de données en entrée
			pc+=strlen("INFILE");
			pc = strchr(pc, '\'');
			pc++;
			if (!pc){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return KO;
			}
			strcpy(infile, pc);
			pc = strchr(infile, '\'');
			if (!pc){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return KO;
			}
			*pc	=	'\0';
			// A ce point on a extrait le INFILE
			Trace(4, "CTL:Infile%s\n", infile);
		}
		if (pc = strstr(tamp, "BADFILE")){
			// BADFILE: fichier des lignes en erreur
			pc+=strlen("BADFILE");
			pc = strchr(pc, '\'');
			pc++;
			if (!pc){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return KO;
			}
			strcpy(badfile, pc);
			pc = strchr(badfile, '\'');
			if (!pc){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return KO;
			}
			*pc	=	'\0';
			// A ce point on a extrait le BADFILE
			Trace(4, "CTL:Badfile:%s\n", badfile);
		}
		if (pc = strstr(tamp, "DISCARDFILE")){
			// DISCARDFILE: fichier des lignes rejettées mais pas en erreur
			pc+=strlen("DISCARDFILE");
			pc = strchr(pc, '\'');
			pc++;
			if (!pc){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return KO;
			}
			strcpy(discardfile, pc);
			pc = strchr(discardfile, '\'');
			if (!pc){
				SetErr("Erreur CTL line:%d \' manquante\n", line);
				return KO;
			}
			*pc	=	'\0';
			// A ce point on a extrait le DISCARDFILE
			Trace(4, "CTL:Discardfile:%s\n", discardfile);
		}
		if (pc = strstr(tamp, "REPLACE")){
			// On note que le type de chargement est REPLACE, ainsi lorsque
			// on fera le load, on commencera par faire un DELETE
			strcpy(typeload, "REPLACE");
			Trace(4, "CTL:OPTION REPLACE\n");
		}else
		if (pc = strstr(tamp, "TRUNCATE")){
			// On note que le type de chargement est REPLACE, ainsi lorsque
			// on fera le load, on commencera par faire un TRUNCATE
			strcpy(typeload, "TRUNCATE");
			Trace(4, "CTL:OPTION TRUNCATE\n");
		}else
		if (pc = strstr(tamp, "INSERT")){
			// On note que le type de chargement est REPLACE, ainsi lorsque
			// on fera le load, on commencera par faire un TRUNCATE
			strcpy(typeload, "INSERT");
			Trace(4, "CTL:OPTION INSERT\n");
		}else
		if (pc = strstr(tamp, "APPEND")){
			// On note que le type de chargement est REPLACE, ainsi lorsque
			// on fera le load, on commencera par faire un TRUNCATE
			strcpy(typeload, "APPEND");
			Trace(4, "CTL:OPTION APPEND\n");
		}

		// ANALYSE de la clause INTO TABLE:
		// Une des multiples CLAUSES INTO possibles, determinant dans quelle
		// table seront chargées les données lorsqu'elles vérifient les critères
		// ennoncés.
		if (pc = strstr(tamp, "INTO TABLE")){
			// récupérer Table Destination
			pc+=strlen("INTO TABLE");
			while (*pc == ' ') pc++;

			// Si jamais on est pas en fin de ligne après le nom de la table
			// c'est qu'il y a une clause TERMINATED BY et le nom de table
			// doit être arrêté avant la fin de la chaîne pour ne pas déborder
			pb	=	strchr(pc+1, ' ');
			if (pb){
				strncpy(tablename, pc, pb-pc);
				tablename[pb-pc] = '\0';
			}else{
				strcpy(tablename, pc);
			}
			All_Trim(tablename);
			// A ce point on a extrait le nom de la table de la clause n°i
			// On va ensuite stocker les informations concernant chacune de
			// ces 'i' tables
			Trace(4, "CTL:Table:%s\n", tablename);
			// Maintenant, on doit trouver une CLAUSE WHEN, qui défini les
			// critères. Donc on positionne le step au niveau suivant=1.
			// Remarque: les critères sont facultatifs: il peut très bien ne
			// pas y avoir de clause WHEN si l'on veut tout charger sans
			// distinction.
			step++;
		}

		// Clause "FIELDS TERMINATED BY"
		// Après le INTO TABLE, on peut avoir "Fields Terminated By "Sep",
		// lorsque l'on a des séparateurs de champs (par exemple ';' ou '|' ...)
		// et non des champs de longueur fixe sans séparateurs.
		if (pc = strstr(tamp, "FIELDS TERMINATED BY \"")){
			if (step < 1){
				SetErr("Erreur CTL line:%d FIELDS TERMINATED inattendu\n", line);
				return KO;
			}
			pc	=	strchr(pc, '"');
			if (!pc){
				SetErr("Erreur CTL line:%d \" attendu\n", line);
				return KO;
			}
			pb = strchr(pc+1, '"');
			if (!pb){
				SetErr("Erreur CTL line:%d \" attendu\n", line);
				return KO;
			}
			*pb = '\0';
			strncpy(Sep, pc+1, pb-pc);
			// Séparateur pour cette table dans le fichier
			Sep[pb-pc] = '\0';
			// On précise que le les champs sont repérés par un séparateur
			TypPos	=	CHSEPARATOR;
		}

		// ANALYSE de la clause WHEN définissant les conditions de transfert
		// des champs du(des) fichier(s) vers la(les) table(s) destination(s)
		if (pc = strstr(tamp, "WHEN")){
			if (step < 2){
				SetErr("Erreur CTL line:%d WHEN inattendu\n", line);
				return KO;
			}
			// Supprimer le WHEN de la chaîne avant analyse syntaxique des conditions
			strcpy(tamp, pc + strlen("WHEN"));
			// Appel de la fonction d'analyse syntaxique de la chaîne de test
			// Elle retourne la racine de l'arbre syntaxique des conditions.
			Trace(4, "CTL:Analyse de la syntaxe:%s\n", tamp);
			if (! (TreeCond	=	SyntaxAnalyze(tamp, line))) return KO;
			step++;
			continue;
		}else if (step == 1){
			// Si on a pas de WHEN on continue normalement ce n'est pas une Erreur
			step++;
		}
		// Debut du bloc de définition de la structure du fichier corespondant
		// à la clause WHEN. Le bloc commence à la ligne suivant celle du WHEN
		// condition, et débute par une '('
		if ((pc = strstr(tamp, "(")) && (step!=3)){
			// L'indice del'étape doit être == 2, c'est à dire après le WHEN
			// mais avant l'ouverture du bloc de definition des champs '('
			// car après, la parenthèse ouvrante '(' est celle de la clause
			// POSITION
			if (step != 2){
				SetErr("Erreur CTL line:%d ( inattendue\n", line);
				return KO;
			}
			// Entre les '(' et ')', on a une ligne par définition de colonne
			// à extraire du fichier. Chcune de ces lignes est au format:
			// "nom_colonne POSITION(pos1:pos2) TYPE"
			// On initialise à zéro pos2 qui représente la position de fin de
			// l'élément précédent (car on intercalera des éléments "fillers" si
			// il y a discontinuité entre les champs successifs des déclarations
			// colonne POSITION (pos1:pos2) TYPE).
			// Remarque: pour l'instant il est OBLIGATOIRE qu'il y ait
			// continuité des diverses CLAUSES POSITION (il peut y avoir des
			// trous, mais pos2 de la clause précédente doit être < à pos1 de la
			// CLAUSE suivante (il faut mettre les champs dans l'ordre)
			pos2	=	0;
			step++;
			continue;
		}
		if (step == 3){
			// Etape 3, on lit les lignes de définition de champs
			// recaler le pointeur au début de l'identificateur de
			// nom de colonne qui est le 1er élément trouvé sur la ligne
			pc	=	tamp;
			while (*pc == ' ') pc++;

			if (*pc == ')'){
				Trace(4, "CTL:Fin du bloc de données: création de la requête\n");
				// - Créer la structure de lecture associée au bloc de contrôle
				// - Générer la structure d'écriture n° nbwhen ainsi que la
				//   requête d'INSERT associée:
				sprintf(req, "INSERT INTO %s(", tablename);
				for (j = 0; j < nbchp; j++){
					if (!strstr(tbt[j].Name, "filler")){
						strcat(req, tbt[j].Name);
						if (j < nbchp - 1){
							strcat(req, ",");
						}else strcat(req, ") VALUES(");
					}
				}
				// A la sortie de la boucle, on a composé une partie de la
				// requete: "INSERT INTO table(col1,col2..) VALUES("
				// il ne nous reste plus qu'à ajouter des :FicDatCTL#col1,..
				// Le nom de la source de lecture associée à la structure
				// de contrôle n° 2 sera CTL02, donc les binds variables
				// correspondantes auront pour identificateur :CTL02#col
				sprintf(stpos2, "CTL%0.2d", nbwhen);
				for (j = 0; j < nbchp; j++){
					if (!strstr(tbt[j].Name, "filler")){
						// Recherche d'une éventuelle expresion SQL:
						// On recherche tous les noms de colonnes dans
						// l'expression SQL. En efet, si on a une expression
						// SQL, elle doit être fonction du champ courant.
						pc	=	NULL;
						if (tbt[j].SQLExpr){
							pc	=	strstr(tbt[j].SQLExpr, tbt[j].Name);
						}
						if (pc){
							// Le champ a été trouvé dans l'expression SQL
							pb	=	pc + strlen(tbt[j].Name);
							strncpy(stpos1, tbt[j].SQLExpr, pc - tbt[j].SQLExpr);
							stpos1[pc - tbt[j].SQLExpr]	=	'\0';
							strcat(stpos1, stpos2);
							strcat(stpos1, "#");
							strcat(stpos1, tbt[j].Name);
							strcat(stpos1, pb);
							// A ce stade, on a remplacé le nom de la colonne dans
							// l'expression SQL, par son nom de bind complet. Par exemple
							// TO_NUMBER(:col) devient TO_NUMBER(:CTL02#col).
							// Remarque importante: A FAIRE:
							// Si l'on avait eu DECODE(:col, 'abc', 'coucou', :col)
							// il aurait fallu remplacer TOUTES les occurences de :col
							// par :CTL02#col et non la 1ère trouvée.
							// Il faudra donc ultérieurement faire une fonction, qui remplace
							// toutes les occurences de la chaîne ":col" par la chaîne
							// ":CTL02#col"
							strcat(req, stpos1);
						}else{
							// Pas d'expression SQL, on rajoute juste le nom complet de
							// la bind variable :CTL02#col
							strcat(req, ":");
							strcat(req, stpos2);
							strcat(req, "#");
							strcat(req, tbt[j].Name);
						}
						if (j < nbchp - 1) strcat(req, ","); else strcat(req, ")");
					}
				}
				// Création de la structure de lecture fichier
				// On ne crée la structure de lecture qu'une fois.
				// Par contre le renseignement de LsWh doit être fait
				// pour chaque structure d'écriture (clause INTO WHEN)
				// Creation de la structure de LECTURE:
				if (TreeCond){
					TreeCond->Sep		=	tbt[0].Sep;
					TreeCond->TypPos	=	TypPos;
				}
				l1	=	new TLectF(
					infile,
					this,
					(short)nbchp,
					(short)nbchp,
					tbt,
					0,
					stpos2,
					"r",
					DELSPACBEG|	// Options:	ignore ' '	AVANT
					DELSPACEND|	//			ignore ' '	APRES
					IGNORECASE	//			ignore		CASSE
				);
				if (!strcmp(typeload, "TRUNCATE")){
					sprintf(reqtypload, "TRUNCATE TABLE %s REUSE STORAGE", tablename);
				}else if (!strcmp(typeload, "INSERT")){
					sprintf(reqtypload, "SELECT COUNT(*) FROM %s", tablename);
				}else if (!strcmp(typeload, "REPLACE")){
					sprintf(reqtypload, "DELETE FROM %s", tablename);
				}
				CurCon()->exereq(NULL, reqtypload);

				if (!strcmp(typeload, "INSERT")){
					/* Verifier que le nombre de lignes est bien zéro sinon KO:	*/
				}
				if (Retour != OK) return KO;
				// Pour SQLLoader, on positionne à WARNON, ce qui fait que
				// si il n'y a pas assez de place dans le champ déclaré dans
				// la clause POSITION(x:y), pour y mettre le champ du fichier,
				// on le tronque. Cela arrive si on a mis un séparateur
				// \n pour le dernier champ et qu'il y a une ligne + longue
				// en effet, si on met un séparateur NULL pour le dernier champ
				// on ne prendra que la longueur exacte de la clause POSITION et
				// le champ sera tronqué quelque soit l'option WARNERR ou WARNON
				// Cependant, si on met NULL comme séparateur de fin et que les
				// lignes d'un même type sont de longueur variable, dans le cas
				// ou le champ du fichier ne rempli pas toute la longueur du
				// champ POSITION(x:y), on rique d'avoir le \n au bout du champ
				// à moins de le suppimer explicitement (ce qui est encore peut
				// être le mieux.
				// dans ce cas, on laisse WARNERR, mais on supprime les \n en
				// bout des champs lus après lecture et on met NULL et non \n
				// comme séparateur terminal.
				/*l1->LWarnErr		=	WARNON;*/

				// Creation de la structure d'ECRITURE:
				sprintf(stpos2, "RqWri%0.2d", nbwhen);
				wi = new TLectB(
					CurCon(),						// Connexion
					this,							// Infos Gen
					req,							// Texte requête
					stpos2,							// Nom Source
					SzBuf							// Taille Buff
				);
				Trace(4, "CTL:Le MODE est: CANCEL_LINE\n");
				wi->MODE			=	EXIT_ON_ERROR;
				wi->MODE			=	CANCEL_LINE;

				if (!Bad){
					Bad = fopen(badfile, "w");
					if (!Bad) return KO;
					l1->Bad	=	Bad;
				}
				if (!Dis){
					Dis = fopen(discardfile, "w");
					if (!Dis) return KO;
					l1->Dis	=	Dis;
				}
				wi->Bad	=	Bad;
				wi->Dis	=	Dis;

				// On positionne le pointeur de WHEN sur l'& d'une fonction
				// afin qu'à la lecture on fasse la différence entre une
				// lecture multi-formats CTL et une lecture traditionnelle
				// de fichiers.
				l1->WHEN			=	StdWhen;
				wi->WHEN			=	StdWhen;
				// Etablir les liens entre sources Lecture/Ecriture:
				wi->CTLLink		=	l1;
				l1->CTLLink		=	wi;
				l1->TreeCond	=	TreeCond;
				nbchp = 0;		// Nombre champs Ràz.
				// On vient de finir une ) de description de structure
				nbwhen++;		// Structure INTO WHEN suivante
				step	=	0;	// Ràz step
				// RàZ du séparateur pour table suivante:
				strcpy(Sep, "");
				TypPos	=	NOSEPARATOR;
			}else{
				pb	=	strchr(pc, ' ');
				// On est recalé après nom de la colonne sur début de ligne
				if (!pb){
					SetErr("Erreur CTL line:%d\n", line);
					return KO;
				}
				*pb = '\0';
				// Nom du champ FmtI (idem nom de colonne pour les Loader)
				strcpy(nomcol, pc);
				All_Trim(nomcol);

				// Recherche de la position de début et de fin:
				pc	=	strstr(pb+1, "POSITION");
				if (!pc){
					SetErr("Erreur CTL line:%d identificateur POSITION attendu\n", line);
					return KO;
				}
				pc	=	strchr(pc, '(');
				if (!pc){
					SetErr("Erreur CTL line:%d ( attendu\n", line);
					return KO;
				}
				if (!strlen(Sep)){
					pb	=	strchr(pc, ':');
					if (!pb){
						SetErr("Erreur CTL line:%d : attendu\n", line);
						return KO;
					}
					// Entre les '(' et les ':', on la 1ère position:
					// Si c'est le 1er élément de la structure, on crée un genre de
					// champ filler de début (un UTI_TYPI allant jusqu'avant la 1ere
					// position:
				}else{
					// On a un séparateur donc Une seule position:
					pb	=	strchr(pc, ')');
					if (!pb){
						SetErr("Erreur CTL line:%d ) attendu\n", line);
						return KO;
					}
				}
				*pb	=	'\0';
				strcpy(stpos1, pc+1);
				pos1	=	atoi(stpos1);
				
				if (!strlen(Sep)){
					if (pos1 > pos2+1){
						// Si il y a un trou entre le pos2 précédent et le pos1
						// courant, on génère un nom de filler (pour l'instant, on
						// se sert de stpos2 comme chaîne a la place d'une chaîne
						// dédiée).
						sprintf(stpos2, "filler%0.2d", nbchp);
						// On crée le champ de début (enfin intercallaire):			*/
						// Remarque: pour l'instant les champs qui sont
						// dans la clause WHEN(...) doivent être ordonnés
						// càd que les position doivent être croissantes.
						tbt[nbchp].Lng	=	pos1 - (pos2 + 1);
						tbt[nbchp].Name = (char *)malloc(strlen(stpos2)+1);
						strcpy(tbt[nbchp].Name, stpos2);
						tbt[nbchp].Sep	=	NULL;
						tbt[nbchp].Type = ORA_STR;
						nbchp++;
					}
					// Recupérer la position 2 (la véritable cette fois-ci, càd
					// celle du champ courrant et non précédent:
					pc	=	pb + 1;
					pb	=	strchr(pc, ')');
					if (!pb){
						SetErr("Erreur CTL line:%d ) attendu\n", line);
						return KO;
					}
					*pb	=	'\0';
					strcpy(stpos2, pc);
					pos2	=	atoi(stpos2);
					Trace(5, "CTL:Colonne:%s position:%d->%d\n", nomcol, pos1, pos2);
					tbt[nbchp].Lng	=	pos2 - pos1 + 1;
					tbt[nbchp].Name = (char *)malloc(strlen(nomcol)+1);
					strcpy(tbt[nbchp].Name, nomcol);
					tbt[nbchp].Sep	=	NULL;
				}else{
					// Spérateur: créer autant de fillers que nécéssaire entre pos1
					// et la position précédente:
					if (pos1 > pos2 + 1){
						for (t = pos2 + 1; t < pos1; t++){
							// Créer un filler n° t:
							sprintf(stpos2, "filler%0.2d", nbchp);
							// Comme ce sont des champs avec séparateurs, on doit
							// dimensionner ceux ci suffisament grands, puisque l'on
							// ne connait pas leur taille réelle, pour être sûr de
							// ne pas avoir de WARNING ou ERREUR "la valeur est trop
							// grande pour le champ".
							tbt[nbchp].Lng	=	200;	/* !!!!!! changer en suite par un #define !!!	*/
							tbt[nbchp].Name = (char *)malloc(strlen(stpos2)+1);
							strcpy(tbt[nbchp].Name, stpos2);
							tbt[nbchp].Sep	=	(char *)malloc(strlen(Sep)+1);
							strcpy(tbt[nbchp].Sep, Sep);
							tbt[nbchp].Type = ORA_STR;
							nbchp++;
						}
					}
					// Sauvgarder position du champ précédent:
					pos2 = pos1;
					// VRAI champ:
					tbt[nbchp].Lng	=	200;	/* #define arbitrairement GRAND !!! */
					tbt[nbchp].Name = (char *)malloc(strlen(nomcol)+1);
					strcpy(tbt[nbchp].Name, nomcol);
					tbt[nbchp].Sep	=	(char *)malloc(strlen(Sep)+1);
					strcpy(tbt[nbchp].Sep, Sep);
				}
				pc = pb+1;
				// Recherche du type de données:
				if (strstr(pc, "INTEGER")){
					tbt[nbchp].Type	=	ORA_INT;
				}else
				if (strstr(pc, "CHAR")){
					tbt[nbchp].Type	=	ORA_STR;
				}else
				if (strstr(pc, "NUMBER")){
					tbt[nbchp].Type	=	ORA_FLO;
				}else{
					SetErr("Erreur CTL line:%d type inconnu\n", line);
					return KO;
				}
				// Recherche de l'expression SQL entre "":
				tbt[nbchp].SQLExpr	=	NULL;
				pc	=	strchr(pc, '"');
				if (pc){
					// Il doit y avoir une expression SQL:
					pb	=	strchr(pc+1, '"');
					if (!pb){
						SetErr("Erreur CTL line:%d \" manquante\n", line);
						return KO;
					}
					*pb	=	'\0';
					tbt[nbchp].SQLExpr	=	(char *)malloc(pb-pc);
					strncpy(tbt[nbchp].SQLExpr, pc+1, pb-pc);
					tbt[nbchp].SQLExpr[pb-pc] = '\0';
					Trace(5, "CTL:SQL EXPR:%s\n", tbt[nbchp].SQLExpr);
				}
				nbchp++;
			}
		}
	}
	fclose(Fctl);

	// SEQUENCE de lecture ECRITURE (Loader):
	memset(CodRet, 0, sizeof(CodRet));
	Trace(4, "CTL:Chargement des données...\n");

	TLectG	*lj;

	while (1){
		nfin = 0;
		for (j = 0; j < 2*nbwhen; j ++){

			lj		=	(TLectG*)((TLectF *)TbLect->GotObj(j));

			if (lj->TypeLecture == FICHI){
				if (CodRet[j] != FIN){
					nfin++;
					CodRet[j] = lj->FetchOrRead();
				}

				Retcode = lj->CTLLink->UtiWrite(-1, CodRet[j]);
				if (CodRet[j] == KO){
						nfin = 0; // pour forcer la sortie de la boucle principale
						Retour = KO;
						break;
				}
			}
		}
		if (nfin == 0){
			// On est arrivé en fin de toutes les sources=>Fini
			break;
		}
	}
	fclose(Bad);
	fclose(Dis);
	Trace(3, "CTL:Fin du LOADER\n");
	
	return Retour;
}

//////////////////////////////////////////////////////////////////////////////
//							 SYNCHROS										//
//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TSynchro :: TSynchro()
{
	rGen	=	NULL;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
TSynchro :: ~TSynchro()
{
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Creation d'une structure de synchronisation.								//
// en parmametres fixes on a:												//
// 1: Pointeur sur une structure de controle de synchro (allouee)			//
// 2: Une suite de nuplets de pointeurs de longeur variable décomosés comme	//
//    suit:																	//
//    a: UTI_LECT /l1 pointeur sur la structure de lecture Maitresse.		//
//	  b: Liste de N X UTI_FCTSYNC, pointeurs de méthodes de comparaison		//
//       correspondante. N correspond au nombre de sources en entrée.		//
//       Ces pointeurs définissent une matrice de méthodes de coimparaison.	//
//       où Mij est la méthode pour comparer la structure receptrice de la	//
//       source i avec la source j.											//
//       Il y a bien entendu une certaine correspondance entre la fonction	//
//       Mij et Mji, car la symétrie fait que si i synchronisée à j, alors	//
//       j est aussi synchronisée à i. Si i est inférieure à j, alors j est	//
//       supérieure à i.													//
// CETTE version du constructeur nécessite que l'on passe et définisse soi	//
// même les méthodes de comparaison 2 à 2 des structures des lecture.		//
// Le constructeur suivant utilise des méthodes par défaut évitant d'avoir	//
// à les définir.															//
//////////////////////////////////////////////////////////////////////////////
TSynchro :: TSynchro (TObjRDBMS *pGen, short nsrc, short Options, TLectG *l1, UTI_FCTSYNC f1,...)
{
	va_list Marker;
	short	s, f, fin;
	TLectG*	li	= NULL;	UTI_FCTSYNC fi	= NULL;
   
	// ecriture deuxième partie du message
	va_start (Marker, f1);
	li		=	ToSync[0]	= l1;		// 1ere source
	fi		=	TbCmpS[0][0]= f1;		// fonction (1,1) identité ou NULL
	rGen	=	pGen;
	// On en est à la seconde fonction de la source n° 1:
	f	=	1;
	s	=	0;
	ns	=	nsrc;
	Option	=	Options;	// Options de traitement des chaînes (ignorecase, arrondi...)

	// Lecture des nsrc sources et fonctions associées:
	fin	=	0;
	while (!fin){
		if (f < nsrc){
			// Il faut alors tenter de lire une fonction
			fi	=	va_arg(Marker, UTI_FCTSYNC);
			TbCmpS[s][f]  = fi;
			f++;
		}else{
			// On a lu toutes les fonction de la source	donc
			// On tente de lire une source:
			if (s < nsrc-1){
				f	=	0;
				s++;
				li	=	va_arg(Marker, TLectG*);
				if (li){
					ToSync[s]	=	li;
				}else{
					return;	// Erreur mettre un méchanisme car constructeur
				}
			}else{
				fin	=	1;
			}
		}
	}
	va_end   (Marker);
	// Initialisation des indicateur à 0 <=> pas dans un état synchronisé:
	for (s = 0; s < ns; s++){
		// Mettre à NULL la liste des noms de champs à synchroniser
		// car cette liste n'est utilisée que pour les synchro automatiques
		for (f = 0; f < ns; f++){
			if (s != f){
				// L'état de synchro initial est indéterminé:
				IsSync[s][f]	=	SYNCNUL;
			}else{
				// La source est toujours synchronise avec elle même
				IsSync[s][f]	=	SYNCHRO;
			}
		}
	}
	// Pas d'évènements par défaut:
	Events	=	NULL;
	return;
}  

//////////////////////////////////////////////////////////////////////////////
// Autre constructeur permettant d'utiliser une synchro sans avoir à écrire	//
// les méthodes de comparaison.												//
// ATTENTION!! il faut que le tri et le comportement des champs des fichiers//
// et/ou du SELECT du SGBD soient standards pour que la comparaison soit	//
// bonne!																	//
// Si par exemple on compare des chaînes au lieu de comparer des chiffers là//
// ou on a mis un tri par ordre "numérique" et que l'on a récupéré le		//
// chiffre sous forme de caractères, cela rique de ne pas marcher.			//
// De plus aucune erreur ne sera signalée !!!								//
// Par exemple les 2 chaînes suivantres sont différentes alors que les		//
// chiffres sont identiques: "   01" et "00001". Et ce n'est pas le seul cas//
// ou le format est primordial!												//
// Au lieu de passer une liste de couples (lecture, fonction)..., on passe	//
// Une liste de noms de champs à synchroniser.								//
// CELA IMPLIQUE que les champs soient nommés au niveau de la déclaration	//
// des formats d'entrée FmtI et que les types soient compatibles.			//
// PAR AILLEURS, les nombre des champs servant à la synchronisation est		//
// forcément le même dans les 2 structures comparées (ainsi que leur nom)	//
// Si l'on voulait synchroniser l1 et l2 sur deux champs c1,c2 et que l'on	//
// voulait synchroniser l2 et l3 sur les champs (c1,c2,c3), cela créerait	//
// un lien entre les 3 fichiers (l1<->l2)<->(l2<->l3). MAIS on ne peut pas	//
// faire une synchro du type (l1<->l2<->l3) car on a pas la même liste de	//
// champs de synchro entre les 3 sources. ET SI les fichiers l1,l2 sont		//
// en + triés par rapport au champ c3, là il faut voir. MAIS en tout cas	//
// peut être serait-il bien de pouvoir prendre comme source de lecture,		//
// le résultat d'un synchronisation (a voir si possible)
//////////////////////////////////////////////////////////////////////////////
TSynchro :: TSynchro (TObjRDBMS *pGen, short nsrc, short nchp, short Options, TLectG *l1,...)
{
	va_list Marker;
	short	s, c, l, n, fin, TypPre, Idxlc;
	TLectG	*li	=	NULL;
	char	*ci	=	NULL;
 
	li		=	ToSync[0]	= l1;		// 1ere source
	Option	=	Options;				// Options de traitement des chaînes (ignorecase, arrondi...)
	rGen	=	pGen;

	/* ecriture deuxième partie du message */
	va_start (Marker, l1);
	s	=	1;
	c	=	0;
	ns	=	nsrc;
	/* Lecture des nsrc sources et fonctions associées:	*/
	/* Ensuite on lira les nchp champs de synchro.		*/
	fin	=	0;
	while (!fin){
		if (s < nsrc){
			li	=	va_arg(Marker, TLectG*);
			if (li){
				ToSync[s]	=	li;
			}else{
				/* Emmettre une ERREUR */
				return;
			}
			s++;	/* Structure de lecture suivante:	*/
		}else{
			break;
		}
	}
	/* Specifier à la structure générale qu'une synchro est utilisée:	*/
	ToSync[0]->pGen->refsync	=	this;

	/* Récupération des champs de synchro:		*/
	fin	=	0;
	while (!fin){
		if (c < nchp){
			ci	=	va_arg(Marker, char*);
			if (ci){
				for (l = 0; l < nsrc; l++){
					li	=	ToSync[l];
					/* Recherche dans la structure de lecture si champs existe:	*/
					for (n = 0; n < li->NfmtI; n++){
						if (!stricmp(li->FmtI[n].Name, ci)){
							/* Ok le champ existe dans structure:				*/
							/* On ajoute son indice dans le tableau IChps:		*/
							IChps[l][c]	=	n;
							break;
						}
					}
					if (n == li->NfmtI){
						/* On a pas trouvé => sortie et Erreur:		*/
						return;
					}
				} /* For */
			}else{
				return;	/* Nom de champ non trouvé:		*/
			}
			c++;	/* champ de synchro suivant:	*/
		}else{
			/* tous les champs ont été trouvés:	*/
			break;
		}
	}
	va_end   (Marker);
	nchps	=	nchp;

	/* Initialisation des indicateur à 0 <=> pas dans un état synchronisé:	*/
	for (s = 0; s < ns; s++){
		for (l = 0; l < ns; l++){
			if (s != l){
				/* L'état de synchro initial est indéterminé:			*/
				IsSync[s][l]	=	SYNCNUL;
			}else{
				/* La source est toujours synchronise avec elle même	*/
				IsSync[s][l]	=	SYNCHRO;
			}
		}
	}
	/* Pas d'évènements par défaut:				*/
	Events	=	NULL;
	/* Initialisation des fonctions de comparaison toutes à la même			*/
	/* valeur, à savoir la fonction de comparaison standarde et générique	*/
	for (l = 0; l < ns; l++){
		for (s = 0; s < l; s++){
			TbCmpS[l][s]  = StdCmp;
			TbCmpS[s][l]  = StdCmp;
		}
		TbCmpS[l][l]  = NULL;
	}

	/* Comparaison des types de données dans les différentes structures	*/
	/* de lecture pour un même champ:									*/
	for (c = 0; c < nchp; c++){
		
		TypPre	=	ToSync[0]->FmtI[IChps[0][c]].Type;
		for (l = 0; l < ns; l++){
			Idxlc	=	IChps[l][c];
			if (ToSync[l]->FmtI[Idxlc].Type != TypPre){
				/* Les types d'un meme colonne diffèrent entre 2 sources:*/
				return;
			}
			TypPre	=	ToSync[l]->FmtI[Idxlc].Type;
		}
	}
	memset(EvState, 0, sizeof(EvState));

	/* Par défaut on affecte NULL_ON (=1) à Sy->null_on:				*/
	/* Si null_on vaut 1, la comparaison d'un NULL avec qq soit d'autre	*/
	/* renvoie que le NULL est le plus grand (rem: oracle renvoie NULL	*/
	/* en fin avec ORDER BY!)											*/
	/* Si null_on vaut 0, NULL est toujours considéré comme + petit que	*/
	/* n'importe quel autre élément.									*/
	null_on = NULL_ON; // NULL_OFF;
	return;
}
//////////////////////////////////////////////////////////////////////////////
//																			//
// Fonction de positionnement d'une erreur:									//
// Le message d'erreur est écrit dans le fichier d'anomalies, ou bien sur	//
// stdout si ce dernier n'est pas défini.									//
//																			//
// IL FAUDRA rajouter un code d'erreur !!									//
// DE PLUS, il faudra peut être stocker de manière interne le + de détails	//
// possibles sur le message d'erreur ORACLE, lorsque l'erreur provient		//
// d'une instruction ORACLE/OCI !!!											//
// VOIR la fonction TCursor::display_error, qui elle est détaillée!!		//
//////////////////////////////////////////////////////////////////////////////
int TObjRDBMS :: SetErr(char* format,...)
{
	va_list Marker;
	FILE	*ft;
	char	fmt[STBIG];
   
	memset(fmt, 0, sizeof(fmt));
	strcat(fmt, format);
	ft = (Ano->hFichier) ? Ano->hFichier:stdout;
	va_start (Marker, format);
	vfprintf(ft, fmt, Marker);
	if (Ano->hFichier) Ano->NbEnreg++;
	va_end   (Marker);
	fflush(ft);
	ErrType		=	APPL;

    return OK; /* ok */
}
//////////////////////////////////////////////////////////////////////////////
int TObjRDBMS :: GetErr()
{
	return(ErrCode);
}
//////////////////////////////////////////////////////////////////////////////
// Ecrit une trace dans le fichier de LOG.
// level sert à gérer le décalage par rapport au début de la ligne.
//////////////////////////////////////////////////////////////////////////////
int TObjRDBMS :: Trace( short level, char* format,...)
{
	char	tabul[STBIG];
	memset(tabul, '\t', sizeof(tabul));
	tabul[level] = '\0';

	Log->Write(strcat(tabul, format));
	return OK;
}

/****************************************************************************/
/* Création d'un structure de synchronisation ou l'on cite juste la liste	*/
/* des noms de champs à synchroniser dans les multiples sources:			*/
/* Cette méthode a pour avantage d'être plus simple à gérer pour le			*/
/* programmeur que la précédente qui nécessite de comprendre un peu le		*/
/* le fonctionnement:														*/
/* Par contre, les noms de champs doivent exister dans toutes les sources de*/
/* données à synchroniser, et ce sont méthodes de comparaisons standardes	*/
/* qui seront utilisées: SE MEFIER donc des types de données qui doivent	*/
/* être les mêmes dans toutes les sources de lecture et avoir le même format*/
/* Si on doit par exemple comparer deux champs nommés numclient dans 2		*/
/* sources différentes ou c'est un chiffre dans l'une et un char.. dans		*/
/* l'autre, c'est PAR LA REQUETE qu'il faudra s'assurer que l'on peut		*/
/* comparer les 2 côtés.													*/
/*																			*/
/* Format d'appel: après le parametre nchp, on lit d'abord nsrc structures	*/
/* de lecture, puis ensuite nchp chaînes de caractères représentant le nom	*/
/* des champs de synchro:													*/
/****************************************************************************/
// REM: AMENEE a remplacer le constructeur précédent car équivalent MAIS
// avec des contrôles + sûrs
TSynchro :: TSynchro (TObjRDBMS *pGen, short Options, short nsrc, short nchp,...) 
{
	va_list Marker;
	short	s, c, l, n, fin, TypPre, Idxlc;
	TLectG*	li	= NULL;	char* ci	= NULL;

	/* ecriture deuxième partie du message */
	va_start (Marker, nchp);
	s		=	c	=	0;
	ns		=	nsrc;
	Option	=	Options;	// Options de traitement des chaînes (ignorecase, arrondi...)
	rGen	=	pGen;
	/* Lecture des nsrc sources et fonctions associées:	*/
	/* Ensuite on lira les nchp champs de synchro.		*/
	fin	=	0;
	while (!fin){
		if (s < nsrc){
			li	=	va_arg(Marker, TLectG*);
			if (li){
				ToSync[s]	=	li;
			}else{
				pGen->SetErr("File:%s Line:%d. Init Synchro pointeur de source attendu et NULL\n",__FILE__, __LINE__);
				return;
			}
			s++;	/* Structure de lecture suivante:	*/
		}else{
			break;
		}
	}
	/* Specifier à la structure générale qu'une synchro est utilisée:	*/
	ToSync[0]->pGen->refsync	=	this;

	/* Récupération des champs de synchro:		*/
	fin	=	0;
	while (!fin){
		if (c < nchp){
			ci	=	va_arg(Marker, char*);
			if (ci){
				for (l = 0; l < nsrc; l++){
					li	=	ToSync[l];
					/* Recherche dans la structure de lecture si champs existe:	*/
					for (n = 0; n < li->NfmtI; n++){
						if (!stricmp(li->FmtI[n].Name, ci)){
							/* Ok le champ existe dans structure:				*/
							/* On ajoute son indice dans le tableau IChps:		*/
							IChps[l][c]	=	n;
							break;
						}
					}
					if (n == li->NfmtI){
						/* On a pas trouvé => sortie et Erreur:		*/
						pGen->SetErr(
							"File:%s Line:%d. Init Synchro Champ:%s non trouvé dans source:%s\n",
							__FILE__, __LINE__, li->ReqName);
						return;
					}
				} /* For */
			}else{
				pGen->SetErr(
					"File:%s Line:%d. Init Synchro Nom de champ n°:%d attendu et NULL\n",
					__FILE__, __LINE__, c);
				return;
			}
			c++;	/* champ de synchro suivant:	*/
		}else{
			/* tous les champs ont été trouvés:	*/
			break;
		}
	}
	va_end   (Marker);
	nchps	=	nchp;

	/* Initialisation des indicateur à 0 <=> pas dans un état synchronisé:	*/
	for (s = 0; s < ns; s++){
		for (l = 0; l < ns; l++){
			if (s != l){
				/* L'état de synchro initial est indéterminé:			*/
				IsSync[s][l]	=	SYNCNUL;
			}else{
				/* La source est toujours synchronise avec elle même	*/
				IsSync[s][l]	=	SYNCHRO;
			}
		}
	}
	/* Pas d'évènements par défaut:				*/
	Events	=	NULL;
	/* Initialisation des fonctions de comparaison toutes à la même			*/
	/* valeur, à savoir la fonction de comparaison standarde et générique	*/
	for (l = 0; l < ns; l++){
		for (s = 0; s < l; s++){
			TbCmpS[l][s]  = StdCmp;
			TbCmpS[s][l]  = StdCmp;
		}
		TbCmpS[l][l]  = NULL;
	}

	/* Comparaison des types de données dans les différentes structures	*/
	/* de lecture pour un même champ:									*/
	for (c = 0; c < nchp; c++){
		TypPre	=	ToSync[0]->FmtI[IChps[0][c]].Type;
		for (l = 0; l < ns; l++){
			Idxlc	=	IChps[l][c];
			if (ToSync[l]->FmtI[Idxlc].Type != TypPre){
				/* Les types d'un meme colonne diffèrent entre 2 sources:*/
				pGen->SetErr("File:%s Line:%d. types différents champ:%s.\n",
					__FILE__, __LINE__, ToSync[l]->FmtI[Idxlc].Name);
				return;
			}
			TypPre	=	ToSync[l]->FmtI[Idxlc].Type;
		}
	}
	memset(EvState, 0, sizeof(EvState));
	return;		// OK
}


/****************************************************************************/
/* On procède à la 1ere lecture/initialisation des flags de synchro.		*/
/****************************************************************************/
short TSynchro :: MajRel ()
{
	short		s, j;
	// Une fois lue chaque source (les structures associées sont chargées)
	// on appelle chacune des fonctions de comparaison pour renseigner les
	// flags.
	for (s = 0; s < ns; s++){
		for (j = s+1; j < ns; j++){
			if (SyState[s] == FIN){
				// s fini=> s < j
				IsSync[s][j]	=	SYNCSUP;
				IsSync[j][s]	=	SYNCINF;
				// On ne peut comparer les 2 sources du fait que la source s est finie
				// => On force j < s et on passe au couple suivant:
				continue;
			}
			if (SyState[j] == FIN){
				// j fini=> j < s
				IsSync[j][s]	=	SYNCSUP;
				IsSync[s][j]	=	SYNCINF;
				// On ne peut comparer les 2 sources du fait que la source s est finie
				// => On force s < j et on passe au couple suivant:
				continue;
			}
			// On a le droit de comparer car les 2 sources ne sont pas finies:
			IsSync[s][j]	=	(*TbCmpS[s][j])(this, s, j);

			// Les autres champs sont déduits par symétrie:
			// si la source a est inférieure à la source b,
			// la source b est nécessairement suppérieure à la
			// source a.
			switch (IsSync[s][j]){
				case	SYNCHRO:
					IsSync[j][s] = SYNCHRO;
				break;
				case	SYNCSUP:
					IsSync[j][s] = SYNCINF;
				break;
				case	SYNCINF:
					IsSync[j][s] = SYNCSUP;
				break;
				default:
				break;
			}
		}
	}
	return OK;
}
/****************************************************************************/
/* On procède à la 1ere lecture/initialisation des flags de synchro.		*/
/****************************************************************************/
short TSynchro :: SyncInit ()
{
	short		s, e;
	// On lit une fois chaque source:
	for (s = 0; s < ns; s++){
		if ( (SyState[s] = ToSync[s]->FetchOrRead()) == KO){
			// Lecture echouée => Ecrire une anomalie et sortir:
			/*STT_Erreur(Sy->ToSync[0]->pGen,
				"File:%s Line:%d: Erreur init Synchro\n", __FILE__, __LINE__);*/
			return KO;
		}
	}
	// On active tous les évènements:
	for (e = 0; e < NEvts; e++){
		Events[e].IsActiv	=	ISACTIV;
		EvState[e] = 0;
	}
	// Mise à jour des relations entre les sources:
	return MajRel();
}
/****************************************************************************/
/* On recherche l'élément delecture le + petit.								*/
/* il y a au - un elt qui ne possède que des flags <= SYNCHRO.				*/
/****************************************************************************/
short TSynchro :: SyncFindSmall ()
{
	short		s, j, cpt;
	short		small = -1;

	// Pour chaque source:
	for (s = 0; s < ns; s++){
		cpt	=	0;
		// Regarder si la source est inférieure à toutes les autres sources
		for (j = 0; j < ns; j++){
			if ((IsSync[s][j] > SYNCHRO) && (s!=j)){
				// Ce n'est pas le + petit => continuer
				break;
			}else{
				cpt++;
			}
		}
		if (cpt == ns){
			// Si tous les éléments sont inférieurs retourner la structure
			// de lecture correspondante au minumum:
			small	=	s;
			return small;
		}
	}
	return small;
}
/****************************************************************************/
/* Reactiver tous les évènements auxquels participe la source small.		*/
/****************************************************************************/
short TSynchro :: SyncReactiv(short small)
{
	short	e, t;
	UTI_EVNT	*evt	=	NULL;

	for (e = 0; e < NEvts; e++){
		evt	=	&Events[e];
		// Il doit y avoir autant de triplet par évènement que de sources:
		for (t = 0; t < ns; t++){
			// Examen du triplet d'evènement:
			if (((evt->lsflag[t].est == small) || (evt->lsflag[t].avec == small)) &&
				(evt->lsflag[t].flg!=SYNCNUL)){
				// La source participe à l'évènement:
				evt->IsActiv	=	ISACTIV;
			}
		}
	}
	return OK;
}

//////////////////////////////////////////////////////////////////////////////
// La fonction appelle sucessivement les fonctions de comparaison de la		// 
// structure de lecture maitresse avec les autres structures de lecture et	// 
// renseigne les indicateurs.												// 
// Cependant, si on veut faire des synchro ou il n'y a pas vraiment de		// 
// source maîtresse, on doit dans ce cas déclencher certaines actions		// 
// lorsque une combinaison donnée de sources sont en synchro. Dans ce cas,	// 
// il faut que pour chacune des sources on ait une méthode de comparaison	// 
// avec chacune des autres sources. Dès que l'un des indicateurs de synchro	// 
// change, on interroge compare l'état courrant à l'un des flags déclenchant// 
// une action avec:															// 
// #define SYNCHRO		1													// 
// #define SYNCINF		0													// 
// #define SYNCSUP		2													// 
// dès que l'un des indicateurs passe de SYNCINF à SYNCHRO ou SYNCSUP, on	// 
// arrête de lire/fetcher la source que l'on était en train de lire, et on	// 
// recherche à déclencher une des actions.									// 
// Ensuite, que l'on ait ou non déclenché une action, on passe à la source	// 
// dont la ligne d'indicateurs est partout < SYNCHRO et on poursuit le		// 
// processus.																//
//////////////////////////////////////////////////////////////////////////////
short TSynchro :: Synchronize ()
{
	short		e, t, nok;
	UTI_EVNT	*evt	=	NULL;
	short		small;
	short		codret = OK, ntry;
	//  1: Regarder si une action est prête à être déclenchée.
	//     Cela peut être notament le cas initialement si dès la
	//     première lecture on est bien positionné par rapport à une
	//     action.
	//  Pour cela, on compare la valeur courrante des flags aux
	//  valeurs déclenchant les évènements.
	for (e = 0; e < NEvts; e++){
		//  Comparaison de l'évènement n°e aux flags courrants
		//  Un évènement est un tableau de Sy->ns triplet au maximum
		//  où chaque triplet contient:
		//  - l'indice de la source n°i
		//  - l'indice de la source n°j
		//  - la valeur du flag pour ce couple (SYNCHRO, SYNCINF,
		//    SYNCSUP).
		evt	=	&Events[e];
		nok	=	0;
		//  Par défaut l'evènement de synchro e n'est pas vérifié:
		EvState[e]	=	0;	//  FAUX

		for (t = 0; t < ns; t++){
			//  Examen du triplet d'evènement:
			if ((evt->lsflag[t].flg	==	IsSync[evt->lsflag[t].est][evt->lsflag[t].avec]) &&
				(evt->IsActiv)){
				nok++;
				if (nok==ns){
					//  Les flags sont identiques (flag courrant pour sources
					//  (est,avec) et flag déclencheur d'évènement)
					//  De plus, chacune des conditions (triplets) est verifiée
					//  En effet, c'est, du mois pour l'instant un "ET" qui
					//  déclenche l'action, il faut que chacune des relations
					//  entre les sources de lecture soit vérifiée.
					//  Par la suite, on pourra envisager des conditions de
					//  déclenchement plus complexs du style:
					//  "(1 SYNC 2) ET ((2 SYNC 3) OU ((3 SYNC 4) ET (3 INF 2)))"
					//  ce qui est très puissant et devient très facile à
					//  programmer alors que cela aurait été incroyablement long
					//  et compliqué sans cet outil générique.

					//  donc on déclenche l'action correspondante:
					if ((*evt->DoEvnt)(this) == KO){
						//  Ecrire anomalie et arreter:
						return KO;
					}
					//  Indiquer que l'évènement n° e est vérifié:
					EvState[e]	=	1;
					//  Desactiver l'évènement dont on vient d'exécuter l'action
					evt->IsActiv	=	INACTIV;
				}
				//  On continue à la recherche d'autres évènements:
			}
		}
	}
	//  Recherche du plus petit élément qui sera le premier lu en vue de la
	//  prochaine réévaluation. On part toujours de la gauche (+ petit indice si
	//  il y a égalité des sources (le maître est à gauche).
	small	=	SyncFindSmall();
	if (small < 0){
		//  Ecrire une anomalie et sortir: il doit y avoir un + petit.
		return KO;
	}
	//  On va lire small: mais avant, on compute les Rupt: en effet, à la
	//  lecture d'avant on a sauvé pour la dernière fois dans SDat, si on était
	//  synchro. Ici on vient de	réévaluer les évènements et on s'apprète à lire
	//  la source suivante: c'est donc le momment de faire la rupture.
	for (e = 0; e < NEvts; e++){
		//  Lancer  les éventuelles action des évènements de ruptures associé
		if (EvState[e]){
			ToSync[small]->ComputeRupt(e);
		}
	}
	//  Si la synchro (ou autres evènements étaient déjà prèts) il ont étés
	//  exécutés, on peut maintenant continuer à lire en commencant par la
	//  source inférieure (càd celle qui est < à toutes les autres).
	//  On fetche ou lit le fichier source:
	if ( (SyState[small] = ToSync[small]->FetchOrRead()) == KO){
		//  Lecture echouée => Ecrire une anomalie et sortir:
		return KO;
	}
	if (SyState[small] == FIN){
		//  Là on a vraiment plus rien à lire:
		//  En effet si on arrive là c'est qu'on a lu la derniere
		//  ligne MAITRE et que l'esclave est > au MAITRE: on a donc
		//  plus de synchro a trouver ni d'evnt MAITRE<ESCLAVE.

		//  C'est la fin: on compute les ruptures qu'il y ait ou non
		//  les évènements de synchro, car de toute manière les
		//  données de ruptures  dépendent de la donnée précédente
		//  qui elle est en PHASE! (en fait cela revient à vider la
		//  dernière rupture:
		for (e = 0; e < NEvts; e++){
			//  Lancer  les éventuels évènements de ruptures associé
			ToSync[small]->ComputeRupt(e);
		}
		for (ntry = 0; ntry < ns; ntry++){
			if (SyState[ntry] != FIN) break;
		}
		if (ntry == ns){
			//  Fin de la synchro: toutes les sources sont en FIN
			return FIN;
		}
	}
	//  Mise à jour des relations entre les sources après la lecture:
	MajRel();
	//  Recherche des évènements à réactiver:
	//  tous les évènements pour lesquels cette source possède
	// un flag différent de SYNCNUL seront réactivés.
	SyncReactiv(small);
	return OK;
}

/****************************************************************************/
/* fait un LTrim dans une chaîne desti qui peut être différente de la source*/
/****************************************************************************/
char	*LTrim(char *desti, char *src)
{
	char	*c	=	src, *p = desti;
	while (c && (*c) && (*c == ' ')) c++;
	while (c && (*c)) *p++=*c++;
	*p='\0';
	return desti;
}
/****************************************************************************/
/****************************************************************************/
char	*RTrim(char *desti, char *src)
{
	char	*c	=	&src[strlen(src)-1];
	int		p;
	while (*c == ' ') c--;
	p	=	c-src+1;
	strncpy(desti, src, p);
	*(desti+p) = '\0';
	return desti;
}
/****************************************************************************/
/* Version spéciale de RTrim, qui permet d'enlever à la fois les ' ',		*/
/* les '\n' mais aussi les retour chariot etc... En fait tous les caractères*/
/* présents de la chaîne filter.											*/
/* Remarque: ces caractères sont tous enlevés mais uniquement en partant de	*/
/* la droite et que si ils sont consécutifs.								*/
/****************************************************************************/
char	*STrim(char *desti, char *src, char *filter)
{
	char	*c	=	&src[strlen(src)-1];
	int		p;
	while (strchr(filter, *c)) c--;
	p	=	c-src+1;
	strncpy(desti, src, p);
	*(desti+p) = '\0';
	return desti;
}
/****************************************************************************/
/* fait comme un LTrim dans une chaîne desti qui peut être différente de la	*/
/* source, mais filtre tous les caractères spécifiés dans filter.			*/
/****************************************************************************/
char	*TTrim(char *desti, char *src, char *filter)
{
	char	*c	=	src, *p = desti;
	while (c && (*c) && (strchr(filter, *c))) c++;
	while (c && (*c)) *p++=*c++;
	*p='\0';
	return desti;
}
/****************************************************************************/
/* fait comme un LTrim+RTrim dans une chaîne desti qui peut être différente */
/* de la source, mais filtre tous les caractères spécifiés dans filter.		*/
/****************************************************************************/
char	*XTrim(char *desti, char *src, char *filter)
{
	STrim(desti, src, filter);
	TTrim(desti, src, filter);
	return desti;
}

/****************************************************************************/
/* Comparaison automatique et standarde des champs entre eux.				*/
/****************************************************************************/
short	StdCmp(TSynchro *S, short i, short j)
{
	TLectG		*li,	*lj;
	short		c, Idxi, Idxj;
	long		*vlongi, *vlongj;
	double		*vdoubi, *vdoubj;
	char		*vchari, *vcharj;
	void		*vvoidi, *vvoidj;
	char		si[200], sj[200];

	li	=	S->ToSync[i];
	lj	=	S->ToSync[j];

	for (c = 0; c < S->nchps; c++){
		Idxi	=	S->IChps[i][c];	/* index du champ dans lecture i	*/
		Idxj	=	S->IChps[j][c];	/* index du champ dans lecture j	*/
		vvoidi	=	li->Data[Idxi];
		vvoidj	=	lj->Data[Idxj];

		/* Remarque: selon que l'on veut ou non que les synchros renvoient	*/
		/* l'état synchronisé lorsque l'on a que des NULLS.					*/
		/* - Si on le veut, NULL doit être considéré comme > à valeur		*/
		/* - Si on le veut pas, NULL doit être considéré comme < à valeur	*/
		/* Cela vient du fait qu'ORACLE renvoie en dernier les NULL dans	*/
		/* l'ORDER BY. De plus il faut noter que pour ORACLE, NULL!=NULL	*/
		/* On va mettre un define pour savoir comment les NULLS seront		*/
		/* gérés.															*/
		if ((vvoidi)  && (!vvoidj)) return (S->null_on)? SYNCINF: SYNCSUP;
		if ((vvoidj)  && (!vvoidi)) return (S->null_on)? SYNCSUP: SYNCINF;
		if ((!vvoidj) && (!vvoidi)) continue;

		/* Comparaison du champ n° c:					*/
		/* Les types sont normalement les mêmes:		*/
		switch(li->FmtI[Idxi].Type){
			case ORA_INT:
				vlongi	=	(long*)(li->Data[Idxi]);
				vlongj	=	(long*)(lj->Data[Idxj]);
				if ((*vlongi) > (*vlongj)){
					return SYNCSUP;
				}else if ((*vlongi) < (*vlongj)){
					return SYNCINF;
				}
			break;
			case ORA_FLO:
				vdoubi	=	(double*)(li->Data[Idxi]);
				vdoubj	=	(double*)(lj->Data[Idxj]);
				if ((*vdoubi) > (*vdoubj)){
					return SYNCSUP;
				}else if ((*vdoubi) < (*vdoubj)){
					return SYNCINF;
				}
			break;
			case ORA_STR:
				vchari	=	(char*)(li->Data[Idxi]);
				vcharj	=	(char*)(lj->Data[Idxj]);

				strcpy(si, vchari);
				strcpy(sj, vcharj);

				if (S->Option & DELSPACBEG){
					LTrim(si, vchari);
					LTrim(sj, vcharj);
				}
				if (S->Option & DELSPACEND){
					RTrim(si, vchari);
					RTrim(sj, vcharj);
				}
				if ((S->Option & IGNORECASE)){
					if (stricmp(si, sj) > 0){
						return SYNCSUP;
					}else if (stricmp(si, sj) < 0){
						return SYNCINF;
					}
				}else{
					if (strcmp(si, sj) > 0){
						return SYNCSUP;
					}else if (strcmp(si, sj) < 0){
						return SYNCINF;
					}
				}
			break;
			default:
			break;
		}
	}
	/* Si on est pas sorti avant, c'est que c'est sychro:	*/
	return SYNCHRO;
}
/****************************************************************************/
/* ACTION de ldb2 < lfic.													*/
/****************************************************************************/
short Evnt1(TSynchro *S)
{
	int Retcode;
	TLectG	*lf		=	S->rGen->FindLectG("F1");
	TLectG	*ei		=	S->rGen->FindLectG("RqIns");
	// Exécuter la requête d'écriture INSERT
	Retcode = ei->UtiWrite(-1, lf->status);
	return Retcode;
}
/****************************************************************************/
/* ACTION de SYNCHRO.														*/
/****************************************************************************/
short Evnt2(TSynchro *S)
{
	int Retcode;
	TLectG	*lf		=	S->rGen->FindLectG("F1");
	TLectG	*eu		=	S->rGen->FindLectG("RqUpd");
	// Exécuter la requête d'écriture UPDATE:
	Retcode = eu->UtiWrite(-1, lf->status);
	return Retcode;
}

/****************************************************************************/
/* Même version que la précédente, MAIS 2 différences:						*/
/* - On ne pointe plus sur des tableaux de classe "STATIC", mais on alloue	*/
/*   la mémoire.															*/
/* - Les SDat ne seront plus classe "AUTO" ou "STATIC", mais allouées sur le*/
/*   tas.																	*/
/* Si on alloue une rupture par cette fonction, on devra libérer la mémoire	*/
/* allouée.																	*/
/* Le nombre de SDat allouées, dépendra de si il y a ou non une SYNCRO. si	*/
/* il y en a une ce sera le nombre d'évènement de synchro surveillés.		*/
/* Dans le cas contraire, il n'y aura qu'un élément au tableau SDat.		*/
/****************************************************************************/
short	TLectG :: UtiLectInitRupt2(
			short NevnP, MASK *MaskRupP, UTI_FCTRUPT *EvnRupP,
			short NRupP, short NCalc, ...
			)
{
	short		i, j, neS, e;
	char		*rptni, *rcalni;
	UTI_TYPI	*tbin;
	va_list		Marker;
	char		*pc, LectName[30];
	int			LngLname;
	TLectG*		lsrc;



	if (pGen->refsync){
		/* Si il y a une référence de synchro, le nombre de lignes			*/
		/* précédentes à sauver est le nombre d'évènements de synchro:		*/
		neS	=	pGen->refsync->NEvts;
	}else{
		/* Sinon le nombre de lignes précédentes à sauvegarder est de 1:	*/
		neS = 1;
	}
	/* Allocation du tableau de "pseudo-structures lignes précédentes:		*/
	SDat		=	(void ***)calloc(neS, sizeof(void **));
	NRupt	=	NRupP;
	/* Allocation du tableau des positions des champs de rupture:			*/
	OrdeRupt	=	(short *)malloc(NRupt*sizeof(short));
	/* Marquage du début de la liste variable des arguments:				*/
	va_start (Marker, NCalc);
	i	=	0;
	while (i < NRupt){
		/* Il faut alors tenter de lire un nom de champ de rupture			*/
		rptni	=	va_arg(Marker, char *);
		if (rptni){
			/* Rechercher la position de rptni dans la structure			*/
			for (j = 0; j < NfmtI; j++){
				if (!stricmp(rptni, FmtI[j].Name)) break;
			}
			/* si non trouvé j=l->NfmtI =>Erreur:							*/
			if (j == NfmtI){
				pGen->SetErr("File:%s Line:%d: champ de rupture:%s inexistant\n",
					__FILE__, __LINE__, rptni);
				return KO;
			}else{
				/* Stockage de l'indice du champ de rupture dans le tableau	*/
				/* dédié à cet effet.										*/
				OrdeRupt[i]	=	j;
			}
			/* Passer au champ de rupture suivant:							*/
			i++;
		}else{
			pGen->SetErr("File:%s Line:%d: champ de rupture=NULL\n",
				__FILE__, __LINE__);
			return KO;
		}
	}
	/* Une fois identifiées tous les champs de rupture, on essaie de créer	*/
	/* les champs pour porter les résultats des calculs:					*/
	/* Les noms passés en paramètres seront non pas les nom des variables	*/
	/* contenant le résultat du calcul elles-mêmes (somme ou comptage), mais*/
	/* un "codage" représentant la variable "source" à partir de laquelle on*/
	/* doit effectuer le calcul. Cela présente l'avantage de permettre de	*/
	/* récupérer le bon type de donnée pour la variable "calculée".			*/
	/* On opte pour le même "codage" que pour le référencement des BindsVars*/
	/* d'écriture: "ReqName1#nbrtival".										*/
	/* Cependant, il nous faut générer un nom pour cette variable calculée.	*/
	/* Deux options se proposent alors:										*/
	/* - Soit on rajoute un autre paramètre à chaque fois après le nom de la*/
	/*   variable source.													*/
	/* - Soit on génère un nom automatiquement à partir de la variable		*/
	/*   source, ce qui évite de passer une liste de couples de nom et		*/
	/*   permet de ne passer que le nom de chacune des sources.				*/
	/* C'est pour l'instant cette 2nde solution qui est adoptée.			*/
	/* Par exemple, si la variable source du calcul est nbrtival, le nom	*/
	/* passé en paramètre sera ReqName1#nbrtival, et le nom généré sera:	*/
	/* TOTnbrtival. On avisera par la suite si c'est la meilleure solution	*/
	/* ou non.																*/
	i	=	0;
	/* Tout d'abord, il nous faut réallouer un tableau de la taille			*/
	/* suffisante pour ajouter les NCalc variables supplémentaires calculées*/
	/* associées à la structure:											*/
	tbin	=	(UTI_TYPI *)calloc(NfmtI + NCalc, sizeof(UTI_TYPI));
	/* Copier le tableau existant dans le nouveau tableau aggrandi:			*/
	memcpy(tbin, FmtI, NfmtI*sizeof(UTI_TYPI));
	/* Libérer l'ancien tableau qui ne sert plus:							*/
	free(FmtI);
	/* Faire pointer le tableau de la structure sur notre nouveau tableau:	*/
	FmtI		=	tbin;
	/* Adapter le nombre total de champs pour tenir compte à la fois des	*/
	/* variables qui proviennent de la source de lecture (requète ou fichier*/
	/* ) ainsi que des variables supplémentaires allant des indices NfmtI à	*/
	/* Nchp, qui sont des variables calculées par le programme que ce soit	*/
	/* dans le cadre des ruptures, des synchronisations, ou même au cour des*/
	/* lectures "simples" (dans ce cas ce sont de simples règles de gestion	*/
	/* qui génère un champ en fonction d'un ou de plusieurs autres champs.	*/
	Nchp	=	NfmtI + NCalc;
	/* On tente de récupérer les NCalc arguments variables passés en		*/
	/* paramètres à la fonction:											*/
	while (i < NCalc){
		/* Il faut alors tenter de lire un nom de champ de rupture			*/
		/* Après décomposition du nom de la variable source qui doit	*/
		/* sommée (SUM()) ou comptée (COUNT(*)), on pourra créer le		*/
		/* champ de stockage du résultat du calcul.						*/
		/* Comme pour les "PlaceHolders" de BindsVariables d'écriture,	*/
		/* et comme plusieurs sources peuvent avoir des champs de même	*/
		/* nom: afin de trouver le bon champ, on doit passer comme nom	*/
		/* variable "source", une chaîne dont la syntaxe est la suivante*/
		/* NomSourceLecture#NomChamp.									*/
		/* Par exemple, pour SUMmer la variable "nbrtival" de la		*/
		/* structure de lecture nommée "ReqName1" (que ce soit une		*/
		/* requête SGBD ou un fichier d'entrée), on codera le nom:		*/
		/* "ReqName1#nbrtival".											*/

		/* Récupération du nom composé sous forme de char* qui doit être*/
		/* non NULL.													*/
		rcalni	=	va_arg(Marker, char *);
		if (rcalni){
			/* Recherche du séparateur #: si celui-ci n'est pas présent	*/
			/* le champ "source" est supposé provenir de la structure	*/
			/* courante de rupture elle-même (pointeur l).				*/
			pc	=	strchr(rcalni, '#');
			if (pc){
				/* Il existe un préfixe de Lecture:						*/
				LngLname	=	pc	-	rcalni;
				/* Extraction du nom de préfixe:						*/
				strncpy(LectName, rcalni, LngLname);
				LectName[LngLname]	=	'\0';
				/* Extraction du reste de la reférence variable:		*/
				pc++;
				/* On pointe après le # sur le véritable nom de champ	*/
			}else{
				/* Pas de # séparateur, donc le nom est simple:			*/
				pc	=	rcalni;
				strcpy(LectName, "");
			}
			/* Ensuite on génère le nom de la variable recevant le		*/
			/* résultat du calcul, par convention TOTnomvar:			*/
			/* Allouer place pour nom du champ de Référence Variable:	*/
			FmtI[NfmtI+i].Name	=	(char *)calloc(strlen(pc) + strlen("TOTxx") + 1, 1);
			/* Et copier le nom de la variable réceptrice:				*/
			/* Remarque: comme on peut avoir des totaux portant sur la	*/
			/* même variable mais à des niveaux d'agregation différents,*/
			/* on rajoute un n° de variable, pour qu'elles aient toutes */
			/* des noms différents.										*/
			strcpy(FmtI[NfmtI+i].Name, pc);
			/* Appel à la fonction de configuration de la UTI_TYPI:		*/
			/* On la CAST en UTI_TYPO, car c'est ce type de donnée qui	*/
			/* est requis. Cependant, comme les 2 structures on les		*/
			/* mêmes champs dans le même ordre, la fonction se comporte	*/
			/* de la même façon que l'on passe une variable d'un type ou*/
			/* de l'autre.												*/
			if (pGen->ConfigBindVar((UTI_TYPO *)(&FmtI[NfmtI+i]), LectName) == KO) return KO;
			sprintf(FmtI[NfmtI+i].Name, "TOT%0.2d%s", i, pc);
			i++;
		}else{
			pGen->SetErr("File:%s Line:%d: Nom de champ de calcul de rupture attendu et pourtant NULL\n",
				__FILE__, __LINE__);
			return KO;
		}
	}
	va_end(Marker);

	/* Allocation du tableau de Masques déclencheurs d'évènements:			*/
	MaskRupt	=	(MASK *)calloc(NevnP, sizeof(MASK));
	for(i = 0; i < NevnP; i++){
		/* Copie des masques:												*/
		memcpy(MaskRupt[i], MaskRupP[i], sizeof(MASK));
	}
	/* Allocation tableau de pointeurs sur les fonctions de "réaction":		*/
	EvnRupt	=	(UTI_FCTRUPT *)calloc(NevnP, sizeof(UTI_FCTRUPT));
	/* Copie des adresses des fonctions:									*/
	memcpy(EvnRupt, EvnRupP, NevnP*sizeof(UTI_FCTRUPT));
	Nevnt	=	NevnP;
	/* Initialiser pointeurs des pseudo-strucutres dans tableau des lignes	*/
	/* de sauvegarde du précédent évènèment vérifié correspondant:			*/
	for (e = 0; e < neS; e ++){
		/* On alloue la pseudo-structure elle-même:							*/
		SDat[e]	=	(void **)calloc(Nchp, sizeof(void *));
		/* On initialise à NULL les champs de la structure temporaire:		*/
		for (i = 0; i < Nchp; i++){
			if (i < NfmtI){
				/* Ce champ sera renseigné par la lecture:					*/
				SDat[e][i]	=	NULL;
			}else{
				/* Le champ doit être alloué et initialisé à zéro:			*/
				/* Pour cela, on alloue de la mémoire:						*/
				SDat[e][i]	=	calloc(1, FmtI[i].Lng);
				/* Par défaut on copie les octets de la donnée source, si	*/
				/* celle-ci n'est pas à NULL:								*/

				
				// REM: on arrive pas pour l'instant à adresser directement
				// lsrc par l'opérateur TCtn :: operator [ ]... à VOIR !!!!
				// lsrc	=	pGen->TbLect[FmtI[i].poslect];
				lsrc	=	(TLectG*)((TLectF *)pGen->TbLect->GotObj(FmtI[i].poslect));

				int	CurBuf;
				if (lsrc->TypeLecture == FETCH){
					CurBuf = ((TLectB *)lsrc)->CurBuf;
				}else{
					CurBuf = 0;
				}
				if (lsrc->Data[FmtI[i].posI]){
					/* Une donnée est présente dans la source.				*/
					/* Rem: en général, ce pointeur sera très souvent à NULL*/
					/* car la source lsrc n'a pas déjà été lue. Cependant	*/
					/* dans des cas particuliers, si la source lsrc a déjà	*/
					/* été lue lorsque l'on crée la Rupture, on peut alors	*/
					/* avoir des données. A tout hasard, on récupère tout de*/
					/* même les infos du champ source si toutefois il y en a*/
					memcpy(SDat[e][i], lsrc->Data[FmtI[i].posI], FmtI[i].Lng);
				}
				/* S'il s'agit de numériques, contrairement aux autres types*/
				/* ,que la source soit NULLE ou pas, on doit initialiser la	*/
				/* variable à zéro, afin de préparer les opérations de cumul*/
				/* De même, si le pointeur source est NULL, même si la		*/
				/* variable calculée est une chaîne, on effectue une RàZ.	*/
				if (
					(FmtI[i].Type == ORA_FLO) ||
					(FmtI[i].Type == ORA_INT) ||
					(!lsrc->Data[FmtI[i].posI])){
					/* RàZ la variable: le memset, remet à 0.0 les doubles,	*/
					/* à 0 les long et à "" les chaînes.					*/
					/* Rem: à priori, les chaînes de caractères n'ont que	*/
					/* peut de chance d'intervenir en temps que var calculée*/
					/* si ce n'est dans certain cas pour effectuer un		*/
					/* opérateur DISTINCT(champ).							*/
					memset(SDat[e][i], 0, FmtI[i].Lng);
				}
			}	// Fin du "Si variable au delà d'indice NfmtI
		}	// Fin du "For i..Nchp"
	}	// Fin du "For e...neS"

	/* Initialisation des masques indicateurs de rupture et déclencheurs des*/
	/* réactions:															*/
	for (i = 0; i < NRupt; i++){
		/* Par defaut tous les champs de rupture sont en rupture:			*/
		TbRupt[i]	=	RUPTON;
	}
	/* Normalement, à ce stade, tout est prèt pour le déclenchement des		*/
	/* lectures, qui appeleront automatiquement les CallBacks de réaction.	*/
	/* Les champs "récepteurs" des calculs sont alloués et initialisés,		*/
	/* le tableau des masques et des fonction est initialisé, ainsi que le	*/
	/* tableau des indices de position permettant d'accéder aux champs de	*/
	/* ruptures et au module de déterminer automatiquement lorsqu'il y a ou	*/
	/* non rupture et enfin d'appeler le CallBack "ad-hoc" de façon			*/
	/* automatique. La seule tâche qui n'est pas encore automatisée et qui	*/
	/* ne pourra peut être pas l'être (cela reste à étudier), est le code	*/
	/* des fonctions de réactions ou CallBacks dans lesquelles il faut		*/
	/* écrire le code de cumul, de comptage, ou de distinct.				*/
	/* En tout état de cause, l'automatisation des CallBacks, nécessiterait	*/
	/* de passer en paramètre à la présente fonction, outre les paramètres	*/
	/* actuels, la description du type de calcul à effectuer pour chaque	*/
	/* champ calculé: "SUM", "COUNT", "DISTINCT", ... et pourquoi pas,		*/
	/* MOY (moyenne), VAR (variance) ...									*/
	/* Cependant, cette automatisation serait certainement très complexe et	*/
	/* nécessiterait de générer automatiquement les tableaux des masques	*/
	/* déclencheurs, celui des pointeurs de CallBacks...					*/
	/* De plus, il faudrait gérer la hierarchisation des cumuls dans les cas*/
	/* où l'on gère plusieurs niveaux de SUM en même temps. Or, on sait que	*/
	/* dans de tels cas, la rupture du niveau le + agrégé, est également une*/
	/* rupture du niveau du dessus (un peu - agrégé). Il faudrait donc		*/
	/* gérer les hierarchies d'agrégation (nous verrons + tard).			*/
	return OK;

	// AUTRE REMARQUE IMPORTANTE:
	// -------------------------
	//
	// Dans le cas présent, on a pas envisagé que l'on pourrait avoir
	// également des champs de ruptures qui seraient répartis sur plusieurs
	// sources de lecture (bien entendu uniquement dans le cas des SYNCHRO)
	// Dans ce cas, il nous faudrait également préfixer (en option), le nom
	// de chaque champ de rupture à surveiller, par le nom de sa source.
	// MAIS cela impliquerait que le programmeur prenne soin:
	// 1: De trier TOUTES les source par rapport au champs de SYNCHRO
	//    (condition nécessaire de la SYNCHRO).
	// 2: MAIS aussi, ensuite de trier chaque source par rapport aux champs
	//    de rupture que celle-ci est sensée contenir. Nous sommes en effet
	//    partis de la supposition (toutefois assez vraissemblable) que l'on
	//    effectuait une jointure, et un regroupement par rapport à une seule
	//    source et un sous-ensemble des champs de la synchro, qui donc
	//    figurent dans chaque source mise en jeu.
	//    CEPENDANT, il est tout à fait envisageable, que le SUM() GROUP BY
	//    ne soit pas constitué des colonnes de la jointure.
	// 3: Il est alors nécessaire en + de l'OrderRupt[] de gérer le n°
	//    de la source ou se trouve la variable de rupture dont le nom figure
	//    dans la liste des paramêtres en entrée de la présente fonction.
	//    Ainsi lors de la fonction ComputeRupt, on se référera à un COUPLE
	//    n° de Source n°de champ et non plus seulement à un n° de champ.
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//						CLASSE TFICHIER										//
// Classe Utilitaire encapsulant le type de données FILE et permettant de	//
// Rendre la manipulation des fichiers plus simple. D'autre part celle-ci	//
// étant dérivée de la classe TObjDB, elle est susceptible d'être stockée	//
// dans des containers.														//
//																			//
// Par ailleurs, une fonctionnalité permettant d'effectuer des lectures		//
// Bufferisées est mis en place. Cela permet de lire les fichiers non pas	//
// par lignes en s'arrêtant à chaque \n, mais de lire des paquets de 'x'	//
// octets d'un coup, tout en laissant transparent l'utilisation de la		//
// fonction 'fgets', qui retourne la ligne suivante jusqu'au \n suivant.	//
//																			//
//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// Constructeur de la classe TFICHIER.										//
// Tous les parmaètres ont des valeurs par défaut, ce qui fait que l'on a	//
// pas besoin du constructeur "Basique" dont le rôle peut être assumé par	//
// la présente méthode.														//
// - 'Nom':       nom du fichier à ouvrir: par défaut "stdout".				//
// - 'opening':   booléen qui si VRAI provoque l'ouverture du fichier en	//
//                mode 'md'.												//
// - 'md'     :   Mode d'ouverture du fichier ("w", "r", "w+" etc...).		//
// - 'nb'     :   Taille du Buffer mémoire tampon de lecture/Ecriture en	//
//                octets. Cela permet d'effectuer des lectures/écritures	//
//                par blocs plutôt que par ligne. Pour cela, on utilise		//
//                alors les fonctions:										//
//                - 'Fgets()' plutôt que 'fgets()' (fonction (C) standarde)	//
//                - 'Fprintf()' plutôt que 'fprintf()' (standard (C)).		//
//                  mais cette dernière reste à écrire contrairement à		//
//                  'Fgets()' qui elle existe déjà.							//
// - 'selt'   :   Taille d'un élément (ou record) du buffer. Par défaut il	//
//                s'agit de la taille du type char, donc 1 octet. Cependant	//
//                il est possible d'effectuer des lectures par blocs		//
//                d'objets dont la taille est différente.					//
// Remarque: le fonctionnement de la classe permet d'utiliser ou pas les	//
// fonctionnalités de lectures bufferisées.									//
// Si l'on utilise les fonctions standardes (C) 'fgets', 'fprintf' ... avec	//
// le membre hFichier (par exemple fprintf(hFichier, "...%s", char*)), alors//
// la classe se comporte comme un fichier "NORMAL".							//
// Si on utilise les membres 'Fgets' ..., la version bufferisée des			//
// fonctions standardes (C) sont alors utilisées.							//
// Comme le format d'appel des fonctions bufferisées est le même que celui	//
// des fonctions standardes (C), il sera très facile de changer les appels	//
// existants pour bénéficier de la bufferisation. Il suffira de mettre en	//
// majuscule le 1er caractère de chaque fonction.							//
//////////////////////////////////////////////////////////////////////////////
TFichier :: TFichier(CString nom, short opening, CString md, long nb, long selt)
{
	szelt		=	selt;
	name		=	nom;
	if (nom == "stdout"){
		hFichier	=	stdout;		// Sortie std (pas besoin d'ouverture)
		mode		=	"w+";		// Mode=écriture (purement informatif)
		state		=	F_ISOPEN;
	}else{
		mode		=	md;
		if (opening){
			hFichier	=	fopen(name, mode);
			if (hFichier) state	=	F_ISOPEN; else state	=	F_OERROR;
		}else{
			hFichier	=	NULL;
			state		=	F_ISCLOS;
		}
	}
	fbuf	=	NULL;
	// Préparation du buffer de lecture
	SetBuff(nb);
	NbEnreg		=	0;
}
//////////////////////////////////////////////////////////////////////////////
// Destructeur de la classe TFICHIER.										//
//////////////////////////////////////////////////////////////////////////////
TFichier :: ~TFichier()
{
	if ((hFichier) && (hFichier != stdout)) fclose(hFichier);
	if (fbuf) free(fbuf);
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void TFichier :: Close( )
{
	if ((hFichier) && (hFichier != stdout)) fclose(hFichier);
	hFichier	=	NULL;
	state		=	F_ISCLOS;
	NbEnreg		=	0;
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Initialisation de la taille du buffer de fichier.						//
// Ne doit être fait qu'une fois, ou tout du moins pas après le début de la	//
// Lecture/Ecriture.														//
//////////////////////////////////////////////////////////////////////////////
void TFichier :: SetBuff(long nb)
{
	nelts	=	0;
	if (fbuf){
		free(fbuf);
	}
	szbuf	=	nb;
	if (! (fbuf = (char *)calloc(nb, sizeof(char)))){
		szbuf	=	0;
		Close();
		state	=	F_OERROR;
	}
	// Pointeur sur le caractère courant
	ppos	=	fbuf;
	fpos	=	0;
	return;
}
//////////////////////////////////////////////////////////////////////////////
// Lecture d'un BLOC de données.											//
//////////////////////////////////////////////////////////////////////////////
size_t TFichier :: Fread( )
{
	// nelts = nombre d'éléments ls correctement et de taille szelt
	// Si tout est lu correctement car on est pas en FIN et que l'on
	// a pas eu d'erreur, on a nelts == szbuf.
	nelts	=	fread(fbuf, szelt, szbuf, hFichier);
	if (feof(hFichier)) state	=	F_EOF;
	if (ferror(hFichier)) state =	F_OERROR;
	fpos	=	0;
	ppos	=	fbuf;
	return nelts;
}

//////////////////////////////////////////////////////////////////////////////
// Lecture Bufferisée équivalente à "fgets" dans un fichier "Normal".		//
//////////////////////////////////////////////////////////////////////////////
char *TFichier :: Fgets(char *string, int n)
{
	char	*pc = string;
	// Remarque: si on ne trouve pas de fin de ligne avant la fin du buffer,
	// on lit un nouveau buffer.
	// Cependant, si il n'y a toujours pas de \n dans le buffer neuf, alors
	// on renvoie une erreur
	if (fpos == nelts){
		// On a déjà lu le dernier caractère au tour préédent:
		// On commence par lire la totalité du buffer
		if (!Fread()) return NULL;
	}
	while (fpos < nelts){
		// Il reste des éléments non examinés dans le buffer
		// On recherche le prochain \n sachant que le pointeur de départ
		// est 'ps'
		while (fpos< nelts){
			// Il faut contrôler que l'on ne sort pas du buffer de retour
			// en tenant compte qu'il faut la place pour un \0 final.
			if (*ppos == 13){
				// Si on a affaire à un retour chariot, on l'ignore.
				// Ainsi on est compatible avec la fonction 'fgets'
				// Standarde du (C)
				ppos++;
				fpos++;
			}
			if (pc > string + (n - 2)) return NULL;
			*pc++	=	*ppos;
			if (pc == string + (n - 1)){
				// Il reste juste un caractère pour le \0 et on a pas trouvé de
				// \n => on met le \0 et on renvoie la chaîne
				*pc	=	'\0';
				return string;
			}
			if (*ppos == '\n'){
				// Si on trouve un \n, on rajoute un \0 dans la chaîne
				// destination et on sort
				*pc	=	'\0';
				ppos++;
				fpos++;
				return string;
			}
			ppos++;
			fpos++;
		}
		// On a fini sans trouver de \n
		// Comme on a déja transféré les données lues de la position courante
		// à la fin de 'fbuf', on lit à nouveau un buffer entier
		Fread();
		if (!nelts){
			// Rajouter un \0 en fin de la dernière chaîne lue
			*pc	=	'\0';
			return string;
		}
	}
	return NULL;
}
//////////////////////////////////////////////////////////////////////////////
// Ouverture du TFICHIER.													//
//////////////////////////////////////////////////////////////////////////////
int TFichier :: Open(CString md)
{
	// Si le fichier est déjà ouvert, on le ferme et on le réouvre
	// avec le mode demandé.
	// Par contre, si il est déjà ouvert avec le même mode, on considère
	// simplement que c'est une erreur et qu'on a demandé 2 fois la même chose
	// donc on ne le ferme pas et on ne tente pas non plus de le ré-ouvrir
	if (hFichier){
		if (md != mode){
			fclose(hFichier);
		}else{
			return 1;	// ok déjà ouvert dans le bon mode
		}
	}
	mode		=	md;
	if (name != "stdout"){
		hFichier	=	fopen(name, mode);
	}else{
		hFichier	=	stdout;
	}
	if (!strchr(mode, '+')){
		NbEnreg = 0;
	}
	if (!hFichier){
		state	=	F_OERROR;
		return 0;
	}
	state	=	F_ISOPEN;
	return 1;		// Ok
}
//////////////////////////////////////////////////////////////////////////////
// Ecriture dans un TFICHIER comme la commande fprintf avec nombre			//
// d'arguments variables.													//
//////////////////////////////////////////////////////////////////////////////
int TFichier :: Write(char *format, ...)
{
	va_list Marker;
	FILE	*ft;
	char	fmt[FILE_BUFFER];
   
	memset(fmt, 0, sizeof(fmt));
	strcat(fmt, format);
	ft = (hFichier) ? hFichier:stdout;
	va_start (Marker, format);
	vfprintf(ft, fmt, Marker);
	if (hFichier) NbEnreg++;
	va_end   (Marker);
	fflush(ft);
    return OK;
}

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
#if 0
/****************************************************************************/
//////////////////// FONCTIONS TEST RUPTURES ///////////////////////////:
/// A SORTIR de la LIB ensuite
/****************************************************************************/
/* Que fait-on lorsque l'on a un des 3 champs en rupture:					*/
/* Le compte change: la donnée courrante EcncourC pointe sur le nouveau cpt	*/
/* La structure EncourP possède le total pour le compte précédent en rupture*/
/****************************************************************************/
short CallOnRuptCompt(TLectG *l, short evS)
{
	char	tmp1[10], tmp2[10];
	TypeA	*EncourC	=	(TypeA *)l->Data;
	TypeA	*EncourP	=	(TypeA *)l->SDat[evS];
	TLectG	*e3			=	(TLectG*)((TLectF *)l->pGen->TbLect->GotObj(2));


	/* Ecrire le sous-total du compte fini:			*/
	if (EncourP->codbanqu){
		sprintf(tmp1, "%0.5ld", *EncourP->codbanqu);
	}else{
		strcpy(tmp1, "NULL");
	}
	if (EncourP->codguori){
		sprintf(tmp2, "%0.5ld", *EncourP->codguori);
	}else{
		strcpy(tmp2, "NULL");
	}
	/* Afficher le total de la rupture dans le fichier d'erreur:		*/
	/* En principe, on l'ecirait plutôt dans un fichier de sortie pour	*/
	/* loader, ou bien on ferait un INSERT dans la base.				*/

	if (evS == 1){	// 1 est l'indice de l'evenement SYNCHRO
		/* Evènement de RUPTURE lié à la synchro:		*/
		/*STT_Erreur(l->pGen,
			"TOTAL COMPTE SYNC:|%.5s|%.5s|%.11s|%12.3lf|\n",
			tmp1, tmp2, EncourP->numcompt, *EncourP->TOT00nbrtival);**/

			e3->UtiWrite(evS, l->status);
	}else{
		/* Evènement de RUPTURE lié au NOT EXISTS:		*/
		/*STT_Erreur(l->pGen,
			"TOTAL COMPTE NEXI:|%.5s|%.5s|%.11s|%12.3lf|\n",
			tmp1, tmp2, EncourP->numcompt, *EncourP->TOT00nbrtival);*/
	}


	/* Si ce n'est pas la rupture de fin:	*/
	if (l->status == OK){
		/* Remise à la nouvelle valeur initiale du total par compte:		*/
		if (EncourC->nbrtival){
			(*EncourP->TOT00nbrtival) = *(EncourC->nbrtival);
			/* Ajout au total par guichet:									*/
			(*EncourP->TOT01nbrtival) += *(EncourC->nbrtival);
		}else{
			/* le NULL de nbrtival est interprété comme un zéro dans total	*/
			(*EncourP->TOT00nbrtival)  = 0;
		}
		(*EncourP->TOT02codguori)++;
	}
	return OK;
}
/****************************************************************************/
/* Que fait-on lorsque l'on a les 3 champs en rupture:						*/
/* Remarque: si le guichet change, le compte aussi mais le traitement est	*/
/* effectué par un autre evènemement.										*/
/****************************************************************************/
short CallOnRuptGuich(TLectG *l, short evS)
{
	char	tmp1[10], tmp2[10];
	TypeA	*EncourC	=	(TypeA *)l->Data;
	TypeA	*EncourP	=	(TypeA *)l->SDat[evS];
	TLectG	*e4			=	(TLectG*)((TLectF *)l->pGen->TbLect->GotObj(3));

	/* Ecrire le sous-total du compte fini:			*/
	if (EncourP->codbanqu){
		sprintf(tmp1, "%0.5ld", *EncourP->codbanqu);
	}else{
		strcpy(tmp1, "NULL");
	}
	if (EncourP->codguori){
		sprintf(tmp2, "%0.5ld", *EncourP->codguori);
	}else{
		strcpy(tmp2, "NULL");
	}
	if (evS == 1){	// 1 est l'indice de l'evenement SYNCHRO
		/* Ecrire les infos de cumul par rapport aux guichet:			*/
		/*STT_Erreur(l->pGen,
			"TOTAL GUICHET SYNC:|%.5s|%.5s|%.11s|%12.3lf|\n",
			tmp1, tmp2, EncourP->numcompt, *EncourP->TOT01nbrtival);*/
		e4->UtiWrite(evS, l->status);
	}else{
		/*STT_Erreur(l->pGen,
			"TOTAL GUICHET NEXI:|%.5s|%.5s|%.11s|%12.3lf|\n",
			tmp1, tmp2, EncourP->numcompt, *EncourP->TOT01nbrtival);*/
	}

	/* Si ce n'est pas la rupture de fin */
	if (l->status == OK){
		/* Remise à 0 du total par guichet:							*/
		/* Rem: on le RaZ et on ne le met pas à la valeur intiale	*/
		/* de encourC->nbrtival, car comme on appelle ensuite la	*/
		/* fonction de rupture de compte, c'est elle qui va le faire*/
		/* de même que c'est elle qui après avoir ecrit le cumul du	*/
		/* compte fini, remettra au nouveau nbrtival le cumul pour	*/
		/* le nouveau compte:										*/
		*EncourP->TOT01nbrtival		= 0;
		*EncourP->TOT02codguori		= 0;
	}

	/* On appelle la rupture de compte:	*/
	CallOnRuptCompt(l, evS);

	/* La rupture de guichet EST AUSSI, une rupture de COMPTE:		*/
	/* Remarque: soit il faut coder toutes les combinaisons			*/
	/* possibles pour les ruptures de comptes dans les évènements	*/
	/* Ainsi que toutes les combinaisons possibles pour les ruptures*/
	/* de guichet, ce qui donnera:									*/
	/* Changement de compte:										*/
	/* --------------------											*/
	/* CODBANQU			CODGUORI			NUMCOMPT				*/
	/* --------			--------			--------				*/
	/* TRUE				FALSE				FALSE					*/
	/* FALSE			TRUE				FALSE					*/
	/* FALSE			FALSE				TRUE					*/
	/* TRUE				TRUE				FALSE					*/
	/* FALSE			TRUE				TRUE					*/
	/* TRUE				FALSE				TRUE					*/
	/* TRUE				TRUE				TRUE					*/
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
	/* Mais ce qui fait 7 pour les comptes et 6 pour les guichet	*/
	/* avec en plus un cas pour FALSE FALSE FALSE (incrémentation)	*/
	/* Il peut alors être + SIMPLE de déclencher l'vènement de		*/
	/* rupture du compte, lorsque la rupture du guichet arrive: en	*/
	/* effet, si on a rupture du guichet, on a forcément rupture du	*/
	/* compte ce que l'on voit dans les cas précédents où les cas de*/
	/* rupture de guichet sont un sous-ensemble des cas de ruptures	*/
	/* des comptes:													*/
	/* dans ce cas on se limite à:									*/
	/* Changement de compte:										*/
	/* --------------------											*/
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


	return OK;
}

/****************************************************************************/
/* Que fait-on lorsque l'on a pas de rupture:								*/
/* On se contente de cumuler le/les champ(s) dont on veut faire la SUM()	*/

/****************************************************************************/
short CallOnRuptNone(TLectG *l, short evS	/* #### */)
{
	TypeA	*EncourC	=	(TypeA *)l->Data;
	TypeA	*EncourP=	(TypeA *)l->SDat[evS];	/* ###*/

	if (l->status == OK){
		/* On teste la non NULLité de la colonne car si NULL dans ORACLE,	*/
		/* NULL aussi dans les variables:									*/
		if (EncourC->nbrtival){
			(*EncourP->TOT00nbrtival) += *(EncourC->nbrtival);
			(*EncourP->TOT01nbrtival) += *(EncourC->nbrtival);
		}
		(*EncourP->TOT02codguori)++;
	}
	return OK;
}
#define NSRCS 2
/****************************************************************************/
/* Test des 2 mêmes Ruptures mais avec en plus la SYNCHRO sur ENCOUR-COMPTE	*/
/* Cela revient à faire un insert .... SUM()..group by à partir d'une		*/
/* jointure sur 2 tables, et d'inserer le resultat dans une 3ième table.	*/
/****************************************************************************/
short Test6(TObjRDBMS	*pGen)
{
	TLectG		*l1, *l2;	/* Objets de lecture	*/
	short		Retour;
	TSynchro	*Synchro;	/* Objet de synchro		*/
	TLectG		*l3,*l4;

	// On crée une 1ère structure de lecture FETCH sur ENCOUR
	l1 = new TLectB(
		pGen->CurCon(),						// Connexion
		pGen,								// Infos Gen
		"SELECT codbanqu,codguori,numcompt,codvareg,nbrtival FROM ENCOUR where rownum<201 ORDER BY codbanqu,codguori,numcompt",
		"ReqName1",							// Nom Source
		4									// Taille Buffer
	);
	// On crée une 2nde structure de lecture FETCH sur COMPTR
	l2 = new TLectB(
		pGen->CurCon(),						// Connexion
		pGen,								// Infos Gen
		"SELECT codbanqu,codguori,numcompt FROM comptr ORDER BY codbanqu,codguori,numcompt",
		"ReqName2",							// Nom Source
		4									// Taille Buff
	);
	// Création de la SYNCHRO qui effectuera automatiquement les appels
	// aux calculs de Ruptures:
	Synchro	=	new TSynchro(
		pGen,
		NSRCS,			// Nombre sources à synchroniser = 2
		3,				// Nombres champs de clé de synchro
		DELSPACBEG|		// Options:	ignore ' '	AVANT
		DELSPACEND|		//			ignore ' '	APRES
		IGNORECASE,		//			ignore		CASSE
		l1,				// 1ère structure de lecture
		l2,				// 2nde structure de lecture
		"codbanqu",		// 1er champ de synchro
		"codguori",		// 2nd champ de synchro
		"numcompt"		// 3me champ de synchro
	);
	// Initialisation des évènements de la synchro:
	Synchro->Events	=	EVN2;
	Synchro->NEvts	=	NEVNT2;

	
	// Initialisation Ruptures: on va va faire SUM(encours) group by
	// codbanqu, codguori, numcompt pour tous codavreg du compte.
	// Les pointeurs de fonctions de ruptures contenues dans EVNRUPT
	// seront appeléees automatiquement loprsqu'il y aura SYNCHRO
	// ou non selon que la rupture est liée à une synchro ou non,
	// et ce callback de rupture est écrit pour appeler l'écriture
	// d'une des requêtes ReqWri1 ou ReqWri2.
	l1->UtiLectInitRupt2(
			NEVNRUPT,			// Nombre d'évènements de rupture =8 dans cet exemple
			MASKRUPT,			// Tableau des masques de ruptures avec {RUPTON, RUPTOF, RUPTOR} (8 donc)
			EVNRUPT,			// Tableau des CallBacks de ruptures
			NRUPT,				// Nombre de champs de ruptures
			3,					// Nombre de champs calculés en sortie (**) 
			"codbanqu",			// 1er champ de rupture
			"codguori",			// 2nd champ de rupture
			"numcompt",			// 3me champ de rupture
			"ReqName1#nbrtival",// Référence destination du 1er champ calculé
			"ReqName1#nbrtival",// Référence destination du 2nd champ calculé
			"ReqName1#codguori"	// Référence destination du 3me champ calculé
			);
	// (**) ICI, le nombre de champs calculés en sortie est de 3:
	// En effet, on veut comptabiliser le nombre de nbrtival (SUM(nbrtival))
	// à 2 niveaux de regroupement différents:
	// - Regroupés au niveau intermédiaire (codguori)
	// - Regroupés au niveau le plus fin (numcompte)
	// - Puis on veut calculer le nombre de guichets (COUNT(codguori))

	// Remarque1: contrairement à ORACLE et au SQL, qui permet d'effectuer
	// des regroupements par GROUP BY, MAIS à un seul niveau d'agrégation
	// pour une requête, avec les ruptures, on peut effectuer des calculs
	// d'agrégation à tous les niveaux de regroupement de la requête
	// simultanéement !!

	// Remarque2: pour l'instant on ne gère pas automatiquement les formules
	// de calcul.
	// Cela signifie que l'on ne précise pas la formule de calcul pour chaque
	// champ calculé.
	// En effet, on pourrait dans l'initialisation de la rupture spécifier que
	// - ReqName1#nbrtival est un SUM() regroupé au niveau codguori,
	// - ReqName1#nbrtival est un SUM() regroupé au niveau numcompt,
	// - ReqName1#codguori est un COUNT() regroupé au niveau codbanqu ...
	// De plus pour faire cela, il faudrait générer automatiquement les
	// CallBacks correspondants, alors que pour l'instant c'est au programmeur
	// d'écrire les CallBacks et c'est ICI que sont définis les niveau de
	// regroupement et les méthodes d'agrégation.
	// Par contre, ce qui est automatisé, c'est la génération des espaces de
	// stockage des résultats des calculs d'agrégation.
	// On génère en effet automatiquement des variables avec des noms composés.
	// :ReqName1#TOT00nbrtival <=> TOTAL (SUM)  des ReqName1#nbrtival regroupés
	// par rapport à numcompt
	// :ReqName1#TOT01nbrtival <=> TOTAL (SUM)  des ReqName1#nbrtival regroupés
	// par rapport à codguori
	// :ReqName1#TOT02codguori <=> TOTAL (COUNT) des ReqName1#codguori regroupés
	// par rapport à codguori


	// Création d'une structure d'écriture sur table des sortie TMPENC
	// Comme on a créé AVANT une rutpure avec un champ calculé
	// on a le droit, de faire référence au total (SUM() group by..),
	// TOT00nbrtival dans la requête d'insertion, car ce champ a été défini
	// automatiquement.
	l3 = new TLectB(
		pGen->CurCon(),						// Connexion
		pGen,								// Infos Gen
		"INSERT INTO tmpenc(codbanqu,codguori,numcompt,nbrtival) VALUES(\
		:ReqName1#codbanqu,:ReqName1#codguori,:ReqName1#numcompt,:ReqName1#TOT00nbrtival)",
		"ReqWri1",							// Nom requête
		4									// Taille Buff
	);
	// Création d'une structure d'écriture sur table des sortie TMPENC
	// on a le droit, de faire référence au total (SUM() group by..),
	// TOT01nbrtival dans la requête d'insertion, car ce champ a été défini
	// automatiquement.
	// De même que pour TOT02codguori (COUNT)
	l4 = new TLectB(
		pGen->CurCon(),						// Connexion
		pGen,								// Infos Gen
		"INSERT INTO tmpenc(codbanqu,codguori,nbrtival,entier) VALUES(\
		:ReqName1#codbanqu,:ReqName1#codguori,:ReqName1#TOT01nbrtival,:ReqName1#TOT02codguori)",
		"ReqWri2",							// Nom requête
		4									// Taille Buff
	);
	// Initialisation de la Synchro:
	Synchro->SyncInit();
	// Boucle de synchro
	while ((Retour = Synchro->Synchronize()) == OK){
		if (Retour != OK) break;
	}
	return Retour;
}

/****************************************************************************/
/* ACTION de ldb2 < lfic.													*/
/****************************************************************************/
short EvntA(TSynchro *S)
{
	// Comme la présente fonction de CallBack de SYNCHRO est appelée
	// dans le cadre d'une SYNCHRO/RUPTURE, on aurait très bien pu ne pas définir
	// de CallBack du tout.
	// C'est pourquoi cette fonction ne fait rien !!
	// En effet, dans les SYNCHRO/RUPTURES, ce sont les CallBacks de Rupture
	// qui effectuent le travail !!
	int Retcode = 0;
	return Retcode;
}
/****************************************************************************/
/* ACTION de SYNCHRO.														*/
/****************************************************************************/
short EvntB(TSynchro *S)
{
	// Comme la présente fonction de CallBack de SYNCHRO est appelée
	// dans le cadre d'une SYNCHRO/RUPTURE, on aurait très bien pu ne pas définir
	// de CallBack du tout.
	// C'est pourquoi cette fonction ne fait rien !!
	// En effet, dans les SYNCHRO/RUPTURES, ce sont les CallBacks de Rupture
	// qui effectuent le travail !!
	int Retcode = 0;
	return Retcode;
}
#endif
