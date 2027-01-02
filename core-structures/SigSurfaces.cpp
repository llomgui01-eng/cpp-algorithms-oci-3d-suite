#include "SigSurfaces.h"
#include "../graphics-3d-engine/igraph.h"
#include <cmath>
#include <vector>
#include <algorithm>
#include <cstdio>

static inline CPoint WorldToScreenSurf(TDocCoo* Rp, double wx, double wy) {
    double sc = Rp ? Rp->GetScalDoc() : 1.0;
    return CPoint((int)std::lround(wx * sc), (int)std::lround(-wy * sc));
}

TGeoSurface::TGeoSurface(long id, CString nom, COLORREF fill, COLORREF border, int zOrder, int borderW)
    : IdSurface(id), Nom(nom), ZOrder(zOrder), FillColor(fill), BorderColor(border), BorderWidth(borderW),
      MinX(0), MaxX(0), MinY(0), MaxY(0), Area(0),
      IsHovered(false), IsNearEdge(false), LastEdgeDist(1e9) {
    Vertices = new TList();
    RelParents = new TList();
    RelChildren = new TList();
}

TGeoSurface::~TGeoSurface() {
    delete Vertices;
    delete RelParents;
    delete RelChildren;
}

void TGeoSurface::AddVertex(double x, double y) {
    if (Vertices) Vertices->Append(new TVect(x, y), NULL);
}

void TGeoSurface::CloseAndComputeMetrics() {
    if (!Vertices || Vertices->Cardinal() < 3) return;
    long n = Vertices->Cardinal();
    TVect* v0 = (TVect*)Vertices->GotObj(0);
    MinX = MaxX = (*v0)[0];
    MinY = MaxY = (*v0)[1];
    double sumArea = 0.0;

    for (long i = 0; i < n; ++i) {
        TVect* cur = (TVect*)Vertices->GotObj(i);
        TVect* nxt = (TVect*)Vertices->GotObj((i + 1) % n);
        double x1 = (*cur)[0], y1 = (*cur)[1];
        double x2 = (*nxt)[0], y2 = (*nxt)[1];
        MinX = std::min(MinX, x1); MaxX = std::max(MaxX, x1);
        MinY = std::min(MinY, y1); MaxY = std::max(MaxY, y1);
        sumArea += (x1 * y2 - x2 * y1);
    }
    Area = std::fabs(sumArea) * 0.5;
}

void TGeoSurface::LinkToParent(TGeoSurface* parent, SurfaceRelType relType, double ratio) {
    if (!parent || parent == this) return;
    if (RelParents) RelParents->Append(new TSurfaceRel(parent, relType, ratio), NULL);
    if (parent->RelChildren) parent->RelChildren->Append(new TSurfaceRel(this, relType, ratio), NULL);
}

bool TGeoSurface::Contains(double wx, double wy) const {
    if (!Vertices || Vertices->Cardinal() < 3) return false;
    if (wx < MinX || wx > MaxX || wy < MinY || wy > MaxY) return false;

    bool inside = false;
    long n = Vertices->Cardinal();
    for (long i = 0, j = n - 1; i < n; j = i++) {
        TVect* vi = (TVect*)Vertices->GotObj(i);
        TVect* vj = (TVect*)Vertices->GotObj(j);
        double xi = (*vi)[0], yi = (*vi)[1];
        double xj = (*vj)[0], yj = (*vj)[1];
        bool intersect = ((yi > wy) != (yj > wy)) &&
                         (wx < (xj - xi) * (wy - yi) / ((yj - yi) + 1e-12) + xi);
        if (intersect) inside = !inside;
    }
    return inside;
}

double TGeoSurface::DistanceToBoundary(double wx, double wy) const {
    if (!Vertices || Vertices->Cardinal() < 2) return 1e9;
    long n = Vertices->Cardinal();
    double best = 1e9;
    for (long i = 0; i < n; ++i) {
        TVect* a = (TVect*)Vertices->GotObj(i);
        TVect* b = (TVect*)Vertices->GotObj((i + 1) % n);
        double ax = (*a)[0], ay = (*a)[1];
        double bx = (*b)[0], by = (*b)[1];
        double dx = bx - ax, dy = by - ay;
        double len2 = dx * dx + dy * dy;
        double t = (len2 > 1e-12) ? ((wx - ax) * dx + (wy - ay) * dy) / len2 : 0.0;
        t = std::max(0.0, std::min(1.0, t));
        double px = ax + t * dx, py = ay + t * dy;
        best = std::min(best, std::hypot(wx - px, wy - py));
    }
    return best;
}

bool TGeoSurface::UpdateHoverState(double wx, double wy, double edgeTolWorld) {
    LastEdgeDist = DistanceToBoundary(wx, wy);
    IsNearEdge = (LastEdgeDist <= edgeTolWorld);
    IsHovered = Contains(wx, wy);
    return IsHovered || IsNearEdge;
}

TGeoSurface* TGeoSurface::FindDeepestAt(double wx, double wy, double edgeTolWorld) {
    bool hitSelf = UpdateHoverState(wx, wy, edgeTolWorld);
    if (!hitSelf && !Contains(wx, wy)) {
        if (RelChildren) {
            for (long i = 0; i < RelChildren->Cardinal(); ++i) {
                TSurfaceRel* rel = (TSurfaceRel*)RelChildren->GotObj(i);
                if (rel && rel->Target) {
                    rel->Target->IsHovered = false;
                    rel->Target->IsNearEdge = false;
                }
            }
        }
        return nullptr;
    }

    TGeoSurface* bestChild = nullptr;
    if (RelChildren) {
        for (long i = 0; i < RelChildren->Cardinal(); ++i) {
            TSurfaceRel* rel = (TSurfaceRel*)RelChildren->GotObj(i);
            if (!rel || !rel->Target) continue;
            TGeoSurface* cand = rel->Target->FindDeepestAt(wx, wy, edgeTolWorld);
            if (cand && (!bestChild || cand->ZOrder >= bestChild->ZOrder)) {
                bestChild = cand;
            }
        }
    }
    return bestChild ? bestChild : (hitSelf ? this : nullptr);
}

CString TGeoSurface::BuildHierarchyBreadcrumb() const {
    char buf[512];
    std::snprintf(buf, sizeof(buf), "#%ld %s", IdSurface, (const char*)Nom);
    CString path(buf);
    const TGeoSurface* cur = this;
    int guard = 0;
    while (cur && cur->RelParents && cur->RelParents->Cardinal() > 0 && guard++ < 8) {
        TSurfaceRel* rel = (TSurfaceRel*)cur->RelParents->GotObj(0);
        if (!rel || !rel->Target) break;
        const char* tag = (rel->RelType == REL_ADMIN_INCLUSION) ? "Admin"
                        : (rel->RelType == REL_HYDRO_DRAINAGE)  ? "Hydro"
                        : (rel->RelType == REL_TOPO_ISOHYPSE)   ? "Topo" : "Inter";
        std::snprintf(buf, sizeof(buf), "  <[%s] %s", tag, (const char*)rel->Target->Nom);
        path += buf;
        cur = rel->Target;
    }
    return path;
}

short TGeoSurface::Draw(CDC* pDC, TDocCoo* Rp) {
    if (!Vertices || !Rp || !pDC || Vertices->Cardinal() < 3) return 0;
    std::vector<CPoint> pts;
    double cx = 0.0, cy = 0.0;
    for (long i = 0; i < Vertices->Cardinal(); ++i) {
        TVect* v = (TVect*)Vertices->GotObj(i);
        if (!v) continue;
        CPoint sp = WorldToScreenSurf(Rp, (*v)[0], (*v)[1]);
        pts.push_back(sp);
        cx += sp.x; cy += sp.y;
    }
    if (pts.size() < 3) return 0;
    cx /= (double)pts.size();
    cy /= (double)pts.size();

    COLORREF fill = FillColor;
    if (IsHovered) {
        int r = std::min(255, (int)GetRValue(fill) + 28);
        int g = std::min(255, (int)GetGValue(fill) + 28);
        int b = std::min(255, (int)GetBValue(fill) + 28);
        fill = RGB(r, g, b);
    }

    COLORREF edge = IsNearEdge ? RGB(255, 195, 25) : (IsHovered ? RGB(235, 110, 15) : BorderColor);
    int penW = IsNearEdge ? (BorderWidth + 3) : (IsHovered ? (BorderWidth + 2) : BorderWidth);

    CPen pen(PS_SOLID, penW, edge);
    CBrush br(fill);
    CPen* oldP = pDC->SelectObject(&pen);
    CBrush* oldB = pDC->SelectObject(&br);
    pDC->Polygon(pts.data(), (int)pts.size());
    pDC->SelectObject(oldB);
    pDC->SelectObject(oldP);

    const char* s = (const char*)Nom;
    if (s && s[0]) {
        // Ancrage intelligent haut-gauche interieur pour eviter la superposition entre parent et enfants imbriques
        double anchorX = MinX + (MaxX - MinX) * 0.12;
        double anchorY = MaxY - (MaxY - MinY) * 0.14;
        if (!Contains(anchorX, anchorY)) {
            // Repli vers le sommet le plus haut puis decalage vers le centre
            double bestY = -1e9, bestX = (MinX + MaxX) * 0.5;
            for (long i = 0; i < Vertices->Cardinal(); ++i) {
                TVect* v = (TVect*)Vertices->GotObj(i);
                if (v && (*v)[1] > bestY) { bestY = (*v)[1]; bestX = (*v)[0]; }
            }
            double midX = (MinX + MaxX) * 0.5, midY = (MinY + MaxY) * 0.5;
            for (double alpha : {0.22, 0.35, 0.50, 0.75, 1.0}) {
                double tx = bestX + (midX - bestX) * alpha;
                double ty = bestY + (midY - bestY) * alpha;
                if (Contains(tx, ty)) { anchorX = tx; anchorY = ty; break; }
            }
        }
        CPoint lp = WorldToScreenSurf(Rp, anchorX, anchorY);
        COLORREF oldTxt = pDC->SetTextColor(IsHovered ? RGB(170, 55, 0) : BorderColor);
        pDC->TextOut(lp.x, lp.y, Nom);
        pDC->SetTextColor(oldTxt);
    }
    return 1;
}

TZoneAdmin::TZoneAdmin(long id, CString nom, CString insee, AdminLevel lvl, long pop)
    : TGeoSurface(id, nom,
                  lvl == ADMIN_DEPARTEMENT ? RGB(238, 232, 245) : (lvl == ADMIN_CANTON ? RGB(226, 218, 242) : RGB(214, 204, 238)),
                  RGB(115, 75, 165),
                  lvl == ADMIN_DEPARTEMENT ? 1 : (lvl == ADMIN_CANTON ? 2 : 3),
                  lvl == ADMIN_DEPARTEMENT ? 3 : 2),
      Level(lvl), CodeInsee(insee), Population(pop) {}

TBassinVersant::TBassinVersant(long id, CString nom, double debit, bool retenue)
    : TGeoSurface(id, nom,
                  retenue ? RGB(180, 230, 252) : RGB(212, 242, 252),
                  retenue ? RGB(0, 115, 195) : RGB(35, 155, 215),
                  retenue ? 3 : 1,
                  retenue ? 3 : 2),
      DebitMoyen(debit), IsRetenue(retenue) {}

TIsohypse::TIsohypse(long id, CString nom, double altitudeM)
    : TGeoSurface(id, nom, RGB(232, 244, 224), RGB(85, 145, 65), 2, 1),
      AltitudeM(altitudeM) {}
