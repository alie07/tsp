// ProductInfo.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "ProductInfo.h"
#include "SaisieTrsCode.h"
#include "ProbConfig.h"
#include "PRBCARDCODWRKSTREAM.h"
#include "TestProgram.h"
#include "ConfigStation.h"
#include "PasswordLimites.h"
#include "Tester.h"
#include "TesterTyp.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProductInfo dialog




CProductInfo::CProductInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CProductInfo::IDD, pParent)
{
	EnableAutomation();

	//{{AFX_DATA_INIT(CProductInfo)
	//}}AFX_DATA_INIT
}


void CProductInfo::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CDialog::OnFinalRelease();
}

void CProductInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProductInfo)
	DDX_Control(pDX, IDC_BUTTON_ADD_WAFER, m_ButtonAddWaf);
	DDX_Control(pDX, IDC_CHECK_ENGI, m_ModeEngi);
	DDX_Control(pDX, IDC_8DUT, m_8DUT);
	DDX_Control(pDX, IDC_4DUT, m_4DUT);
	DDX_Control(pDX, IDC_32DUT, m_32DUT);
	DDX_Control(pDX, IDC_2DUT, m_2DUT);
	DDX_Control(pDX, IDC_1DUT, m_1DUT);
	DDX_Control(pDX, IDC_16DUT, m_16DUT);
	DDX_Control(pDX, IDC_COMBO_PRGM_SPECIAL, m_Nom_Special_Prgm);
	DDX_Control(pDX, IDC_CHECK_PRGM_SPECIAL, m_Special_Prgm);
	DDX_Control(pDX, IDC_EDIT_CODE_CLIENT, m_Client);
	DDX_Control(pDX, IDC_CHECK_PROBE3, m_Check_P3);
	DDX_Control(pDX, IDC_CHECK_PROBE2, m_Check_P2);
	DDX_Control(pDX, IDC_CHECK_PROBE1, m_Check_P1);
	DDX_Control(pDX, IDC_OPERATOR, m_Operator);
	DDX_Control(pDX, IDC_COMBO_REVISION, m_Revision);
	DDX_Control(pDX, IDC_COMBO_PRODUIT, m_Produit);
	DDX_Control(pDX, IDC_EDIT_LOT_NUMBER, m_Lot_Number);
	DDX_Control(pDX, IDC_NB_WAFERS, m_nb_Wafers);
	DDX_Control(pDX, IDC_SPIN_NB_WAFERS, m_spin_nb_wafers);
	DDX_Control(pDX, IDC_LIST_WAFERS_A_PROBER, m_Selected_Wafer);
	DDX_Control(pDX, IDC_LIST_CHOIX_WAFERS, m_Choix_Wafer);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProductInfo, CDialog)
	//{{AFX_MSG_MAP(CProductInfo)
	ON_CBN_DROPDOWN(IDC_COMBO_PRGM_SPECIAL, OnDropdownComboPrgmSpecial)
	ON_CBN_DROPDOWN(IDC_COMBO_PRODUIT, OnDropdownComboProduit)
	ON_CBN_DROPDOWN(IDC_COMBO_REVISION, OnDropdownComboRevision)
	ON_BN_CLICKED(IDC_CHECK_PROBE1, OnCheckProbe1)
	ON_BN_CLICKED(IDC_CHECK_PROBE2, OnCheckProbe2)
	ON_BN_CLICKED(IDC_CHECK_PROBE3, OnCheckProbe3)
	ON_BN_CLICKED(IDC_CHECK_PRGM_SPECIAL, OnCheckPrgmSpecial)
	ON_BN_CLICKED(IDC_BUTTON_TOUS, OnButtonTous)
	ON_BN_CLICKED(IDC_BUTTON_ADD_WAFER, OnButtonAddWafer)
	ON_BN_CLICKED(IDC_BUTTON_AUCUN, OnButtonAucun)
	ON_BN_CLICKED(IDC_BUTTON_REMOVE_WAFER, OnButtonRemoveWafer)
	ON_CBN_EDITCHANGE(IDC_COMBO_PRODUIT, OnEditchangeComboProduit)
	ON_CBN_EDITCHANGE(IDC_COMBO_REVISION, OnEditchangeComboRevision)
	ON_BN_CLICKED(IDC_16DUT, On16dut)
	ON_BN_CLICKED(IDC_1DUT, On1dut)
	ON_BN_CLICKED(IDC_2DUT, On2dut)
	ON_BN_CLICKED(IDC_32DUT, On32dut)
	ON_BN_CLICKED(IDC_4DUT, On4dut)
	ON_BN_CLICKED(IDC_8DUT, On8dut)
	ON_BN_CLICKED(IDC_CHECK_ENGI, OnCheckEngi)
	ON_BN_CLICKED(IDC_MODIF_INFO, OnModifInfo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CProductInfo, CDialog)
	//{{AFX_DISPATCH_MAP(CProductInfo)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_IProductInfo to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {C1DAC55F-FE34-11D3-ADA6-0050DA414D46}
static const IID IID_IProductInfo =
{ 0xc1dac55f, 0xfe34, 0x11d3, { 0xad, 0xa6, 0x0, 0x50, 0xda, 0x41, 0x4d, 0x46 } };

BEGIN_INTERFACE_MAP(CProductInfo, CDialog)
	INTERFACE_PART(CProductInfo, IID_IProductInfo, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProductInfo message handlers



void CProductInfo::OnDropdownComboPrgmSpecial() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

     
    CString Prod=ptrApp->ProbeInfo.Produit;
    CString Rev =ptrApp->ProbeInfo.Revision;
    CString Probe;

    
    
    if(m_Check_P1.GetCheck())
        Probe="Probe1";
    else if(m_Check_P2.GetCheck())
        Probe="Probe2";
    else if(m_Check_P3.GetCheck())
        Probe="Probe3";

    
    if(   Prod==""||Rev=="" ||Probe=="")
        return;

    HANDLE fichier;
	WIN32_FIND_DATA data; 

	CComboBox* ComboPrgmEngi;
	ComboPrgmEngi=(CComboBox*) GetDlgItem(IDC_COMBO_PRGM_SPECIAL);
	


    ComboPrgmEngi->ResetContent();
    CString directory;
	directory=SERVER_NAME;
	directory+=PRGM_ACCES;
    directory+=ptrApp->ProbeInfo.Produit;
    directory+="\\";
   	directory+=Probe;

    //read all product release in the setup directory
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
	   // Si c'est un repertoire ...
	 // if(data.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY ) 
	 //{
		  // Remplissage de la combo_box : si la chaine != ".."
		  if(strstr(data.cFileName, ".zip"))
		  {
			  CString temp1,temp2;
			  temp1=data.cFileName;
			  temp2=temp1.Left(temp1.GetLength()-4);
		  	   ComboPrgmEngi->AddString(temp2) ;
		  }
	  //}

	}while( FindNextFile(fichier,&data));
	FindClose( fichier  );	
	
}

void CProductInfo::OnDropdownComboProduit() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_Produit.ResetContent();
	m_Revision.ResetContent();
	m_Lot_Number.SetWindowText("");
	
	//reset code client in the window and in the probe info struct 
    m_Client.SetWindowText("--");
	ptrApp->ProbeInfo.Code="--";
    
    //reset probe choice
    m_Check_P1.SetCheck(0);
	m_Check_P2.SetCheck(0);
	m_Check_P3.SetCheck(0);
  
	//reset prgm choice
	m_Nom_Special_Prgm.ResetContent();
	m_Nom_Special_Prgm.ShowWindow(SW_HIDE);
	m_Special_Prgm.SetCheck(0);

    
	CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
	
	ListAllProduct.m_strSort="PRODID ASC";
	CString SQLCmd;
	SQLCmd.Format("SELECT DISTINCT \"PRODID\"  from \"ATPG\".\"PRBCONFIG\" WHERE CODSITE = '%s' ",ptrApp->ProbeInfo.CodeSite);
	ListAllProduct.Open(2, SQLCmd);
	
	CString prevProdid="";
	while(!ListAllProduct.IsEOF() )
	{
		CString Prodid;
		Prodid=ListAllProduct.m_PRODID.Left(ListAllProduct.m_PRODID.GetLength()-1);
		if(Prodid!=prevProdid)
			m_Produit.AddString(Prodid) ;
		prevProdid=Prodid;
		ListAllProduct.MoveNext();
	}
	ListAllProduct.Close( );

  /*  
    HANDLE fichier;
	WIN32_FIND_DATA data; 

	CComboBox* ProductDir;
	CComboBox* RevDir;

    //reset product list
	ProductDir=	(CComboBox*)GetDlgItem(IDC_COMBO_PRODUIT);
	ProductDir->ResetContent();
	
    //reset revision list
	RevDir=	(CComboBox*)GetDlgItem(IDC_COMBO_REVISION);
	RevDir->ResetContent();

	CButton* p1;
	CButton* p2;
	CButton* p3;
	p1=(CButton*)GetDlgItem(IDC_CHECK_PROBE1);
	p2=(CButton*)GetDlgItem(IDC_CHECK_PROBE2);
	p3=(CButton*)GetDlgItem(IDC_CHECK_PROBE3);

    //reset code client in the window and in the probe info struct 
    CEdit* code;
    code=(CEdit*)GetDlgItem(IDC_EDIT_CODE_CLIENT);
    code->SetWindowText("...");
    ptrApp->ProbeInfo.Code="";
    
    //reset probe choice
    p1->SetCheck(0);
	p2->SetCheck(0);
	p3->SetCheck(0);

    //reset prgm choice
	CButton* PrgmEngi;
	CComboBox* ComboPrgmEngi;
	PrgmEngi=(CButton*)GetDlgItem(IDC_CHECK_PRGM_SPECIAL);
	ComboPrgmEngi=(CComboBox*) GetDlgItem(IDC_COMBO_PRGM_SPECIAL);
	PrgmEngi->SetCheck(0);
	ComboPrgmEngi->ShowWindow(SW_HIDE);
	ComboPrgmEngi->ResetContent();
	ComboPrgmEngi->SetWindowText("");
    

    //read all product release in the setup directory
	if(!SetCurrentDirectory(SETUP_ACCES))
	{
		AfxMessageBox("Erreur Acces SERVER",MB_OK);
		return;
	}

	// Recherche du premier element contenu dans le repertoire
	fichier = FindFirstFile("*",&data);	

	// Tant qu'il y a des elements dans le repertoire...
	do
	{
	   // Si c'est un repertoire ...
	  if(data.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY ) 
	  {
		  // Remplissage de la combo_box : si la chaine != ".."
		  if(lstrcmp(data.cFileName, "..") &&lstrcmp(data.cFileName, "."))
		  	   ProductDir->AddString(data.cFileName) ;
		  
	  }

	}while( FindNextFile(fichier,&data));
	FindClose( fichier  );	*/
}

void CProductInfo::OnDropdownComboRevision() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_Revision.ResetContent();
	m_Lot_Number.SetWindowText("");
	
	//reset code client in the window and in the probe info struct 
    m_Client.SetWindowText("--");
	ptrApp->ProbeInfo.Code="--";
    
    //reset probe choice
    m_Check_P1.SetCheck(0);
	m_Check_P2.SetCheck(0);
	m_Check_P3.SetCheck(0);
  
	//reset prgm choice
	m_Nom_Special_Prgm.ResetContent();
	m_Nom_Special_Prgm.ShowWindow(SW_HIDE);
	m_Special_Prgm.SetCheck(0);


	//controle si un produit a ete choisi
	CString Produit;
	m_Produit.GetWindowText(Produit) ;
	if (Produit.IsEmpty())
	{
		AfxMessageBox("Choisir un produit ...",MB_OK);
		return;
	}

	CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
	ListAllProduct.m_strSort="";
	CString SQLCmd;
	SQLCmd.Format("SELECT DISTINCT \"PRODID\"  from \"ATPG\".\"PRBCONFIG\" \
							WHERE \"PRODID\" LIKE '%s%s' \
							AND CODSITE ='%s' \
							ORDER BY PRODID ASC",Produit,"%",ptrApp->ProbeInfo.CodeSite);
	ListAllProduct.Open(2,SQLCmd) ;
	
	CString prevRevision="";
	while(!ListAllProduct.IsEOF() )
	{
		CString Revision;

		Revision=ListAllProduct.m_PRODID.Right(1);
		if(Revision!=prevRevision)
			m_Revision.AddString(Revision) ;
		prevRevision=Revision;
		ListAllProduct.MoveNext();
	}
	ListAllProduct.Close( );
  /*  
    HANDLE fichier;
	WIN32_FIND_DATA data; 

	CComboBox* ProductDir;
	CComboBox* RevDir;
	ProductDir=	(CComboBox*)GetDlgItem(IDC_COMBO_PRODUIT);
	RevDir=	(CComboBox*)GetDlgItem(IDC_COMBO_REVISION);
	RevDir->ResetContent();
	
    //reset code client in the window and in the probe info struct 
    CEdit* code;
    code=(CEdit*)GetDlgItem(IDC_EDIT_CODE_CLIENT);
    code->SetWindowText("...");
    ptrApp->ProbeInfo.Code="";
    
    //reset probe choice
   	CButton* p1;
	CButton* p2;
	CButton* p3;
	p1=(CButton*)GetDlgItem(IDC_CHECK_PROBE1);
	p2=(CButton*)GetDlgItem(IDC_CHECK_PROBE2);
	p3=(CButton*)GetDlgItem(IDC_CHECK_PROBE3);

    p1->SetCheck(0);
	p2->SetCheck(0);
	p3->SetCheck(0);

    //reset prgm choice
	CButton* PrgmEngi;
	CComboBox* ComboPrgmEngi;
	PrgmEngi=(CButton*)GetDlgItem(IDC_CHECK_PRGM_SPECIAL);
	ComboPrgmEngi=(CComboBox*) GetDlgItem(IDC_COMBO_PRGM_SPECIAL);
	PrgmEngi->SetCheck(0);
	ComboPrgmEngi->ShowWindow(SW_HIDE);
	ComboPrgmEngi->ResetContent();
	ComboPrgmEngi->SetWindowText("");


	//controle si un produit a ete choisi
	CString produit;
	ProductDir->GetWindowText(produit) ;
	if (produit.IsEmpty())
	{
		AfxMessageBox("Choisir un produit ...",MB_OK,0);
		return;
	}

	//construit le chemin de recherche
	CString directory=SETUP_ACCES;
	directory+=produit;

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
	   // Si c'est un repertoire ...
	  if(data.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY ) 
	  {
		  // Remplissage de la combo_box : si la chaine != ".."
		  if(lstrcmp(data.cFileName, "..") &&lstrcmp(data.cFileName, "."))
			RevDir->AddString(data.cFileName) ;
		  
	  }

	}while( FindNextFile(fichier,&data));
	FindClose( fichier  );	*/
}

void CProductInfo::OnCheckProbe1() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    //reset probe choice
    m_Check_P1.SetCheck(1);
	m_Check_P2.SetCheck(0);
	m_Check_P3.SetCheck(0);

	
    //reset code client in the window and in the probe info struct 
    m_Client.SetWindowText("--");
	ptrApp->ProbeInfo.Code="--";
 
    m_Produit.GetWindowText(ptrApp->ProbeInfo.Produit);
    m_Revision.GetWindowText(ptrApp->ProbeInfo.Revision);

    //check if product and rev are up to date
    if(!ptrApp->ProbeInfo.Produit.GetLength()||!ptrApp->ProbeInfo.Revision.GetLength())
    {
		AfxMessageBox("Choisir Le produit et la revision !!!",MB_OK);
		return;
	}


	ptrApp->ProbeInfo.ProbeOracle="Prb_1";

	//reset prgm choice
	m_Nom_Special_Prgm.ResetContent();
	m_Nom_Special_Prgm.ShowWindow(SW_HIDE);
	m_Special_Prgm.SetCheck(0);
    
	CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
	ListAllProduct.m_strSort="";
	CString SQLCmd;
	SQLCmd.Format("SELECT DISTINCT \"PRODCOD\"  from \"ATPG\".\"PRBCONFIG\" \
							WHERE	\"PRODID\"  = '%s%s' \
								AND \"PRBTYPE\" = '%s' \
								AND \"CODSITE\" = '%s' \
							ORDER BY PRODCOD ASC",ptrApp->ProbeInfo.Produit,ptrApp->ProbeInfo.Revision,ptrApp->ProbeInfo.ProbeOracle);
	ListAllProduct.Open(2,SQLCmd) ;
	

	
	//search if this product has transport code for this probe
	ptrApp->ProbeInfo.SmartCardFlag=FALSE;
	while(!ListAllProduct.IsEOF() )
	{
		if(ListAllProduct.m_PRODID!="--")
			ptrApp->ProbeInfo.SmartCardFlag=TRUE;
		
		ListAllProduct.MoveNext();
	}
	ListAllProduct.Close();

	if(ptrApp->ProbeInfo.SmartCardFlag==TRUE)
    {
        CSaisieTrsCode dlg;
        if(dlg.DoModal()==IDOK)
        {
            ptrApp->ProbeInfo.SmartCardFlag=TRUE;
            m_Client.SetWindowText(ptrApp->ProbeInfo.Code);
        }
        else
        {
            ptrApp->ProbeInfo.SmartCardFlag=FALSE;
            m_Check_P1.SetCheck(0);
            m_Client.SetWindowText("--");
        }
    }
}

void CProductInfo::OnCheckProbe2() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
    //reset probe choice
    m_Check_P1.SetCheck(0);
	m_Check_P2.SetCheck(1);
	m_Check_P3.SetCheck(0);

	
    //reset code client in the window and in the probe info struct 
    m_Client.SetWindowText("--");
	ptrApp->ProbeInfo.Code="--";
 
    m_Produit.GetWindowText(ptrApp->ProbeInfo.Produit);
    m_Revision.GetWindowText(ptrApp->ProbeInfo.Revision);

    //check if product and rev are up to date
    if(!ptrApp->ProbeInfo.Produit.GetLength()||!ptrApp->ProbeInfo.Revision.GetLength())
    {
		AfxMessageBox("Choisir Le produit et la revision !!!",MB_OK);
		return;
	}

	ptrApp->ProbeInfo.ProbeOracle="Prb_2";

	//reset prgm choice
	m_Nom_Special_Prgm.ResetContent();
	m_Nom_Special_Prgm.ShowWindow(SW_HIDE);
	m_Special_Prgm.SetCheck(0);
    
	CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
	ListAllProduct.m_strSort="";
	CString SQLCmd;
	SQLCmd.Format("SELECT DISTINCT \"PRODCOD\"  from \"ATPG\".\"PRBCONFIG\" \
							WHERE	\"PRODID\"  = '%s%s' \
								AND \"PRBTYPE\" = '%s' \
								AND \"CODSITE\" = '%s' \
							ORDER BY PRODCOD ASC",
										ptrApp->ProbeInfo.Produit,
										ptrApp->ProbeInfo.Revision,
										ptrApp->ProbeInfo.ProbeOracle,
										ptrApp->ProbeInfo.CodeSite);
	ListAllProduct.Open(2,SQLCmd) ;
	

	//seach if this product has transport code for this probe
	ptrApp->ProbeInfo.SmartCardFlag=FALSE;
	while(!ListAllProduct.IsEOF() )
	{
		if(ListAllProduct.m_PRODID!="--")
			ptrApp->ProbeInfo.SmartCardFlag=TRUE;
		
		ListAllProduct.MoveNext();
	}
	ListAllProduct.Close();

	if(ptrApp->ProbeInfo.SmartCardFlag==TRUE)
    {
        CSaisieTrsCode dlg;
        if(dlg.DoModal()==IDOK)
        {
            ptrApp->ProbeInfo.SmartCardFlag=TRUE;
            m_Client.SetWindowText(ptrApp->ProbeInfo.Code);
        }
        else
        {
            ptrApp->ProbeInfo.SmartCardFlag=FALSE;
            m_Check_P2.SetCheck(0);
            m_Client.SetWindowText("--");
        }
    }

}

void CProductInfo::OnCheckProbe3() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

   //reset probe choice
    m_Check_P1.SetCheck(0);
	m_Check_P2.SetCheck(0);
	m_Check_P3.SetCheck(1);

	
    //reset code client in the window and in the probe info struct 
    m_Client.SetWindowText("--");
	ptrApp->ProbeInfo.Code="--";
 
    m_Produit.GetWindowText(ptrApp->ProbeInfo.Produit);
    m_Revision.GetWindowText(ptrApp->ProbeInfo.Revision);

    //check if product and rev are up to date
    if(!ptrApp->ProbeInfo.Produit.GetLength()||!ptrApp->ProbeInfo.Revision.GetLength())
    {
		AfxMessageBox("Choisir Le produit et la revision !!!",MB_OK);
		return;
	}

	ptrApp->ProbeInfo.ProbeOracle="Prb_3";

	//reset prgm choice
	m_Nom_Special_Prgm.ResetContent();
	m_Nom_Special_Prgm.ShowWindow(SW_HIDE);
	m_Special_Prgm.SetCheck(0);
    
	CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
	ListAllProduct.m_strSort="";
	CString SQLCmd;
	SQLCmd.Format("SELECT DISTINCT \"PRODCOD\"  from \"ATPG\".\"PRBCONFIG\" \
							WHERE	\"PRODID\"  = '%s%s' \
								AND \"PRBTYPE\" = '%s' \
								AND \"CODSITE\" = '%s' \
							ORDER BY PRODCOD ASC",
									ptrApp->ProbeInfo.Produit,
									ptrApp->ProbeInfo.Revision,
									ptrApp->ProbeInfo.ProbeOracle,
									ptrApp->ProbeInfo.CodeSite);
	ListAllProduct.Open(2,SQLCmd) ;
	

	//seach if this product has transport code for this probe
	ptrApp->ProbeInfo.SmartCardFlag=FALSE;
	while(!ListAllProduct.IsEOF() )
	{
		if(ListAllProduct.m_PRODID!="--")
			ptrApp->ProbeInfo.SmartCardFlag=TRUE;
		
		ListAllProduct.MoveNext();
	}
	ListAllProduct.Close();
	if(ptrApp->ProbeInfo.SmartCardFlag==TRUE)
    {
        CSaisieTrsCode dlg;
        if(dlg.DoModal()==IDOK)
        {
            ptrApp->ProbeInfo.SmartCardFlag=TRUE;
            m_Client.SetWindowText(ptrApp->ProbeInfo.Code);
        }
        else
        {
            ptrApp->ProbeInfo.SmartCardFlag=FALSE;
            m_Check_P3.SetCheck(0);
            m_Client.SetWindowText("--");
        }
    }

}

void CProductInfo::OnCheckPrgmSpecial() 
{
	// TODO: Add your control notification handler code here
	
	if(m_Special_Prgm.GetCheck( ) ==1)
		m_Nom_Special_Prgm.ShowWindow( SW_SHOW);
	else
		m_Nom_Special_Prgm.ShowWindow( SW_HIDE);

}

BOOL CProductInfo::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    //init struct PROBEINFO
	for(int i=1;i<=25;i++)
	{
		m_Selected_Wafer.AddString( "" );
		m_Choix_Wafer.AddString( "" );
	}
	if(ptrApp->ProbeInfo.NoWSPRB=="0")
	{
		ptrApp->ProbeInfo.Produit="";
		ptrApp->ProbeInfo.Revision="";
		ptrApp->ProbeInfo.Lot="";
		ptrApp->ProbeInfo.Code="";
		ptrApp->ProbeInfo.Fab="";
		ptrApp->ProbeInfo.FabName="";
		ptrApp->ProbeInfo.SmartCardFlag=FALSE;
		ptrApp->ProbeInfo.ProbeOracle="";
		
		for(int i=0;i<25;i++)
			ptrApp->ProbeInfo.Waferlist[i]=0;
	
		//fix the spin limite from 1 to 25 for the number of wafers
		m_spin_nb_wafers.SetRange(1,25);
		m_spin_nb_wafers.SetPos(25);

		//initialize wafers list from 1 to 25
		CString Num;

		m_Choix_Wafer.ResetContent();
		for(i=1;i<=25;i++)
		{
			Num.Format("%02d",i);
			m_Choix_Wafer.AddString( Num );
		}


   		
	}
	else
	{
		int nbwaf=0;
		for(int i=0;i<25;i++)
		{
			CString TempWaf;
			TempWaf.Format("%02d",ptrApp->ProbeInfo.Waferlist[i] );
			m_Selected_Wafer.InsertString( ptrApp->ProbeInfo.Waferlist[i]-1, TempWaf);
			m_Choix_Wafer.InsertString( ptrApp->ProbeInfo.Waferlist[i]-1, TempWaf);
			if(ptrApp->ProbeInfo.Waferlist[i]!=0)
				nbwaf++;
		}

		
		
		m_spin_nb_wafers.SetRange(1,nbwaf);
		m_spin_nb_wafers.SetPos(nbwaf);

		//init and lock the fiels
		m_Lot_Number.SetWindowText(ptrApp->ProbeInfo.Lot);
		m_Lot_Number.SetReadOnly(TRUE);
		m_Produit.AddString(ptrApp->ProbeInfo.Produit);
		m_Produit.SetCurSel(0);
		m_Produit.EnableWindow(FALSE);
		m_Revision.AddString(ptrApp->ProbeInfo.Revision);
		m_Revision.SetCurSel(0);
		m_Revision.EnableWindow(FALSE);
		m_Client.SetWindowText(ptrApp->ProbeInfo.Code);
		m_Client.SetReadOnly(TRUE);

		
		
/* removed to be compliant with the new oracle's tables
		switch(ptrApp->ProbeInfo.Probe)
		{
			case 1 :	m_Check_P1.SetCheck(1);
						m_Check_P2.SetCheck(0);
						m_Check_P3.SetCheck(0);break;
			case 2 :	m_Check_P1.SetCheck(0);
						m_Check_P2.SetCheck(1);
						m_Check_P3.SetCheck(0);break;
			case 3 :	m_Check_P1.SetCheck(0);
						m_Check_P2.SetCheck(0);
						m_Check_P3.SetCheck(1);break;
		}
*/		m_Check_P1.EnableWindow(FALSE);
		m_Check_P2.EnableWindow(FALSE);
		m_Check_P3.EnableWindow(FALSE);
		m_Special_Prgm.SetCheck(0);
		m_Special_Prgm.EnableWindow(FALSE);
	
		
		

	
	}


    ptrApp->ProbeInfo.Program="";
    ptrApp->ProbeInfo.CAP="";
    ptrApp->ProbeInfo.LDBDName="";
	ptrApp->ProbeInfo.LDBDNo=0;
	ptrApp->ProbeInfo.SlaveLDBDNo=0;
    ptrApp->ProbeInfo.Operator="";
    
    
    
	ptrApp->ProbeInfo.NoSetup="";
	ptrApp->ProbeInfo.NoPrb=0;
	ptrApp->ProbeInfo.NbrTester=0;
	ptrApp->HardWareID.SlaveTesterID="";
	
    ptrApp->ProbeInfo.RetentionMax=0;
    ptrApp->ProbeInfo.MaxOpenPerSite=0;
    ptrApp->ProbeInfo.MaxOpenGlobal=0;
    ptrApp->ProbeInfo.MaxFailPerSite=0;
    ptrApp->ProbeInfo.MaxFailGlobal=0;
    ptrApp->ProbeInfo.MaxDiffPerSite=0;
    ptrApp->ProbeInfo.YieldMini=0;
    ptrApp->ProbeInfo.FollowBin[0][0]=0;
    ptrApp->ProbeInfo.FollowBin[1][0]=0;
    ptrApp->ProbeInfo.FollowBin[2][0]=0;

    


	ptrApp->CapConf.ChkSum=0;
	ptrApp->CapConf.Name="";
	ptrApp->CapConf.Num=0;;
	ptrApp->CapConf.NbDUT=0;;
	ptrApp->CapConf.CurrTchCnt=0;
	ptrApp->CapConf.MaxTchCnt=0;
	ptrApp->CapConf.Overtravel=0;
	ptrApp->CapConf.CleanCAPValue=0;
	ptrApp->CapConf.CodeWS="";
	ptrApp->CapConf.Orientation="";
	ptrApp->CapConf.Config="";
	ptrApp->CapConf.CreateFlag=FALSE;





	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CProductInfo::OnButtonTous() 
{
	// TODO: Add your control notification handler code here
	m_Choix_Wafer.SelItemRange( TRUE, 0, 24 );

}

void CProductInfo::OnButtonAddWafer() 
{
	// TODO: Add your control notification handler code here
	int rgIndex[25];
	int nb_waf;
	int i;
	int j=0;
	CString data;

	nb_waf=m_Choix_Wafer.GetSelCount( );
	m_Choix_Wafer.GetSelItems( 25, rgIndex ); 
	
	//si la liste est vide
	if(m_Selected_Wafer.GetCount( )==0)
	  for(i=0;i<25 ;i++)
	  {
		if(rgIndex[j]==i&&j<nb_waf)
		{
		   m_Choix_Wafer.GetText( rgIndex[j], data );
		   m_Selected_Wafer.AddString( data );
		   j++;
		}
		else
        {
		   m_Selected_Wafer.AddString( "" );
		}
	  }
	// si des saisies ont deja ete faites
	else 
	  for(i=0;i<25 && j<nb_waf;i++)
	  {
		if(rgIndex[j]==i)
		{
		   m_Choix_Wafer.GetText( rgIndex[j], data ); 
		   m_Selected_Wafer.DeleteString( i );
		   m_Selected_Wafer.InsertString( i, data );
		   j++;
		}
	  }
}

void CProductInfo::OnButtonAucun() 
{
	// TODO: Add your control notification handler code here
	m_Choix_Wafer.SelItemRange( FALSE, 0, 24 );
}


void CProductInfo::OnButtonRemoveWafer() 
{
	// TODO: Add your control notification handler code here
	int rgIndex[25];
	int nb_waf;
	int i;
	int j=0;
	CString data;

	nb_waf=m_Selected_Wafer.GetSelCount( );
	m_Selected_Wafer.GetSelItems( 25, rgIndex ); 
	
	// retire les wafers selectionnes de la liste
	if(m_Selected_Wafer.GetCount( )!=0)
	  for(i=0;i<25 ;i++)
	  {
		if(rgIndex[j]==i&&j<nb_waf)
		{
		   m_Selected_Wafer.DeleteString( i );
		   m_Selected_Wafer.InsertString( i, "" );
		   j++;
		}
		
	  }

}

void CProductInfo::OnOK() 
{
	// TODO: Add extra validation here
	
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    //--------------
    //check all data
    CString Message;
    BOOL PROBLEM=FALSE;

    //check produit
    CString produit;
    m_Produit.GetWindowText(produit);
    if(produit.GetLength()==0 )
    {
        PROBLEM=TRUE;
        Message="\nSaisir le nom du produit.\n\n";
    }

    
    //check produit
    CString revision;
    m_Revision.GetWindowText(revision);
    if(revision.GetLength()==0 )
    {
        PROBLEM=TRUE;
        Message+="Saisir la revision.\n\n";
    }
    
    //check probe
    if(     !m_Check_P1.GetCheck()  
        &&  !m_Check_P2.GetCheck()
        &&  !m_Check_P3.GetCheck())

    {
        PROBLEM=TRUE;
        Message+="Saisir le numero du PROBE.\n\n";
    }


    //compare the number of wafer with the selected wafer in the list
    int nb_waf=0;
    CString Num;
    for(int i=0;i<25 ;i++)
    {
        m_Selected_Wafer.GetText( i, Num);
        if(Num!="")
            nb_waf++;
    }
  
    m_nb_Wafers.GetWindowText(Num);
    if (nb_waf!=atoi(Num))
    {
        PROBLEM=TRUE;
        CString Message1;
        Message1.Format("Nb wafers programmes = %d\nNb wafers dans la liste = %d\n\n",atoi(Num),nb_waf);
        Message+=Message1;
    }
    
	ptrApp->ProbeInfo.NbWaferInLot=nb_waf;

   
    //check lot number "nannnn"
    CString Lot;
    m_Lot_Number.GetWindowText(Lot);
    if(Lot.GetLength()!=6 )
    {
        PROBLEM=TRUE;
        Message+="Le numero de lot doit comporter 6 caracteres. Ex : 0T1234\n\n";
    }

    else
    {
        if(    !isdigit(Lot.GetAt(0))
            ||  !isalpha(Lot.GetAt(1))
            ||  !isdigit(Lot.GetAt(2))
            ||  !isdigit(Lot.GetAt(3))
            ||  !isdigit(Lot.GetAt(4))
            ||  !isdigit(Lot.GetAt(5)))
        {
            PROBLEM=TRUE;    
            Message+="Erreur dans le format du numero de lot. Ex : 0T1234\n\n";
        }
            //check Fab
        CString Fab;
        Fab=Lot.GetAt(1);
        if(Fab.FindOneOf("ABCD")!=-1)  ptrApp->ProbeInfo.Fab="3";
        else if(Fab.FindOneOf("JGEH")!=-1)  ptrApp->ProbeInfo.Fab="5";
        else if(Fab.FindOneOf("STRP")!=-1)  ptrApp->ProbeInfo.Fab="7";
        else
        {
            PROBLEM=TRUE;
            Message+="La lettre du numero de lot ne correspond a aucune Fab connue.\n\n";
        }
    }

    
    
    //check operator
    CString operateur;
    m_Operator.GetWindowText(operateur);
    if(operateur.GetLength()!=3 )
    {
        PROBLEM=TRUE;
        Message+="Saisir vos initiales (3 caracteres).\n\n";
    }

    
    
    
    if(PROBLEM==TRUE)
    {
        AfxMessageBox(Message,MB_OK);
        return;
    }


    
    if(!UpdateProductInfo())
        return;

	CDialog::OnOK();
}

void CProductInfo::OnEditchangeComboProduit() 
{
	// TODO: Add your control notification handler code here
	AfxMessageBox("Selectionner le produit dans la liste proposee !!!",MB_OK);
    m_Produit.SetWindowText("");
}

void CProductInfo::OnEditchangeComboRevision() 
{
	// TODO: Add your control notification handler code here
	AfxMessageBox("Selectionner la revision dans la liste proposee !!!",MB_OK);
    m_Revision.SetWindowText("");

}

int CProductInfo::UpdateProductInfo()
{
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 


    //init variables from Dialog Window
    m_Produit.GetWindowText(ptrApp->ProbeInfo.Produit);
    m_Revision.GetWindowText(ptrApp->ProbeInfo.Revision);
    m_Lot_Number.GetWindowText(ptrApp->ProbeInfo.Lot);
    m_Operator.GetWindowText(ptrApp->ProbeInfo.Operator);
    m_Client.GetWindowText(ptrApp->ProbeInfo.Code);
 
	
/* removed to be compliant with the new oracle's tables

    if(m_Check_P1.GetCheck())
        ptrApp->ProbeInfo.Probe=1;
    else if(m_Check_P2.GetCheck())
        ptrApp->ProbeInfo.Probe=2;
    else if(m_Check_P3.GetCheck())
        ptrApp->ProbeInfo.Probe=3;

*/    
    //update waferlist with the wafer selected in the window
    CString Num;
    int j=0;
	int i=0;
	
	//reset waferList
    for(i=0;i<25;i++)
        ptrApp->ProbeInfo.Waferlist[i]=0;

    
	for(i=0;i<25;i++)
    {
        m_Selected_Wafer.GetText( i, Num);
        if(Num!="")
        {
            ptrApp->ProbeInfo.Waferlist[j]=atoi(Num);
            j++;
        }
    }

   

	//init probe limits
	CProbConfig  ListAllProduct(&(ptrApp->PrimaryDBAcces));
	ListAllProduct.m_strSort="";
	
	CString Filter;
	Filter.Format("PRODID = '%s%s' \
					AND PRODCOD = '%s' \
					AND PRBTYPE = '%s' \
					AND CODSITE = '%s' \
					AND NOFAB = '%s' ",ptrApp->ProbeInfo.Produit
										,ptrApp->ProbeInfo.Revision
										,ptrApp->ProbeInfo.Code
										,ptrApp->ProbeInfo.ProbeOracle
										,ptrApp->ProbeInfo.CodeSite
										,ptrApp->ProbeInfo.Fab);

	ListAllProduct.m_strFilter=Filter;
	try
	{
		if(!ListAllProduct.Open() )
		{
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			return 0;
		}

		if(ListAllProduct.GetRecordCount()==0)
		{
			AfxMessageBox( "Pas de configuration dans Oracle pour ce produit ...\
				\nPrevenir l'engineering",MB_OK|MB_ICONSTOP);
			return 0;
		}

//		ptrApp->ProbeInfo.NoSetup=ListAllProduct.m_NOSETUP;
		ptrApp->CapConf.Name=ListAllProduct.m_PRBCARDNAM;
//		ptrApp->ProbeInfo.LDBD=ListAllProduct.m_LDBDNAM;
//		ptrApp->ProbeInfo.LDBD+="-";
   
		ptrApp->ProbeInfo.Potential=atoi(ListAllProduct.m_NBRDIEWAF);
		ptrApp->ProbeInfo.OpenMax=atoi(ListAllProduct.m_MAXOPEN);
		ptrApp->ProbeInfo.ShortMax=atoi(ListAllProduct.m_MAXSHORT);
		ptrApp->ProbeInfo.LeakageMax=atoi(ListAllProduct.m_MAXLEAK);
		ptrApp->ProbeInfo.RetentionMax=atoi(ListAllProduct.m_MAXRETENTION);
		ptrApp->ProbeInfo.MaxOpenPerSite=atoi(ListAllProduct.m_CONSOPENPERSITE);
		ptrApp->ProbeInfo.MaxOpenGlobal=atoi(ListAllProduct.m_CONSOPENGLOBAL);
		ptrApp->ProbeInfo.MaxFailPerSite=atoi(ListAllProduct.m_CONSFAILPERSITE);
		ptrApp->ProbeInfo.MaxFailGlobal=atoi(ListAllProduct.m_CONSFAILGLOBAL);
		ptrApp->ProbeInfo.MaxDiffPerSite=atoi(ListAllProduct.m_DIFFMAXPERSITE);
//		ptrApp->ProbeInfo.YieldMini=atoi(ListAllProduct.m_LIMONEWAF);
    
		int NbMonitorBin=0;

		if(ListAllProduct.m_ALARMBIN1NO!="" )
		{
			ptrApp->ProbeInfo.FollowBin[NbMonitorBin][0]=atoi(ListAllProduct.m_ALARMBIN1NO);
			ptrApp->ProbeInfo.FollowBin[NbMonitorBin][1]=atoi(ListAllProduct.m_ALARMBIN1MAX);
			NbMonitorBin++;
		}

		if(ListAllProduct.m_ALARMBIN2NO!="" )
		{
			ptrApp->ProbeInfo.FollowBin[NbMonitorBin][0]=atoi(ListAllProduct.m_ALARMBIN2NO);
			ptrApp->ProbeInfo.FollowBin[NbMonitorBin][1]=atoi(ListAllProduct.m_ALARMBIN2MAX);
			NbMonitorBin++;
		}

		
		if(ListAllProduct.m_ALARMBIN1NO!="" )
		{
			ptrApp->ProbeInfo.FollowBin[NbMonitorBin][0]=atoi(ListAllProduct.m_ALARMBIN3NO);
			ptrApp->ProbeInfo.FollowBin[NbMonitorBin][1]=atoi(ListAllProduct.m_ALARMBIN3MAX);
			NbMonitorBin++;
		}

		ListAllProduct.Close();
  	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read ProbConfig Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible de lire la table PrbConfig dans Oracle ...",MB_OK|MB_ICONSTOP);
		return 0;
	}

   //update CAP type

	//search WS code according the site Number
    if(m_1DUT.GetCheck())       {ptrApp->ProbeInfo.NbDUT=1;ptrApp->CapConf.NbDUT=1;}
    else if(m_2DUT.GetCheck())  {ptrApp->ProbeInfo.NbDUT=2;ptrApp->CapConf.NbDUT=2;}
    else if(m_4DUT.GetCheck())  {ptrApp->ProbeInfo.NbDUT=4;ptrApp->CapConf.NbDUT=4;}
    else if(m_8DUT.GetCheck())  {ptrApp->ProbeInfo.NbDUT=8;ptrApp->CapConf.NbDUT=8;}
    else if(m_16DUT.GetCheck()) {ptrApp->ProbeInfo.NbDUT=16;ptrApp->CapConf.NbDUT=16;}
	else if(m_32DUT.GetCheck()) {ptrApp->ProbeInfo.NbDUT=32;ptrApp->CapConf.NbDUT=32;}
    else 
    {
        AfxMessageBox("Carte � pointes : Donner le nombre de DUT(s)",MB_OK);
        return 0;
    }
	

	//-----------------------
	//search the TesterTypNam
	CTester Tester(&(ptrApp->PrimaryDBAcces));

	
	
	CString SQLCmd;

	SQLCmd.Format("SELECT \"TESTERTYPNAM\"  from \"ATPG\".\"TESTER\" \
						WHERE	\"TESTERNAM\" = '%s' \
							AND \"CODSITE\" = '%s' ",ptrApp->TesterName
													,ptrApp->ProbeInfo.CodeSite);

//	Tester.m_strSort="";
//	Filter.Format("TESTERNAM = '%s'" ,ptrApp->TesterName);
//	Tester.m_strFilter=Filter;
	try
	{
		if(!Tester.Open(2,SQLCmd)  )
		{
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			return 0;
		}
		
		if(Tester.GetRecordCount()==0)
		{
			CString Message;
			Message.Format("Le testeur %s n'existe pas dans Oracle",ptrApp->TesterName); 
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			Tester.Close();
			return 0;
		}

		ptrApp->TesterTypNam=Tester.m_TESTERNAM;
		Tester.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read Tester Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible d'acceder a la table tester ...",MB_OK|MB_ICONSTOP);

		return 0;
	}
	//------------------------


	//-----------------------
	//search the TesterFamily
	CTesterTyp TesterTyp(&(ptrApp->PrimaryDBAcces));
	TesterTyp.m_strSort="";
	Filter.Format("TESTERTYPNAM = '%s'" ,ptrApp->TesterTypNam);
	TesterTyp.m_strFilter=Filter;
	try
	{
		if(!TesterTyp.Open() )
		{
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			return 0;
		}
		
		if(TesterTyp.GetRecordCount()==0)
		{
			CString Message;
			Message.Format("Le type du testeur %s n'est pas definit dans Oracle",ptrApp->TesterName); 
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			TesterTyp.Close();
			return 0;
		}
		ptrApp->TesterFamily=TesterTyp.m_TESTERFAMILY;
		TesterTyp.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read TesterTyp Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible d'acceder a la table TesterTyp ...",MB_OK|MB_ICONSTOP);

		return 0;
	}
	//------------------------



	//------------------------
	// read Probe Card WS code
	CPRBCARDCODWRKSTREAM CodeWS(&(ptrApp->PrimaryDBAcces));
	CodeWS.m_strSort="";
	Filter.Format("TESTERFAMILY = '%s' AND NBRSITES = '%d' " ,
		ptrApp->TesterFamily,ptrApp->ProbeInfo.NbDUT);
	
	CodeWS.m_strFilter=Filter;

	try
	{
		if(!CodeWS.Open() )
		{
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			return 0;
		}
		if(CodeWS.GetRecordCount()==0)
		{
			CString Message;
			Message.Format("Le code de la carte a pointe  ( %s SITES ) \
				\nn'est pas definit dans Oracle pour ce type de testeur",ptrApp->ProbeInfo.NbDUT); 
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			CodeWS.Close();
			return 0;
		}

		ptrApp->CapConf.CodeWS=CodeWS.m_CODWRKSTREAM;
		CodeWS.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read CodeWS Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible d'acceder a la table PRBCARDCODWRKSTREAM ...",MB_OK|MB_ICONSTOP);

		return 0;
	}
	//-------------------------------------

 	//-------------------------------------
	//Read the test program name
 	CTestProgram PrgmName(&(ptrApp->PrimaryDBAcces));
	PrgmName.m_strSort="";

	
	Filter.Format("PRODID = '%s%s' AND PRODCOD = '%s' AND PRBTYPE = '%s' \
					AND NBRSITE = '%d' AND TESTERFAMILY = '%s' ",ptrApp->ProbeInfo.Produit
										,ptrApp->ProbeInfo.Revision
										,ptrApp->ProbeInfo.Code
										,ptrApp->ProbeInfo.ProbeOracle
										,ptrApp->ProbeInfo.NbDUT
										,ptrApp->TesterFamily);
	PrgmName.m_strFilter=Filter;
	try
	{
		if(!PrgmName.Open() )
		{
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			return 0;
		}

		if(PrgmName.GetRecordCount()==0)
		{
			PrgmName.Close();
			AfxMessageBox("Pas de programme de test associe pour ce probe",MB_OK);
			return 0;
		}
		ptrApp->ProbeInfo.Program= PrgmName.m_PROGNAM;
		ptrApp->ProbeInfo.NbrTester=atoi(PrgmName.m_NBRTESTER);
		ptrApp->ProbeInfo.NbrCtrl=atoi(PrgmName.m_NBRCTRL);
		PrgmName.Close();
	}
  	catch( CDBException *e)
	{
		CString Message;
		Message="Read TstProgram Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible d'acceder a la table TestProgram ...",MB_OK|MB_ICONSTOP);
		

		return 0;
	}
	
	if(m_Special_Prgm.GetCheck())
	{
        if(m_Nom_Special_Prgm.GetCurSel()==CB_ERR)
        {
            AfxMessageBox("Vous devez choisir un programme de test dans la liste propos�e !!!",MB_OK);
            return 0;
        }
        else
            m_Nom_Special_Prgm.GetWindowText(ptrApp->ProbeInfo.Program);
        
    }

	//check station config if we need 2 testers
	if(!CheckStationConfig())
	{
		AfxMessageBox("Probleme de configuration de la station de test",MB_OK);
		return 0;
	}

    
	return 1;
}
void CProductInfo::On1dut() 
{
	// TODO: Add your control notification handler code here
	m_1DUT.SetCheck(1);
    m_2DUT.SetCheck(0);
    m_4DUT.SetCheck(0);
    m_8DUT.SetCheck(0);
    m_16DUT.SetCheck(0);
	m_32DUT.SetCheck(0);	
}

void CProductInfo::On2dut() 
{
	// TODO: Add your control notification handler code here
	m_1DUT.SetCheck(0);
    m_2DUT.SetCheck(1);
    m_4DUT.SetCheck(0);
    m_8DUT.SetCheck(0);
    m_16DUT.SetCheck(0);
	m_32DUT.SetCheck(0);	
}

void CProductInfo::On4dut() 
{
	// TODO: Add your control notification handler code here
	m_1DUT.SetCheck(0);
    m_2DUT.SetCheck(0);
    m_4DUT.SetCheck(1);
    m_8DUT.SetCheck(0);
    m_16DUT.SetCheck(0);
	m_32DUT.SetCheck(0);	
}

void CProductInfo::On8dut() 
{
	// TODO: Add your control notification handler code here
	m_1DUT.SetCheck(0);
    m_2DUT.SetCheck(0);
    m_4DUT.SetCheck(0);
    m_8DUT.SetCheck(1);
    m_16DUT.SetCheck(0);
	m_32DUT.SetCheck(0);
}


void CProductInfo::On16dut() 
{
	// TODO: Add your control notification handler code here
	m_1DUT.SetCheck(0);
    m_2DUT.SetCheck(0);
    m_4DUT.SetCheck(0);
    m_8DUT.SetCheck(0);
    m_16DUT.SetCheck(1);
	m_32DUT.SetCheck(0);
}


void CProductInfo::On32dut() 
{
	// TODO: Add your control notification handler code here
	m_1DUT.SetCheck(0);
    m_2DUT.SetCheck(0);
    m_4DUT.SetCheck(0);
    m_8DUT.SetCheck(0);
    m_16DUT.SetCheck(0);
	m_32DUT.SetCheck(1);
}


void CProductInfo::OnCheckEngi() 
{
	// TODO: Add your control notification handler code here

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	if(m_ModeEngi.GetCheck()==1)
	{

		ptrApp->PwdLevelRequest=ENGIPWD;

		CPasswordLimites dlgPassword;
		if(dlgPassword.DoModal()==IDOK)
		{
			ptrApp->ProbeInfo.ModeEngi=TRUE;
			return;
		}
		else
		{
			ptrApp->ProbeInfo.ModeEngi=FALSE;
			m_ModeEngi.SetCheck(0);
		}
	}
	
}

int CProductInfo::CheckStationConfig()
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	if(ptrApp->ProbeInfo.NbrTester==2)
	{
		//read the last config in the file c:\TspFile\Station.conf
		CStdioFile FileConf;
		char TempPath[255];
		BOOL ConfToDo=FALSE;
		strcpy(TempPath,"C:\\TspFile\\");
		

		if(!SetCurrentDirectory(TempPath))
		{
			if(SetCurrentDirectory("C:\\"))
			{
				if(!CreateDirectory("TspFile",NULL))
				{	
					AfxMessageBox("Impossible de creer le repertoire C:\\TspFile !!!",MB_OK);
					return 0;
				}
			}
			else
			{	
				AfxMessageBox("Impossible d'acceder a C:\\ !!!",MB_OK);
				return 0;
			}
		}	
		strcat(TempPath,"Station.conf");
		CString rString;
		if( !FileConf.Open( TempPath, CFile::modeRead | CFile::shareDenyNone | CFile::typeText ) ) 
			ConfToDo=TRUE;
		else
		{
			FileConf.ReadString(rString);
			FileConf.Close();
			if(rString.GetLength()==0)
				ConfToDo=TRUE;
			else
			{	
				CString Message;
				Message.Format("La derniere configuration en mode DUAL utilisait le testeur : %s\
					\n\n\nEST-CE CORRECT ?",rString);
				if(AfxMessageBox(Message,MB_YESNO)==IDNO)
					ConfToDo=TRUE;
				else
					ptrApp->HardWareID.SlaveTesterID=rString;
			}

		}
		
		if(ConfToDo==TRUE)
		{
			CConfigStation dlg;
			if(dlg.DoModal()==IDCANCEL)
				return 0;

			//update the file c:\TspFile\Station.conf
			if( !FileConf.Open( TempPath, CFile::modeCreate |CFile::modeWrite | CFile::shareDenyNone | CFile::typeText ) ) 
			{
				AfxMessageBox("Impossible de sauver la configuration de la station\
					\nLe probe peut continuer.",MB_OK);
			}
			else
			{
				FileConf.WriteString(ptrApp->HardWareID.SlaveTesterID);
				FileConf.Close();
			}

		}
	}
	return 1;


}

void CProductInfo::OnModifInfo() 
{
	// TODO: Add your control notification handler code here

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

 
	ptrApp->PwdLevelRequest=ENGIPWD;

	CPasswordLimites dlgPassword;

	if(dlgPassword.DoModal()!=IDOK)
		return;

//	m_Lot_Number.SetReadOnly(FALSE);
//	m_Produit.EnableWindow(TRUE);
//	m_Revision.EnableWindow(TRUE);
	
//	m_Check_P1.EnableWindow(TRUE);
//	m_Check_P2.EnableWindow(TRUE);
//	m_Check_P3.EnableWindow(TRUE);
	m_Special_Prgm.EnableWindow(TRUE);


}


