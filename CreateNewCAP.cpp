// CreateNewCAP.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "CreateNewCAP.h"
#include "PrbCard.h"
#include "ProbCardDefInfo.h"
#include "HardwareInfo.h"




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCreateNewCAP dialog


CCreateNewCAP::CCreateNewCAP(CWnd* pParent /*=NULL*/)
	: CDialog(CCreateNewCAP::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCreateNewCAP)
	//}}AFX_DATA_INIT
}


void CCreateNewCAP::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCreateNewCAP)
	DDX_Control(pDX, IDC_COMBOORIENTATION, m_Orientation);
	DDX_Control(pDX, IDC_NOM_CAP, m_NomCAP);
	DDX_Control(pDX, IDC_EDIT_INIT_TCH, m_InitTchCnt);
	DDX_Control(pDX, IDC_COMBOTYPE, m_TypeCAP);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCreateNewCAP, CDialog)
	//{{AFX_MSG_MAP(CCreateNewCAP)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCreateNewCAP message handlers

BOOL CCreateNewCAP::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_NomCAP.SetWindowText(ptrApp->ProbeInfo.CAP);
	m_InitTchCnt.SetWindowText("0");
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CCreateNewCAP::OnOK() 
{
	// TODO: Add extra validation here
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 


	ptrApp->CapConf.CreateFlag=TRUE;

	CString TypeCAP;
	m_TypeCAP.GetWindowText(TypeCAP);
	if(TypeCAP.GetLength()<1)
	{
		AfxMessageBox("Vous devez choisir le type de CAP ...",MB_OK);
		return;
	}

	CString InitTchCnt;
	m_InitTchCnt.GetWindowText(InitTchCnt);



	//calculate CHKSUM
	((CHardwareInfo*)GetParent())->CheckVerify(0);


	//read the default values
	CProbCardDefInfo DefParam(&(ptrApp->PrimaryDBAcces));
	CString Filter;
	if(TypeCAP=="EPOXY")
		Filter="PRBCARDTYP = 'E'";
	else
		Filter="PRBCARDTYP = 'C'";

	DefParam.m_strFilter=Filter;
	DefParam.m_strSort="";
	
	
	try
	{
		if(!DefParam.Open() )
		{
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			return ;
		}
		if(DefParam.GetRecordCount()==0)
		{
			CString Message;
			Message.Format("La table ProbCardDefInfo n'est pas renseignee pour le type : \"%s\" ",TypeCAP); 
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			DefParam.Close();
			return ;
		}

		ptrApp->CapConf.MaxTchCnt=atoi(DefParam.m_MAXCOUNTTOUCH);
		ptrApp->CapConf.CleanCAPValue=atoi(DefParam.m_CLEANUPFREQ);

		DefParam.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read Tester Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible d'acceder a la table : ProbCardDefInfo ...",MB_OK|MB_ICONSTOP);
		return ;
	}

	
	if(atoi(InitTchCnt)>atoi(DefParam.m_MAXCOUNTTOUCH) || InitTchCnt.GetLength()==0)
	{
		CString Message;
		Message.Format("Le nombre de Touchdowns doit etre inferieur a : %d\n",atoi(DefParam.m_MAXCOUNTTOUCH));
		AfxMessageBox(Message,MB_OK);
		return;
	}


	m_Orientation.GetWindowText(ptrApp->CapConf.Orientation);
	if(ptrApp->CapConf.Orientation.GetLength()<=0)
	{
		AfxMessageBox("Choisir l'orientation du wafer",MB_OK);
		return;
	}

	CTime CurrDate = CTime::GetCurrentTime();

	//init Oracle table
	CPrbCard NewCAP(&(ptrApp->PrimaryDBAcces));
	NewCAP.m_strFilter="";
	NewCAP.m_strSort="";
		
	try
	{
		if(!NewCAP.Open() )
		{
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			return ;
		}

		NewCAP.AddNew();

//		NewCAP.m_PRBCARDNAM=ptrApp->CapConf.Name;
		NewCAP.m_PRBCARDNO.Format("%d",ptrApp->CapConf.Num);
//		NewCAP.m_NBRSITES.Format("%d",ptrApp->CapConf.NbDUT);
//		NewCAP.m_TESTERFAMILY=ptrApp->TesterFamily;
		NewCAP.m_DATECREATION=CurrDate;
		
			
		if(TypeCAP=="EPOXY")
			NewCAP.m_PRBCARDTYP="E";
		else
			NewCAP.m_PRBCARDTYP="C";

//		NewCAP.m_FLATPOS=ptrApp->CapConf.Orientation;
		NewCAP.m_CURRCOUNTTOUCH=InitTchCnt;
		NewCAP.m_CHKSUM.Format("%d",ptrApp->CapConf.ChkSum);

		//should be given by the prober
//		NewCAP.m_PRBCARDCONF="";
		//------------------------------
		
		NewCAP.m_OVERTRAVEL=DefParam.m_OVERTRAVEL;
		NewCAP.m_MAXCOUNTTOUCH=DefParam.m_MAXCOUNTTOUCH;
		NewCAP.m_CLEANUPFREQ=DefParam.m_CLEANUPFREQ;
		
		ptrApp->CapConf.CurrTchCnt=0;
		ptrApp->CapConf.CleanCAPValue= atoi(NewCAP.m_CLEANUPFREQ);
		ptrApp->CapConf.Overtravel=atoi(NewCAP.m_OVERTRAVEL);
		ptrApp->CapConf.MaxTchCnt=atoi(NewCAP.m_MAXCOUNTTOUCH);
//		ptrApp->CapConf.Orientation=NewCAP.m_FLATPOS;

		if( !NewCAP.Update( ) )
		{
			AfxMessageBox( "Impossible de creer la CAP dans ORACLE ...",MB_OK|MB_ICONSTOP);
			
			NewCAP.Close();
			return ;
		}
		
		NewCAP.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Create PrbCard Record\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		AfxMessageBox( "Impossible de creer la CAP dans Oracle ...",MB_OK|MB_ICONSTOP);

		return ;
	}

	CDialog::OnOK();
}
