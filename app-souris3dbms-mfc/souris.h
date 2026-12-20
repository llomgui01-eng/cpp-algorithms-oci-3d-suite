// souris.h : main header file for the SOURIS application
//

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#ifndef RESSOURCE
	#include "resource.h"
	#define RESSOURCE
#endif

#define SOURIS

//////////////////////////////////////////////////////////////////////////////
// Inclusion du source de classe Appli de Base.								//
//////////////////////////////////////////////////////////////////////////////
#ifndef APPLIRDBMS
	#include "applirdbms.h"
#endif


/////////////////////////////////////////////////////////////////////////////
// CSourisApp:
// See souris.cpp for the implementation of this class
//
/////////////////////////////////////////////////////////////////////////////
class CSourisApp : public CWinApp
{
	public:
		TObjRDBMS	*RDBMSLink;		// Pointeur sur un objet TObjRDBMS
		CString		NomAppli;		// nom exécutable
		CString		DatDComp;		// Date heure dernière compile
		CString		Version;		// Version de l'appli
		CString		Language;		// Language
		CString		Comments;		// Commentaire
		TFichier	*Log;
		TFichier	*Ano;

		int			ErrCode;	// Code retour Applicatif (n° d'erreur ou warning)
		int			ErrLevel;	// Niveau de gravité d'erreur (WARNING, ERROR, FATAL)
		int			ErrType;	// Type de l'Erreur (APPLICATIVE, OCI, ORACLE...)

		~CSourisApp();
		CSourisApp();
		CSourisApp(CString nom, CString date, CString ver, CString lang, CString comm, CString log, CString ano);
		void AppInfos();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSourisApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CSourisApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
