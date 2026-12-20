#include "stdafx.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>

#ifndef CMATHS
	#include	"cmaths.h"
	#define		CMATHS
#endif

//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en degrés vers des radians.						//
// Remarque: la conversion ne modifie pas la donnée source.					//
//////////////////////////////////////////////////////////////////////////////
double DegRad(double ang)
{
	return((ang / 180) * PI);
}
//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en degrés vers des radians.						//
// Remarque: la conversion modifie la donnée source.						//
//////////////////////////////////////////////////////////////////////////////
double DegRad(double *ang)
{
	*ang	=	(*ang / 180) * PI;
	return *ang;
}
//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en degrés vers des radians.						//
// Remarque: la conversion ne modifie pas la donnée source.					//
//////////////////////////////////////////////////////////////////////////////
TReel DegRad(TReel ang)
{
	return(TReel((ang.data / 180) * PI));
}
//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en degrés vers des radians.						//
// Remarque: la conversion modifie la donnée source.						//
//////////////////////////////////////////////////////////////////////////////
TReel& DegRad(TReel *ang)
{
	ang->data = (ang->data / 180) * PI;
	return (*ang);
}

//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en radians vers des degrés.						//
// Remarque: la conversion ne modifie pas la donnée source.					//
//////////////////////////////////////////////////////////////////////////////
double RadDeg(double ang)
{
	return( (ang / (2 * PI)) * 360);
}
//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en radians vers des degrés.						//
// Remarque: la conversion modifie la donnée source.						//
//////////////////////////////////////////////////////////////////////////////
double RadDeg(double *ang)
{
	*ang	=	(*ang / (2 * PI)) * 360;
	return *ang;
}
//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en radians vers des degrés.						//
// Remarque: la conversion ne modifie pas la donnée source.					//
//////////////////////////////////////////////////////////////////////////////
TReel RadDeg(TReel ang)
{
	return(TReel((ang.data / (2 * PI)) * 360));
}
//////////////////////////////////////////////////////////////////////////////
// Conversion d'un angle en radians vers des degrés.						//
// Remarque: la conversion modifie la donnée source.						//
//////////////////////////////////////////////////////////////////////////////
TReel& RadDeg(TReel *ang)
{
	ang->data = (ang->data / (2 * PI)) * 360;
	return (*ang);
}
//////////////////////////////////////////////////////////////////////////////
// COMBLINE																	//
// Effectue la combinaison lineaire de 2 vecteurs en fonction du			//
// coefficient:al. Renvoie le point resultant dans ptres.					//
//																			//
//////////////////////////////////////////////////////////////////////////////
void  CombLine(double	*pt1,	double	*pt2,
			   double	al,		double	*ptres	)
{
	ptres[0] = al*pt1[0] + (1-al)*pt2[0];
	ptres[1] = al*pt1[1] + (1-al)*pt2[1];
	ptres[2] = al*pt1[2] + (1-al)*pt2[2];
	return;
}

//////////////////////////////////////////////////////////////////////////////
// Teste l'égalité d'un point MAIS en 2D seulement.							//
//////////////////////////////////////////////////////////////////////////////
short PtEqual  ( double	*pt1, double	*pt2)
{
	if ((fabs( pt1[0] - pt2[0]) < EPSILON_DIST) && (fabs(pt1[1] - pt2[1]) < EPSILON_DIST)){
		return 1;
	}else{
		return 0;
	}
}
//////////////////////////////////////////////////////////////////////////////
// INTERSEG																	//
// Effectue le calcul de l'intersection entre les segments pta1->pta2   	//
// et ptb1->ptb2. Renvoie dans ptres le point d'intersection, dans al1  	//
// le coefficient de combinaison lineaire sur le segment a, dans al2 le 	//
// coefficient du segment b et retourne une valeur entiere:             	//
//  1: les segment appartiennent a la meme droite                       	//
//  2: les segment sont sur 2 droites paralelles                        	//
//  0: il existe une intersection unique sur ou en dehors des segments  	//
//     selon la valeur des coefficients                                 	//
//																			//
// Remarque: contrairement à la version à base de TVect et + complète, la	//
// présente fonction ne prend pas en compte la coordonnée Z.				//
//////////////////////////////////////////////////////////////////////////////
short InterSeg(
			   double	*pta1,	double	*pta2,	// Segment A
			   double	*ptb1,	double	*ptb2,	// Segment B
			   double	*al1,	double	*al2,	// Coefficient d'inter sur A,B
			   double	*ptres					// Point Résultat d'inter
			   )
{
	double a, b, c, d, e, f, den, num;
	int typ;

	a = pta1[0]-pta2[0];
	b = ptb1[0]-ptb2[0];
	c = ptb2[0]-pta2[0];
	d = pta1[1]-pta2[1];
	e = ptb1[1]-ptb2[1];
	f = ptb2[1]-pta2[1];

	den = (b*d)-(e*a);
	num = (f*a)-(c*d);

	if (den == 0.0){
		// segments paralleles
		if ( (c*e) == (f*b) ){
			// segments paralleles et confondus 
			typ = 1;
			if (PtEqual(pta1,ptb1)){
				*al1=1.0; *al2=1.0;
				ptres[0] = pta1[0]; ptres[1] = pta1[1]; ptres[2] = pta1[2];
				return typ;
			}
			if (PtEqual(pta1,ptb2)){
				*al1=1.0; *al2=0;
				ptres[0] = pta1[0]; ptres[1] = pta1[1]; ptres[2] = pta1[2];
				return typ;
			}
			if (PtEqual(pta2,ptb1)){
				*al1=0; *al2=1.0; 
				ptres[0] = pta2[0]; ptres[1] = pta2[1]; ptres[2] = pta2[2];
				return typ;
			}
			if (PtEqual(pta2,ptb2)){
				*al1=0.0; *al2=0.0;
				ptres[0] = ptb2[0]; ptres[1] = ptb2[1]; ptres[2] = ptb2[2]; 
				return typ;
			}
			return typ;
		}else{
			return 2;  // segment paralleles mais non confondus 
		}
	}else{
		// segments non paralleles=>intersection 
		typ = 0;
		(*al2) = num/den;

		// REM: dans certains cas limite on a a differente de 0 mais tend vers 0
		// et le test a!=0 renvoie vrai. MAIS la division par 0.0000...x
		// entraine une perte de decimales qui peut provoquer une erreur
		// d'estimation. On a eu un exemple ou la fonction renvoyait une
		// intersection pour al1 = 1.0 alors qu'en fait par la seconde methode
		// (comme si a etait=0) on trouvait al1=1.000000x ce qui signifie
		// que l'intersection n'est pas sur le segment. Ceci peut etre tres
		// embetant mais on peut y remedier par la technique suivante.
		// Si a est tres proche de 0 on peut regarder si d est != 0 car dans
		// ce cas on peut appliquer la seconde methode de calcul qui elle
		// renverra le bon resultat. 
		if ( (fabs(a) > IOTA) || ( (d == 0.0) && (a != 0.0) ) ){
			*al1 = ((*al2)*b+c)/a;
		}else{
			*al1 = ((*al2)*e+f)/d;
		}
		CombLine(pta1,pta2,*al1,ptres);
		return typ;
	}
}
//////////////////////////////////////////////////////////////////////////////
// Calcule l'intersection entre 2 segments et renvoie un jeu d'informations	//
// sous forme d'indicateurs binaires dans le code retour.					//
// Les infroamtions sont les suivante:										//
//																			//
// ONSEG_A	: l'intersection est physiquement sur le segment fini A			//
// ONSEG_B	: l'intersection est physiquement sur le segment fini B			//
// ALPHA_A	: le coefficient de combinaison linéaire sur A est calculable	//
//            ce qui n'est pass toujours le cas même si une intersection	//
//            existe. Il suffit par exemple que A soit un point.			//
//            ce coefficient est donc renseigné dans c2.					//
// ALPHA_B	: le coefficient de combinaison linéaire sur A est calculable	//
//            ce coefficient est donc renseigné dans c2.					//
// INTER_A	: le point d'intersection sur le segment A est renseigné		//
// INTER_B	: le point d'intersection sur le segment B est renseigné		//
//																			//
// Remarque: INTER_A et INTER_B ne sont pas forcément le même point. C'est	//
//           le cas le plus fréquent mais si on a 2 segments confondus, on	//
//           peut dans certains cas récupérer 2 points distincts. L'un au -	//
//           est alors une extremité d'un segment et l'autre est au milieu	//
//           de l'autre segment. Enfin il s'agit d'un cas très particulier.	//
//////////////////////////////////////////////////////////////////////////////
unsigned long InterSeg(
			   TVect	&a1,		TVect	&a2,		// Segment A
			   TVect	&b1,		TVect	&b2,		// Segment B
			   double	&c1,		double	&c2,		// Coefficient d'inter sur A,B
			   TVect	&i1,		TVect	&i2			// Points Résultat d'inter
			   )
{
	double			a, b, c, d, e, f, g, h, i, den1, den2, den3;
	short			flg = 0;
	unsigned long	codret = 0;
	// Définition des variables de calcul intermédiaire:
	a = a1[AXX]-a2[AXX];
	b = b2[AXX]-b1[AXX];
	c = a2[AXX]-b2[AXX];
	d = a1[AXY]-a2[AXY];
	e = b2[AXY]-b1[AXY];
	f = a2[AXY]-b2[AXY];
	g = a1[AXZ]-a2[AXZ];
	h = b2[AXZ]-b1[AXZ];
	i = a2[AXZ]-b2[AXZ];
	// Calcul des dénominateurs des 3 équations car on a affaire à
	// un système surdéterminé de 3 équation à 2 inconnues.
	den1 = (e*a) - (b*d);
	den2 = (d*h) - (e*g);
	den3 = (a*h) - (b*g);
	// Recherche  d'une équation "soluble"
	if ((fabs(den1) > IOTA) && (fabs(a)>IOTA)){
		c2	=	((c*d) - (f*a))/den1;
		c1	=	(-c -(c2)*b)/a;
		flg	=	1;
	}else
	if ((fabs(den2) > IOTA) && (fabs(d)>IOTA)){
		c2	=	((f*g) - (d*i))/den2;
		c1	=	(-f -(c2)*e)/d;
		flg	=	1;
	}else
	if (fabs(den3) > IOTA){
		c2	=	((c*g) - (a*i))/den3;
		c1	=	(-c -(c2)*b)/a;
		flg		=	1;
	}
	if (flg){
		// On est dans le cas "normal" de 2 vrais segments de droite
		// avec une solution réelle et calculable.
		i1	=	i2	=	a1*c1 + a2*(1 - c1);
		codret	=	INTER_A | ALPHA_A | INTER_B | ALPHA_B;
		if ((c1 >= 0-IOTA) && (c1 <= 1+IOTA)) codret |= ONSEG_A;
		if ((c2 >= 0-IOTA) && (c2 <= 1+IOTA)) codret |= ONSEG_B;
		return codret;
	}else{
		// Aucune équation ne fonctionne: on essaye les cas particuliers:
		codret |= PARALEL;
		// Si A1,A2 est un point:
		if (a1 == a2){
			codret |= A_ISPNT;
			if (b1 == b2){
				codret |= B_ISPNT;
				// B1,B2 est aussi un point:
				// Si b1=a1 alors les deux points sont confondus
				if (b1 == a1){
					// Tous les indicateurs sont renseignés sauf les
					// coefs de combinaison linéaire qui n'on aucun sens.
					i1	=	i2	=	a1;
					codret	|=	INTER_A | INTER_B | ONSEG_A | ONSEG_B;
					return	codret;
				}else{
					// Deux point différents: aucune inter possible donc
					// aucun indicateur.
					return 0;
				}
			}else{
				// A est un point mais B un segment:
				// b1,b2 est un segment: recherche combinaison linéaire
				// sur b1,b2 égale à a1(=a2)
				if (fabs(b) > IOTA){
					c2	=	(a1[AXX] - b2[AXX])/(-b);
				}else
				if (fabs(e) > IOTA){
					c2	=	(a1[AXY] - b2[AXY])/(-e);
				}else
				if (fabs(h) > IOTA){
					c2	=	(a1[AXZ] - b2[AXZ])/(-h);
				}
				// Point a sur segment B: une seule intersection sur segment B
				// c1 indéfini, c2 est défini, i1 indéfini et i2=A
				i2	=	b1*(c2) + b2*(1 - c2);
				// Contrôller que la combinaison linéaire de B donne bien A:
				if (i2 == a1){
					codret	=	INTER_B | ALPHA_B;
					if ((c2 >= 0-IOTA) && (c2<=1+IOTA)){
						codret |= ONSEG_B | ONSEG_A;
					}
					return	codret;
				}else{
					return 0;	// la combinaison linéaire ne donne pas A
				}
			}
		}else{
			// A est un segment
			if (b1 == b2){
				// B est un point: rechercher B sur segment a1 a2
				codret |= B_ISPNT;
				if (fabs(a) > IOTA){
					c1	=	(b1[AXX] - a2[AXX])/a;
				}else
				if (fabs(d) > IOTA){
					c1	=	(b1[AXY] - a2[AXY])/d;
				}else
				if (fabs(g) > IOTA){
					c1	=	(b1[AXZ] - a2[AXZ])/g;
				}else{
					// IMPOSSIBLE normalement: renvoyer des NULL
					return 0;
				}
				// Point b sur segment A: on retourne seult al1 et res1
				// al2 et res2 restent NULL
				i1	=	a1*(c1) + a2*(1 - c1);
				// Contrôller que la combinaison linéaire de A donne bien B:
				if (i1 == b1){
					codret	|=	INTER_A | ALPHA_A;
					if ((c1 >= 0-IOTA) && (c1<=1+IOTA)){
						codret |= ONSEG_A | ONSEG_B;
					}
					return	codret;
				}else{
					return 0;	// la combinaison linéaire ne donne pas B
				}
			}else{
				// A et B sont des segments mais aucune formule ne fonctionne
				// On recherche alors successivement b1, puis b2 sur A
				// si on échoue c'est qu'il n'y a vraiment pas d'inter
				// possible
				// Rechercher b1 sur segment a1 a2
				if (fabs(a) > IOTA){
					c1	=	(b1[AXX] - a2[AXX])/a;	// pojection de b1
					c2	=	-c/a;					// pojection de b2
				}else
				if (fabs(d) > IOTA){
					c1	=	(b1[AXY] - a2[AXY])/d;	// pojection de b1
					c2	=	-f/d;					// pojection de b2
				}else
				if (fabs(g) > IOTA){
					c1	=	(b1[AXZ] - a2[AXZ])/g;	// pojection de b1
					c2	=	-i/g;					// pojection de b2
				}else{
					// IMPOSSIBLE normalement: renvoyer des NULL
					return 0;
				}
				i1	=	a1*(c1) + a2*(1 - c1);
				i2	=	a1*(c2) + a2*(1 - c2);
				// Si les 2 segments sont paralèlles ET confondus
				// les projections linéaires sur A nous donnent les points
				// b1 et b2. De plus si les 2 segments on un tronçon commun
				// un des coefficents sur A est compris dans [0,1]
				if  ( ((i1 == b1) || (i1 == b2)) &&
					  ((i2 == b1) || (i2 == b2)) ){
					// La combinaison linéaire sur A donne bien les points
					// de B. Les segments sont donc colinéaires et/ou en partie
					// confondus.

					if ((c1>= 0-IOTA) && (c1 <= 1+IOTA)){
						// b1 est sur le segment A (coef c1)
						// Si c2 est négatif, b2 est du côté de a2
						// la seconde intersection sera a2 avec un coeficient
						// de a2 sur B qui reste à calculer mais qui sera
						// nécessairement dans [0,1]

						// Si c2 est > 1, b2 est du côté de a1 avec un
						// coeficent de a1 sur B qui reste calculer, mais qui
						// sera nécessairement dans [0,1]
						if (c2 < 0){
							// Recherche de a2 sur B:
							if (fabs(b) > IOTA){
								c2	=	(a2[AXX] - b2[AXX])/(-b);
							}else
							if (fabs(e) > IOTA){
								c2	=	(a2[AXY] - b2[AXY])/(-e);
							}else
							if (fabs(h) > IOTA){
								c2	=	(a2[AXZ] - b2[AXZ])/(-h);
							}
						}else if (c2 > 1){
							// Recherche de a1 sur B:
							if (fabs(b) > IOTA){
								c2	=	(a1[AXX] - b2[AXX])/(-b);
							}else
							if (fabs(e) > IOTA){
								c2	=	(a1[AXY] - b2[AXY])/(-e);
							}else
							if (fabs(h) > IOTA){
								c2	=	(a1[AXZ] - b2[AXZ])/(-h);
							}
						}else{
							// c2 est aussi compris entre [0,1], on prend b2
							// sur segment B, et donc un coeficient de 0
							c2	=	0;
						}
						// Le c1 est ok [0,1], donc on remplace i2,c2
						i2	=	b1*(c2) + b2*(1 - c2);
					}else if ((c2>= 0-IOTA) && (c2 <= 1+IOTA)){
						// b2 est sur le segment A (coef c2)
						// Si c1 est négatif, b1 est du côté de a2
						// la seconde intersection sera a2 avec un coeficient
						// de a2 sur B qui reste à calculer mais qui sera
						// nécessairement dans [0,1]

						// Si c1 est > 1, b1 est du côté de a1 avec un
						// coeficent de a1 sur B qui reste calculer, mais qui
						// sera nécessairement dans [0,1]

						
						if (c1 < 0){
							// Mais comme i1 est associé à A, c1 doit être
							// remplacé par c2
							c1	=	c2;
							i1	=	i2;

							// Recherche de a2 sur B:
							if (fabs(b) > IOTA){
								c2	=	(a2[AXX] - b2[AXX])/(-b);
							}else
							if (fabs(e) > IOTA){
								c2	=	(a2[AXY] - b2[AXY])/(-e);
							}else
							if (fabs(h) > IOTA){
								c2	=	(a2[AXZ] - b2[AXZ])/(-h);
							}
						}else if (c1 > 1){
							// Mais comme i1 est associé à A, c1 doit être
							// remplacé par c2
							c1	=	c2;
							i1	=	i2;

							// Recherche de a1 sur B:
							if (fabs(b) > IOTA){
								c2	=	(a1[AXX] - b2[AXX])/(-b);
							}else
							if (fabs(e) > IOTA){
								c2	=	(a1[AXY] - b2[AXY])/(-e);
							}else
							if (fabs(h) > IOTA){
								c2	=	(a1[AXZ] - b2[AXZ])/(-h);
							}
						}
						// Le c1 est ok [0,1], donc on remplace i2,c2
						i2	=	b1*(c2) + b2*(1 - c2);
					}else{
						// Aucun des 2 n'est entre [0,1] (tout à gauche, tout
						// à droite ou b1,b2 englobe totalement A)
						if (c1 < 0){
							// on a forcément les 2 coefs < 0
							// si c2 < c1, on garde c1, i1 pour A
							// et on prend la projection de a2 pour B
							if (c2 < c1){
								// tout en de hors de A et b2 plus
								// eloigné que b1 de a2, ou bien B
								// engmlobe tout A (on prend c2, i2 comme
								// point sur B).
								// Recherche de a2 sur B:
								if (fabs(b) > IOTA){
									c2	=	(a2[AXX] - b2[AXX])/(-b);
								}else
								if (fabs(e) > IOTA){
									c2	=	(a2[AXY] - b2[AXY])/(-e);
								}else
								if (fabs(h) > IOTA){
									c2	=	(a2[AXZ] - b2[AXZ])/(-h);
								}
								i2	=	b1*(c2) + b2*(1 - c2);
							}else if (c2 > 1){
								// sur A on prend a2 avec c1=0, i1=a2
								// sur B on prend la projection de a1
								c1	=	0;	i1	=	a2;
								// Recherche de a1 sur B:
								if (fabs(b) > IOTA){
									c2	=	(a1[AXX] - b2[AXX])/(-b);
								}else
								if (fabs(e) > IOTA){
									c2	=	(a1[AXY] - b2[AXY])/(-e);
								}else
								if (fabs(h) > IOTA){
									c2	=	(a1[AXZ] - b2[AXZ])/(-h);
								}
								i2	=	b1*(c2) + b2*(1 - c2);
							}else if (c2 < 0){
								// c1 < 0 et c2 aussi mais > c1
								// c1, i1 va devenir c2,i2 (b2) alors
								// que c2,i2 (B) va devenir la projection de
								// a2 sur B
								c1	=	c2;
								i1	=	i2;
								// Recherche de a2 sur B:
								if (fabs(b) > IOTA){
									c2	=	(a2[AXX] - b2[AXX])/(-b);
								}else
								if (fabs(e) > IOTA){
									c2	=	(a2[AXY] - b2[AXY])/(-e);
								}else
								if (fabs(h) > IOTA){
									c2	=	(a2[AXZ] - b2[AXZ])/(-h);
								}
								i2	=	b1*(c2) + b2*(1 - c2);
							}else{
								// c2 > c1, et c2 dans [0,1]: c1,i1 devient 0, a2
								// et c2,i2 devient b2, 0:
								c1	=	0;	i1	=	a2;
								c2	=	0;	i2	=	b2;
							}
						}else if (c1 > 1){
							if (c2 > c1){
								// on remplace i2, c2 en prenant la
								// projection de a1 sur B
								// Recherche de a1 sur B:
								if (fabs(b) > IOTA){
									c2	=	(a1[AXX] - b2[AXX])/(-b);
								}else
								if (fabs(e) > IOTA){
									c2	=	(a1[AXY] - b2[AXY])/(-e);
								}else
								if (fabs(h) > IOTA){
									c2	=	(a1[AXZ] - b2[AXZ])/(-h);
								}
								i2	=	b1*(c2) + b2*(1 - c2);
							}else if (c2 > 1){
								// c1, i1 devient la projection de b2 sur A
								// donc c2,i2 quant à c2,i2 il devient la
								// projection de a1 sur B
								c1	=	c2;	i1	=	i2;
								// Recherche de a1 sur B:
								if (fabs(b) > IOTA){
									c2	=	(a1[AXX] - b2[AXX])/(-b);
								}else
								if (fabs(e) > IOTA){
									c2	=	(a1[AXY] - b2[AXY])/(-e);
								}else
								if (fabs(h) > IOTA){
									c2	=	(a1[AXZ] - b2[AXZ])/(-h);
								}
								i2	=	b1*(c2) + b2*(1 - c2);
							}else{
								// c1 i1 devient 1,a1 quant à c2,i2 il devient
								// 0,b2
								c1	=	1;	i1	=	a1;
								c2	=	0;	i2	=	b2;
							}
						}
					}
					codret	|=	INTER_A | INTER_B | ALPHA_A | ALPHA_B;
					if ((c2>=0-IOTA) && (c2<=1+IOTA)){
						codret	|=	ONSEG_B;
					}
					if ((c1>=0-IOTA) && (c1<=1+IOTA)){
						codret	|=	ONSEG_A;
					}
					// Normalement à ce stade, soit les segments n'on pas
					// d'intersection "finie", et dans ce cas on a c1,c2 en
					// dehors de [0,1]. Soit au contraire, on a une
					// intersection finie et dans ce cas les 2 coefs sont dans
					// [0,1], (c1 sur segment A et c2 sur segment B).
					return codret;
				}else{
					// Segment parallèles mais non confondus=> aucun résultat
					return 0;
				}
			}
		}
	}
	return 0;
}
//////////////////////////////////////////////////////////////////////////
// Suppression des boucles dans les polylignes. Ceci est nécessaire à	//
// la fonction de décalage qui permet notamment de générer des			//
// polylignes "épaisses" ainsi que des "flèches".						//
// En effet, si la liste initiale de point possède des angles très		//
// prononcés voir des "boucles", l'algorithme va bien générer une		//
// polyligne décalée, mais elle ne sera pas satisfaisante du point de	//
// vue "aspect". Cette étape préalable permet d'obtenir des résultats	//
// visuels satisfaisants dans la pluipart des cas (pour ne pas dire		//
// tous les cas).														//
//////////////////////////////////////////////////////////////////////////
short CheckPoly(TList *lspt)
{
	return OK;	// A VOIR
}
//////////////////////////////////////////////////////////////////////////
// La fonction Polar effectue la projection linéaire du point 'pt1'		//
//  dans la direction définie par l'angle 'ang', sur une distance		//
// 'dist' et stocke le résultat dans le point 'res' qui peut ou non être//
// le même point (adresse) que le point d'origine '&res = &pt1'.		//
// L'angle est exprimé en RADIANs.										//
//																		//
// La fonction retourne (pour l'instant) toujours OK,.					//
//																		//
// L'algorithme est très simple:										//
// On applique simplement:												//
// -  resx  = pt1x + dist*cos(ang)										//
// -  resy  = pt1y + dist*sin(ang)										//
//																		//
// Par contre, il faut s'assurer que l'on passe bien un angle compris	//
// entre [0..2PI].														//
//																		//
// Remarque: la coordonnée Z n'est pas prise en compte. En effet, si	//
// l'on vzut prendre en compte les 3 dimensions, il nous faut alors 2	//
// angles et non 1.														//
// D'ailleurs, on créera dans un avenir proche, une telle fonction dont	//
// il n'y a pour l'instant que le prototype.							//
//////////////////////////////////////////////////////////////////////////
short Polar(TVect& pt1, double ang, double dist, TVect& res)
{
	res.data[0][AXX]	=	pt1.data[0][AXX] + dist*cos(ang);
	res.data[0][AXY]	=	pt1.data[0][AXY] + dist*sin(ang);
	res.data[0][AXZ]	=	pt1.data[0][AXZ];
	return OK;
}
//////////////////////////////////////////////////////////////////////////
// Version 3D avec 2 angles de la fonction précédetne Polar.			//
//////////////////////////////////////////////////////////////////////////
short Polar(TVect& pt1, double angXZ, double angYZ, double dist, TVect& res)
{
	res.data[0][AXX]	=	pt1.data[0][AXX] + dist*cos(angXZ);
	res.data[0][AXY]	=	pt1.data[0][AXY] + dist*sin(angYZ);
	res.data[0][AXZ]	=	pt1.data[0][AXZ] + dist*sin(angXZ);
	return OK;
}
//////////////////////////////////////////////////////////////////////////
// Retourne l'angle correspondant à une valeur de COSINUS donnée.		//
// Le problème est que la fonction ACOS standarde ne distingue pas		//
// l'angle alpha de l'angle -alpha, puisqu'ils ont même COS.			//
// La seule façon d'obtenir le véritable angle dans [0..2*PI] radians	//
// est d'examiner au passage la coordonnée X. Si elle est positive,		//
// l'angle est ACOS(cosa), sinon l'angle est égal à ACOS(cosa)+ PI*3/2	//
//																		//
// De même, si l'on veut renvoyer un angle compris entre [-PI et +PI],	//
// il nous faut se servir de la coordonnéee Y.							//
//																		//
// Attention: dans le cas présent, on ne se préocupe pas de Z que l'on	//
// considère comme fixe.												//
//////////////////////////////////////////////////////////////////////////
double ACos(double cosa, TVect& v)
{
	// La fonction standarde ACOS renvoie des valeurs entre 0 et PI
	// Notre fonction, gràce à l'étude de la coordonnée Y renverra
	// une valeur comprise entre -PI et PI, comme la fonction standarde
	// ATAN2
	return (v.data[0][AXY] > 0 ? acos(cosa):(acos(cosa)- PI));
}
//////////////////////////////////////////////////////////////////////////
// DECALEPOLY															//
// decale la polyligne source représentée par la liste de points lspt	//
// de façon parallèle.													//
// Elle est décalée d'une distance 'dist' vers:							//
//																		//
// - la droite si le parametre 'droite' vaut 1,							//
// - la gauche sinon.													//
//																		//
// Retourne la liste de points resultat dans lsres.						//
//																		//
// Retourne 1 si on a supprime un point pour vertex/angle trop petit/	//
// aigu (ou bine une boucle) et 0 si aucun point n'a ete supprime.		//
//																		//
// Remarque:															//
// bien que les points soient en 3D, on considère que les coordonnées Z	//
// de tous les points sont identiques. En effet, créer un "serpent",	//
// une polyligne "épaisse" dont les points ne seraient pas dans un plan	//
// donné et fixe n'aurait aucune signification, car cela générerait des	//
// zonées non "planes" localisées aux jointures entre les morceaux de	//
// segment représentés par des petits bouts de plans "rectangles".		//
// Par contre, on pourrait très bien envisager d'efectuer cette			//
// opération pour une polyligne qui soit dans un plan "non fixe" en Z.	//
// MAIS pour cela, on effectuera le travail en 2 étapes:				//
// - determination de l'équation du plan de la polyligne.				//
// - Rotation pour mettre la polyligne dans un plan ISO-Z.				//
// - Décalage par la présetne fonction.									//
// - re-changement de coordonnées pour revenir dans le système initial.	//
//																		//
// *Pour cela il faudra créer une fonction d'identification des			//
//  coordonnées du plan constitué par les points d'une polyligne (en	//
//  verifiant que tous les points sont bien dans le même plan).			//
// *Une fonction qui permette de déterminer la rotation nécessaire pour	//
//  passer en ISO-Z..													//
// * Les fonctions de ROTATION existent déjà.							//
//////////////////////////////////////////////////////////////////////////
int DecalePoly (
					   TList*	lspt,
					   double	dist, 
					   int		droite,
					   TList*	lsres,	// liste vide mais créée en entrée
					   double	corr )

{
  TVect  *pti,	 *ptim1,
	     pta,	 ptb,
		 ptc,	 ptd,	ptstoc, i2, dxy, diff;
  double ang,	 al1,	 al2,	angim1,	delta;
  int	 first= 1,
		 s2nd = 0,
		 ret  = 0;
  TAtom *A;

  // Tout d'abord supprimer les boucles:
  CheckPoly(lspt);

  A		=	(TAtom *)lspt->fils;
  ptim1	=	(TVect *)A->fils;

  while (A = A->os){
    pti		=	(TVect *)A->fils;

    if (*ptim1 != *pti){
		// Calcul de pta, un point perpendiculaire au segment
		// ptim1->pti a gauche ou a droite selon le param droite
		// et a une distance dist au niveau de ptim1
		// On calcule l'angle formé par le segment ptim1,pti
		diff	=	*pti - *ptim1;
		// Attention: voir fonction SET DECIMALS ? qui peut être spécifié
		// à l'aide de SET DECIMALS.pour la précision des ATAN ?
		// La fonction standarde C ATAN2 est encore mieux car elle prend 2
		// paramètres et effectue elle même le test pour savoir dans quel
		// quadrant est l'angle concerné, ce qui permet de ne pas avoir à tester
		// si x est négatif ou non ce qui est fait dans notre méthode "maison" ACos
		// qui du coup ne sert plus vraiment
		// Du coup ATAN2 renvoie une valeur comprise entre PI et -PI au lieu de PI/2
		ang	=	atan2(diff[AXY], diff[AXX]);
		// Normalement a possède la même valeur que ang, au problème de quadrant
		// près

		if (droite){
			dxy.data[0][AXX] =  dist * sin(ang);
			dxy.data[0][AXY] = -dist * cos(ang);
		}else{
			dxy.data[0][AXX] = -dist * sin(ang);
			dxy.data[0][AXY] =  dist * cos(ang);
		}
		ptc = *ptim1 + dxy;
		ptd = *pti   + dxy;
		// si on avait un segment d'avant pta->ptb, il faut
		// stocker l'intersection de pta->ptb avec ptc->ptd
		// sinon on stocke ptc
		if (first){
			first = 0;
			s2nd = 1;
			ptstoc = ptc;
		}else{
			InterSeg(pta, ptb, ptc, ptd, al1, al2, ptstoc, i2);
			if (s2nd){
				// 2nd tour => on teste si angim1 n'est pas oppose a angle(pta,ptstoc)
				// car si c'est le cas on a affaire a un petit bout de segment dont
				// le decalage provoque un "REBROUSSE POIL". on positionne alors
				// un flag qui nous dira de supprimer le 1er point de la liste
				// resultat avant retours. Remarque: on ne fait ce test que pour
				// le 1er segment car sinon cela ne garantirait pas le parallelisme.
				s2nd = 0;
				diff	=	ptstoc - pta;
				// si tout est normal, angcor est à zéro:
				double	angcor	=	atan2(diff[AXY], diff[AXX]);
				delta = fabs(angim1 - angcor);
				if ((delta > IOTA+0.09) && (delta < PI-IOTA-0.09) && (corr > 0.0)){
					// Les angles sont opposes => supprimer le dernier point stocke:
					delete lsres->GetLast();
					ret = 1;  // un point a ete supprime
					// On rapproche ptstoc d'une distance corr vers ptd:
					Polar(ptstoc, ang, corr, ptstoc);
				}
			}
		}
		// ajouter ptstoc a la liste d'atomes:
		lsres->Append(new TAtom(new TVect(ptstoc)));
		pta = ptc;
		ptb = ptd;
	}
	// suivant:
	ptim1 = pti;
	// angle precedent:
	angim1 = ang;
  }
  // ajouter le dernier point ptd a la liste d'atomes:
  lsres->Append(new TAtom(new TVect(ptd)));
  return ret;
}
