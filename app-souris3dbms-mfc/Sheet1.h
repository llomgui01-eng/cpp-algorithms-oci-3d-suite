// Sheet1.h : header file
//
#ifndef RESSOURCE
	#include	"resource.h"
#endif
#define		RESSOURCE

#define SHEET1

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
class CBmpBut : public CBitmapButton{
	DECLARE_DYNCREATE(CBmpBut)
public:
	CBmpBut( );
	~CBmpBut( );
	void ModifBut(CDC *pDC);

	// Dialog Data
	//{{AFX_DATA(CBmpBut)
	enum { IDD = IDC_BUTTON1 };
	//}}AFX_DATA

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CBmpBut)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

protected:
	// Generated message map functions
	//{{AFX_MSG(CBmpBut)
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnNcPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

/////////////////////////////////////////////////////////////////////////////
// CSheet1 dialog
class CPsheets;

class CSheet1 : public CPropertyPage
{
	DECLARE_DYNCREATE(CSheet1)

// Construction
public:
	CSheet1(CPsheets *ps = NULL);
	~CSheet1();

	CEdit			*EpaissBox;
	CSpinButtonCtrl	*EpaissSpin;
	CPsheets		*pSheet;



	CBmpBut	button;

	virtual BOOL OnInitDialog();
	virtual void OnOK( );
	virtual void OnCancel( );


	// Dialog Data
	//{{AFX_DATA(CSheet1)
	enum { IDD = IDD_DIALOG2 };
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CSheet1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CSheet1)
	afx_msg void OnDeltaposSpin1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButton1();
	afx_msg void OnButton2();
	afx_msg void OnUpdateEdit1();
	afx_msg void OnChangeEdit1();
	afx_msg void OnKillfocusEdit1();
	afx_msg void OnSetfocusSpin1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClickSpin1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
