#include "stdafx.h"
#include "Classb.h"
#include "GeoMath.h"
#include <cmath>
#include <algorithm>
#include <queue>
#include <limits>

namespace GeoMath {

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kEps = 1e-9;
inline double Clamp(double v, double lo, double hi) { return v < lo ? lo : (v > hi ? hi : v); }

inline double VX(const TVect& v) { return (v.data && v.nl > 0 && v.nc > 0) ? v.data[0][0] : 0.0; }
inline double VY(const TVect& v) { return (v.data && v.nl > 1 && v.nc > 0) ? v.data[1][0] : 0.0; }
inline double VZ(const TVect& v) { return (v.data && v.nl > 2 && v.nc > 0) ? v.data[2][0] : 0.0; }

double Dist2D(const TVect& a, const TVect& b) {
    double dx = VX(b) - VX(a), dy = VY(b) - VY(a);
    return std::sqrt(dx * dx + dy * dy);
}
} // namespace

TVect ProjectOrtho(const TVect& pt, const TVect& s1, const TVect& s2, double* alphaOut) {
    double dx = VX(s2) - VX(s1), dy = VY(s2) - VY(s1), dz = VZ(s2) - VZ(s1);
    double len2 = dx * dx + dy * dy + dz * dz;
    double alpha = (len2 > kEps) ? Clamp(((VX(pt) - VX(s1)) * dx + (VY(pt) - VY(s1)) * dy + (VZ(pt) - VZ(s1)) * dz) / len2, 0.0, 1.0) : 0.0;
    if (alphaOut) *alphaOut = alpha;
    return TVect(VX(s1) + alpha * dx, VY(s1) + alpha * dy, VZ(s1) + alpha * dz);
}

SegmentHit SegmentIntersect2D(const TVect& a1, const TVect& a2, const TVect& b1, const TVect& b2) {
    SegmentHit res;
    double rX = VX(a2) - VX(a1), rY = VY(a2) - VY(a1), sX = VX(b2) - VX(b1), sY = VY(b2) - VY(b1);
    double denom = rX * sY - rY * sX;
    if (std::fabs(denom) < kEps) return res;
    double t = ((VX(b1) - VX(a1)) * sY - (VY(b1) - VY(a1)) * sX) / denom;
    double u = ((VX(b1) - VX(a1)) * rY - (VY(b1) - VY(a1)) * rX) / denom;
    if (t >= -kEps && t <= 1.0 + kEps && u >= -kEps && u <= 1.0 + kEps) {
        t = Clamp(t, 0.0, 1.0); u = Clamp(u, 0.0, 1.0);
        res.hit = true; res.t1 = t; res.t2 = u;
        res.point = TVect(VX(a1) + t * rX, VY(a1) + t * rY, VZ(a1) + t * (VZ(a2) - VZ(a1)));
    }
    return res;
}
std::vector<TVect> SegmentCircleIntersect2D(const TVect& p1, const TVect& p2, const TVect& center, double radius) {
    std::vector<TVect> hits;
    double dx = VX(p2) - VX(p1), dy = VY(p2) - VY(p1), fx = VX(p1) - VX(center), fy = VY(p1) - VY(center);
    double a = dx * dx + dy * dy;
    if (a < kEps) return hits;
    double b = 2.0 * (fx * dx + fy * dy), c = (fx * fx + fy * fy) - radius * radius;
    double disc = b * b - 4.0 * a * c;
    if (disc < -kEps) return hits;
    double sq = std::sqrt(std::max(0.0, disc));
    double ts[2] = { (-b - sq) / (2.0 * a), (-b + sq) / (2.0 * a) };
    for (int i = 0; i < (sq < kEps ? 1 : 2); ++i)
        if (ts[i] >= -kEps && ts[i] <= 1.0 + kEps) {
            double t = Clamp(ts[i], 0.0, 1.0);
            hits.emplace_back(VX(p1) + t * dx, VY(p1) + t * dy, VZ(p1) + t * (VZ(p2) - VZ(p1)));
        }
    return hits;
}

std::vector<TVect> CircleCircleIntersect2D(const TVect& c1, double r1, const TVect& c2, double r2) {
    std::vector<TVect> hits;
    double dx = VX(c2) - VX(c1), dy = VY(c2) - VY(c1), d = std::sqrt(dx * dx + dy * dy);
    if (d < kEps || d > r1 + r2 + kEps || d < std::fabs(r1 - r2) - kEps) return hits;
    double a = (r1 * r1 - r2 * r2 + d * d) / (2.0 * d), h = std::sqrt(std::max(0.0, r1 * r1 - a * a));
    double xm = VX(c1) + a * dx / d, ym = VY(c1) + a * dy / d, rx = -dy * (h / d), ry = dx * (h / d);
    hits.emplace_back(xm + rx, ym + ry, VZ(c1));
    if (h > kEps) hits.emplace_back(xm - rx, ym - ry, VZ(c1));
    return hits;
}

bool PointInPolygon2D(const TVect& pt, const std::vector<TVect>& polygon) {
    if (polygon.size() < 3) return false;
    double angleSum = 0.0;
    for (size_t i = 0, n = polygon.size(); i < n; ++i) {
        const TVect &p1 = polygon[i], &p2 = polygon[(i + 1) % n];
        double v1x = VX(p1) - VX(pt), v1y = VY(p1) - VY(pt), v2x = VX(p2) - VX(pt), v2y = VY(p2) - VY(pt);
        if ((std::fabs(v1x) < kEps && std::fabs(v1y) < kEps) || (std::fabs(v2x) < kEps && std::fabs(v2y) < kEps)) return true;
        angleSum += std::atan2(v1x * v2y - v1y * v2x, v1x * v2x + v1y * v2y);
    }
    return std::fabs(angleSum) > kPi;
}

double PolygonArea2D(const std::vector<TVect>& polygon, double* perimeterOut) {
    if (polygon.size() < 3) { if (perimeterOut) *perimeterOut = 0.0; return 0.0; }
    double area2 = 0.0, perim = 0.0;
    for (size_t i = 0, n = polygon.size(); i < n; ++i) {
        area2 += (VX(polygon[i]) * VY(polygon[(i + 1) % n]) - VX(polygon[(i + 1) % n]) * VY(polygon[i]));
        perim += Dist2D(polygon[i], polygon[(i + 1) % n]);
    }
    if (perimeterOut) *perimeterOut = perim;
    return 0.5 * std::fabs(area2);
}

double PolygonAreaWithHoles2D(const std::vector<TVect>& outer, const std::vector<std::vector<TVect>>& holes) {
    double area = PolygonArea2D(outer, nullptr);
    for (const auto& h : holes) area -= PolygonArea2D(h, nullptr);
    return std::max(0.0, area);
}
std::vector<TVect> OffsetPolyline2D(const std::vector<TVect>& poly, double offsetDist) {
    if (poly.size() < 2) return poly;
    auto segNorm = [&](size_t i) -> TVect {
        double dx = VX(poly[i + 1]) - VX(poly[i]), dy = VY(poly[i + 1]) - VY(poly[i]), l = std::sqrt(dx * dx + dy * dy);
        return (l < kEps) ? TVect(0.0, 0.0) : TVect(-dy / l, dx / l);
    };
    std::vector<TVect> out; out.reserve(poly.size());
    TVect n0 = segNorm(0);
    out.emplace_back(VX(poly[0]) + VX(n0) * offsetDist, VY(poly[0]) + VY(n0) * offsetDist);
    for (size_t i = 1; i + 1 < poly.size(); ++i) {
        TVect nP = segNorm(i - 1), nN = segNorm(i);
        double bx = VX(nP) + VX(nN), by = VY(nP) + VY(nN), bl = std::sqrt(bx * bx + by * by);
        if (bl < kEps) out.emplace_back(VX(poly[i]) + VX(nN) * offsetDist, VY(poly[i]) + VY(nN) * offsetDist);
        else {
            bx /= bl; by /= bl;
            double cosH = bx * VX(nN) + by * VY(nN);
            double sc = (std::fabs(cosH) > 0.2) ? (offsetDist / cosH) : offsetDist;
            out.emplace_back(VX(poly[i]) + bx * sc, VY(poly[i]) + by * sc);
        }
    }
    TVect nL = segNorm(poly.size() - 2);
    out.emplace_back(VX(poly.back()) + VX(nL) * offsetDist, VY(poly.back()) + VY(nL) * offsetDist);
    return out;
}

double TGeoPolyline::TotalLength() const {
    double t = 0.0;
    for (size_t i = 0; i + 1 < vertices.size(); ++i) t += Dist2D(vertices[i], vertices[i + 1]);
    return t;
}

TVect TGeoPolyline::PointAtPK(double pk) const {
    if (vertices.empty()) return TVect();
    if (vertices.size() == 1 || pk <= pkStart) return vertices.front();
    double acc = pkStart;
    for (size_t i = 0; i + 1 < vertices.size(); ++i) {
        double sl = Dist2D(vertices[i], vertices[i + 1]);
        if (acc + sl >= pk && sl > kEps) {
            double a = (pk - acc) / sl;
            return TVect(VX(vertices[i]) + a * (VX(vertices[i + 1]) - VX(vertices[i])),
                         VY(vertices[i]) + a * (VY(vertices[i + 1]) - VY(vertices[i])),
                         VZ(vertices[i]) + a * (VZ(vertices[i + 1]) - VZ(vertices[i])));
        }
        acc += sl;
    }
    return vertices.back();
}

PKProjection TGeoPolyline::ProjectToPK(const TVect& pt) const {
    PKProjection best;
    if (vertices.empty()) return best;
    if (vertices.size() == 1) { best.pk = pkStart; best.projectedPoint = vertices[0]; best.lateralOffset = Dist2D(pt, vertices[0]); return best; }
    double bestD = std::numeric_limits<double>::max(), acc = pkStart;
    for (size_t i = 0; i + 1 < vertices.size(); ++i) {
        double a = 0.0; TVect p = ProjectOrtho(pt, vertices[i], vertices[i + 1], &a);
        double d = Dist2D(pt, p), sl = Dist2D(vertices[i], vertices[i + 1]);
        if (d < bestD) { bestD = d; best.pk = acc + a * sl; best.lateralOffset = d; best.projectedPoint = p; }
        acc += sl;
    }
    return best;
}

std::vector<TVect> TGeoPolyline::Subdivide(double step) const {
    if (vertices.empty() || step <= kEps) return vertices;
    std::vector<TVect> pts;
    for (double d = 0.0, len = TotalLength(); d < len; d += step) pts.push_back(PointAtPK(pkStart + d));
    pts.push_back(vertices.back());
    return pts;
}
int TConstrainedGraph::AddEdge(int u, int v, double cost, double maxLoad, int lineId, double pk1, double pk2) {
    numNodes = std::max(numNodes, std::max(u, v) + 1);
    edges.push_back({u, v, cost, maxLoad, true, lineId, pk1, pk2});
    return static_cast<int>(edges.size()) - 1;
}

void TConstrainedGraph::AllShortestPaths(int src, double requiredLoad, std::vector<double>& distOut, std::vector<int>& parentOut) const {
    distOut.assign(numNodes, std::numeric_limits<double>::max() / 4.0);
    parentOut.assign(numNodes, -1);
    if (src < 0 || src >= numNodes) return;
    std::vector<std::vector<std::pair<int, double>>> adj(numNodes);
    for (const auto& e : edges) if (e.active && e.maxLoad >= requiredLoad) adj[e.from].emplace_back(e.to, e.cost);
    using State = std::pair<double, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    distOut[src] = 0.0; pq.emplace(0.0, src);
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > distOut[u]) continue;
        for (const auto& [v, w] : adj[u])
            if (distOut[u] + w < distOut[v]) { distOut[v] = distOut[u] + w; parentOut[v] = u; pq.emplace(distOut[v], v); }
    }
}

std::vector<int> TConstrainedGraph::PetitPoucet(int src, int dst, const std::vector<int>& parent) {
    std::vector<int> path;
    if (dst < 0 || dst >= static_cast<int>(parent.size())) return path;
    for (int cur = dst, g = 0; cur != -1 && g++ <= static_cast<int>(parent.size()); cur = parent[cur]) {
        path.push_back(cur);
        if (cur == src) break;
    }
    if (path.empty() || path.back() != src) return {};
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<int> TConstrainedGraph::ShortestPathConstrained(int src, int dst, double requiredLoad, double* totalCostOut) const {
    std::vector<double> dist; std::vector<int> parent;
    AllShortestPaths(src, requiredLoad, dist, parent);
    auto path = PetitPoucet(src, dst, parent);
    if (totalCostOut) *totalCostOut = (!path.empty() && dst >= 0 && dst < static_cast<int>(dist.size())) ? dist[dst] : -1.0;
    return path;
}

int TConstrainedGraph::InsertTempNodeOnEdge(int edgeIndex, double pk) {
    if (edgeIndex < 0 || edgeIndex >= static_cast<int>(edges.size())) return -1;
    ConstrainedEdge orig = edges[edgeIndex];
    double span = std::fabs(orig.pk2 - orig.pk1);
    double a = (span > kEps) ? Clamp(std::fabs(pk - orig.pk1) / span, 0.0, 1.0) : 0.5;
    int newNode = numNodes++;
    edges[edgeIndex].active = false;
    AddEdge(orig.from, newNode, orig.cost * a, orig.maxLoad, orig.lineId, orig.pk1, pk);
    AddEdge(newNode, orig.to, orig.cost * (1.0 - a), orig.maxLoad, orig.lineId, pk, orig.pk2);
    return newNode;
}

TVect TAutoRouter::SnapPoint(const TVect& pt, double stepX, double stepY, double baseX, double baseY) {
    return TVect((stepX > kEps) ? baseX + std::round((VX(pt) - baseX) / stepX) * stepX : VX(pt),
                 (stepY > kEps) ? baseY + std::round((VY(pt) - baseY) / stepY) * stepY : VY(pt), VZ(pt));
}

std::vector<TVect> TAutoRouter::CleanCollinear(const std::vector<TVect>& pts, double eps) {
    std::vector<TVect> noDup, clean;
    for (const auto& p : pts) if (noDup.empty() || Dist2D(noDup.back(), p) > eps) noDup.push_back(p);
    if (noDup.size() < 3) return noDup;
    clean.push_back(noDup.front());
    for (size_t i = 1; i + 1 < noDup.size(); ++i) {
        bool sx = std::fabs(VX(clean.back()) - VX(noDup[i])) <= eps && std::fabs(VX(noDup[i]) - VX(noDup[i + 1])) <= eps;
        bool sy = std::fabs(VY(clean.back()) - VY(noDup[i])) <= eps && std::fabs(VY(noDup[i]) - VY(noDup[i + 1])) <= eps;
        if (!sx && !sy) clean.push_back(noDup[i]);
    }
    clean.push_back(noDup.back());
    return clean;
}

BypassResult TAutoRouter::ComputeBypass(const PinSpec& pinA, const PinSpec& pinB, double midRatio) const {
    BypassResult res;
    double dA = (pinA.orient == 0) ? -1.0 : 1.0, dB = (pinB.orient == 0) ? -1.0 : 1.0;
    TVect p1 = pinA.anchor, p2(VX(p1) + dA * leadOut, VY(p1), VZ(p1));
    TVect p6 = pinB.anchor, p5(VX(p6) + dB * leadOut, VY(p6), VZ(p6));
    res.bypassA = (pinA.orient == 0) ? (VX(p5) > VX(p2)) : (VX(p5) < VX(p2));
    res.bypassB = (pinB.orient == 0) ? (VX(p2) > VX(p5)) : (VX(p2) < VX(p5));
    res.minVerticalClearance = ((res.bypassA ? 1 : 0) + (res.bypassB ? 1 : 0)) * clearance;
    std::vector<TVect> raw{p1, p2};
    if (!res.bypassA && !res.bypassB) {
        double mx = VX(p2) + Clamp(midRatio, 0.1, 0.9) * (VX(p5) - VX(p2));
        raw.emplace_back(mx, VY(p2), VZ(p1)); raw.emplace_back(mx, VY(p5), VZ(p1));
    } else if (res.bypassA != res.bypassB) {
        double xg = (dA > 0.0 || dB > 0.0) ? std::max(VX(p2), VX(p5)) : std::min(VX(p2), VX(p5));
        raw.emplace_back(xg, VY(p2), VZ(p1)); raw.emplace_back(xg, VY(p5), VZ(p1));
    } else {
        double sA = pinA.topEntry ? 1.0 : -1.0;
        double yR = (sA > 0.0) ? std::max(VY(p2), VY(p5)) + clearance : std::min(VY(p2), VY(p5)) - clearance;
        raw.emplace_back(VX(p2), yR, VZ(p1)); raw.emplace_back(VX(p5), yR, VZ(p1));
    }
    raw.push_back(p5); raw.push_back(p6);
    res.polyline = CleanCollinear(raw);
    return res;
}
} // namespace GeoMath
