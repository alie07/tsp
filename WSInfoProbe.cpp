// WSInfoProbe.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "WSInfoProbe.h"
#include "WsPrb.h"
#include "WsWaf.h"
#include "PasswordLimites.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWSInfoProbe dialog


CWSInfoProbe::CWSInfoProbe(CWnd* pParent /*=NULL*/)
	: CDialog(CWSInfoProbe::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWSInfoProbe)
	//}}AFX_DATA_INIT
}


void CWSInfoProbe::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWSInfoProbe)
	DDX_Control(pDX, IDC_CHECK_1MOIS, m_check_1mois);
	DDX_Control(pDX, IDC_EDIT_FILTRE_LOT, m_FiltreLot);
	DDX_Control(pDX, IDC_COMBO_FILTRE_PROBE, m_FiltrePrb);
	DDX_Control(pDX, IDC_COMBO_LOT, m_lot);
	DDX_Control(pDX, IDC_CHECK_TOUS, m_check_tous);
	DDX_Control(pDX, IDC_CHECK_SEMAINE, m_check_semaine);
	DDX_Control(pDX, IDC_CHECK_JOUR, m_check_jour);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWSInfoProbe, CDialog)
	//{{AFX_MSG_MAP(CWSInfoProbe)
	ON_CBN_DROPDOWN(IDC_COMBO_LOT, OnDropdownComboLot)
	ON_BN_CLICKED(IDC_CHECK_JOUR, OnCheckJour)
	ON_BN_CLICKED(IDC_CHECK_SEMAINE, OnCheckSemaine)
	ON_BN_CLICKED(IDC_CHECK_TOUS, OnCheckTous)
	ON_BN_CLICKED(IDC_BUTTON_ENGI, OnButtonEngi)
	ON_BN_CLICKED(IDC_CHECK_1MOIS, OnCheck1mois)
	ON_CBN_DROPDOWN(IDC_COMBO_FILTRE_PROBE, OnDropdownComboFiltreProbe)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWSInfoProbe message handlers

void CWSInfoProbe::OnDropdownComboLot() 
{
	// TODO: Add your control notification handler code here
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	m_lot.ResetContent();
	
	CWsPrb AccesWS(&(ptrApp->PrimaryDBAcces));
	CWsWaf AccesWSWaf(&(ptrApp->PrimaryDBAcces));

	AccesWS.m_strSort="NOWSPRB DESC";


	CTime t1 = CTime::GetCurrentTime();
	CTime t2;

	if(	m_check_jour.GetCheck()==1)
		t2= t1 - CTimeSpan( 1, 0, 0, 0 );    
	else if (m_check_semaine.GetCheck()==1)
		t2= t1 - CTimeSpan( 7, 0, 0, 0 );    
	else if (m_check_1mois.GetCheck()==1)
		t2= t1 - CTimeSpan( 30, 0, 0, 0 );    


	CString SQLCmd="";
	if(m_check_tous.GetCheck()==0)
	{
		CString s = t2.Format( "%d-%b-%y" );
		SQLCmd.Format("WSDATE > '%s' ",s);
	}
	else
		SQLCmd="";


	CString FiltreLot,FiltrePrb;
	CString TmpSQL="";
	m_FiltreLot.GetWindowText(FiltreLot);
	m_FiltrePrb.GetWindowText(FiltrePrb);
	if(FiltreLot!="*")
	{
		if(SQLCmd.GetLength() >1 )
			TmpSQL.Format(" AND WSLOTID LIKE '%s%s%s' ","%",FiltreLot,"%"); 
		else
			TmpSQL.Format(" WSLOTID LIKE '%s%s%s' ","%",FiltreLot,"%");
		
		SQLCmd+=TmpSQL;
	}

	if(FiltrePrb!="All")
	{
		if(SQLCmd.GetLength() >1 )
			TmpSQL.Format(" AND PRBTYPE = '%s' ",FiltrePrb); 
		else
			TmpSQL.Format(" PRBTYPE = '%s' ",FiltrePrb); 

		SQLCmd+=TmpSQL;
	}


	AccesWS.m_strFilter=SQLCmd;

	
	
	try
	{
		AccesWS.Open();
		
		
		while(!AccesWS.IsEOF() )
		{
			//read the number of wafers
			CString SQLCmdForWSWaf;
			SQLCmdForWSWaf.Format("SELECT COUNT(*) FROM \"ATPG\".\"WSWAF\" WHERE \"ATPG\".\"WSWAF\".NOWSPRB = '%s' ",AccesWS.m_NOWSPRB);
			AccesWSWaf.Open(2, SQLCmdForWSWaf);
			
			CString lotWS,date;
					
			date=AccesWS.m_WSDATE.Format("%d-%b-%Y   " );
			lotWS=date;
			

			lotWS+=AccesWS.m_PRBTYPE;
			lotWS+="    ";
			
			if(AccesWSWaf.m_NOWSPRB.GetLength()==1)
				lotWS+="0";
		
			//nb waf in the lot
			lotWS+=AccesWSWaf.m_NOWSPRB;
			lotWS+="    ";

			lotWS+=AccesWS.m_WSLOTID;
			
			lotWS+="             WSID=";
			
			lotWS+=AccesWS.m_NOWSPRB;
			m_lot.AddString(lotWS);
			AccesWS.MoveNext();
			AccesWSWaf.Close();
		}
		AccesWS.Close( );

	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read WorkStream Records\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible de lire la table records WorkStream dans Oracle ...",MB_OK|MB_ICONSTOP);
		return ;
	}
	

}


BOOL CWSInfoProbe::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_check_tous.SetCheck(0);
	m_check_semaine.SetCheck(0);
	m_check_jour.SetCheck(1);

	m_FiltreLot.SetWindowText("*");
	m_FiltrePrb.SetCurSel(0);

	for(int i=0;i<25;i++)
		ptrApp->ProbeInfo.Waferlist[i]=0;


	ptrApp->ProbeInfo.Produit="";
	ptrApp->ProbeInfo.Revision="";
	ptrApp->ProbeInfo.Lot="";
	ptrApp->ProbeInfo.Code="";
	ptrApp->ProbeInfo.Fab="";
	ptrApp->ProbeInfo.FabName="";
	ptrApp->ProbeInfo.ProbeOracle="";

	ptrApp->ProbeInfo.SmartCardFlag=FALSE;
	


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWSInfoProbe::OnCheckJour() 
{
	// TODO: Add your control notification handler code here
	m_check_tous.SetCheck(0);
	m_check_1mois.SetCheck(0);
	m_check_semaine.SetCheck(0);
	m_check_jour.SetCheck(1);
	
	
}

void CWSInfoProbe::OnCheckSemaine() 
{
	// TODO: Add your control notification handler code here
	m_check_tous.SetCheck(0);
	m_check_1mois.SetCheck(0);
	m_check_semaine.SetCheck(1);
	m_check_jour.SetCheck(0);
	
	
}

void CWSInfoProbe::OnCheckTous() 
{
	// TODO: Add your control notification handler code here
	m_check_tous.SetCheck(1);
	m_check_1mois.SetCheck(0);
	m_check_semaine.SetCheck(0);
	m_check_jour.SetCheck(0);
	
	
}



void CWSInfoProbe::OnButtonEngi() 
{
	// TODO: Add your control notification handler code here
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	ptrApp->PwdLevelRequest=ENGIPWD;
	CPasswordLimites dlgPassword;
	if(dlgPassword.DoModal()!=IDOK)
		return;
	

	strcpy(ptrApp->ProbeInfo.NoWSPRB,"0");
	CDialog::OnOK();
	
}

void CWSInfoProbe::OnOK() 
{
	// TODO: Add extra validation here
	//read the NoWsPrb in the combobox
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString Selection;
	
	m_lot.GetWindowText(Selection);
	if(Selection.GetLength()==0)
	{
		AfxMessageBox("Pas de selection !!!",MB_OK);
		return;
	}

	
	strcpy(ptrApp->ProbeInfo.NoWSPRB,Selection.Right(Selection.GetLength()-Selection.Find("WSID=")-5));

	CWsPrb AccesWS(&(ptrApp->PrimaryDBAcces));
	CWsWaf AccesWSWaf(&(ptrApp->PrimaryDBAcces));


	CString SQLCmd;
	SQLCmd.Format("NOWSPRB = '%s' ",ptrApp->ProbeInfo.NoWSPRB);


	AccesWS.m_strFilter=SQLCmd;
	AccesWSWaf.m_strFilter=SQLCmd;
	AccesWSWaf.m_strSort="WAFID ASC";
	
	
	try
	{
		AccesWS.Open();
	
		if(AccesWS.GetRecordCount()==0 )
		{
			CString Message;
			Message.Format("Pas d'enregistrement Work Stream portant le numero : %s\
				\nContacter l'engineering.",ptrApp->ProbeInfo.NoWSPRB);
			AfxMessageBox(Message,MB_OK);
			return;
		}
		
		ptrApp->ProbeInfo.Produit=AccesWS.m_PRODID.Left(AccesWS.m_PRODID.GetLength()-1);;
		ptrApp->ProbeInfo.Revision=AccesWS.m_PRODID.Right(1);
		ptrApp->ProbeInfo.Lot=AccesWS.m_FELOTID;
		ptrApp->ProbeInfo.Code=AccesWS.m_PRODCOD;
		ptrApp->ProbeInfo.Fab=AccesWS.m_NOFAB;
		ptrApp->ProbeInfo.ProbeOracle=AccesWS.m_PRBTYPE;
	
		if(AccesWS.m_PRODCOD=="--")
			ptrApp->ProbeInfo.SmartCardFlag=FALSE;
		else
			ptrApp->ProbeInfo.SmartCardFlag=TRUE;

/* removed to be compliant with the new oracle's tables		
		if(AccesWS.m_PRBTYPE=="Prb_1")
			ptrApp->ProbeInfo.Probe=1;
		else if(AccesWS.m_PRBTYPE=="Prb_2")
			ptrApp->ProbeInfo.Probe=2;
		else if(AccesWS.m_PRBTYPE=="Prb_3")
			ptrApp->ProbeInfo.Probe=3;
*/
		AccesWS.Close( );

		AccesWSWaf.Open();
	
		if(AccesWSWaf.GetRecordCount()==0 )
		{
			CString Message;
			Message.Format("Pas de wafer dans l'enregistrement Work Stream portant le numero : %s\
				\nContacter l'engineering.",ptrApp->ProbeInfo.NoWSPRB);
			AfxMessageBox(Message,MB_OK);
			return;
		}
		
		int i=0;
		while(!AccesWSWaf.IsEOF() )
		{
			//read the number of wafers
			ptrApp->ProbeInfo.Waferlist[i]=atoi(AccesWSWaf.m_WAFID);
			i++;
			AccesWSWaf.MoveNext();
		}
		
		AccesWSWaf.Close( );

	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Init probe info with WorkStream Records\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible de lire la table records WorkStream dans Oracle ...",MB_OK|MB_ICONSTOP);
		return ;
	}

	CDialog::OnOK();
}

void CWSInfoProbe::OnCheck1mois() 
{
	// TODO: Add your control notification handler code here
	m_check_tous.SetCheck(0);
	m_check_1mois.SetCheck(1);
	m_check_semaine.SetCheck(0);
	m_check_jour.SetCheck(0);
	
}

void CWSInfoProbe::OnDropdownComboFiltreProbe() 
{
	// TODO: Add your control notification handler code here
	m_lot.ResetContent();
}
