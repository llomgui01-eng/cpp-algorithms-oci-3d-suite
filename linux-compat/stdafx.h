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
class CPen : public CGdiObject { public: CPen(int=0, int=0, COLORREF=0) {} };
class CBrush : public CGdiObject { public: CBrush(COLORREF=0) {} };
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
    BOOL CreateCompatibleDC(CDC*) { return TRUE; }
    BOOL DeleteDC() { return TRUE; }
    CPoint MoveTo(int, int) { return CPoint(); }
    CPoint MoveTo(POINT) { return CPoint(); }
    BOOL LineTo(int, int) { return TRUE; }
    BOOL LineTo(POINT) { return TRUE; }
    BOOL Rectangle(int, int, int, int) { return TRUE; }
    BOOL Rectangle(const RECT*) { return TRUE; }
    BOOL RoundRect(int, int, int, int, int, int) { return TRUE; }
    BOOL RoundRect(RECT, POINT) { return TRUE; }
    BOOL RoundRect(const RECT*, POINT) { return TRUE; }
    BOOL Ellipse(int, int, int, int) { return TRUE; }
    BOOL Ellipse(RECT) { return TRUE; }
    BOOL Ellipse(const RECT*) { return TRUE; }
    BOOL Arc(const RECT*, POINT, POINT) { return TRUE; }
    BOOL Arc(RECT, POINT, POINT) { return TRUE; }
    BOOL Polygon(const POINT*, int) { return TRUE; }
    BOOL Polyline(const POINT*, int) { return TRUE; }
    BOOL FillRgn(CRgn*, CBrush*) { return TRUE; }
    BOOL TextOut(int, int, const char*, int=0) { return TRUE; }
    int DrawText(const char*, RECT*, UINT) { return 0; }
    CSize GetTextExtent(const char*, int=0) { return CSize(8, 12); }
    COLORREF SetTextColor(COLORREF c) { return c; }
    COLORREF SetBkColor(COLORREF c) { return c; }
    CPoint GetWindowOrg() const { return CPoint(); }
    CPoint SetWindowOrg(int, int) { return CPoint(); }
    CWnd* GetWindow() const { return nullptr; }
    void LPtoDP(POINT*, int=1) {}
    void LPtoDP(RECT) {}
    void LPtoDP(RECT*) {}
    BOOL RectVisible(const RECT*) const { return TRUE; }
    BOOL BitBlt(int, int, int, int, CDC*, int, int, DWORD) { return TRUE; }
    template<typename T> T* SelectObject(T* p) { return p; }
};
class CClientDC : public CDC { public: CClientDC(CWnd*) {} };
#define stricmp strcasecmp
