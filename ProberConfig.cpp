// ProberConfig.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "ProberConfig.h"
#include "PasswordLimites.h"
#include "SetupRecipe.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern BOOL GlobalOpenPrimaryDB(void);

/////////////////////////////////////////////////////////////////////////////
// CProberConfig dialog


CProberConfig::CProberConfig(CWnd* pParent /*=NULL*/)
	: CDialog(CProberConfig::IDD, pParent)
{
	//{{AFX_DATA_INIT(CProberConfig)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CProberConfig::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProberConfig)
	DDX_Control(pDX, IDC_COMBO_CHUCK_TEMP, m_ChuckTmpList);
	DDX_Control(pDX, IDC_COMBO_PROBE_RECIPE, m_ProbeRecipeList);
	DDX_Control(pDX, IDC_CHECK_MANUAL_PROBE_RECIPE, m_ManuallySelectProbeRecipe);
	DDX_Control(pDX, IDC_CHECK_ACME_FLAG, m_Check_Acme);
	DDX_Control(pDX, IDC_SPIN_TIMEOUT, m_SpinTimeOut);
	DDX_Control(pDX, IDC_EDIT_TIMEOUT, m_TstPrgmTimeOut);
	DDX_Control(pDX, IDC_EDIT_TEST_SESSION_COMMENT, m_CommentString);
	DDX_Control(pDX, IDC_CHECK_TCH_CAP, m_CheckTchCap);
	DDX_Control(pDX, IDC_CHECK_SETUP_RESEAU, m_Check_Setup);
	DDX_Control(pDX, IDC_CHECK_PMI, m_Check_PMI);
	DDX_Control(pDX, IDC_CHECK_OCR, m_Check_OCR);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProberConfig, CDialog)
	//{{AFX_MSG_MAP(CProberConfig)
	ON_BN_CLICKED(IDC_CHECK_MANUAL_PROBE_RECIPE, OnCheckManualProbeRecipe)
	ON_CBN_DROPDOWN(IDC_COMBO_PROBE_RECIPE, OnDropdownComboProbeRecipe)
	ON_BN_CLICKED(IDC_CHECK_SETUP_RESEAU, OnCheckSetupReseau)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProberConfig message handlers

BOOL CProberConfig::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_Check_Setup.SetCheck(ptrApp->Setup_State);
	m_Check_PMI.SetCheck(ptrApp->PMI_State);
	m_Check_OCR.SetCheck(ptrApp->OCR_State);
	m_CheckTchCap.SetCheck(ptrApp->CheckCapState);
	
	if(ptrApp->Setup_State==0)
	{
		m_ProbeRecipeList.SetWindowText("");
		m_ProbeRecipeList.ShowWindow(SW_HIDE);
		m_ManuallySelectProbeRecipe.SetCheck(0)	;
		m_ManuallySelectProbeRecipe.EnableWindow( FALSE );
		ptrApp->ProbeInfo.SetupRecipeSelected=-1;
	}

	if(ptrApp->ProbeInfo.SetupRecipeSelected!=-1)
	{
		m_ManuallySelectProbeRecipe.SetCheck(1);
		m_ProbeRecipeList.ShowWindow(SW_SHOW);

		CString Tmp;
		Tmp.Format("%d %s",ptrApp->ProbeInfo.SetupRecipeSelected,ptrApp->ProbeInfo.NameSetupRecipeSelected);
		m_ProbeRecipeList.SetWindowText(Tmp);

	}
	m_CommentString.SetLimitText( 150 );

/*	if(ptrApp->ProbeInfo.ModeEngi)
		m_Check_Acme.SetCheck(0);
	else
		m_Check_Acme.SetCheck(1);
*/
	m_CommentString.SetWindowText(ptrApp->CommentString);

	m_SpinTimeOut.SetRange(5,30000);
	m_SpinTimeOut.SetPos(int(ptrApp->TstPrgmTimeOut/60000));


	if(ptrApp->LanguageToUse=="FR")
	{
		m_Check_Setup.SetWindowText("Telechargement du setup prober ");
		m_Check_PMI.SetWindowText("Utilisation PMI");
		m_Check_OCR.SetWindowText("Utilisation OCR");
		m_CheckTchCap.SetWindowText("Controle la limite de touchdown de la CAP");
//		m_Check_Acme.SetWindowText("Copie les resultats dans ACME");
		m_ManuallySelectProbeRecipe.SetWindowText("Selection manuelle de le recette de probe");
	}
	else
	{
		m_Check_Setup.SetWindowText("Download setup Prober");
		m_Check_PMI.SetWindowText("Use PMI");
		m_Check_OCR.SetWindowText("Use OCR");
		m_CheckTchCap.SetWindowText("Check the PrbCard Touchdowns limit");
//		m_Check_Acme.SetWindowText("Store test results in ACME");
		m_ManuallySelectProbeRecipe.SetWindowText("Manually Select Probe Recipe");
	}

	if(ptrApp->ProbeInfo.ModeEngi==TRUE)
	{
		m_ChuckTmpList.EnableWindow( TRUE );
		m_ChuckTmpList.ResetContent();
		m_ChuckTmpList.AddString("ROOM_TEMP");
		m_ChuckTmpList.AddString("-   40 C°);
		m_ChuckTmpList.AddString("-   25 C°);
		m_ChuckTmpList.AddString("     0 C°);
		m_ChuckTmpList.AddString("+   25 C°);
		m_ChuckTmpList.AddString("+   85 C°);
		if(ptrApp->ProbeInfo.ChuckTemperature.IsEmpty() )
			m_ChuckTmpList.SetWindowText("ROOM_TEMP");
		else if(ptrApp->ProbeInfo.ChuckTemperature.Find("ROOM_TEMP")!=-1)
			m_ChuckTmpList.SetWindowText("ROOM_TEMP");
		else if(ptrApp->ProbeInfo.ChuckTemperature.Find("-40")!=-1)
			m_ChuckTmpList.SetWindowText("-   40 C°);
		else if(ptrApp->ProbeInfo.ChuckTemperature.Find("-25")!=-1)
			m_ChuckTmpList.SetWindowText("-   25 C°);
		else if(ptrApp->ProbeInfo.ChuckTemperature.Find("0")!=-1)
			m_ChuckTmpList.SetWindowText("     0 C°);
		else if(ptrApp->ProbeInfo.ChuckTemperature.Find("+25")!=-1)
			m_ChuckTmpList.SetWindowText("+   25 C°);
		else if(ptrApp->ProbeInfo.ChuckTemperature.Find("+85")!=-1)
			m_ChuckTmpList.SetWindowText("+   85 C°);
	}
	else
	{
		m_ChuckTmpList.EnableWindow( FALSE );
		m_ChuckTmpList.ResetContent();
		m_ChuckTmpList.SetWindowText("ROOM_TEMP");
	}


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CProberConfig::OnOK() 
{
	// TODO: Add extra validation here

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	ptrApp->PwdLevelRequest=ENGIPWD;

	CString NoRecipe;
	m_ProbeRecipeList.GetWindowText(NoRecipe);
	NoRecipe=NoRecipe.Left(NoRecipe.Find(" "));
	if(m_ManuallySelectProbeRecipe.GetCheck() && NoRecipe.IsEmpty())
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Selectionner une recette de probe ou retirer la selection manuelle!!",MB_OK);
		else
			AfxMessageBox("Select a probe recipe or uncheck the Manual Probe Recipe",MB_OK);

		return ;
	}
				
	m_ChuckTmpList.GetWindowText(ptrApp->ProbeInfo.ChuckTemperature);
	if(ptrApp->ProbeInfo.ChuckTemperature.IsEmpty())
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Selectionner une Temperature de probe !!",MB_OK);
		else
			AfxMessageBox("Select a probe Temperature !!",MB_OK);

		return ;
	}
		
	ptrApp->ProbeInfo.ChuckTemperature.Replace('�',' ');
	ptrApp->ProbeInfo.ChuckTemperature.Replace('C',' ');
	ptrApp->ProbeInfo.ChuckTemperature.Remove(' ');


//	ptrApp->ProbeInfo.ChuckTemperature
	CPasswordLimites dlgPassword;
	if(dlgPassword.DoModal()!=IDOK)
		return;


	//Prober Config MODIFICATION
	
	ptrApp->Setup_State	=	(BOOL)m_Check_Setup.GetCheck();
	ptrApp->PMI_State	=	(BOOL)m_Check_PMI.GetCheck	();
	ptrApp->OCR_State	=	(BOOL)m_Check_OCR.GetCheck	();
	ptrApp->CheckCapState=	(BOOL)m_CheckTchCap.GetCheck();
//	ptrApp->ACME_Transfer=	(BOOL)m_Check_Acme.GetCheck();
	m_CommentString.GetWindowText(ptrApp->CommentString);
	ptrApp->TstPrgmTimeOut=m_SpinTimeOut.GetPos()*60000;

	if(m_ManuallySelectProbeRecipe.GetCheck())
	{
		CString NoRecipe;
		CString Tmp;
		m_ProbeRecipeList.GetWindowText(NoRecipe);
		Tmp=NoRecipe.Left(NoRecipe.Find(" "));
		ptrApp->ProbeInfo.SetupRecipeSelected=atoi(Tmp);
		Tmp=NoRecipe.Right(NoRecipe.GetLength()-NoRecipe.Find(" ")-1);
		ptrApp->ProbeInfo.NameSetupRecipeSelected=Tmp;
	}


	CDialog::OnOK();
}

void CProberConfig::OnCheckManualProbeRecipe() 
{
	// TODO: Add your control notification handler code here
	if(m_ManuallySelectProbeRecipe.GetCheck())
		m_ProbeRecipeList.ShowWindow(SW_SHOW);
	else
		m_ProbeRecipeList.ShowWindow(SW_HIDE);	
}

void CProberConfig::OnDropdownComboProbeRecipe() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_ProbeRecipeList.ResetContent();
	
	ptrApp->PrimaryDBAcces.Close();

	if(!GlobalOpenPrimaryDB())
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Acces Impossible a la base ORACLE pour LIRE LES RECETTES DE PROBE\
			\nImpossible de demarrer le probe !!",MB_OK);
		else
			AfxMessageBox("Unable to access ORACLE DB to  READ PROBE RECIPE\
			\nPROBE ABORTED !!",MB_OK);

		return ;
	}
	CSetupRecipe SetupRecipe(&(ptrApp->PrimaryDBAcces));
	SetupRecipe.m_strSort="";
	CString Filter;

	Filter.Format("CODSITE = '%s' AND NOSETUP = '%s' AND PRBCARDCONF = '%s' ",
				ptrApp->ProbeInfo.CodeSite,
				ptrApp->ProbeInfo.NoSetup,
				ptrApp->CapConf.StoredConfig
				);
	
	SetupRecipe.m_strFilter=Filter;

	
	try
	{
		if( !SetupRecipe.Open( ) )
			return ;
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Setup table : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return;
	}

	if(SetupRecipe.GetRecordCount()==0)
	{
		SetupRecipe.Close();
		return ;
	}

	//Read all the RECIPE available
	while(!SetupRecipe.IsEOF() )
	{
		CString RecipeName;
		CString NoRecipe;
		CString Tmp;

		Tmp.Format("%d %s",SetupRecipe.m_NORECIPE,SetupRecipe.m_NOMRECIPE);
		m_ProbeRecipeList.AddString(Tmp) ;
		SetupRecipe.MoveNext();
	}

	
	SetupRecipe.Close();
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces.Close();


}

void CProberConfig::OnCheckSetupReseau() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	if(m_Check_Setup.GetCheck()==0)
	{
		m_ProbeRecipeList.SetWindowText("");
		m_ProbeRecipeList.ShowWindow(SW_HIDE);
		m_ManuallySelectProbeRecipe.SetCheck(0)	;
		m_ManuallySelectProbeRecipe.EnableWindow( FALSE );
		ptrApp->ProbeInfo.SetupRecipeSelected=-1;

	}
	else
	{
		m_ManuallySelectProbeRecipe.EnableWindow( TRUE );
		ptrApp->ProbeInfo.SetupRecipeSelected=-1;
	}



}
