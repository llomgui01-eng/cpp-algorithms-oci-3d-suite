// TstBut.h : header file
//
#define TSTBUT

/////////////////////////////////////////////////////////////////////////////
// TstBut window

class TstBut : public CButton
{
	DECLARE_DYNCREATE(TstBut)

// Construction
public:
	TstBut();


	// Dialog Data
	//{{AFX_DATA(CBmpBut)
	enum { IDD = IDC_BUTTON1 };
	//}}AFX_DATA

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(TstBut)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~TstBut();

	// Generated message map functions
protected:
	//{{AFX_MSG(TstBut)
	afx_msg void OnPaint();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
