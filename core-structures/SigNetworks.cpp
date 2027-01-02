#include "SigNetworks.h"
#include "../graphics-3d-engine/igraph.h"
#include <cmath>
#include <vector>
#include <map>
#include <algorithm>

static inline CPoint WorldToScreen(TDocCoo* Rp, double wx, double wy) { wy = -wy;
    double sc = Rp ? Rp->GetScalDoc() : 1.0;
    return CPoint((int)std::lround(wx * sc), (int)std::lround(wy * sc));
}

static void DrawArrowHead(CDC* pDC, CPoint tip, double ux, double uy, double size, COLORREF col) {
    CPen pen(PS_SOLID, 2, col);
    CBrush br(col);
    CPen* oldP = pDC->SelectObject(&pen);
    CBrush* oldB = pDC->SelectObject(&br);
    double nx = -uy, ny = ux;
    CPoint poly[3];
    poly[0] = tip;
    poly[1] = CPoint((int)std::lround(tip.x - ux * size + nx * size * 0.55),
                     (int)std::lround(tip.y - uy * size + ny * size * 0.55));
    poly[2] = CPoint((int)std::lround(tip.x - ux * size - nx * size * 0.55),
                     (int)std::lround(tip.y - uy * size - ny * size * 0.55));
    pDC->Polygon(poly, 3);
    pDC->SelectObject(oldB);
    pDC->SelectObject(oldP);
}

static void DrawNodeLabel(CDC* pDC, CPoint c, int dyPx, const CString& txt, COLORREF col) {
    const char* s = (const char*)txt;
    if (!s || !s[0]) return;
    COLORREF oldTxt = pDC->SetTextColor(col);
    pDC->TextOut(c.x - (int)std::strlen(s) * 3, c.y + dyPx, txt);
    pDC->SetTextColor(oldTxt);
}

TFluvialNode::TFluvialNode(CString nom, TVect& pos, HydroNodeType type, double alt)
    : TGraphGraphicNode(nom, pos, 22, 10, RGB(0, 165, 225)), NodeType(type), Altitude(alt) {}

short TFluvialNode::Draw(CDC* pDC, TDocCoo* Rp) {
    if (!position || !Rp || !pDC) return 0;
    CPoint c = WorldToScreen(Rp, (*position)[0], (*position)[1]);

    if (NodeType == HYDRO_SOURCE) {
        CPen pen(PS_SOLID, 2, RGB(0, 120, 180));
        CBrush br(RGB(120, 230, 255));
        CPen* oldP = pDC->SelectObject(&pen); CBrush* oldB = pDC->SelectObject(&br);
        CPoint d[4] = { CPoint(c.x, c.y - 7), CPoint(c.x + 7, c.y), CPoint(c.x, c.y + 7), CPoint(c.x - 7, c.y) };
        pDC->Polygon(d, 4);
        pDC->SelectObject(oldB); pDC->SelectObject(oldP);
    } else if (NodeType == HYDRO_ECLUSE) {
        CPen pen(PS_SOLID, 2, RGB(0, 95, 160));
        CBrush br(RGB(225, 250, 255));
        CPen* oldP = pDC->SelectObject(&pen); CBrush* oldB = pDC->SelectObject(&br);
        pDC->Rectangle(c.x - 9, c.y - 6, c.x + 9, c.y + 6);
        pDC->MoveTo(c.x - 4, c.y - 6); pDC->LineTo(c.x + 4, c.y + 6);
        pDC->SelectObject(oldB); pDC->SelectObject(oldP);
    } else if (NodeType == HYDRO_EMBOUCHURE) {
        CPen pen(PS_SOLID, 2, RGB(0, 75, 150));
        CBrush br(RGB(0, 140, 215));
        CPen* oldP = pDC->SelectObject(&pen); CBrush* oldB = pDC->SelectObject(&br);
        CPoint tri[3] = { CPoint(c.x, c.y - 10), CPoint(c.x + 11, c.y + 9), CPoint(c.x - 11, c.y + 9) };
        pDC->Polygon(tri, 3);
        pDC->SelectObject(oldB); pDC->SelectObject(oldP);
    } else {
        CPen pen(PS_SOLID, 2, RGB(0, 100, 175));
        CBrush brOuter(RGB(0, 185, 235));
        CPen* oldP = pDC->SelectObject(&pen); CBrush* oldB = pDC->SelectObject(&brOuter);
        pDC->Ellipse(c.x - 10, c.y - 10, c.x + 10, c.y + 10);
        CBrush brInner(RGB(210, 250, 255));
        pDC->SelectObject(&brInner);
        pDC->Ellipse(c.x - 5, c.y - 5, c.x + 5, c.y + 5);
        pDC->SelectObject(oldB); pDC->SelectObject(oldP);
    }
    DrawNodeLabel(pDC, c, -18, NmNode, RGB(0, 75, 135));
    return 1;
}

TFluvialArc::TFluvialArc(TCtn* lstpts, int ordre, double debit, bool oriented)
    : TGraphGraphicArc(lstpts, ordre >= 3 ? 8 : (ordre == 2 ? 5 : 2),
                       ordre >= 3 ? RGB(0, 125, 205) : (ordre == 2 ? RGB(0, 175, 230) : RGB(75, 210, 242))),
      OrdreStrahler(ordre), Debit(debit), OrientedFlow(oriented) {}

short TFluvialArc::Draw(CDC* pDC, TDocCoo* Rp) {
    if (!lstvect || !Rp || !pDC || lstvect->Cardinal() < 2) return 0;
    int ep = (OrdreStrahler >= 3) ? 8 : ((OrdreStrahler == 2) ? 5 : 2);
    COLORREF mainCol = (OrdreStrahler >= 3) ? RGB(0, 120, 200)
                     : ((OrdreStrahler == 2) ? RGB(0, 175, 230) : RGB(70, 210, 242));

    std::vector<CPoint> pts;
    for (long i = 0; i < lstvect->Cardinal(); ++i) {
        TVect* v = (TVect*)lstvect->GotObj(i);
        if (v) pts.push_back(WorldToScreen(Rp, (*v)[0], (*v)[1]));
    }
    if (pts.size() < 2) return 0;

    CPen penMain(PS_SOLID, ep, mainCol);
    CPen* oldP = pDC->SelectObject(&penMain);
    pDC->MoveTo(pts[0]);
    for (size_t i = 1; i < pts.size(); ++i) pDC->LineTo(pts[i]);

    if (OrdreStrahler >= 3) {
        CPen penCore(PS_SOLID, 2, RGB(170, 245, 255));
        pDC->SelectObject(&penCore);
        pDC->MoveTo(pts[0]);
        for (size_t i = 1; i < pts.size(); ++i) pDC->LineTo(pts[i]);
    }
    pDC->SelectObject(oldP);

    if (OrientedFlow) {
        for (size_t i = 0; i + 1 < pts.size(); ++i) {
            double dx = pts[i+1].x - pts[i].x, dy = pts[i+1].y - pts[i].y;
            double len = std::hypot(dx, dy);
            if (len < 24.0) continue;
            CPoint mid((int)std::lround(pts[i].x + dx * 0.58), (int)std::lround(pts[i].y + dy * 0.58));
            double arrSz = (OrdreStrahler >= 3) ? 13.0 : ((OrdreStrahler == 2) ? 10.0 : 8.0);
            DrawArrowHead(pDC, mid, dx / len, dy / len, arrSz, RGB(0, 85, 165));
        }
    }
    return 1;
}

void ComputeHydroHierarchy(TGraphe* graph) {
    if (!graph || !graph->Nodes || !graph->Arcs) return;
    long nN = graph->Nodes->Cardinal(), nA = graph->Arcs->Cardinal();
    std::map<TGraphNode*, std::vector<TFluvialArc*>> inArcs, outArcs;
    for (long i = 0; i < nA; ++i) {
        auto* fa = dynamic_cast<TFluvialArc*>((TGraphArc*)graph->Arcs->GotObj(i));
        if (!fa) continue;
        fa->OrdreStrahler = 1;
        if (fa->ToNode) inArcs[fa->ToNode].push_back(fa);
        if (fa->FromNode) outArcs[fa->FromNode].push_back(fa);
    }
    for (long pass = 0; pass < nN; ++pass) {
        bool changed = false;
        for (long i = 0; i < nN; ++i) {
            TGraphNode* nd = (TGraphNode*)graph->Nodes->GotObj(i);
            const auto& inc = inArcs[nd]; const auto& out = outArcs[nd];
            if (inc.empty() || out.empty()) continue;
            int maxOrd = 0, countMax = 0;
            for (auto* a : inc) {
                if (a->OrdreStrahler > maxOrd) { maxOrd = a->OrdreStrahler; countMax = 1; }
                else if (a->OrdreStrahler == maxOrd) { countMax++; }
            }
            int newOrd = (countMax >= 2) ? (maxOrd + 1) : maxOrd;
            for (auto* a : out) {
                if (a->OrdreStrahler != newOrd) { a->OrdreStrahler = newOrd; changed = true; }
            }
        }
        if (!changed) break;
    }
    for (long i = 0; i < nN; ++i) {
        auto* fn = dynamic_cast<TFluvialNode*>((TGraphNode*)graph->Nodes->GotObj(i));
        if (!fn) continue;
        size_t nin = inArcs[fn].size(), nout = outArcs[fn].size();
        if (nin == 0 && nout > 0) fn->NodeType = HYDRO_SOURCE;
        else if (nout == 0 && nin > 0) fn->NodeType = HYDRO_EMBOUCHURE;
        else if (nin >= 2) fn->NodeType = HYDRO_CONFLUENT;
        else fn->NodeType = HYDRO_ECLUSE;
    }
}

TFerroNode::TFerroNode(CString nom, TVect& pos, FerroNodeType type)
    : TGraphGraphicNode(nom, pos, 24, 12, RGB(125, 30, 95)), NodeType(type) {}

short TFerroNode::Draw(CDC* pDC, TDocCoo* Rp) {
    if (!position || !Rp || !pDC) return 0;
    CPoint c = WorldToScreen(Rp, (*position)[0], (*position)[1]);

    if (NodeType == FERRO_BIFURCATION) {
        CPen pen(PS_SOLID, 2, RGB(90, 20, 70));
        CBrush br(RGB(235, 195, 225));
        CPen* oldP = pDC->SelectObject(&pen); CBrush* oldB = pDC->SelectObject(&br);
        CPoint d[4] = { CPoint(c.x, c.y - 8), CPoint(c.x + 8, c.y), CPoint(c.x, c.y + 8), CPoint(c.x - 8, c.y) };
        pDC->Polygon(d, 4);
        pDC->SelectObject(oldB); pDC->SelectObject(oldP);
    } else if (NodeType == FERRO_HALTE) {
        CPen pen(PS_SOLID, 2, RGB(90, 20, 70));
        CBrush br(RGB(255, 255, 255));
        CPen* oldP = pDC->SelectObject(&pen); CBrush* oldB = pDC->SelectObject(&br);
        pDC->Rectangle(c.x - 6, c.y - 6, c.x + 6, c.y + 6);
        pDC->SelectObject(oldB); pDC->SelectObject(oldP);
    } else {
        CPen pen(PS_SOLID, 2, RGB(110, 20, 80));
        CBrush brExt(RGB(145, 35, 105));
        CPen* oldP = pDC->SelectObject(&pen); CBrush* oldB = pDC->SelectObject(&brExt);
        pDC->Rectangle(c.x - 10, c.y - 8, c.x + 10, c.y + 8);
        CBrush brInt(RGB(255, 245, 250));
        pDC->SelectObject(&brInt);
        pDC->Rectangle(c.x - 5, c.y - 4, c.x + 5, c.y + 4);
        pDC->SelectObject(oldB); pDC->SelectObject(oldP);
    }
    DrawNodeLabel(pDC, c, -18, NmNode, RGB(95, 20, 70));
    return 1;
}

TFerroArc::TFerroArc(TCtn* lstpts, FerroTrackType type, bool oriented)
    : TGraphGraphicArc(lstpts, type == VOIE_LGV ? 5 : 3, RGB(125, 30, 95)),
      TrackType(type), OrientedTrack(oriented) {}

short TFerroArc::Draw(CDC* pDC, TDocCoo* Rp) {
    if (!lstvect || !Rp || !pDC || lstvect->Cardinal() < 2) return 0;
    std::vector<CPoint> pts;
    for (long i = 0; i < lstvect->Cardinal(); ++i) {
        TVect* v = (TVect*)lstvect->GotObj(i);
        if (v) pts.push_back(WorldToScreen(Rp, (*v)[0], (*v)[1]));
    }
    if (pts.size() < 2) return 0;

    COLORREF railCol = (TrackType == VOIE_LGV) ? RGB(150, 25, 105) : RGB(75, 45, 70);
    CPen penTie(PS_SOLID, 2, railCol);
    CPen* oldP = pDC->SelectObject(&penTie);
    double step = (TrackType == VOIE_LGV) ? 14.0 : 18.0;
    double halfTie = (TrackType == VOIE_LGV) ? 6.5 : 5.0;

    for (size_t i = 0; i + 1 < pts.size(); ++i) {
        double dx = pts[i+1].x - pts[i].x, dy = pts[i+1].y - pts[i].y;
        double len = std::hypot(dx, dy);
        if (len < 6.0) continue;
        double ux = dx / len, uy = dy / len, nx = -uy, ny = ux;
        for (double d = step * 0.6; d < len - step * 0.4; d += step) {
            double cx = pts[i].x + ux * d, cy = pts[i].y + uy * d;
            pDC->MoveTo((int)std::lround(cx - nx * halfTie), (int)std::lround(cy - ny * halfTie));
            pDC->LineTo((int)std::lround(cx + nx * halfTie), (int)std::lround(cy + ny * halfTie));
        }
    }

    CPen penRail(PS_SOLID, (TrackType == VOIE_LGV) ? 5 : 3, railCol);
    pDC->SelectObject(&penRail);
    pDC->MoveTo(pts[0]);
    for (size_t i = 1; i < pts.size(); ++i) pDC->LineTo(pts[i]);

    if (TrackType == VOIE_LGV || TrackType == DOUBLE_VOIE) {
        CPen penBallast(PS_SOLID, (TrackType == VOIE_LGV) ? 2 : 1, RGB(255, 245, 252));
        pDC->SelectObject(&penBallast);
        pDC->MoveTo(pts[0]);
        for (size_t i = 1; i < pts.size(); ++i) pDC->LineTo(pts[i]);
    }
    pDC->SelectObject(oldP);

    if (OrientedTrack) {
        for (size_t i = 0; i + 1 < pts.size(); ++i) {
            double dx = pts[i+1].x - pts[i].x, dy = pts[i+1].y - pts[i].y;
            double len = std::hypot(dx, dy);
            if (len < 28.0) continue;
            CPoint mid((int)std::lround(pts[i].x + dx * 0.55), (int)std::lround(pts[i].y + dy * 0.55));
            DrawArrowHead(pDC, mid, dx / len, dy / len, 10.0, railCol);
        }
    }
    return 1;
}
