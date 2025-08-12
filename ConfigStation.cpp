// ConfigStation.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "ConfigStation.h"
#include "PasswordLimites.h"
#include "Tester.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CConfigStation dialog


CConfigStation::CConfigStation(CWnd* pParent /*=NULL*/)
	: CDialog(CConfigStation::IDD, pParent)
{
	//{{AFX_DATA_INIT(CConfigStation)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CConfigStation::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConfigStation)
	DDX_Control(pDX, IDC_COMBO_TESTERNAME, m_TesterName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CConfigStation, CDialog)
	//{{AFX_MSG_MAP(CConfigStation)
	ON_CBN_DROPDOWN(IDC_COMBO_TESTERNAME, OnDropdownComboTestername)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CConfigStation message handlers

void CConfigStation::OnDropdownComboTestername() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_TesterName.ResetContent();

	CTester  ListAllTester(&(ptrApp->PrimaryDBAcces));
	ListAllTester.m_strSort="";
	ListAllTester.m_strFilter.Format("TESTERTYPNAM = '%s' AND CODSITE = '%s'",ptrApp->TesterTypNam,ptrApp->ProbeInfo.CodeSite);
//	CString SQLCmd;
//	SQLCmd.Format("SELECT \"TESTERNAM\" from \"ATPG\".\"TESTER\" WHERE TESTERTYPNAM = '%s' \
//		AND CODSITE = '%s'",ptrApp->TesterTypNam,ptrApp->ProbeInfo.CodeSite);
	
	
	try
	{
		ListAllTester.Open();
			
		while(!ListAllTester.IsEOF() )
		{
			CString TesterName;
			TesterName=ListAllTester.m_TESTERNAM;
			m_TesterName.AddString(TesterName) ;
			ListAllTester.MoveNext();
		}
		ListAllTester.Close( );
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read Tester Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox( "Impossible de lire la table des testers dans Oracle ...",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "Unable to read tester's table in Oracle ...",MB_OK|MB_ICONSTOP);

		return ;
	}
	
}

void CConfigStation::OnOK() 
{
	// TODO: Add extra validation here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	
	ptrApp->PwdLevelRequest=SUSTAININGPWD;
	CPasswordLimites dlgPassword;
	if(dlgPassword.DoModal()!=IDOK)
		return;

	m_TesterName.GetWindowText(ptrApp->HardWareID.SlaveTesterID);
	
	CDialog::OnOK();
}

void CConfigStation::OnCancel() 
{
	// TODO: Add extra cleanup here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	ptrApp->HardWareID.SlaveTesterID="";

	CDialog::OnCancel();
}

BOOL CConfigStation::OnInitDialog() 
{
	CDialog::OnInitDialog();

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	// TODO: Add extra initialization here
	CStatic* TextTester			=(CStatic*)((CConfigStation*)this)->GetDlgItem(IDC_STATIC_2TESTER);

	if(ptrApp->LanguageToUse=="FR")
	{
		this->SetWindowText("CHOIX DU TESTEUR ESCLAVE");
		TextTester->SetWindowText("Testeur esclave");
	}
	else
	{
		this->SetWindowText("SELECT SLAVE TESTER");
		TextTester->SetWindowText("Slave Tester");
	}

	
		
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
