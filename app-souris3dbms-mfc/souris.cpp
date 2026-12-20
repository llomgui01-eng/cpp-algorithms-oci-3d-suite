// souris.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"

#ifndef SOURIS
	#include "souris.h"
#endif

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

#include "time.h"

//////////////////////////////////////////////////////////////////////////////
// Initialisation Obligatoire des statics members des diverses Classes:		//
//////////////////////////////////////////////////////////////////////////////
long	TObjApp		:: nb  =0;		// nombre total courrant d'objets
long	TObjApp		:: nxt =0;		// Id incremental unique objet suivant
long	TGraphArc	:: nxt =0;		// Id incremental unique objet suivant
long	TGraphNode	:: nxt =0;		// Id incremental unique objet suivant
short	TMaillon	:: boucle =1;	// List à "TMaillons sont-elles "bouclées"
	  
// Gestion des erreurs: On doit libérer erreur en fin de process si !=NULL
TError* TMatrice	:: MatErr	=	NULL;
// Gestion des calculs temporaires: On doit libérer matrice tempo en fin de
// processus si différente de NULL
TMatrice* TMatrice	:: MatTmp	=	NULL;



#ifdef _DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif


//////////////////////////////////////////////////////////////////////////////
// Création de l'unique Objet de classe CWinApp dérivé.						//
//////////////////////////////////////////////////////////////////////////////
CSourisApp theApp(
			"R.D.B.M.S Application number one",
			__DATE__,
			"1.0",
			"French",
			"Première Version d'application RDBMS ORACLE (C++)",
			"C:\\MSDEV\\Projects\\OCIdvpt\\ficlog.log",
			"C:\\MSDEV\\Projects\\OCIdvpt\\ficano.ano"
		);
	
	
//////////////////////////////////////////////////////////////////////////////
// Message Map de la classe CSourisApp.										//
//////////////////////////////////////////////////////////////////////////////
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
//////////////////////////////////////////////////////////////////////////////
// CSourisApp construction													//
//////////////////////////////////////////////////////////////////////////////
CSourisApp::CSourisApp()
{
	// Constructeur: les autres initialisations sont faites dans InitInstance
	NomAppli	=	"Nom Appli";
	DatDComp	=	"Date Comp";
	Version		=	"Version";
	Language	=	"Language";
	Comments	=	"Comments";
	Log			=	NULL;
	Ano			=	NULL;
}

char	sysdate[250];
//////////////////////////////////////////////////////////////////////////////
// Récupère la date et l'heure système et la renvoie sous forme de chaîne.	//
//////////////////////////////////////////////////////////////////////////////
char* SysGetDateTime()
{
        time_t temps;
        struct tm *tm1;
        
        /* Récupération de l'heure locale */
        time(&temps);
        tm1 = localtime(&temps);

		sprintf(sysdate, "%0.4d/%0.2d/%0.2d %0.2dH %0.2dmn %0.2dsec",
                  tm1->tm_year+1900, tm1->tm_mon+1, tm1->tm_mday, tm1->tm_hour, tm1->tm_min, tm1->tm_sec);

        return sysdate;
}
//////////////////////////////////////////////////////////////////////////////
// Impression juste de l'Heure, pour suivi des traitements.					//
//////////////////////////////////////////////////////////////////////////////
char* SysGetTime()
{
        time_t temps;
        struct tm *tm1;
        /* Récupération de l'heure locale */
        time(&temps);
        tm1 = localtime(&temps);
		sprintf(sysdate, "%0.2dH %0.2dmn %0.2dsec", tm1->tm_hour, tm1->tm_min, tm1->tm_sec);
        return sysdate;
}

//////////////////////////////////////////////////////////////////////////////
// Construction de la classe CSourisApp.									//
//////////////////////////////////////////////////////////////////////////////
CSourisApp::CSourisApp(CString nom, CString date, CString ver, CString lang, CString comm, CString log, CString ano)
{
	ErrCode		=	NONE;		// Pas d'erreur
	ErrLevel	=	NONE;
	ErrType		=	NONE;

	// Nom de l'Application qui devra à l'AVENIR se placer dans la fenêtre
	// des propriétés de l'application.
	NomAppli	=	nom;
	// Date de dernière compilation de l'Executable:
	DatDComp	=	date;
	// Version du programme:
	Version		=	ver;
	// Langue des textes du programme:
	Language	=	lang;
	// Commentaires sur l'application:
	Comments	=	comm;
	// Ouverture du fichier de LOG
	Log	=	new TFichier(log);
	if (!Log->Open("w+")){
		fprintf(stderr, "Impossible d'ouvrir la log!");
	}


	// Test d'écriture d'une liste de TReel en disque:
/*	TList *lstr = new TList();
	lstr->Append(new TReel(1.1), new TReel(2.2), new TReel(3.3), new TReel(4.4), NULL);
	lstr->Write(Log);
	delete lstr;*/

	// Ouverture du fichier d' ANO
	Ano	=	new TFichier(ano);
	if (!Ano->Open("w")){
		Log->Write("Impossible d'ouvrir le fichier d'ano\n");
	}
	RDBMSLink	=	new TObjRDBMS(Log, Ano);
}
//////////////////////////////////////////////////////////////////////////////
// Destructeur.																//
//////////////////////////////////////////////////////////////////////////////
CSourisApp :: ~CSourisApp(){
	if (RDBMSLink)	delete RDBMSLink;

	Log->Write("-------------------------------------------------------------------------------\n");
	Log->Write("APPLICATION %s terminee:", NomAppli);
	Log->Write("\n\tFin a:%s\n", SysGetDateTime());
	Log->Write("-------------------------------------------------------------------------------\n");
	if (Log)		delete Log;
	if (Ano)		delete Ano;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void CSourisApp :: AppInfos()
{
	Log->Write("-------------------------------------------------------------------------------\n");
	Log->Write("APPLICATION:%s\n\tdernière compilation:%s\n", NomAppli, __DATE__);
	Log->Write("PROGRAMME: %s\n", m_pszExeName);
	Log->Write("Debut:%s\n", SysGetDateTime());
	Log->Write("-------------------------------------------------------------------------------\n");
}
//////////////////////////////////////////////////////////////////////////////
// CSourisApp initialization												//
//////////////////////////////////////////////////////////////////////////////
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

	LoadStdProfileSettings();		// Load std INI file options (include MRU)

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
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME)) return FALSE;
	m_pMainWnd = pMainFrame;

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	AppInfos();

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo)) return FALSE;


	// The main window has been initialized, so show and update it.
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

	return TRUE;
}
//////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About.										//
//////////////////////////////////////////////////////////////////////////////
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
//////////////////////////////////////////////////////////////////////////////
// Constructeur de la "CAboutDlg".											//
//////////////////////////////////////////////////////////////////////////////
CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}
//////////////////////////////////////////////////////////////////////////////
// Echange à la Initialisation/validation.									//
//////////////////////////////////////////////////////////////////////////////
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}
//////////////////////////////////////////////////////////////////////////////
BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
//////////////////////////////////////////////////////////////////////////////
// App command to run the dialog.											//
//////////////////////////////////////////////////////////////////////////////
void CSourisApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}
//////////////////////////////////////////////////////////////////////////////
// CSourisApp commands (rien pour le momment).								//
//////////////////////////////////////////////////////////////////////////////
