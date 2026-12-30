#pragma once
class TVect;
#include <cstddef>
#include <vector>

namespace GeoMath {

struct SegmentHit {
    bool hit = false;
    TVect point{};
    double t1 = 0.0;
    double t2 = 0.0;
};

struct PKProjection {
    double pk = 0.0;
    double lateralOffset = 0.0;
    TVect projectedPoint{};
    size_t segmentIndex = 0;
};

TVect ProjectOrtho(const TVect& pt, const TVect& s1, const TVect& s2, double* alphaOut = nullptr);
SegmentHit SegmentIntersect2D(const TVect& a1, const TVect& a2, const TVect& b1, const TVect& b2);
std::vector<TVect> SegmentCircleIntersect2D(const TVect& p1, const TVect& p2, const TVect& center, double radius);
std::vector<TVect> CircleCircleIntersect2D(const TVect& c1, double r1, const TVect& c2, double r2);
bool PointInPolygon2D(const TVect& pt, const std::vector<TVect>& polygon);
double PolygonArea2D(const std::vector<TVect>& polygon, double* perimeterOut = nullptr);
double PolygonAreaWithHoles2D(const std::vector<TVect>& outer, const std::vector<std::vector<TVect>>& holes);
std::vector<TVect> OffsetPolyline2D(const std::vector<TVect>& poly, double offsetDist);

class TGeoPolyline {
public:
    std::vector<TVect> vertices;
    double pkStart = 0.0;
    double TotalLength() const;
    double PKEnd() const { return pkStart + TotalLength(); }
    TVect PointAtPK(double pk) const;
    PKProjection ProjectToPK(const TVect& pt) const;
    std::vector<TVect> Subdivide(double step) const;
};

struct ConstrainedEdge {
    int from = 0;
    int to = 0;
    double cost = 1.0;
    double maxLoad = 1e9;
    bool active = true;
    int lineId= 0;
    double pk1 = 0.0;
    double pk2 = 0.0;
};

class TConstrainedGraph {
public:
    int numNodes = 0;
    std::vector<ConstrainedEdge> edges;

    void Clear(int n = 0) { numNodes = n; edges.clear(); }
    int AddEdge(int u, int v, double cost, double maxLoad = 1e9, int lineId = 0, double pk1 = 0.0, double pk2 = 0.0);
    void AllShortestPaths(int src, double requiredLoad, std::vector<double>& distOut, std::vector<int>& parentOut) const;
    static std::vector<int> PetitPoucet(int src, int dst, const std::vector<int>& parent);
    std::vector<int> ShortestPathConstrained(int src, int dst, double requiredLoad, double* totalCostOut = nullptr) const;
    int InsertTempNodeOnEdge(int edgeIndex, double pk);
};

struct PinSpec {
    TVect anchor{};
    int orient = 1;
    bool topEntry = true;
};

struct BypassResult {
    bool bypassA = false;
    bool bypassB = false;
    double minVerticalClearance = 0.0;
    std::vector<TVect> polyline;
};

class TAutoRouter {
public:
    double leadOut = 24.0;
    double clearance = 28.0;

    BypassResult ComputeBypass(const PinSpec& pinA, const PinSpec& pinB, double midRatio = 0.5) const;
    static TVect SnapPoint(const TVect& pt, double stepX, double stepY, double baseX = 0.0, double baseY = 0.0);
    static std::vector<TVect> CleanCollinear(const std::vector<TVect>& pts, double eps = 1e-4);
};

} // namespace GeoMath
