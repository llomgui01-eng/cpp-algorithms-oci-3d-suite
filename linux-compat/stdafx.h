#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdarg>
#include <cfloat>
#include <climits>
#include <ctime>
#include <string>

typedef int BOOL;
typedef unsigned long DWORD;
typedef unsigned int UINT;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;
typedef void* LPVOID;
typedef const char* LPCSTR;
typedef char* LPSTR;
typedef unsigned long COLORREF;
#define TRUE 1
#define FALSE 0
#define MM_TEXT 1
#define PS_SOLID 0
#define PS_DASH 1
#define PS_DOT 2
#define DT_CENTER 1
#define DT_VCENTER 4
#define SRCCOPY 0x00CC0020
#define RGN_DIFF 4
#define RGB(r,g,b) ((COLORREF)(((BYTE)(r)|((WORD)((BYTE)(g))<<8))|(((DWORD)(BYTE)(b))<<16)))
#define ASSERT(x) ((void)0)
#define TRACE(...) ((void)0)
#define __max(a,b) (((a) > (b)) ? (a) : (b))
#define __min(a,b) (((a) < (b)) ? (a) : (b))

struct POINT { long x; long y; };
struct SIZE { long cx; long cy; };
struct RECT { long left; long top; long right; long bottom; };
struct LOGFONT { long lfHeight; long lfWidth; char lfFaceName[32]; };
struct BITMAP { long bmType; long bmWidth; long bmHeight; long bmWidthBytes; WORD bmPlanes; WORD bmBitsPixel; LPVOID bmBits; };

class CPoint : public POINT {
public:
    CPoint(long ix = 0, long iy = 0) { x = ix; y = iy; }
    CPoint(POINT pt) { x = pt.x; y = pt.y; }
};
inline bool operator==(POINT a, POINT b) { return a.x == b.x && a.y == b.y; }
inline bool operator!=(POINT a, POINT b) { return !(a == b); }
inline CPoint operator+(POINT a, POINT b) { return CPoint(a.x + b.x, a.y + b.y); }
inline CPoint operator-(POINT a, POINT b) { return CPoint(a.x - b.x, a.y - b.y); }
inline CPoint operator+(POINT p, SIZE s) { return CPoint(p.x + s.cx, p.y + s.cy); }
inline CPoint operator-(POINT p, SIZE s) { return CPoint(p.x - s.cx, p.y - s.cy); }

class CSize : public SIZE {
public:
    CSize(long icx = 0, long icy = 0) { cx = icx; cy = icy; }
};

class CRect : public RECT {
public:
    CRect(long l = 0, long t = 0, long r = 0, long b = 0) { left = l; top = t; right = r; bottom = b; }
    CRect(POINT p1, POINT p2) { left = p1.x; top = p1.y; right = p2.x; bottom = p2.y; }
    long Width() const { return right - left; }
    long Height() const { return bottom - top; }
    CPoint CenterPoint() const { return CPoint((left + right)/2, (top + bottom)/2); }
};
class CString : public std::string {
public:
    CString() : std::string() {}
    CString(int) : std::string() {}
    CString(const char* s) : std::string(s ? s : "") {}
    CString(const std::string& s) : std::string(s) {}
    CString(char c, int n = 1) : std::string(n, c) {}
    operator const char*() const { return c_str(); }
    int GetLength() const { return (int)size(); }
    BOOL IsEmpty() const { return empty(); }
    void Empty() { clear(); }
    int CompareNoCase(const char* s) const { return strcasecmp(c_str(), s); }
    CString Left(int n) const { return substr(0, n); }
    CString Mid(int first, int count = -1) const { return count < 0 ? substr(first) : substr(first, count); }
    void Format(const char* fmt, ...) {
        char buf[2048]; va_list ap; va_start(ap, fmt);
        vsnprintf(buf, sizeof(buf), fmt, ap); va_end(ap); assign(buf);
    }
};
inline CString operator+(const CString& a, const CString& b) { return CString(std::string(a) + std::string(b)); }
inline CString operator+(const CString& a, const char* b) { return CString(std::string(a) + (b ? b : "")); }
inline CString operator+(const char* a, const CString& b) { return CString(std::string(a ? a : "") + std::string(b)); }

class CObject { public: virtual ~CObject() {} };
class CGdiObject : public CObject { public: BOOL DeleteObject() { return TRUE; } };
#ifdef USE_WX_GUI
#include <wx/dc.h>
#include <wx/pen.h>
#include <wx/brush.h>
#endif
#define GetRValue(rgb) ((BYTE)(rgb))
#define GetGValue(rgb) ((BYTE)(((WORD)(rgb)) >> 8))
#define GetBValue(rgb) ((BYTE)((rgb) >> 16))

class CPen : public CGdiObject {
public:
    int style; int width; COLORREF color;
    CPen(int s=0, int w=1, COLORREF c=0) : style(s), width(w), color(c) {}
};
class CBrush : public CGdiObject {
public:
    COLORREF color;
    CBrush(COLORREF c=0) : color(c) {}
};
class CFont : public CGdiObject { public: BOOL GetLogFont(LOGFONT*) { return TRUE; } BOOL CreateFontIndirect(const LOGFONT*) { return TRUE; } };
class CRgn : public CGdiObject { public: BOOL CreateEllipticRgn(int,int,int,int){return TRUE;} int CombineRgn(CRgn*,CRgn*,int){return 1;} };
class CBitmap : public CGdiObject { public: BOOL CreateCompatibleBitmap(void*,int,int){return TRUE;} int GetObject(int,void*){return 0;} };

class CWnd : public CObject { public: CFont* GetFont() { static CFont f; return &f; } };
class CView : public CWnd {};
class CScrollView : public CView { public: CPoint GetScrollPosition() const { return CPoint(); } };
class CWinApp : public CObject { public: CWnd* m_pMainWnd = nullptr; };
class CMDIFrameWnd : public CWnd { public: void SetMessageText(const char*) {} };
inline CWinApp* AfxGetApp() { static CWinApp app; return &app; }

class CDC : public CObject {
public:
    CPoint m_curPos;
    CPen* m_curPen = nullptr;
    CBrush* m_curBrush = nullptr;
    COLORREF m_txtColor = 0;
#ifdef USE_WX_GUI
    wxDC* m_wxDC = nullptr;
    CDC(wxDC* dc = nullptr) : m_wxDC(dc) {}
    wxColour ToWx(COLORREF c) const { return wxColour(GetRValue(c), GetGValue(c), GetBValue(c)); }
#endif
    BOOL CreateCompatibleDC(CDC*) { return TRUE; }
    BOOL DeleteDC() { return TRUE; }
    CPoint MoveTo(int x, int y) { CPoint old = m_curPos; m_curPos = CPoint(x, y); return old; }
    CPoint MoveTo(POINT pt) { return MoveTo(pt.x, pt.y); }
    BOOL LineTo(int x, int y) {
#ifdef USE_WX_GUI
        if (m_wxDC) m_wxDC->DrawLine(m_curPos.x, m_curPos.y, x, y);
#endif
        m_curPos = CPoint(x, y); return TRUE;
    }
    BOOL LineTo(POINT pt) { return LineTo(pt.x, pt.y); }
    BOOL Rectangle(int x1, int y1, int x2, int y2) {
#ifdef USE_WX_GUI
        if (m_wxDC) m_wxDC->DrawRectangle(std::min(x1, x2), std::min(y1, y2), abs(x2 - x1), abs(y2 - y1));
#endif
        return TRUE;
    }
    BOOL Rectangle(const RECT* r) { return r ? Rectangle(r->left, r->top, r->right, r->bottom) : FALSE; }
    BOOL RoundRect(int x1, int y1, int x2, int y2, int w, int h) {
#ifdef USE_WX_GUI
        if (m_wxDC) m_wxDC->DrawRoundedRectangle(std::min(x1, x2), std::min(y1, y2), abs(x2 - x1), abs(y2 - y1), abs(w) / 2.0);
#endif
        return TRUE;
    }
    BOOL RoundRect(RECT r, POINT p) { return RoundRect(r.left, r.top, r.right, r.bottom, p.x, p.y); }
    BOOL RoundRect(const RECT* r, POINT p) { return r ? RoundRect(*r, p) : FALSE; }
    BOOL Ellipse(int x1, int y1, int x2, int y2) {
#ifdef USE_WX_GUI
        if (m_wxDC) m_wxDC->DrawEllipse(std::min(x1, x2), std::min(y1, y2), abs(x2 - x1), abs(y2 - y1));
#endif
        return TRUE;
    }
    BOOL Ellipse(RECT r) { return Ellipse(r.left, r.top, r.right, r.bottom); }
    BOOL Ellipse(const RECT* r) { return r ? Ellipse(*r) : FALSE; }
    BOOL Arc(const RECT*, POINT, POINT) { return TRUE; }
    BOOL Arc(RECT, POINT, POINT) { return TRUE; }
    BOOL Polygon(const POINT* pts, int n) {
#ifdef USE_WX_GUI
        if (m_wxDC && pts && n > 0) {
            wxPoint* wpts = new wxPoint[n];
            for (int i = 0; i < n; ++i) wpts[i] = wxPoint(pts[i].x, pts[i].y);
            m_wxDC->DrawPolygon(n, wpts);
            delete[] wpts;
        }
#endif
        return TRUE;
    }
    BOOL Polyline(const POINT* pts, int n) {
#ifdef USE_WX_GUI
        if (m_wxDC && pts && n > 0) {
            wxPoint* wpts = new wxPoint[n];
            for (int i = 0; i < n; ++i) wpts[i] = wxPoint(pts[i].x, pts[i].y);
            m_wxDC->DrawLines(n, wpts);
            delete[] wpts;
        }
#endif
        return TRUE;
    }
    BOOL FillRgn(CRgn*, CBrush*) { return TRUE; }
    BOOL TextOut(int x, int y, const char* txt, int=0) {
#ifdef USE_WX_GUI
        if (m_wxDC && txt) m_wxDC->DrawText(wxString::FromUTF8(txt), x, y);
#endif
        return TRUE;
    }
    CSize GetTextExtent(const char* txt, int=0) {
#ifdef USE_WX_GUI
        if (m_wxDC && txt) { wxCoord w, h; m_wxDC->GetTextExtent(wxString::FromUTF8(txt), &w, &h); return CSize(w, h); }
#endif
        return CSize(8, 12);
    }
    COLORREF m_bkColor = RGB(255, 255, 255);
    COLORREF SetBkColor(COLORREF c) {
        COLORREF old = m_bkColor; m_bkColor = c;
#ifdef USE_WX_GUI
        if (m_wxDC) m_wxDC->SetTextBackground(ToWx(c));
#endif
        return old;
    }
    int DrawText(const char* s, RECT* r, UINT) {
#ifdef USE_WX_GUI
        if (m_wxDC && s && r) {
            int h = abs(r->bottom - r->top);
            if (h < 6) h = 6;
            int w = abs(r->right - r->left);
            int len = (int)strlen(s); if (len < 1) len = 1;
            int pxH = std::min((int)(h * 0.72), (int)((w * 1.45) / len));
            if (pxH < 6) pxH = 6;
            wxFont fnt(wxSize(0, pxH), wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
            m_wxDC->SetFont(fnt);
            m_wxDC->SetTextForeground(ToWx(m_txtColor));
            wxRect wr(std::min(r->left, r->right), std::min(r->top, r->bottom),
                      abs(r->right - r->left), abs(r->bottom - r->top));
            m_wxDC->DrawLabel(wxString(s), wr, wxALIGN_CENTER);
            return h;
        }
#endif
        return 12;
    }
    COLORREF SetTextColor(COLORREF c) {
        COLORREF old = m_txtColor; m_txtColor = c;
#ifdef USE_WX_GUI
        if (m_wxDC) m_wxDC->SetTextForeground(ToWx(c));
#endif
        return old;
    }
    CPoint GetWindowOrg() const { return CPoint(); }
    CPoint SetWindowOrg(int, int) { return CPoint(); }
    CWnd* GetWindow() const { return nullptr; }
    void LPtoDP(POINT*, int=1) {}
    void LPtoDP(RECT) {}
    void LPtoDP(RECT*) {}
    BOOL RectVisible(const RECT*) const { return TRUE; }
    BOOL BitBlt(int, int, int, int, CDC*, int, int, DWORD) { return TRUE; }
    CPen* SelectObject(CPen* p) {
        CPen* old = m_curPen; m_curPen = p;
#ifdef USE_WX_GUI
        if (m_wxDC && p) {
            wxPenStyle st = (p->style == PS_DASH) ? wxPENSTYLE_SHORT_DASH : (p->style == PS_DOT ? wxPENSTYLE_DOT : wxPENSTYLE_SOLID);
            m_wxDC->SetPen(wxPen(ToWx(p->color), p->width > 0 ? p->width : 1, st));
        }
#endif
        return old;
    }
    CBrush* SelectObject(CBrush* b) {
        CBrush* old = m_curBrush; m_curBrush = b;
#ifdef USE_WX_GUI
        if (m_wxDC && b) m_wxDC->SetBrush(wxBrush(ToWx(b->color)));
#endif
        return old;
    }
    template<typename T> T* SelectObject(T* p) { return p; }
};
class CClientDC : public CDC { public: CClientDC(CWnd*) {} };
#define stricmp strcasecmp
