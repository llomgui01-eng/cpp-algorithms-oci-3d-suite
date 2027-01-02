#ifndef SIGNETWORKS_H
#define SIGNETWORKS_H

#include "stdafx.h"
#include "../core-structures/Classb.h"

enum HydroNodeType {
    HYDRO_SOURCE = 0,
    HYDRO_CONFLUENT = 1,
    HYDRO_ECLUSE = 2,
    HYDRO_EMBOUCHURE = 3
};

class TFluvialNode : public TGraphGraphicNode {
public:
    HydroNodeType NodeType;
    double Altitude;
    TFluvialNode(CString nom, TVect& pos, HydroNodeType type = HYDRO_CONFLUENT, double alt = 0.0);
    virtual short Draw(CDC* pDC, TDocCoo* Rp) override;
};

class TFluvialArc : public TGraphGraphicArc {
public:
    int OrdreStrahler;   // 1 = affluent, 2 = confluent, >=3 = cours principal equipotentiel
    double Debit;        // m3/s
    bool OrientedFlow;
    TFluvialArc(TCtn* lstpts, int ordre = 1, double debit = 10.0, bool oriented = true);
    virtual short Draw(CDC* pDC, TDocCoo* Rp) override;
};

enum FerroNodeType {
    FERRO_HALTE = 0,
    FERRO_GARE = 1,
    FERRO_BIFURCATION = 2
};

enum FerroTrackType {
    VOIE_UNIQUE = 0,
    DOUBLE_VOIE = 1,
    VOIE_LGV = 2
};

class TFerroNode : public TGraphGraphicNode {
public:
    FerroNodeType NodeType;
    TFerroNode(CString nom, TVect& pos, FerroNodeType type = FERRO_GARE);
    virtual short Draw(CDC* pDC, TDocCoo* Rp) override;
};

class TFerroArc : public TGraphGraphicArc {
public:
    FerroTrackType TrackType;
    bool OrientedTrack;
    TFerroArc(TCtn* lstpts, FerroTrackType type = DOUBLE_VOIE, bool oriented = true);
    virtual short Draw(CDC* pDC, TDocCoo* Rp) override;
};

// Calcule automatiquement l'ordre de Strahler et les types de noeuds fluviaux
void ComputeHydroHierarchy(TGraphe* graph);

#endif
