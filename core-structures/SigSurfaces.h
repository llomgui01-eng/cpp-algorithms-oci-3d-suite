#pragma once
#include "stdafx.h"
#include "../core-structures/Classb.h"

enum SurfaceRelType {
    REL_ADMIN_INCLUSION = 0,
    REL_HYDRO_DRAINAGE  = 1,
    REL_TOPO_ISOHYPSE   = 2,
    REL_INTERSECT_PARTIAL = 3
};

class TGeoSurface;

class TSurfaceRel : public TContSerial {
public:
    TGeoSurface* Target;
    SurfaceRelType RelType;
    double OverlapRatio;
    TSurfaceRel(TGeoSurface* target, SurfaceRelType type, double ratio = 1.0)
        : Target(target), RelType(type), OverlapRatio(ratio) {}

    virtual TContenu& operator[](const long) const { return *(TContenu*)this; }
    virtual TObj& crochet(long) { return *this; }
    virtual TContenu* MakObj() const { return new TSurfaceRel(Target, RelType, OverlapRatio); }
    virtual short Draw(CDC*, TDocCoo*) { return 1; }
    virtual short operator>(TContenu& o) { return Target > ((TSurfaceRel&)o).Target; }
    virtual short operator<(TContenu& o) { return Target < ((TSurfaceRel&)o).Target; }
    virtual short operator==(TContenu& o) { return Target == ((TSurfaceRel&)o).Target && RelType == ((TSurfaceRel&)o).RelType; }
    virtual short operator!=(TContenu& o) { return !(*this == o); }
};

class TGeoSurface : public TContSerial {
public:
    long IdSurface;
    CString Nom;
    int ZOrder;
    COLORREF FillColor;
    COLORREF BorderColor;
    int BorderWidth;

    TList* Vertices;
    double MinX, MaxX, MinY, MaxY;
    double Area;

    TList* RelParents;
    TList* RelChildren;

    bool IsHovered;
    bool IsNearEdge;
    double LastEdgeDist;

    TGeoSurface(long id, CString nom, COLORREF fill, COLORREF border, int zOrder = 0, int borderW = 2);
    virtual ~TGeoSurface();

    virtual TContenu& operator[](const long) const { return *(TContenu*)this; }
    virtual TObj& crochet(long) { return *this; }
    virtual TContenu* MakObj() const { return new TGeoSurface(IdSurface, Nom, FillColor, BorderColor, ZOrder, BorderWidth); }
    virtual short operator>(TContenu& o) { return ZOrder > ((TGeoSurface&)o).ZOrder; }
    virtual short operator<(TContenu& o) { return ZOrder < ((TGeoSurface&)o).ZOrder; }
    virtual short operator==(TContenu& o) { return IdSurface == ((TGeoSurface&)o).IdSurface; }
    virtual short operator!=(TContenu& o) { return IdSurface != ((TGeoSurface&)o).IdSurface; }

    void AddVertex(double x, double y);
    void CloseAndComputeMetrics();
    void LinkToParent(TGeoSurface* parent, SurfaceRelType relType, double ratio = 1.0);

    bool Contains(double wx, double wy) const;
    double DistanceToBoundary(double wx, double wy) const;
    bool UpdateHoverState(double wx, double wy, double edgeTolWorld);

    TGeoSurface* FindDeepestAt(double wx, double wy, double edgeTolWorld);
    CString BuildHierarchyBreadcrumb() const;

    virtual short Draw(CDC* pDC, TDocCoo* Rp);
};

enum AdminLevel { ADMIN_COMMUNE = 0, ADMIN_CANTON = 1, ADMIN_DEPARTEMENT = 2 };

class TZoneAdmin : public TGeoSurface {
public:
    AdminLevel Level;
    CString CodeInsee;
    long Population;
    TZoneAdmin(long id, CString nom, CString insee, AdminLevel lvl, long pop = 0);
};

class TBassinVersant : public TGeoSurface {
public:
    double DebitMoyen;
    bool IsRetenue;
    TBassinVersant(long id, CString nom, double debit = 0.0, bool retenue = false);
};

class TIsohypse : public TGeoSurface {
public:
    double AltitudeM;
    TIsohypse(long id, CString nom, double altitudeM);
};
