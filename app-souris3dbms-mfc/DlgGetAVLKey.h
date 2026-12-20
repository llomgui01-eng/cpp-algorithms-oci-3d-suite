// DlgGetAVLKey.h : header file
//
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CDlgGetAVLKey dialog
/////////////////////////////////////////////////////////////////////////////
class CSourisView;
class TContenu;

class CDlgGetAVLKey : public CDialog, public TContenu
{
// Construction
public:
	CSourisView	*RefView;	// Référence à la vue (donne aussi accès au document)
	short		IsAbT;		// VRAI si la selection courante est AB plutôt que AVL
	TGenTree	*Arbre;

	CDlgGetAVLKey(CWnd* pParent = NULL);   // standard constructor
	virtual  ~CDlgGetAVLKey();
	virtual  BOOL OnInitDialog( );

// Dialog Data
	//{{AFX_DATA(CDlgGetAVLKey)
	enum { IDD = IDD_DIALOG_KEY_VALUE };
	double	m_KeyVal;
	double	m_RepVal;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgGetAVLKey)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL



	// Instanciabilité de TContenu
	virtual TContenu*	MakObj		( ) const {return NULL;};
	virtual	short	operator >	(TContenu& obj){return 0;};
	virtual	short	operator <	(TContenu& obj){return 0;};
	virtual	short	operator ==	(TContenu& obj){return 0;};
	virtual	short	operator !=	(TContenu& obj){return 0;};
	virtual	TContenu&	operator []	(const long i ) const {return (TContenu&)*this;};
	virtual TObj&		crochet		(const long i ) {return *this;};
	virtual short	Draw(CDC* pDC, TDocCoo	*Rp){ return NULL;};

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgGetAVLKey)
	virtual void OnCancel();
	afx_msg void OnInskey();
	afx_msg void OnDelkey();
	afx_msg void OnRadioAbt();
	afx_msg void OnRadioAvl();
	afx_msg void OnRepkey();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
