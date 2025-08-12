// SaisieTrsCode.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "SaisieTrsCode.h"
#include "ProbConfig.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSaisieTrsCode dialog


CSaisieTrsCode::CSaisieTrsCode(CWnd* pParent /*=NULL*/)
	: CDialog(CSaisieTrsCode::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSaisieTrsCode)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSaisieTrsCode::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSaisieTrsCode)
	DDX_Control(pDX, IDC_COMBO_CODE_CLIENT, m_Code);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSaisieTrsCode, CDialog)
	//{{AFX_MSG_MAP(CSaisieTrsCode)
	ON_CBN_DROPDOWN(IDC_COMBO_CODE_CLIENT, OnDropdownComboCodeClient)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSaisieTrsCode message handlers

void CSaisieTrsCode::OnDropdownComboCodeClient() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
  
	m_Code.ResetContent();

	CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
	ListAllProduct.m_strSort="";
	CString SQLCmd;
	SQLCmd.Format("SELECT DISTINCT \"PRODCOD\"  from \"ATPG\".\"PRBCONFIG\" \
							WHERE \"PRODID\" = '%s%s' \
								AND \"PRBTYPE\" = '%s' \
								AND \"CODSITE\" = '%s' \
							ORDER BY PRODCOD ASC",	ptrApp->ProbeInfo.Produit,
													ptrApp->ProbeInfo.Revision,
													ptrApp->ProbeInfo.ProbeOracle,
													ptrApp->ProbeInfo.CodeSite);
	ListAllProduct.Open(2,SQLCmd) ;
	

	//search all transport codes for this probe
	while(!ListAllProduct.IsEOF() )
	{
		m_Code.AddString(ListAllProduct.m_PRODID);
		ListAllProduct.MoveNext();
	}
	ListAllProduct.Close();





/*


    HANDLE fichier;
	WIN32_FIND_DATA data; 


    CComboBox* CodeClient;
    CodeClient=	(CComboBox*)GetDlgItem(IDC_COMBO_CODE_CLIENT);
	CodeClient->ResetContent();
	
	//controle si un produit a ete choisi
	CString Produit=ptrApp->ProbeInfo.Produit;
    CString Revision=ptrApp->ProbeInfo.Revision;
	
    if (Revision.IsEmpty())
	{
		AfxMessageBox("Choisir la revision du produit ...",MB_OK,0);
		return;
	}

	//construit le chemin de recherche
	CString directory=SETUP_ACCES;
	directory+=Produit;
	directory+="\\";
	directory+=Revision;


	if(!SetCurrentDirectory(directory))
	{
		AfxMessageBox("Erreur Acces SERVER",MB_OK);
		return;
	}

	// Recherche du premier element contenu dans le repertoire
	fichier = FindFirstFile("*",&data);	

	// Tant qu'il y a des elements dans le repertoire...
	do
	{
	   // Si c'est un fichier de setup Probe 2
	  if(strstr(data.cFileName,"P2_" ) !=NULL)
	  {
		  CString NewCode;
		  NewCode=data.cFileName;
          NewCode.Find("P2_");
          NewCode.Find(".");

		  // Remplissage de la combo_box : si la chaine != ".."
		  CodeClient->AddString(NewCode.Mid(NewCode.Find("P2_")+3,NewCode.Find(".")-NewCode.Find("P2_")-3)) ;		  
	  }

	}while( FindNextFile(fichier,&data));
	FindClose( fichier  );	
    
*/
}



void CSaisieTrsCode::OnCancel() 
{
	// TODO: Add extra cleanup here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
    
    ptrApp->ProbeInfo.Code="";

	
	CDialog::OnCancel();
}

void CSaisieTrsCode::OnOK() 
{
	// TODO: Add extra validation here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
    
    
    CString Code;
    CString Message;

    CComboBox* CodeClient;
    CodeClient=	(CComboBox*)GetDlgItem(IDC_COMBO_CODE_CLIENT);

    CodeClient->GetWindowText(Code);

    if(Code.GetLength()<2 || CodeClient->GetCurSel()==CB_ERR)
    {
        AfxMessageBox("Selectionner un code dans le liste !!!",MB_OK);
        return;
    }

    Message.Format("Code Client : %s",Code);
    if(AfxMessageBox(Message,MB_OKCANCEL)==IDOK)
    {
		CodeClient->GetWindowText(ptrApp->ProbeInfo.Code);

		CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
		ListAllProduct.m_strSort="";
		CString SQLCmd;

		SQLCmd.Format("SELECT \"NOSETUP\"  from \"ATPG\".\"PRBCONFIG\" \
						WHERE	\"PRODID\" LIKE '%s%s' \
							AND \"PRBTYPE\" = '%s' \
							AND \"PRODCOD\" = '%s' \
							AND \"CODSITE\" = '%s' ",ptrApp->ProbeInfo.Produit
													,ptrApp->ProbeInfo.Revision
													,ptrApp->ProbeInfo.ProbeOracle
													,ptrApp->ProbeInfo.Code
													,ptrApp->ProbeInfo.CodeSite);
		ListAllProduct.Open(2,SQLCmd) ;
		ptrApp->ProbeInfo.NoSetup=ListAllProduct.m_PRODID;
		ListAllProduct.Close();


	    CDialog::OnOK();
    }



}
