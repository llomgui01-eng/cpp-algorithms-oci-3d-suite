// SzDocDlg.h : header file
//
#define SZDOCDLG

/////////////////////////////////////////////////////////////////////////////
// CSzDocDlg dialog

class CSzDocDlg : public CDialog
{
// Construction
public:
	CSzDocDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSzDocDlg)
	enum { IDD = ID_DLG_m_SizeDoc };
	int		m_SizeDocH;
	int		m_SizeDocL;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSzDocDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSzDocDlg)
	virtual void OnCancel();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
