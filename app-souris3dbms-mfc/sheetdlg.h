// AllControlsSheet.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CPsheets

#define	SHEETDLG

class CSourisView;
class CSheet1;
class CSheet2;

class CPsheets : public CPropertySheet
{
	//DECLARE_DYNAMIC(CPsheets)
	DECLARE_DYNCREATE(CPsheets)

// Construction
public:
	CPsheets(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CPsheets(LPCTSTR pszCaption="CPPsheet!?", CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

protected:
	void AddControlPages(void);

// Attributes
public:
	CSourisView	*pSview;		// CSourisView portant les infos à communiquer
	CSheet1		*m_sheet1;
	CSheet2		*m_sheet2;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPsheets)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPsheets();

	void EndDialog( int nEndID );

	// Generated message map functions
protected:

	HICON m_hIcon;

	//{{AFX_MSG(CPsheets)
	afx_msg HCURSOR OnQueryDragIcon();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
