///////////////////////////////////////////////////////////////////////////////
///			MODULE de DEFINITION des ROUTINES MATHEMATIQUES de BASE servant	///
//			par exemple à CLASSB.CPP (dans le cadre des matrices et autres	///
//			objets mathémiques), ainsi qu'à IGRAPH.CPP (maths géométrie).	///
//																			///
// Ce module regroupe les classes dédiées aux calculs mathématiques			///
// élémentaires																///
// graphiques, c'est à dire:												///
//																			///
///			Le Vendredi 22/11/2002.											///
///		Auteur:	SIMON Guillaume.											///
///////////////////////////////////////////////////////////////////////////////

#ifndef CLASSB
	#include "classb.h"
	#define CLASSB
#endif

#define CMATHS


#define		PI					3.141592654
#define		IOTA				0.00000000001	// infini petit
#define		EPSILON_DIST		0.001			// petite quantite linéaire
#define		EPSILON_COEF		0.001			// petite quantite pour les
												// %, les rapports ...
//////////////////////////////////////////////////////////////////////////////
// Code retour pour la version InterSegRefs, qui prend en paramètre des		//
// TVect déjà alloués et non créés à l'interieur de la fonction.			//
// Ce n'est donc pas la nullité des pointeurs en sortie qui peut indiquer	//
// la nature de l'intersection, mais uniquement le code retour.				//
// Définition des composantes du code retour pour intersections de segments	//
// On a une suite de 3 indicateurs pour chaque segment, ce qui fait 6 bits	//
// à renseigner (1,2,4,8,16,32): AAABBB										//
// Segment A:																//
// - Bit 32: 1 si une intersection est définie sur le segment A (dans ce cas//
//           le TVect 'res1' est renseigné. 0 si cette variable n'a pas de	//
//           signification.													//
// - Bit 16: 1 si le coefficient linéaire sur le segment A à une			//
//           signification, 0 sinon.										//
// - Bit 08: 1 si le coefficient sur le segment A est fini c'est à dire		//
//           appartient à [0...1].											//
// Segment B:																//
// - même signifiaction que pour A mais avec les bits 04, 02 et 01			//
//																			//
// On accedera à ces information par des ou/et binaires.					//
//////////////////////////////////////////////////////////////////////////////
#define	A_ISPNT		256
#define	B_ISPNT		128
#define	PARALEL		64
#define	INTER_A		32
#define	ALPHA_A		16
#define	ONSEG_A		 8
#define	INTER_B		 4
#define	ALPHA_B		 2
#define	ONSEG_B		 1


///////////////////////////////////////////////////////////////////////////////
///////////////////////// ~~ FONCTIONS GENERIQUES ~~///////////////////////////
///////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en degrés vers des radians.						//
//////////////////////////////////////////////////////////////////////////////
double DegRad(double ang);
double DegRad(double *ang);
TReel  DegRad(TReel ang);
TReel& DegRad(TReel *ang);
//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en radians vers des degrés.						//
//////////////////////////////////////////////////////////////////////////////
double RadDeg(double ang);
double RadDeg(double *ang);
TReel  RadDeg(TReel ang);
TReel& RadDeg(TReel *ang);


//////////////////////////////////////////////////////////////////////////////
// Version de la fonction de calcul d'intersection 3D entre segments avec	//
// informations portées par le code retour (voir #defines correspondants au	//
// début de ce même HEADER). Les paramètres TVect et doubles sont passés en	//
// références et non en adresses de pointeurs. Ce qui fait que l'on a pas	//
// besoin de libérer les pointeurs en retour de fonction et que le code de	//
// la fonction est un peu plus lisible.										//
//////////////////////////////////////////////////////////////////////////////
unsigned long InterSeg(
			   TVect	&a1,		TVect	&a2,		// Segment A
			   TVect	&b1,		TVect	&b2,		// Segment B
			   double	&c1,		double	&c2,		// Coefficient d'inter sur A,B
			   TVect	&i1,		TVect	&i2			// Points Résultat d'inter
			   );
//////////////////////////////////////////////////////////////////////////////
// version moins copmplète avec des double* au lieu de références sur des	//
// TVect.																	//
//////////////////////////////////////////////////////////////////////////////
short InterSeg(
			   double	*pta1,	double	*pta2,	// Segment A
			   double	*ptb1,	double	*ptb2,	// Segment B
			   double	*al1,	double	*al2,	// Coefficient d'inter sur A,B
			   double	*ptres					// Point Résultat d'inter
			   );
//////////////////////////////////////////////////////////////////////////////
// Création d'une polyligne décalée d'une distance 'dist' par rapport à		//
// celle d'origine.															//
//////////////////////////////////////////////////////////////////////////////
int DecalePoly (	TList*	lspt,
					double	dist, 
					int		droite,
					TList*	lsres,
					double	corr );

double ACos(double cosa, TVect& v);

short Polar(TVect& pt1, double ang, double dist, TVect& res);
short Polar(TVect& pt1, double angXZ, double angYZ, double dist, TVect& res);

short CheckPoly(TList *lspt);

short PtEqual  ( double	*pt1, double *pt2);

void  CombLine(double	*pt1,	double	*pt2,
			   double	al,		double	*ptres	);


