// sourisDoc.h : interface of the CSourisDoc class
//
/////////////////////////////////////////////////////////////////////////////
#ifndef IGRAPH
	#include "igraph.h"
	#define IGRAPH
#endif


#define NB_SAISIES 17	// nombre de commandes de saisie
#define NB_CMDVIEW 10	// nombre de commandes de visualisation

#ifndef COMMAND
	#include "command.h"
	#define COMMAND
#endif

#define SOURISDOC



/* TEST tablepage */
//#include <afxdb.h>
/*#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxcview.h>*/
#include <afxdb.h>          // MFC database classes
#include "catsets.h"

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
class CSourisDoc : public CDocument
{
protected: // create from serialization only
	CSourisDoc();
	DECLARE_DYNCREATE(CSourisDoc)

// Attributes
public:


protected:
/*		CSize	m_SizeDoc;
		CPoint	m_OrigDoc;
		short	m_flag;	  */

	
// Operations
public:

	/* $$$$ */
	CRectTracker m_tracker;
	BOOL m_bAllowInvert;

/* $$$	// Système de coordonnées du document (origine, repaire, taille...)
	TDocCoo	*DocSysCo;	** $$$ */
	// Liste d'objets graphiques
	TList		*GrObj;
	// Liste de commandes de visualisation
	TList	*CtrlC;
	TList	*CtrlV;

	// Arbre AVL "dictionnaire" permettant d'accéder aux objets "Applicatifs"
	// par:
	// - le nom qu'on leur donne à leur création
	// - l'Identificateur numérique (long) UNIQUE associé à l'objet lors de sa
	//   création
	// Dans le 1er ARBRE DicoNames, l'indexation est faite sur le nom de l'objet
	// (de préférence unique). Sous chaque clé on a alors les objets suivants:
	// - Adresse de l'objet correspondant au nom (TContenu *).
	// - Identificateur numérique (Id) corespondant au nom
	TGBTree		*DicoNames;
	// Dans le 2nd ARBRE DicoIdent, l'indexation est faite sur l'Id de l'objet
	// Sous chaque clé on a alors les objets suivants:
	// - Adresse de l'objet correspondant au nom (TContenu *).
	// - Nom corespondant à l'Id de l'objet
	TGBTree		*DicoIdent;
	// Ainsi, on a 2 points d'entrée (2 indexs) pour accéder aux objets

	// Guillaume
	int NewGraphics ( );
	int NewCommands ( );

	virtual void	DeleteContents( );
	void			InitDocument( );
	
	TObjApp		*GetObjApp(CString tosearch);
	TObjApp		*GetObjApp(TString tosearch);
	TObjApp		*GetObjApp(TLong tosearch);
	TObjApp		*GetObjApp(long tosearch);

	short		TEST_INTERS();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSourisDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSourisDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


/* TEST property page poour tables */
	// current database
	CDatabase   m_Database;

	// table stuff
	CTables*    m_pTableset;
	BOOL        m_bSystemTables;
	BOOL        m_bViews;
	BOOL        m_bSynonyms;

	// column stuff
	CColumns*   m_pColumnset;
	BOOL        m_bLength;
	BOOL        m_bPrecision;
	BOOL        m_bNullability;

	// level possibilities
	enum Level
	{
		levelNone,
		levelTable,
		levelColumn
	};

	Level       m_nLevel;
	void FetchColumnInfo(LPCSTR lpszName);
	BOOL FetchTableInfo();
	void SetLevel(Level nLevel);
	void LaunchTabPage();
/*** FIN TEST **/

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CSourisDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
