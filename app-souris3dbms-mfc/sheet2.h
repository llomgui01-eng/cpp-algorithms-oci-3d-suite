// sheet2.h : header file
//
#ifndef RESSOURCE
	#include	"resource.h"
#endif
#define		RESSOURCE

#define	SHEET2

/////////////////////////////////////////////////////////////////////////////
// CSheet2 dialog

class CPsheets;
class CSheet2 : public CPropertyPage
{
	DECLARE_DYNCREATE(CSheet2)

// Construction
public:
	CSheet2(CPsheets *ps = NULL);
	~CSheet2();

	CPsheets	*pSheet;	// référence à la feuille pour remonter les infos

// Dialog Data
	//{{AFX_DATA(CSheet2)
	enum { IDD = IDD_DIALOG3 };
	long	m_epaiss;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CSheet2)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CSheet2)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
