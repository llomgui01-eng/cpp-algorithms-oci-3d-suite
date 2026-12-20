// souris.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif
#define SOURIS


#ifndef MAINFRM
	#include "MainFrm.h"
#endif
#define MAINFRM

#ifndef CHILDFRM
	#include "ChildFrm.h"
#endif
#define CHILDFRM

#ifndef SOURISDOC
	#include "sourisDoc.h"
#endif
#define SOURISDOC

#ifndef SOURISVIEW
	#include "sourisView.h"
#endif
#define SOURISVIEW



	  long	TObjApp		:: nb  =0;			// nombre total courrant d'objets
	  long	TObjApp		:: nxt =0;			// Id incremental unique objet suivant

	  // @@@@@
	  long	TGraphArc	:: nxt =0;			// Id incremental unique objet suivant
	  long	TGraphNode	:: nxt =0;			// Id incremental unique objet suivant
	  short	TMaillon	:: boucle =1;		// Les Listes à "TMaillons sont-elles "bouclées"
	  
	  // Gestion des erreurs: On doit libérer l'erreur en fin de processus si différente de NULL
	  TError* TMatrice :: MatErr	=	NULL;
	  
	  // Gestion des calculs temporaires: On doit libérer la matrice temporaire en fin de processus si différente de NULL
	  TMatrice* TMatrice ::	MatTmp	=	NULL;



#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSourisApp

BEGIN_MESSAGE_MAP(CSourisApp, CWinApp)
	//{{AFX_MSG_MAP(CSourisApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSourisApp construction

CSourisApp::CSourisApp()
{
;	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CSourisApp object

CSourisApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CSourisApp initialization

BOOL CSourisApp::InitInstance()
{
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(
		IDR_SOURISTYPE,
		RUNTIME_CLASS(CSourisDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CSourisView));
	AddDocTemplate(pDocTemplate);

	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// The main window has been initialized, so show and update it.
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CSourisApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CSourisApp commands
