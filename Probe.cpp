// Probe.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Probe.h"
//#include "cwvariant.h"
#include "ProbeOne.h"

#include "ArretFinWafer.h"
#include "LimitesProbe.h"
#include "ProberConfig.h"
#include "SetupPrb.h"
#include "AcmeSetup.h"


#include <decl-32.h>

#define BUFFERSIZE 2048


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CProbe dialog


CProbe::CProbe(CWnd* pParent /*=NULL*/)
	: CDialog(CProbe::IDD, pParent)
{
	EnableAutomation();

	//{{AFX_DATA_INIT(CProbe)
	//}}AFX_DATA_INIT
}


void CProbe::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.
	
	CDialog::OnFinalRelease();
}

void CProbe::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProbe)
	DDX_Control(pDX, IDC_BUTTON_PROBE_INSTRUCTION, m_BP_ProbeInstruction);
	DDX_Control(pDX, IDC_TABNUMBER, m_TabNumber);
	DDX_Control(pDX, IDC_CHECK_TESTER_ENGI, m_TesterEngiMode);
	DDX_Control(pDX, IDC_BUTTON_REWORK, m_Rework_Button);
	DDX_Control(pDX, IDC_BUTTON_SHOW_BINNING, m_ShowBinning);
	DDX_Control(pDX, IDC_CABLE, m_Cable);
	DDX_Control(pDX, IDC_BIN_DUT16, m_bin_DUT16);
	DDX_Control(pDX, IDC_BIN_DUT15, m_bin_DUT15);
	DDX_Control(pDX, IDC_BIN_DUT14, m_bin_DUT14);
	DDX_Control(pDX, IDC_BIN_DUT13, m_bin_DUT13);
	DDX_Control(pDX, IDC_BIN_DUT12, m_bin_DUT12);
	DDX_Control(pDX, IDC_BIN_DUT11, m_bin_DUT11);
	DDX_Control(pDX, IDC_BIN_DUT10, m_bin_DUT10);
	DDX_Control(pDX, IDC_BIN_DUT09, m_bin_DUT09);
	DDX_Control(pDX, IDC_ARRET_PROBE, m_ArretProbe);
	DDX_Control(pDX, IDC_PASS16, m_PassDut16);
	DDX_Control(pDX, IDC_PASS15, m_PassDut15);
	DDX_Control(pDX, IDC_PASS14, m_PassDut14);
	DDX_Control(pDX, IDC_PASS13, m_PassDut13);
	DDX_Control(pDX, IDC_PASS12, m_PassDut12);
	DDX_Control(pDX, IDC_PASS11, m_PassDut11);
	DDX_Control(pDX, IDC_PASS10, m_PassDut10);
	DDX_Control(pDX, IDC_PASS09, m_PassDut09);
	DDX_Control(pDX, IDC_YIELD16, m_yield_dut_16);
	DDX_Control(pDX, IDC_YIELD15, m_yield_dut_15);
	DDX_Control(pDX, IDC_YIELD14, m_yield_dut_14);
	DDX_Control(pDX, IDC_YIELD13, m_yield_dut_13);
	DDX_Control(pDX, IDC_YIELD12, m_yield_dut_12);
	DDX_Control(pDX, IDC_YIELD11, m_yield_dut_11);
	DDX_Control(pDX, IDC_YIELD10, m_yield_dut_10);
	DDX_Control(pDX, IDC_YIELD09, m_yield_dut_09);
	DDX_Control(pDX, IDC_PROBER_CONFIG, m_Prober_Config);
	DDX_Control(pDX, IDC_EDIT_WAFER_DURATION, m_TestWaferDuration);
	DDX_Control(pDX, IDC_EDIT_LOT_DURATION, m_TestLotDuration);
	DDX_Control(pDX, IDC_EDIT_LAST_TEST_DURATION, m_TestDieDuration);
	DDX_Control(pDX, IDC_EDIT_END_EXPECTED, m_EndExpected);
	DDX_Control(pDX, IDC_PASS07, m_PassDut07);
	DDX_Control(pDX, IDC_PASS08, m_PassDut08);
	DDX_Control(pDX, IDC_PASS06, m_PassDut06);
	DDX_Control(pDX, IDC_PASS05, m_PassDut05);
	DDX_Control(pDX, IDC_PASS04, m_PassDut04);
	DDX_Control(pDX, IDC_PASS03, m_PassDut03);
	DDX_Control(pDX, IDC_PASS02, m_PassDut02);
	DDX_Control(pDX, IDC_PASS01, m_PassDut01);
	DDX_Control(pDX, IDC_YIELD08, m_yield_dut_08);
	DDX_Control(pDX, IDC_YIELD07, m_yield_dut_07);
	DDX_Control(pDX, IDC_YIELD06, m_yield_dut_06);
	DDX_Control(pDX, IDC_YIELD05, m_yield_dut_05);
	DDX_Control(pDX, IDC_YIELD04, m_yield_dut_04);
	DDX_Control(pDX, IDC_YIELD03, m_yield_dut_03);
	DDX_Control(pDX, IDC_YIELD02, m_yield_dut_02);
	DDX_Control(pDX, IDC_YIELD01, m_yield_dut_01);
	DDX_Control(pDX, IDC_SHORT, m_ShortMax);
	DDX_Control(pDX, IDC_LEAKAGE, m_LeakageMax);
	DDX_Control(pDX, IDC_OPEN, m_OpenMax);
	DDX_Control(pDX, IDC_BUTTON_START_PROBE, m_StartButton);
	DDX_Control(pDX, IDC_LIST_PROBER_COMMUNICATION, m_debug_Window);
	DDX_Control(pDX, IDC_BIN_DUT08, m_bin_DUT08);
	DDX_Control(pDX, IDC_BIN_DUT07, m_bin_DUT07);
	DDX_Control(pDX, IDC_BIN_DUT06, m_bin_DUT06);
	DDX_Control(pDX, IDC_BIN_DUT05, m_bin_DUT05);
	DDX_Control(pDX, IDC_BIN_DUT04, m_bin_DUT04);
	DDX_Control(pDX, IDC_BIN_DUT03, m_bin_DUT03);
	DDX_Control(pDX, IDC_BIN_DUT02, m_bin_DUT02);
	DDX_Control(pDX, IDC_STATIC_BINNING, m_cadre_binning);
	DDX_Control(pDX, IDC_BIN_DUT01, m_bin_DUT01);
	DDX_Control(pDX, IDC_ACTIVITE, m_activite);
	DDX_Control(pDX, IDC_LOT, m_Lot);
	DDX_Control(pDX, IDC_POTENTIEL, m_Potentiel);
	DDX_Control(pDX, IDC_PROBE_IN_PROGRESS, m_wafer_liste);
	DDX_Control(pDX, IDC_YIELD_MIN, m_yield_mini);
	DDX_Control(pDX, IDC_STATIC_BIN_Y, m_Caption_bin_y);
	DDX_Control(pDX, IDC_STATIC_BIN_Z, m_Caption_bin_z);
	DDX_Control(pDX, IDC_STATIC_BIN_X, m_Caption_bin_x);
	DDX_Control(pDX, IDC_BIN_Z, m_bin_z);
	DDX_Control(pDX, IDC_BIN_Y, m_bin_y);
	DDX_Control(pDX, IDC_BIN_X, m_bin_x);
	DDX_Control(pDX, IDC_ORIENTATION, m_Orientation);
	DDX_Control(pDX, IDC_RETENTION, m_Retention);
	DDX_Control(pDX, IDC_OPEN_PER_SITE, m_Open_Per_Site);
	DDX_Control(pDX, IDC_FAIL_PER_SITE, m_Max_Fail_Per_Site);
	DDX_Control(pDX, IDC_DIFF, m_Diff);
	DDX_Control(pDX, IDC_CHECK_DEBUG, m_Check_Debug);
	DDX_Control(pDX, IDC_CHECK_ARRET_FIN_WAFER, m_Check_Arret_Fin_Wafer);
	DDX_Control(pDX, IDC_PROGRAM_NAME, m_ProgramName);
	DDX_Control(pDX, IDC_PRODUIT, m_Produit);
	DDX_Control(pDX, IDC_REVISION, m_Revision);
	DDX_Control(pDX, IDC_PROBE, m_PROBE);
	DDX_Control(pDX, IDC_LDBD, m_LDBD);
	DDX_Control(pDX, IDC_FAB, m_Fab);
	DDX_Control(pDX, IDC_CODE, m_Code);
	DDX_Control(pDX, IDC_CAP, m_CAP);
//	DDX_Control(pDX, IDC_CWGPIB_PROBER, m_GPIB_PROBER); //!!Commented out because it causes error on Windows 10
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProbe, CDialog)
	//{{AFX_MSG_MAP(CProbe)
	ON_BN_CLICKED(IDC_BUTTON_START_PROBE, OnButtonStartProbe)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_CONTINUER, OnContinuer)
	ON_BN_CLICKED(IDC_ARRET_PROBE, OnArretProbe)
	ON_BN_CLICKED(IDC_CHECK_DEBUG, OnCheckDebug)
	ON_BN_CLICKED(IDC_CHECK_ARRET_FIN_WAFER, OnCheckArretFinWafer)
	ON_BN_CLICKED(IDC_MODIFICATION, OnModification)
	ON_BN_CLICKED(IDC_PROBER_CONFIG, OnProberConfig)
	ON_BN_CLICKED(IDC_BUTTON_SHOW_BINNING, OnButtonShowBinning)
	ON_BN_CLICKED(IDC_BUTTON_REWORK, OnButtonRework)
	ON_BN_CLICKED(IDC_CHECK_TESTER_ENGI, OnCheckTesterEngi)
	ON_BN_CLICKED(IDC_BUTTON_PROBE_INSTRUCTION, OnButtonProbeInstruction)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CProbe, CDialog)
	//{{AFX_DISPATCH_MAP(CProbe)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_IProbe to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {C1DAC55B-FE34-11D3-ADA6-0050DA414D46}
static const IID IID_IProbe =
{ 0xc1dac55b, 0xfe34, 0x11d3, { 0xad, 0xa6, 0x0, 0x50, 0xda, 0x41, 0x4d, 0x46 } };

BEGIN_INTERFACE_MAP(CProbe, CDialog)
	INTERFACE_PART(CProbe, IID_IProbe, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProbe message handlers

//BEGIN_EVENTSINK_MAP(CProbe, CDialog)
    //{{AFX_EVENTSINK_MAP(CProbe)
//	ON_EVENT(CProbe, IDC_CWGPIB_PROBER, 4 /* OnGPIBNotify */, OnOnGPIBNotifyCwgpibProber, VTS_I2)
	//}}AFX_EVENTSINK_MAP
//END_EVENTSINK_MAP()

//!!Commented out because it causes error on Windows 10


//void CProbe::OnOnGPIBNotifyCwgpibProber(short mask) 
int CProbe::MyGPIBCallBack(int local_ud, int local_ibsta, int local_iberr, long local_ibcntl, void *RefData)
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	COleVariant vOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	CString* ReceivePrb=&ptrApp->DataFromPrb;
	CString* SendPrb=&ptrApp->DataToPrb;
	CString* Expected=&ptrApp->ExpectedResult;
	int*	 TspStatus=&ptrApp->TspStatus; 
	int*	 ProberStatus=&ptrApp->ProberStatus; 

	char Buffer[BUFFERSIZE + 1];

	//If the ERR bit is set in LocalIbsta, then print an error message and return.
	if (local_ibsta & ERR)
	{
		KillTimer(WAITSRQ);
		*TspStatus=PROBERNoAnswer;
		*ProberStatus=ERROR_PROBER;
		return 0;
	}
	//------------------------------------------------------
	// Read PROBER answer
//	*ReceivePrb = (CCWVariant)m_GPIB_PROBER.Read(vOptional);
	local_ibsta = ibrd(m_ud, Buffer, BUFFERSIZE);
	if (local_ibsta & ERR)
	{
		KillTimer(WAITSRQ);
		*TspStatus=PROBERNoAnswer;
		*ProberStatus=ERROR_PROBER;
		return 0;
	}
	Buffer[ibcnt] = '\0';
	//------------------------------------------------------	
	*ReceivePrb = CString(Buffer);

	//---------------------------------------------------------------------------
	// write PROBER answer in the debug window
	
    if(m_Check_Debug.GetCheck())
    {
        CListCtrl* Debug_GPIB = (CListCtrl*)GetDlgItem(IDC_LIST_PROBER_COMMUNICATION);
	    int nItem;
	    nItem=Debug_GPIB->InsertItem( 0,"Prb ==> Tst :");
	    Debug_GPIB->SetItemText( nItem, 1, *ReceivePrb );
	    UpdateWindow();
    }
	//----------------------------------------------------------------------------



	//---------------------------------
	// check if pause
	if(ReceivePrb->Find("C-4")!=-1)
	{
		KillTimer(WAITSRQ);
		*ProberStatus=PAUSE;
		*TspStatus=PROBERAnswerOK;
		return 1;
	}



	//---------------------------------
	// check if answer is correct
	int toto=ReceivePrb->Find(*Expected);
	if(    (*Expected =="TFX" && ReceivePrb->Find("TSX")==0) 
		|| ReceivePrb->Find(*Expected)==0
		|| *Expected=="?"
		|| (ReceivePrb->Find(*Expected)!=-1 && *Expected=="EG-") 
		)
	{
		KillTimer(WAITSRQ);
		*TspStatus=PROBERAnswerOK;
		
		if(*ProberStatus==LOAD && (ReceivePrb->Find("TFX")==0 ||  ReceivePrb->Find("TSX")==0 ))
			*ProberStatus=PROBE;
		else if(*ProberStatus==CONTINUE || *ProberStatus==REWORK || *ProberStatus==STARTWAFER )
			*ProberStatus=PROBE;
		
		return 1;
	}
 	else if(SendPrb->Find("ET")==0&&*ReceivePrb=="MC")	// to be compatible with EG-7 and EG-9
	{													// Avoid an index time > 2s
		KillTimer(WAITSRQ);
		//m_GPIB_PROBER.Notify();
		return RQS;
	}
    else if(*Expected=="-"&&ReceivePrb->FindOneOf("- ")!=-1)//OCR Case
	{
		KillTimer(WAITSRQ);
		*TspStatus=PROBERAnswerOK;
		return 1;
	}
	else if(*ReceivePrb=="MF")
	{
		KillTimer(WAITSRQ);
		*ProberStatus=ERROR_PROBER;
		*TspStatus=PROBERAnswerMF;
		return 1;
	}
	else if(ReceivePrb->Find("A")==0)
	{
		KillTimer(WAITSRQ);
		if(ReceivePrb->Find("A189")!=-1)
		{
			*ProberStatus=ALARMEIDI;
			*TspStatus=PROBERAnswerOK;
			return 1;
		}
		

		//-----------------------------------------------
		//TSP 3.1
		// to be able to continue the probe after an error 
		// caused by an unallowed command 
		// on the prober screen
		if(ReceivePrb->Find("A3806")!=-1 
			|| ReceivePrb->Find("A3807")!=-1 
			|| ReceivePrb->Find("A3811")!=-1)
		{
			KillTimer(WAITSRQ);
			Sleep(2000);
			//m_GPIB_PROBER.Notify();
			return RQS;
		}
		//------------------------------------------------
		
		if(*SendPrb=="?R")
		{
			KillTimer(WAITSRQ);
			Sleep(2000);
			//m_GPIB_PROBER.Notify();
			return RQS;
		}
		
		
		*ProberStatus=ALARME;
		//m_GPIB_PROBER.SetNotifyMask(SRQ) ;	//Active SRQ 
		CString ExtractCmd=SendPrb->Left(2);
		
		if(strstr(COMMAND_WITHOUT_MC_MF,ExtractCmd)==NULL && SendPrb->Find("?")==-1)
		{

		//	m_GPIB_PROBER.Notify();
			*TspStatus=PROBERAnswerOK;
			return RQS;
		}
		*TspStatus=PROBERAnswerOK;
		return 1;
	}
	else if(*ReceivePrb=="PA" && SendPrb->Find("ME")!=-1 )
	{
		KillTimer(WAITSRQ);
		Sleep(2000);
		//m_GPIB_PROBER.Notify();
		return RQS;
	}
	else if(*ReceivePrb=="PA"&&*SendPrb!="?R")
	{
		KillTimer(WAITSRQ);
		*TspStatus=PROBERAnswerOK;
		*ProberStatus=PAUSE;
		return 1;
	}
	else if(*ReceivePrb=="PA"&&*SendPrb=="?R")
	{
		KillTimer(WAITSRQ);
		Sleep(2000);
		//m_GPIB_PROBER.Notify();
		return RQS;
	}
	else if((ReceivePrb->Find("TFX")!=-1 || ReceivePrb->Find("TSX")!=-1)&&*SendPrb=="?R") //start autoprobe
	{
		KillTimer(WAITSRQ);
		*ProberStatus=STARTWAFER;
		Sleep(1000);
		//------------------------------------------------------
		// Read PROBER answer
		//(CCWVariant)m_GPIB_PROBER.Read(vOptional); // to flush the status answer
		local_ibsta = ibrd(m_ud, Buffer, BUFFERSIZE);
		//------------------------------------------------------	
		*TspStatus=PROBERAnswerOK;
		return 1;
	}
	else if(*ReceivePrb=="CO")
	{
		Sleep(2000);
		//m_GPIB_PROBER.Notify();
		return RQS;
	}
	else if(*SendPrb=="PA"&&*ReceivePrb=="MC")
	{
		KillTimer(WAITSRQ);
		Sleep(2000);
		//m_GPIB_PROBER.Notify();
		return RQS;
	}
	else if(*ReceivePrb=="PC")
	{
		KillTimer(WAITSRQ);
		*ProberStatus=FINWAFER;
		*TspStatus=PROBERAnswerOK;
		return 1;
	}
	
	//if I did'nt receive the expected answer
	KillTimer(WAITSRQ);
	Sleep(2000);
	//m_GPIB_PROBER.Notify();
	return RQS;
}

void CProbe::OnButtonStartProbe() 
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 ProberStatus=&ptrApp->ProberStatus; 
	SetWindowPos(&wndNoTopMost, 0,0,0,0,SWP_NOMOVE |SWP_NOSIZE );

	if(ptrApp->ProbeInfo.ModeEngi==TRUE)
	{
		if(ptrApp->CommentString.GetLength()==0)
		{
			CString Message;
			if(ptrApp->LanguageToUse=="FR")
				Message="En mode engi, il faut saisir un commentaire !!!";
			else
				Message="Please enter a comment to use engi mode !!!";
		
			AfxMessageBox(Message,MB_OK|MB_ICONEXCLAMATION);
			return;
		}

		//!!25082021:LBs:Removed Acme dialog box at start-up
/*		CAcmeSetup Dlg;
		Dlg.DoModal();
        if(ptrApp->ACME_Transfer==FALSE)
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("LES RESULTATS DE PROBE NE SERONT PAS TRANSFERE DANS ACME !!",MB_OK,0);
		    else
				AfxMessageBox("PROBE RESULTS WILL NOT BE TRANSFERED TO ACME !!",MB_OK,0);
		}
*/

	}

	if(*ProberStatus==READY)
	{

		if(ptrApp->TransfertBar!=NULL)
			((CTransfetBar*)ptrApp->TransfertBar)->DestroyWindow();

		//check tch value
		if(ptrApp->CapConf.CurrTchCnt > ptrApp->CapConf.MaxTchCnt)
		{
			CString Message;
			if(ptrApp->LanguageToUse=="FR")
				Message.Format("DEPASSEMENT DU NOMBRE DE TOUCHDOWNS\nVALEUR COURANTE \t= %d\nLIMITE \t\t=%d\nCHANGER LA CAP AVANT DE LANCER LE LOT",ptrApp->CapConf.CurrTchCnt,ptrApp->CapConf.MaxTchCnt);
			else
				Message.Format("TOUCHDOWN LIMIT REACHED\nCURRENT VALUE \t= %d\nLIMIT \t\t=%d\nCHANGE THE PRBCARD BEFORE TO RESTART AN OTHER LOT",ptrApp->CapConf.CurrTchCnt,ptrApp->CapConf.MaxTchCnt);

			AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
			if(ptrApp->CheckCapState==TRUE)
				return;
			else
			{
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("N'abusez pas du bypass du controle des CAP !!!",MB_OK);
				else
					AfxMessageBox("Please, be careful with this bypass !!!",MB_OK);

			}
		}


		//get EG Version + ProberType
		CString EGVersion;
		CProber ProberTable(&(ptrApp->PrimaryDBAcces));
		if(!GlobalOpenPrimaryDB())
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Acces Impossible a la base ORACLE pour identification du prober\
				\nImpossible de demarrer le probe !!",MB_OK);
			else
				AfxMessageBox("Unable to access ORACLE DB to identify the prober\
				\nPROBE ABORTED !!",MB_OK);

			return ;
		}

		ProberTable.m_strSort="";
		CString Filter;



//		Filter.Format("	PROBERNAM = '%s' AND CODSITE = '%s'",
//					ptrApp->HardWareID.ProberID,
//					ptrApp->ProbeInfo.CodeSite
//					);
		//changed for Precio compatibility as prober name cannot be stored in ConfigID on the prober
		Filter.Format("	PROBERNAM = '%s' AND CODSITE = '%s'",
					ptrApp->ProbeInfo.ProberName,
					ptrApp->ProbeInfo.CodeSite
					);
		
		ProberTable.m_strFilter=Filter;


		
		try
		{
			if( !ProberTable.Open( ) )
			{
				ptrApp->PrimaryDBAcces.Close(); //added to solve access issue
			}
			
			EGVersion=ProberTable.m_EG_VERSION;
			ptrApp->ProbeInfo.ProberType=ProberTable.m_PROBERTYP;
			
			ProberTable.Close( );
			ptrApp->PrimaryDBAcces.Close();
			
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Prober table : Open\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			ptrApp->StoreOracleError(Message);
			ptrApp->PrimaryDBAcces.Close();
		}



		//-----------------
		
/*		if(ptrApp->Setup_State==TRUE)
		{

			//check if the setup exist in Oracle
			if(ptrApp->ProbeInfo.NoSetup.GetLength()!=0)
			{
				CSetupPrb SetupPrb(&(ptrApp->PrimaryDBAcces));
				if(!GlobalOpenPrimaryDB())
				{
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox("Acces Impossible a la base ORACLE pour identification du setup prober\
						\nImpossible de demarrer le probe !!",MB_OK);
					else
						AfxMessageBox("Unable to access ORACLE DB to identify the setup prober\
						\nPROBE ABORTED !!",MB_OK);

					return ;
				}

				SetupPrb.m_strFilter.Format("NOSETUP = '%s'	AND CODSITE = '%s' AND PADSET = '%s' AND CLEANINGMETHOD = '%s'",
								ptrApp->ProbeInfo.NoSetup,
								ptrApp->ProbeInfo.CodeSite,
								ptrApp->CapConf.PadSetToUse,
								ptrApp->CapConf.CleaningMethod);
		
			

				try
				{
					if(!SetupPrb.Open() )
					{
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox( "Impossible de lire le setup prober dans ORACLE...",MB_OK|MB_ICONSTOP);
						else
							AfxMessageBox( "Unable to read the setup prober record in ORACLE ...",MB_OK|MB_ICONSTOP);
						
						ptrApp->PrimaryDBAcces.Close();
						return ;
					}

					if(SetupPrb.GetRecordCount()!=1)
					{
						int RecordCount=SetupPrb.GetRecordCount();
						SetupPrb.Close();
						ptrApp->PrimaryDBAcces.Close();
						CString Message;
						if(ptrApp->LanguageToUse=="FR")
							Message.Format("Attention : il y a %d record(s) pour le setup %s codesite '%s'\nCleaning Methode = %s - PadsetToUse = %s",
									RecordCount,ptrApp->ProbeInfo.NoSetup,
									ptrApp->ProbeInfo.CodeSite,
									ptrApp->CapConf.CleaningMethod,
									ptrApp->CapConf.PadSetToUse);
						else
							Message.Format("Attention : there is  %d record(s) for setup %s codesite '%s'\nCleaning Methode = %s - PadsetToUse = %s",
									RecordCount,ptrApp->ProbeInfo.NoSetup,
									ptrApp->ProbeInfo.CodeSite,
									ptrApp->CapConf.CleaningMethod,
									ptrApp->CapConf.PadSetToUse
									);

						AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
						return;
					}
					else
					{
						ptrApp->ProbeInfo.SetupProber=SetupPrb.m_PROBERSETUPNAM; //==> This name includes the cleaning method and the PadSet ID
						SetupPrb.Close();
						ptrApp->PrimaryDBAcces.Close();
						ptrApp->DownLoadFlag=TRUE;
					}
				}
				catch( CDBException *e)
				{
					SetupPrb.Close();
					ptrApp->PrimaryDBAcces.Close();
					CString Message;
					Message="Read Setup Name according NoSetup\n";
					Message+=e->m_strStateNativeOrigin;
					Message+=e->m_strError;
					ptrApp->StoreOracleError(Message);
					if(ptrApp->LanguageToUse=="FR")
						Message+="\nLECTURE NOM SETUP PROBER IMPOSSIBLE DANS LA BASE ORACLE \n\nARRET DU PROBE";
					else
						Message+="\nUNABLE TO IDENTIFY THE SETUP IN ORACLE \n\nPROBE ABORTED";

					AfxMessageBox(Message,MB_OK |MB_ICONSTOP);
					return ;
				}
				
			}
			//----------------------------------------------

			else if (EGVersion.Find("TEL")==-1)//no setup defined for an EG prober ==> check if there is for TEL
			{
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
					Message="Pas de setup attache a ce produit ...\nVoulez-vous utiliser le setup actuellement charge ?";
				else
					Message="No setup attached to this product ...\nDo you want to use the loaded setup ?";

				if(AfxMessageBox(Message,MB_YESNO)==IDYES)
				{
					ptrApp->PwdLevelRequest=SUSTAININGPWD;
					CPasswordLimites dlgPassword;
					if(dlgPassword.DoModal()!=IDCANCEL)
					{
						ptrApp->DownLoadFlag=FALSE;
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox("ATTENTION : Le probe demarre avec le setup du prober\nPensez a prevenir l'engineering pour mise en reseau du setup",MB_OK);
						else
							AfxMessageBox("ATTENTION : You start the probe with the loaded setup\nRemember to inform engineering to update the network setup",MB_OK);
                    }
					else
					{
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox("Impossible de lancer le Probe ...\nPrevenir l'engineering",MB_OK);
						else
							AfxMessageBox("Unable to start the probe ...\nPlease inform engineering",MB_OK);

						return;
					}

				}
				else
				{
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox("Impossible de lancer le Probe ...\nPrevenir l'engineering",MB_OK);
					else
						AfxMessageBox("Unable to start the probe ...\nPlease inform engineering",MB_OK);
					return;
				}
			}
			else if (EGVersion.Find("TEL")!=-1)//no setup defined for a TEL prober
			{
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("Impossible de lancer le Probe sans setup prober...\nPrevenir l'engineering",MB_OK);
				else
					AfxMessageBox("Unable to start the probe withoutr setup prober ...\nPlease inform engineering",MB_OK);
				return;
			}

        
		}
		else
		{
			ptrApp->DownLoadFlag=FALSE;
		}
*/

		if(ptrApp->Setup_State==TRUE)
		{

			//check if the setup exist in Oracle
			if(ptrApp->ProbeInfo.NoSetup.GetLength()!=0)
			{
				CSetupPrb SetupPrb(&(ptrApp->PrimaryDBAcces));
				if(!GlobalOpenPrimaryDB())
				{
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox("Acces Impossible a la base ORACLE pour identification du setup prober\
						\nImpossible de demarrer le probe !!",MB_OK);
					else
						AfxMessageBox("Unable to access ORACLE DB to identify the setup prober\
						\nPROBE ABORTED !!",MB_OK);

					return ;
				}


				SetupPrb.m_strFilter.Format("NOSETUP = '%s'	AND CODSITE = '%s' AND PADSET = '%s' AND CLEANINGMETHOD = '%s' AND EG_VERSION = '%s' ",
								ptrApp->ProbeInfo.NoSetup,
								ptrApp->ProbeInfo.CodeSite,
								ptrApp->CapConf.PadSetToUse,
								ptrApp->CapConf.CleaningMethod,
								EGVersion);		// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
												// add EGVERSION to manage TEL case ==> Hardcoded TEL for the moment
		
			

				try
				{
					if(!SetupPrb.Open() )
					{
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox( "Impossible de lire le setup prober dans ORACLE...",MB_OK|MB_ICONSTOP);
						else
							AfxMessageBox( "Unable to read the setup prober record in ORACLE ...",MB_OK|MB_ICONSTOP);
						
						ptrApp->PrimaryDBAcces.Close();
						return ;
					}

					//!!23112021:LBs:Because of EG6 & 7 compatibility for Rousset and EKB: If no record found for EG7, retry with EG6
					int RecordCount=SetupPrb.GetRecordCount();
					if(RecordCount==0 && EGVersion.GetAt(0)=='7'
						&&	(ptrApp->ProbeInfo.CodeSite =='R' || ptrApp->ProbeInfo.CodeSite =='E' ) )
					{
						SetupPrb.Close();
						EGVersion = "6";
						SetupPrb.m_strFilter.Format("NOSETUP = '%s'	AND CODSITE = '%s' AND PADSET = '%s' AND CLEANINGMETHOD = '%s' AND EG_VERSION = '%s' ",
												ptrApp->ProbeInfo.NoSetup,
												ptrApp->ProbeInfo.CodeSite,
												ptrApp->CapConf.PadSetToUse,
												ptrApp->CapConf.CleaningMethod,
												EGVersion);

						if(!SetupPrb.Open() )
						{
							if(ptrApp->LanguageToUse=="FR")
								AfxMessageBox( "Impossible de lire le setup prober dans ORACLE...",MB_OK|MB_ICONSTOP);
							else
								AfxMessageBox( "Unable to read the setup prober record in ORACLE ...",MB_OK|MB_ICONSTOP);
							
							ptrApp->PrimaryDBAcces.Close();
							return ;
						}
						RecordCount=SetupPrb.GetRecordCount();
					}

					if(RecordCount!=1)
					{
						SetupPrb.Close();
						ptrApp->PrimaryDBAcces.Close();
						CString Message;
						if(ptrApp->LanguageToUse=="FR")
							Message.Format("Attention : il y a %d record(s) pour le setup %s codesite '%s'\nCleaning Methode = %s - PadsetToUse = %s - EG_VERSION = %s",
									RecordCount,ptrApp->ProbeInfo.NoSetup,
									ptrApp->ProbeInfo.CodeSite,
									ptrApp->CapConf.CleaningMethod,
									ptrApp->CapConf.PadSetToUse,
									EGVersion);
						else
							Message.Format("Attention : there is  %d record(s) for setup %s codesite '%s'\nCleaning Methode = %s - PadsetToUse = %s - EG_VERSION = %s",
									RecordCount,ptrApp->ProbeInfo.NoSetup,
									ptrApp->ProbeInfo.CodeSite,
									ptrApp->CapConf.CleaningMethod,
									ptrApp->CapConf.PadSetToUse,
									EGVersion);

						AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
						return;
					}
					else
					{
						ptrApp->ProbeInfo.SetupProber=SetupPrb.m_PROBERSETUPNAM; //==> This name includes the cleaning method and the PadSet ID
						//read XCoord and YCoord to update SetupInProgress.txt file
						ptrApp->ProbeInfo.X_Step=SetupPrb.m_XSTEP;
						ptrApp->ProbeInfo.Y_Step=SetupPrb.m_YSTEP;
						SetupPrb.Close();
						ptrApp->PrimaryDBAcces.Close();
						ptrApp->DownLoadFlag=TRUE;
					}
				}
				catch( CDBException *e)
				{
					SetupPrb.Close();
					ptrApp->PrimaryDBAcces.Close();
					CString Message;
					Message="Read Setup Name according NoSetup\n";
					Message+=e->m_strStateNativeOrigin;
					Message+=e->m_strError;
					ptrApp->StoreOracleError(Message);
					if(ptrApp->LanguageToUse=="FR")
						Message+="\nLECTURE NOM SETUP PROBER IMPOSSIBLE DANS LA BASE ORACLE \n\nARRET DU PROBE";
					else
						Message+="\nUNABLE TO IDENTIFY THE SETUP IN ORACLE \n\nPROBE ABORTED";

					AfxMessageBox(Message,MB_OK |MB_ICONSTOP);
					return ;
				}
				
			}
			//----------------------------------------------

			else //no setup defined
			{
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
					Message="Pas de setup attache a ce produit ...\nVoulez-vous utiliser le setup actuellement charg� ?";
				else
					Message="No setup attached to this product ...\nDo you want to use the loaded setup ?";

				if(AfxMessageBox(Message,MB_YESNO)==IDYES)
				{
					ptrApp->PwdLevelRequest=SUSTAININGPWD;
					CPasswordLimites dlgPassword;
					if(dlgPassword.DoModal()!=IDCANCEL)
					{
						ptrApp->DownLoadFlag=FALSE;
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox("ATTENTION : Le probe demarre avec le setup du prober\nPensez a prevenir l'engineering pour mise en reseau du setup",MB_OK);
						else
							AfxMessageBox("ATTENTION : You start the probe with the loaded setup\nRemember to inform engineering to update the network setup",MB_OK);
                    }
					else
					{
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox("Impossible de lancer le Probe ...\nPrevenir l'engineering",MB_OK);
						else
							AfxMessageBox("Unable to start the probe ...\nPlease inform engineering",MB_OK);

						return;
					}

				}
				else
				{
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox("Impossible de lancer le Probe ...\nPrevenir l'engineering",MB_OK);
					else
						AfxMessageBox("Unable to start the probe ...\nPlease inform engineering",MB_OK);
					return;
				}
			}

        
		}
		else
		{
			ptrApp->DownLoadFlag=FALSE;
		}



		//Check if the PRBCARD config is stored in Oracle
		if(ptrApp->CapConf.StoredConfig.GetLength()<4)
		{
			CString Message;
			if(ptrApp->LanguageToUse=="FR")
			{
				Message.Format("ATTENTION : Cette carte a pointes est utilisee en production pour la premiere fois");
				Message+="\n\nLe probe doit donc etre lance sous controle engineering pour valider la configuration de la CAP";
			}
			else
			{
				Message.Format("ATTENTION : It is the first use of this probe card");
				Message+="\n\nProbe has to be started by engineering to validate the Probe Card configuration";
			}
			AfxMessageBox(Message,MB_OK);
			

			ptrApp->PwdLevelRequest=SUSTAININGPWD;
			CPasswordLimites dlgPassword;
			if(dlgPassword.DoModal()!=IDOK)
			{
				if(ptrApp->LanguageToUse=="FR")
				{
					AfxMessageBox("Impossible de lancer le probe sans le password\
						\n\nArret du probe !!",MB_OK|MB_ICONEXCLAMATION);
				}
				else
				{
					AfxMessageBox("No way to start the probe without the password\
						\n\nPROBE ABORTED !!",MB_OK|MB_ICONEXCLAMATION);
				}
				return;
			}
		}




		//*************************************************
		// Active a new thread which manage the wafer probe 
		
		if(CreateThread(NULL,									// pointer to thread security attributes  
						0,										// initial thread stack size, in bytes 
						(LPTHREAD_START_ROUTINE) ThreadStartLot,//LPTHREAD_START_ROUTINE lpStartAddress,	// pointer to thread function 
						this,									// argument for new thread 
						CREATE_NEW,								// creation flags 
						&ptrApp->id										// pointer to returned thread identifier 
						)==NULL)

		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Erreur lors de la creation de \"ThreadStartWafer\"",MB_OK,0);
			else
				AfxMessageBox("Error during \"ThreadStartWafer\" creation",MB_OK,0);
			return;
		}
		else
        {
            *ProberStatus=INIT;
            m_StartButton.ShowWindow( SW_HIDE );
			m_Prober_Config.ShowWindow( SW_HIDE );
			m_TesterEngiMode.ShowWindow(SW_HIDE);
			m_TesterEngiMode.ShowWindow(SW_HIDE);



        }

		ptrApp->TransfertBar = new CTransfetBar(NULL);
		ptrApp->TransfertBar->Create(IDD_PROGRESSBAR);
		((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);

	}
				
}

void CProbe::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	int*	 TspStatus=&ptrApp->TspStatus; 
	int*	 ProberStatus=&ptrApp->ProberStatus; 
	
	switch(nIDEvent)
	{
		case WAITSRQ	:	KillTimer(WAITSRQ);
							*TspStatus=PROBERNoAnswer;
							*ProberStatus=TIMEOUT;
							break;
		case ENDOFPROBE :   static BOOL WinState;
							m_activite.EnableWindow( WinState );
							WinState=~WinState;
							break;
	}
	CDialog::OnTimer(nIDEvent);
}

void CProbe::ExecuteCmd(CString Cmd,CString ExpectedResult,__int32 MaxDuration,int ProberType)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	COleVariant vOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	CString* ReceivePrb=&ptrApp->DataFromPrb;
	CString* SendPrb=&ptrApp->DataToPrb;
	CString* Expected=&ptrApp->ExpectedResult;
	int*	 TspStatus=&ptrApp->TspStatus; 
	


	*SendPrb=Cmd;
	//remove old value
	*ReceivePrb="";
	
	//this value is used in GPIBNotify
	*Expected=ExpectedResult;
	
	//fix tsp status and initialize  timeout value before GPIB.write
	if( ExpectedResult.GetLength()>0 )
	{
		*TspStatus= TSPWaitAnswer;
//		if(MaxDuration!=Tnone)
//            SetTimer(WAITSRQ,MaxDuration,NULL);
		ibtmo(m_ud, MaxDuration);
	}


	//-----------------------------
	//Write command into PROBER
	if(Cmd!="")
		//m_GPIB_PROBER.Write((CCWVariant)Cmd);
		ibwrt(m_ud, (char*)(LPCTSTR)Cmd, (long)Cmd.GetLength());
	//-----------------------------------
	
	
	//----------------------------------------------------------------------------
	// write command in the debug window
	
    if(m_Check_Debug.GetCheck())
    {
        CListCtrl* Debug_GPIB = (CListCtrl*)GetDlgItem(IDC_LIST_PROBER_COMMUNICATION);
	    int nItem;
	    nItem=Debug_GPIB->InsertItem( 0,"Tst ==> Prb :");
	    Debug_GPIB->SetItemText( nItem, 1, Cmd );
	    UpdateWindow();
    }
	//-----------------------------------------------------------------------------
	
	//------------------------------------
	// Valid SRQ notify after each command
	// only if answer is expected
	if( ExpectedResult.GetLength()>0 && ProberType==EG_4090)
	{
//			m_GPIB_PROBER.SetNotifyMask(SRQ) ;	//Active SRQ 
//			m_GPIB_PROBER.Notify();

		//!!LBs:TODO: MyGPIBCallBack called this way doesn't compile: To be debugged
		//ibnotify(m_ud, RQS, CProbe::MyGPIBCallBack, NULL);
	}
	else if( ExpectedResult.GetLength()>0 && ProberType==TEL_PRECIO)
	{
		if(ExpectedResult.Find("SRQ")!=-1)
		{
			CString SRQ1="NULL";
			CString SRQ2="NULL";
			SRQ1=ExpectedResult.Mid(3,2);
			SRQ1.MakeLower();
			int Loop=1;

			if(ExpectedResult.Find("+")!=-1)
			{
				SRQ2=ExpectedResult.Mid(9,2);
				SRQ2.MakeLower();
			}

			
			CString OldReceivePrb = "";
			BOOL WaferStart=FALSE;
			do
			{
//				int SrqAns=m_GPIB_PROBER.SerialPoll();
				int SrqAns;
				char SerialPollResponse = '\0';
				ibwait(m_ud, RQS | TIMO);
				if (ibsta & RQS)
				{
					ibrsp( m_ud, &SerialPollResponse );
					SrqAns = (int)SerialPollResponse;
					ReceivePrb->Format("%02x",SrqAns);
					ReceivePrb->MakeLower();

//					TRACE("SRQ received		: 0x%s\n", *ReceivePrb);

					if(m_Check_Debug.GetCheck() && *ReceivePrb!=OldReceivePrb)
					{
						CListCtrl* Debug_GPIB = (CListCtrl*)GetDlgItem(IDC_LIST_PROBER_COMMUNICATION);
						int nItem;
						nItem=Debug_GPIB->InsertItem( 0,"Prb ==> Tst :");
						Debug_GPIB->SetItemText( nItem, 1, *ReceivePrb );
						OldReceivePrb=*ReceivePrb;
						UpdateWindow();
					}
				
					//to stop waiting after SRQ70 if cassette map is not set at YES 
					if( (SRQ1=="70" && *ReceivePrb=="4a") || (SRQ1=="4a" && *ReceivePrb=="46") ) //!!LBs:!!!!WORKAROUND!!! on OPUS: Sometimes while we wait for 4A, we get directly 46
						WaferStart=TRUE;
					else
						WaferStart=FALSE;
				}

			}while(*ReceivePrb!=SRQ1 
				&& WaferStart==FALSE	//to stop waiting after SRQ70 if cassette map is not set at YES 
				&& *ReceivePrb!="62"	//STOP 
				&& *ReceivePrb!="4e"	//Error 
				&& *ReceivePrb!="4b"	//END WAFER
				&& *ReceivePrb!="48"	//END LOT
				&& *ReceivePrb!="5a");	//END LOT

			if(SRQ2!="NULL" && *ReceivePrb!="62" && *ReceivePrb!="4e" && *ReceivePrb!="4b" && *ReceivePrb!="48" && *ReceivePrb!="5a")
			{
			
				OldReceivePrb = "";
				do
				{
//					int SrqAns=m_GPIB_PROBER.SerialPoll();
					int SrqAns;
					char SerialPollResponse = '\0';
					ibwait(m_ud, RQS | TIMO);
					if (ibsta & RQS)
					{
						ibrsp( m_ud, &SerialPollResponse );
						SrqAns = (int)SerialPollResponse;

						ReceivePrb->Format("%02x",SrqAns);
//						TRACE("SRQ received		: 0x%s\n", *ReceivePrb);

						if(m_Check_Debug.GetCheck() && *ReceivePrb!=OldReceivePrb)
						{
							CListCtrl* Debug_GPIB = (CListCtrl*)GetDlgItem(IDC_LIST_PROBER_COMMUNICATION);
							int nItem;
							nItem=Debug_GPIB->InsertItem( 0,"Prb ==> Tst :");
							Debug_GPIB->SetItemText( nItem, 1, *ReceivePrb );
							OldReceivePrb=*ReceivePrb;
							UpdateWindow();
						}
					}
			
				}while(*ReceivePrb!=SRQ2
					&& *ReceivePrb!="62" 	//62 is for a STOP
					&& *ReceivePrb!="4e"	//Error //!!LBs:"4E" changed to "4e" since we have formatted string in lower case
					&& *ReceivePrb!="4b"	//END WAFER
					&& *ReceivePrb!="48"	//END LOT
					&& *ReceivePrb!="5a");	//END LOT
			}
			//Sleep(2000); //!!LBs:Sleep present here in version for OPUS
		}
		else
		{
//			*ReceivePrb = (CCWVariant)m_GPIB_PROBER.Read(vOptional);

			char Buffer[BUFFERSIZE + 1];

			//------------------------------------------------------
			// Read PROBER answer
			ibrd(m_ud, Buffer, BUFFERSIZE);

			Buffer[ibcnt] = '\0';
			//------------------------------------------------------	
			*ReceivePrb = CString(Buffer);
			
			
//			TRACE("DATA Read	: %s\n", *ReceivePrb);
			if(m_Check_Debug.GetCheck())
			{
				CListCtrl* Debug_GPIB = (CListCtrl*)GetDlgItem(IDC_LIST_PROBER_COMMUNICATION);
				int nItem;
				nItem=Debug_GPIB->InsertItem( 0,"Prb ==> Tst :");
				Debug_GPIB->SetItemText( nItem, 1, *ReceivePrb );
				UpdateWindow();
			}

		}
		KillTimer(WAITSRQ);
		*TspStatus=PROBERAnswerOK;
	}
}




BOOL CProbe::init_GPIB(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	//*********
	//init GPIB
//	m_GPIB_PROBER.Reset();
//	m_GPIB_PROBER.Configure();
//	m_GPIB_PROBER.SetExceptionOnError(TRUE);
//	m_GPIB_PROBER.Clear();
//    m_GPIB_PROBER.SerialPoll();
//	m_GPIB_PROBER.SetNotifyMask(0x00) ;	//disable SRQ when the Notify function is called
//    m_GPIB_PROBER.Notify();
//	m_GPIB_PROBER.SetUnaddressing(TRUE);
//    m_GPIB_PROBER.SetEOTMode(TRUE);
//	m_GPIB_PROBER.SetNotifyMask(0x00) ;	//Enable SRQ when the Notify function is called

//	m_GPIB_PROBER.Configure();

//	if(m_GPIB_PROBER.IsOnline()==FALSE)
//	{
//		m_GPIB_PROBER.SetBoardNumber(1);
//		m_GPIB_PROBER.Reset();
//		m_GPIB_PROBER.Configure();
//		m_GPIB_PROBER.SetExceptionOnError(TRUE);
//		m_GPIB_PROBER.Clear();
//		m_GPIB_PROBER.SerialPoll();
//		m_GPIB_PROBER.SetNotifyMask(0x00) ;	//disable SRQ when the Notify function is called
//		m_GPIB_PROBER.Notify();
//		m_GPIB_PROBER.SetUnaddressing(TRUE);
//		m_GPIB_PROBER.SetEOTMode(TRUE);
//		m_GPIB_PROBER.SetNotifyMask(0x00) ;	//Enable SRQ when the Notify function is called

//		m_GPIB_PROBER.Configure();


//	}
//#define BDINDEX					0     // Board Index
//#define PAD_PROBER				1     // Primary address of device
//#define SAD_PROBER				NO_SAD// Secondary address of device
//#define TIMEOUT					T10s  // Timeout value = 10 seconds
//#define EOTMODE					1     // Enable the END message
//#define EOSMODE					0     // Disable the EOS mode


	m_ud = ibdev(0, 1, NO_SAD, T10s, 1, 0);
	if(ibsta & ERR)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Impossible de communiquer avec le Prober\
			\nControler la liaison GPIB!!!",MB_OK);
		else
			AfxMessageBox("Unable to open GPIB communication\
			\nCheck GPIB link (on Dual test station, very often the problem is on the other tester\
			\nSelect the second tester and try to run \"scan for instrument\") !!!",MB_OK);
		return FALSE;
	}	

	ibclr(m_ud);
	if(ibsta & ERR)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Impossible d'initialiser la comm. GPIB",MB_OK);
		else
			AfxMessageBox("Unable to initialize GPIB communication",MB_OK);
		return FALSE;
	}



//	if(m_GPIB_PROBER.IsOnline()==FALSE)


	for(int i=0;i<10;i++)
	{
		//int SrqAns=m_GPIB_PROBER.SerialPoll();
		char SerialPollResponse = '\0';
		ibrsp(m_ud, &SerialPollResponse);
	}

	ibnotify(m_ud, 0, NULL, NULL);

	return TRUE;
	// serial poll is acive on standart
	// notify for SRQ need to be validate each time it is monitored
}

BOOL CProbe::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	this->SetForegroundWindow();
	this->BringWindowToTop( );
	this->CenterWindow(NULL );
	SetWindowPos(&wndTopMost, 0,0,0,0,SWP_NOMOVE |SWP_NOSIZE );
	int*	 ProberStatus=&ptrApp->ProberStatus; 
	*ProberStatus=READY;


	if(ptrApp->ProbeInfo.ProbeInstFormAllowed)
		m_BP_ProbeInstruction.ShowWindow(SW_SHOW);
	else
		m_BP_ProbeInstruction.ShowWindow(SW_HIDE);


	ptrApp->CommentString="";
	if(ptrApp->TimeOutFromPrgm==FALSE)
		ptrApp->TstPrgmTimeOut=TEST_TIMEOUT;
	//--------------------------------------------------
	//display prober/tsp communication in a debug window
	CListCtrl* Debug_GPIB = (CListCtrl*)GetDlgItem(IDC_LIST_PROBER_COMMUNICATION);
	Debug_GPIB->InsertColumn( 0, "Direction");
	Debug_GPIB->SetColumnWidth( 0, 110 );
	

	Debug_GPIB->InsertColumn( 1, "Prober / Tester Communication");
	Debug_GPIB->SetColumnWidth( 1, 300 );
    //disable debug window for tester/prober communication
    m_debug_Window.EnableWindow( FALSE );
	//--------------------------------------------------

	//------------------------
    //init title for waferlist
    m_wafer_liste.InsertColumn( 0, "#Waf");
    m_wafer_liste.SetColumnWidth( 0, 50);
    m_wafer_liste.InsertColumn( 1, "Good");
    m_wafer_liste.SetColumnWidth( 1, 50);
    m_wafer_liste.InsertColumn( 2, "Bad");
    m_wafer_liste.SetColumnWidth( 2, 50);
    m_wafer_liste.InsertColumn( 3, "Yield");
    m_wafer_liste.SetColumnWidth( 3, 50);
    m_wafer_liste.InsertColumn( 4, "07");
    m_wafer_liste.SetColumnWidth( 4, 35);
    m_wafer_liste.InsertColumn( 5, "08");
    m_wafer_liste.SetColumnWidth( 5, 35);
    m_wafer_liste.InsertColumn( 6, "09");
    m_wafer_liste.SetColumnWidth( 6, 35);
    m_wafer_liste.InsertColumn( 7, "10");
    m_wafer_liste.SetColumnWidth( 7, 35);
    m_wafer_liste.InsertColumn( 8, "11");
    m_wafer_liste.SetColumnWidth( 8, 35);

	int OffsetCol=0;
	if(ptrApp->ProbeInfo.RetentionMax!=0)
	{
		OffsetCol=1;
		//Retention = bin 30,31,32
		m_wafer_liste.InsertColumn( 9, "Ret.");
		m_wafer_liste.SetColumnWidth( 9, 40);
	}

	//update specific Bin x,y,z
	for(int i=0;i<3;i++)
	{
		if(ptrApp->ProbeInfo.FollowBin[i][0]!=0)
		{
			CString my_string;
			my_string.Format("Bin %d",ptrApp->ProbeInfo.FollowBin[i][0]);
			m_wafer_liste.InsertColumn( 9+i+OffsetCol, my_string);
			m_wafer_liste.SetColumnWidth( 9+i+OffsetCol, 45);
		}
	}

    //init the list with the wafers selected
   	int Item=0;
    do
    {
        CString Num;
        Num.Format("%02d",ptrApp->ProbeInfo.Waferlist[Item]);
	    m_wafer_liste.InsertItem( Item,Num);
	    Item++;
    }while(ptrApp->ProbeInfo.Waferlist[Item]!=0 && Item<25);
	//------------------------

   
   	CFont my_font;
    // Construct it, then initialize
    my_font.CreateFont( -14/* nHeight*/,
						0/*int nWidth*/,
						0/*int nEscapement*/,
						180/*int nOrientation*/,
						FW_BOLD/*int nWeight*/,
						0/*BYTE bItalic*/,
						0/*BYTE bUnderline*/,
						0/*BYTE cStrikeOut*/,
						DEFAULT_CHARSET/*BYTE nCharSet*/,
						OUT_CHARACTER_PRECIS/*BYTE nOutPrecision*/,
						CLIP_DEFAULT_PRECIS/*BYTE nClipPrecision*/,
						DRAFT_QUALITY/*BYTE nQuality*/,
						FF_ROMAN/*BYTE nPitchAndFamily*/,
						NULL/*LPCTSTR lpszFacename*/ );

     
    //init struct for binning view
    m_bin_DUT01.InsertItem( 0,"");
    m_bin_DUT02.InsertItem( 0,"");
    m_bin_DUT03.InsertItem( 0,"");
    m_bin_DUT04.InsertItem( 0,"");
    m_bin_DUT05.InsertItem( 0,"");
    m_bin_DUT06.InsertItem( 0,"");
    m_bin_DUT07.InsertItem( 0,"");
    m_bin_DUT08.InsertItem( 0,"");
    m_bin_DUT09.InsertItem( 0,"");
    m_bin_DUT10.InsertItem( 0,"");
    m_bin_DUT11.InsertItem( 0,"");
    m_bin_DUT12.InsertItem( 0,"");
    m_bin_DUT13.InsertItem( 0,"");
    m_bin_DUT14.InsertItem( 0,"");
    m_bin_DUT15.InsertItem( 0,"");
    m_bin_DUT16.InsertItem( 0,"");

    
    m_bin_DUT01.SetFont( &my_font, TRUE);
    m_bin_DUT02.SetFont( &my_font, TRUE);
    m_bin_DUT03.SetFont( &my_font, TRUE);
    m_bin_DUT04.SetFont( &my_font, TRUE);
    m_bin_DUT05.SetFont( &my_font, TRUE);
    m_bin_DUT06.SetFont( &my_font, TRUE);
    m_bin_DUT07.SetFont( &my_font, TRUE);
    m_bin_DUT08.SetFont( &my_font, TRUE);
    m_bin_DUT09.SetFont( &my_font, TRUE);
    m_bin_DUT10.SetFont( &my_font, TRUE);
    m_bin_DUT11.SetFont( &my_font, TRUE);
    m_bin_DUT12.SetFont( &my_font, TRUE);
    m_bin_DUT13.SetFont( &my_font, TRUE);
    m_bin_DUT14.SetFont( &my_font, TRUE);
    m_bin_DUT15.SetFont( &my_font, TRUE);
    m_bin_DUT16.SetFont( &my_font, TRUE);
    
    //init product & hardware info
    m_ProgramName.SetWindowText(ptrApp->ProbeInfo.Program.Left(ptrApp->ProbeInfo.Program.GetLength()-4));
    m_ProgramName.SetFont( &my_font, TRUE );

	m_Produit.SetWindowText(ptrApp->ProbeInfo.Produit);
    m_Produit.SetFont(&my_font,TRUE);
	m_Revision.SetWindowText(ptrApp->ProbeInfo.Revision);
    m_Revision.SetFont(&my_font,TRUE);
    m_Orientation.SetWindowText(ptrApp->CapConf.Orientation);
    m_Orientation.SetFont(&my_font,TRUE);
	m_TabNumber.SetWindowText(ptrApp->ProbeInfo.TabNumber);
	m_TabNumber.SetFont(&my_font,TRUE);

	CString temp;
	if(ptrApp->TesterTypNam!="MAV_GT" && ptrApp->TesterTypNam!="MAV_HD" && ptrApp->TesterTypNam!="J800")
	{
		if(ptrApp->ProbeInfo.NbrTester > 1)
			temp.Format("%s-%d & %d",ptrApp->ProbeInfo.LDBDName,ptrApp->ProbeInfo.LDBDNo,ptrApp->ProbeInfo.SlaveLDBDNo);
		else
			temp.Format("%s-%d",ptrApp->ProbeInfo.LDBDName,ptrApp->ProbeInfo.LDBDNo);
    
		m_LDBD.SetWindowText(temp);
		m_LDBD.SetFont(&my_font,TRUE);

		temp.Format("%s-%d",ptrApp->ProbeInfo.CableName,ptrApp->ProbeInfo.CableNo);
		m_Cable.SetWindowText(temp);
		m_Cable.SetFont(&my_font,TRUE);
	}
	else
	{
		ptrApp->ProbeInfo.LDBDName="";
		ptrApp->ProbeInfo.LDBDNo=-1;
		ptrApp->ProbeInfo.SlaveLDBDNo=-1;
		ptrApp->ProbeInfo.CableName="";
		ptrApp->ProbeInfo.CableNo=-1;

		m_LDBD.ShowWindow(SW_HIDE);
		m_Cable.ShowWindow(SW_HIDE);
	}


    m_Fab.SetWindowText(ptrApp->ProbeInfo.Fab);
	m_Fab.SetFont(&my_font,TRUE);
    m_Code.SetWindowText(ptrApp->ProbeInfo.Code);
	m_Code.SetFont(&my_font,TRUE);
    m_CAP.SetWindowText(ptrApp->ProbeInfo.CAP);
    m_CAP.SetFont(&my_font,TRUE);
    m_Lot.SetWindowText(ptrApp->ProbeInfo.Lot);
    m_Lot.SetFont(&my_font,TRUE);
    
    
    CString LimitValue;
    LimitValue.Format("%d",ptrApp->ProbeInfo.Potential);
    m_Potentiel.SetWindowText(LimitValue);
    m_Potentiel.SetFont(&my_font,TRUE);
    
    m_PROBE.SetWindowText(ptrApp->ProbeInfo.ProbeOracle);
    m_PROBE.SetFont(&my_font,TRUE);
    LimitValue.Format("%d",ptrApp->ProbeInfo.YieldMini);
    m_yield_mini.SetWindowText(LimitValue);
    LimitValue.Format("%d",ptrApp->ProbeInfo.RetentionMax);
    if(ptrApp->ProbeInfo.RetentionMax!=0)
		m_Retention.SetWindowText(LimitValue);
	else
		m_Retention.SetWindowText("...");

    LimitValue.Format("%d",ptrApp->ProbeInfo.OpenMax);
    m_OpenMax.SetWindowText(LimitValue);
    LimitValue.Format("%d",ptrApp->ProbeInfo.ShortMax);
    m_ShortMax.SetWindowText(LimitValue);
    LimitValue.Format("%d",ptrApp->ProbeInfo.LeakageMax);
    m_LeakageMax.SetWindowText(LimitValue);

    
    LimitValue.Format("%d",ptrApp->ProbeInfo.MaxOpenPerSite);
    m_Open_Per_Site.SetWindowText(LimitValue);
    
    LimitValue.Format("%d",ptrApp->ProbeInfo.MaxFailPerSite);
    m_Max_Fail_Per_Site.SetWindowText(LimitValue);
    
    LimitValue.Format("%d",ptrApp->ProbeInfo.MaxDiffPerSite);
    m_Diff.SetWindowText(LimitValue);
    
    
    my_font.Detach();
    my_font.DeleteObject( );

    m_Check_Debug.SetCheck(0);
    m_Check_Arret_Fin_Wafer.SetCheck(0);

    CString NumBin;
    CString Title;
    if(ptrApp->ProbeInfo.FollowBin[0][0]!=0)
    {
        NumBin.Format("%d",ptrApp->ProbeInfo.FollowBin[0][0]);
        Title="BIN ";
        Title+=NumBin;
        m_Caption_bin_x.SetWindowText(Title);
        LimitValue.Format("%d",ptrApp->ProbeInfo.FollowBin[0][1]);
        m_bin_x.SetWindowText(LimitValue);
    }
    else
    {
        m_Caption_bin_x.SetWindowText("...");
        m_bin_x.SetWindowText("...");
    }

    if(ptrApp->ProbeInfo.FollowBin[1][0]!=0)
    {
        NumBin.Format("%d",ptrApp->ProbeInfo.FollowBin[1][0]);
        Title="BIN ";
        Title+=NumBin;
        m_Caption_bin_y.SetWindowText(Title);
        LimitValue.Format("%d",ptrApp->ProbeInfo.FollowBin[1][1]);
        m_bin_y.SetWindowText(LimitValue);
    }
    else
    {
        m_Caption_bin_y.SetWindowText("...");
        m_bin_y.SetWindowText("...");
    }

    
    if(ptrApp->ProbeInfo.FollowBin[2][0]!=0)
    {
        NumBin.Format("%d",ptrApp->ProbeInfo.FollowBin[2][0]);
        Title="BIN ";
        Title+=NumBin;
        m_Caption_bin_z.SetWindowText(Title);
        LimitValue.Format("%d",ptrApp->ProbeInfo.FollowBin[2][1]);
        m_bin_z.SetWindowText(LimitValue);
    }
    else
    {
        m_Caption_bin_z.SetWindowText("...");
        m_bin_z.SetWindowText("...");
    }

    //prober config
	ptrApp->OCR_State=TRUE;
	ptrApp->PMI_State=FALSE;		//cannot be used on PRECIO
	ptrApp->Setup_State=TRUE;
	ptrApp->CheckCapState=TRUE;
	ptrApp->ManuelAbort=FALSE;
	ptrApp->ProbeInfo.SetupRecipeSelected=-1; //==> no setup recipe selection ==> optimized will be used if available



	//init window informations according language choice
	CStatic* Text_info_probe			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_INFORMATIONS_PROBE);
	CStatic* Text_Produit				=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_PRODUIT);
	CStatic* Text_Revision				=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_REVISION);
	CStatic* Text_Potentiel				=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_POTENTIEL);
	CStatic* Text_Materiel				=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_MATERIEL);
	CStatic* Text_CAP					=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_CAP);
	CStatic* Text_Cond_Arret			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_CONDITION_ARRET);
	CStatic* Text_Limite_Open			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_LIMITE_OPEN);
	CStatic* Text_Limite_Fail			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_LIMITE_FAIL);
	CStatic* Text_Arret_Fin_Probe		=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_SEUIL_ARRET_FIN_PROBE);
	CStatic* Text_Surveillance_Bin		=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_SURVEILLANCE_BIN);
	CStatic* Text_Tps_de_Test			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_TPS_DE_TEST);
	CStatic* Text_Dernier_Test			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_DERNIER_TEST);
	CStatic* Text_Waf_En_Cours_Depuis	=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_WAF_EN_COURS_DEPUIS);
	CStatic* Text_Prgm_De_Test			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_PRGM_DE_TEST);
	CStatic* Text_Activite				=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_STATIC_ACTICITE);
	CStatic* Text_Check_arret			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_CHECK_ARRET_FIN_WAFER);
	CStatic* Text_BP_arret				=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_ARRET_PROBE);
	CStatic* Text_BP_continue			=(CStatic*)((CProbe*)this)->GetDlgItem(IDC_CONTINUER);

	
	             
	if(ptrApp->LanguageToUse=="FR")
	{
		Text_info_probe->SetWindowText("INFORMATIONS PRODUIT");		
		Text_Produit->SetWindowText("Produit :");				
		Text_Revision->SetWindowText("R�vision :");
		Text_Potentiel->SetWindowText("Potentiel :");
		Text_Materiel->SetWindowText("MATERIEL");
		Text_CAP->SetWindowText("CAP :");		
		Text_Cond_Arret->SetWindowText("Conditions d'arr�t du probe");			
		Text_Limite_Open->SetWindowText("Limite d'open consecutifs par site :");			
		Text_Limite_Fail->SetWindowText("Limite de fail consecutifs par site :");			
		Text_Arret_Fin_Probe->SetWindowText("Limites d'arret en fin de Wafer");		
		Text_Surveillance_Bin->SetWindowText("Surveillance des  bins :");		
		Text_Tps_de_Test->SetWindowText("Temps de test");			
		Text_Dernier_Test->SetWindowText("Dernier Test :");			
		Text_Waf_En_Cours_Depuis->SetWindowText("Wafer en cours depuis :");
		Text_Prgm_De_Test->SetWindowText("Programme de test");			
		Text_Activite->SetWindowText("Activit�");	
		Text_Check_arret->SetWindowText("Arret fin wafer");

		Text_BP_arret->SetWindowText("ABANDON");	
		Text_BP_continue->SetWindowText("CONTINUER");
	}
	else
	{
		Text_info_probe->SetWindowText("PRODUCT INFORMATIONS");		
		Text_Produit->SetWindowText("Product :");				
		Text_Revision->SetWindowText("Revision :");
		Text_Potentiel->SetWindowText("Potential :");
		Text_Materiel->SetWindowText("HARDWARE");
		Text_CAP->SetWindowText("PrbCard :");		
		Text_Cond_Arret->SetWindowText("Stop conditions ");			
		Text_Limite_Open->SetWindowText("Max consecutive OPENS per site :");			
		Text_Limite_Fail->SetWindowText("Max consecutive FAILS per site:");			
		Text_Arret_Fin_Probe->SetWindowText("Stop conditions after each wafer");		
		Text_Surveillance_Bin->SetWindowText("Specifics bins to follow :");		
		Text_Tps_de_Test->SetWindowText("Test Time");			
		Text_Dernier_Test->SetWindowText("Last Test :");			
		Text_Waf_En_Cours_Depuis->SetWindowText("Wafer in progress since :");
		Text_Prgm_De_Test->SetWindowText("Test Program");			
		Text_Activite->SetWindowText("Activity Window");
		Text_Check_arret->SetWindowText("Stop required at the end of the wafer");
		Text_BP_arret->SetWindowText("ABORT");	
		Text_BP_continue->SetWindowText("CONTINUE");

	}
	    
	m_ShowBinning.EnableWindow(FALSE);
	m_Rework_Button.ShowWindow(SW_HIDE);

	if(ptrApp->EngiModeAllowed)
		m_TesterEngiMode.ShowWindow(SW_SHOW);
	else
		m_TesterEngiMode.ShowWindow(SW_HIDE);
		
	if(ptrApp->ProbeInfo.ModeEngi==TRUE)
		m_TesterEngiMode.SetCheck(1);
	else
		m_TesterEngiMode.SetCheck(0);

	          
	OffsetSiteCap.RemoveAll();

//to remove !!!!!!!!!!!!!!!!!!!!!!!!!!!

/*
OffsetSiteCap.Add(CPoint(0,0));
OffsetSiteCap.Add(CPoint(0,1));
OffsetSiteCap.Add(CPoint(1,0));
OffsetSiteCap.Add(CPoint(1,1));
OffsetSiteCap.Add(CPoint(2,0));
OffsetSiteCap.Add(CPoint(2,1));
OffsetSiteCap.Add(CPoint(3,0));
OffsetSiteCap.Add(CPoint(3,1));
OffsetSiteCap.Add(CPoint(4,0));
OffsetSiteCap.Add(CPoint(4,1));
OffsetSiteCap.Add(CPoint(5,0));
OffsetSiteCap.Add(CPoint(5,1));
OffsetSiteCap.Add(CPoint(6,0));
OffsetSiteCap.Add(CPoint(6,1));
OffsetSiteCap.Add(CPoint(7,0));
OffsetSiteCap.Add(CPoint(7,1));
OffsetSiteCap.Add(CPoint(8,0));
OffsetSiteCap.Add(CPoint(8,1));
OffsetSiteCap.Add(CPoint(9,0));
OffsetSiteCap.Add(CPoint(9,1));
OffsetSiteCap.Add(CPoint(10,0));
OffsetSiteCap.Add(CPoint(10,1));
OffsetSiteCap.Add(CPoint(11,0));
OffsetSiteCap.Add(CPoint(11,1));
OffsetSiteCap.Add(CPoint(12,0));
OffsetSiteCap.Add(CPoint(12,1));
OffsetSiteCap.Add(CPoint(13,0));
OffsetSiteCap.Add(CPoint(13,1));
OffsetSiteCap.Add(CPoint(14,0));
OffsetSiteCap.Add(CPoint(14,1));
OffsetSiteCap.Add(CPoint(15,0));
OffsetSiteCap.Add(CPoint(15,1));


*/

//
	ptrApp->ACME_Transfer=TRUE;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CProbe::OnContinuer() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	int*	 ProberStatus=&ptrApp->ProberStatus;
	*ProberStatus=CONTINUE;

	CButton* BP_Continuer	=(CButton*)GetDlgItem(IDC_CONTINUER);
	CButton* BP_Arret		=(CButton*)GetDlgItem(IDC_ARRET_PROBE);

	BP_Continuer->ShowWindow( SW_HIDE);
	m_Rework_Button.ShowWindow(SW_HIDE);	
	BP_Arret->ShowWindow( SW_HIDE);
	m_TesterEngiMode.ShowWindow(SW_HIDE);

    if(ResumeThread(ptrApp->HandleThreadProbe)== 0xFFFFFFFF)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Impossible de red�marrer le programme !!!",MB_OK);
		else
			AfxMessageBox("Unabable to restart the TSP !!!",MB_OK);

		*ProberStatus=ARRET;
	}
    
	    

}

void CProbe::OnArretProbe() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	int*	 ProberStatus=&ptrApp->ProberStatus;
	
	
	if(ptrApp->ProberStatus==CONTINUE)
		return;
		
	CButton* BP_Continuer	=(CButton*)GetDlgItem(IDC_CONTINUER);
	CButton* BP_Arret		=(CButton*)GetDlgItem(IDC_ARRET_PROBE);
	CButton* BP_Rework		=(CButton*)GetDlgItem(IDC_BUTTON_REWORK);

	BP_Continuer->ShowWindow( SW_HIDE);
	BP_Rework->ShowWindow(SW_HIDE);
	BP_Arret->ShowWindow( SW_HIDE);

	if(ResumeThread(ptrApp->HandleThreadProbe)== 0xFFFFFFFF)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Impossible de red�marrer le programme !!!",MB_OK);
		else
			AfxMessageBox("Unabable to restart the TSP !!!",MB_OK);

		*ProberStatus=ARRET;
	}
    else
    	*ProberStatus=ARRET;
	ptrApp->ManuelAbort=TRUE;
	
}

void CProbe::UpdateBinningView(int DUT[MAX_NB_DUT])
{

    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	int NbDUT=ptrApp->ProbeInfo.NbDUT;
    int NumDut=0;
    
    CString sBin;

    do
    {
        COLORREF color;
        if (DUT[NumDut]>=1&&DUT[NumDut]<=6) color=0x0000FF00;
        else if (DUT[NumDut]>=7&&DUT[NumDut]<=255) color=0x000000FF;
        else color=0x007F7F7F;

        if(DUT[NumDut]!=0) sBin.Format(" %d",DUT[NumDut]);
        else sBin="...";



		if(ptrApp->m_pModeless!=NULL)
		{
			ptrApp->BinArray[NumDut].SetBkColor( color);
			ptrApp->BinArray[NumDut].SetTextBkColor(color);
			ptrApp->BinArray[NumDut].SetItemText( 0, 0, sBin);
		//	ptrApp->BinArray[NumDut].UpdateData(TRUE);
			
		}

/*        switch(NumDut)
        {
            case 0 :    m_bin_DUT01.SetBkColor( color);
                        m_bin_DUT01.SetTextBkColor(color);
                        m_bin_DUT01.SetItemText( 0, 0, sBin);
                        break;
            case 1 :    m_bin_DUT02.SetBkColor( color);
                        m_bin_DUT02.SetTextBkColor(color);
                        m_bin_DUT02.SetItemText( 0, 0, sBin);
                        break;
            case 2 :    m_bin_DUT03.SetBkColor( color);
                        m_bin_DUT03.SetTextBkColor(color);
                        m_bin_DUT03.SetItemText( 0, 0, sBin);
                        break;
            case 3 :    m_bin_DUT04.SetBkColor( color);
                        m_bin_DUT04.SetTextBkColor(color);
                        m_bin_DUT04.SetItemText( 0, 0, sBin);
                        break;
            case 4 :    m_bin_DUT05.SetBkColor( color);
                        m_bin_DUT05.SetTextBkColor(color);
                        m_bin_DUT05.SetItemText( 0, 0, sBin);
                        break;
            case 5 :    m_bin_DUT06.SetBkColor( color);
                        m_bin_DUT06.SetTextBkColor(color);
                        m_bin_DUT06.SetItemText( 0, 0, sBin);
                        break;
            case 6 :    m_bin_DUT07.SetBkColor( color);
                        m_bin_DUT07.SetTextBkColor(color);
                        m_bin_DUT07.SetItemText( 0, 0, sBin);
                        break;
            case 7 :    m_bin_DUT08.SetBkColor( color);
                        m_bin_DUT08.SetTextBkColor(color);
                        m_bin_DUT08.SetItemText( 0, 0, sBin);
                        break;
            case 8 :    m_bin_DUT09.SetBkColor( color);
                        m_bin_DUT09.SetTextBkColor(color);
                        m_bin_DUT09.SetItemText( 0, 0, sBin);
                        break;
            case 9 :    m_bin_DUT10.SetBkColor( color);
                        m_bin_DUT10.SetTextBkColor(color);
                        m_bin_DUT10.SetItemText( 0, 0, sBin);
                        break;
            case 10:    m_bin_DUT11.SetBkColor( color);
                        m_bin_DUT11.SetTextBkColor(color);
                        m_bin_DUT11.SetItemText( 0, 0, sBin);
                        break;
            case 11:    m_bin_DUT12.SetBkColor( color);
                        m_bin_DUT12.SetTextBkColor(color);
                        m_bin_DUT12.SetItemText( 0, 0, sBin);
                        break;
            case 12:    m_bin_DUT13.SetBkColor( color);
                        m_bin_DUT13.SetTextBkColor(color);
                        m_bin_DUT13.SetItemText( 0, 0, sBin);
                        break;
            case 13:    m_bin_DUT14.SetBkColor( color);
                        m_bin_DUT14.SetTextBkColor(color);
                        m_bin_DUT14.SetItemText( 0, 0, sBin);
                        break;
            case 14:    m_bin_DUT15.SetBkColor( color);
                        m_bin_DUT15.SetTextBkColor(color);
                        m_bin_DUT15.SetItemText( 0, 0, sBin);
                        break;
            case 15:    m_bin_DUT16.SetBkColor( color);
                        m_bin_DUT16.SetTextBkColor(color);
                        m_bin_DUT16.SetItemText( 0, 0, sBin);
                        break;


        }
		*/
        NumDut++;
    }while(NumDut<NbDUT);

}

void CProbe::OnOK() 
{
	// TODO: Add extra validation here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	


	//to remove
 /*   int DUT[MAX_NB_DUT];
    DUT[0]=rand()%255;
    DUT[1]=rand()%255;
    DUT[2]=rand()%255;
    DUT[3]=rand()%255;
    DUT[4]=rand()%255;
    DUT[5]=rand()%255;
    DUT[6]=0;
    DUT[7]=rand()%255;
    DUT[8]=rand()%255;
    DUT[9]=rand()%255;
    DUT[10]=rand()%255;
    DUT[11]=rand()%255;
    DUT[12]=rand()%255;
    DUT[13]=rand()%255;
    DUT[14]=0;
    DUT[15]=rand()%255;
    
	ptrApp->ProbeInfo.NbDUT=16;
//	int NbDUT=ptrApp->ProbeInfo.NbDUT;
//    int i;
//    for(i=1;i<=NbDUT;i++)
//    DUT[i]=rand()%255;
//    for(i=NbDUT+1;i<=32;i++)
//    DUT[i]=0;
    

    UpdateBinningView(DUT);
	UpdateWaferInfo( DUT);	
	m_ShowBinning.EnableWindow(TRUE);
	return;
    //------------------

*/

	
	if(ptrApp->ThreadStoreOracleRunning==TRUE)
    {
        if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Pour quitter proprement, le transfert doit etre termine\n==> Clicker sur OK et attendre la fin du transfert",MB_OK,0);
        else
			AfxMessageBox("Wait the end of the transfer in Oracle Before to quit",MB_OK,0);
			
		return;
    }


    if(ptrApp->ProberStatus!=ARRET&&ptrApp->ProberStatus!=READY&&ptrApp->ProberStatus!=INIT&&ptrApp->ProberStatus!=FINWAFER)
    {
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Pour quitter proprement, le probe en cours doit �tre arr�t�\n==> Mettre le Prober en pause et arreter le probe",MB_OK,0);
		else
			AfxMessageBox("Probe must be stopped to quit\n==> Place the prober in PAUSE and STOP the probe",MB_OK,0);
		return;
    }
	UINT uExitCode=0;

	if(ptrApp->EngiModeAllowed)
	{
		char SendTst[20];
		strcpy(SendTst,"UNLOAD ");
		DWORD nbByteWrt;

		WriteFile(  ptrApp->hpipe,  // handle to file to write to
					SendTst,        // pointer to data to write to file
					strlen(SendTst),// number of bytes to write
					&nbByteWrt,		// pointer to number of bytes written
					NULL			// pointer to structure for overlapped I/O
				 );

		SetEvent(ptrApp->hvt_start);
//		Sleep(3000);
	}


	if(WaitForSingleObject(ptrApp->pi.hProcess, 15000) == WAIT_TIMEOUT)
	{
		//UI/TX didn't close after timeout: Terminate it
		TerminateProcess(	ptrApp->pi.hProcess,	// handle to the process 
							uExitCode 	// exit code for the process  
						);
	}

	if(ptrApp->LanguageToUse=="FR")
		AfxMessageBox("Arret du Probe...\n",MB_OK|MB_ICONSTOP);
	else
		AfxMessageBox("PROBE ABORTED...\n",MB_OK|MB_ICONSTOP);

	if(ptrApp->HardWareID.StationID.GetLength()>1)
		UpdateStationStatus((HWND)this,"IDLE");


	if(ptrApp->TransfertBar!=NULL)
		((CTransfetBar*)ptrApp->TransfertBar)->DestroyWindow();


	CDialog::OnOK();
}

void CProbe::OnCheckDebug() 
{
	// TODO: Add your control notification handler code here
	if(m_Check_Debug.GetCheck())
       m_debug_Window.EnableWindow( TRUE );
    else
       m_debug_Window.EnableWindow( FALSE );
}

void CProbe::OnCheckArretFinWafer() 
{
	// TODO: Add your control notification handler code here
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    
    
    if(m_Check_Arret_Fin_Wafer.GetCheck()==1)
    {
        CArretFinWafer dlg;
	    dlg.DoModal();
    }
    else
        ptrApp->MessageArretFinWafer="";
 
}

BOOL CProbe::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	if(ptrApp->TransfertBar!=NULL)
		((CTransfetBar*)ptrApp->TransfertBar)->DestroyWindow();
	//if(ptrApp->HardWareID.StationID.GetLength()>1)
	//	UpdateStationStatus((HWND)this,"IDLE");
//	m_GPIB_PROBER.Reset();
	ibonl(m_ud, 0);

	return CDialog::DestroyWindow();
}

void CProbe::UpdateWaferInfo(int DUT[MAX_NB_DUT])
{
	
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//static ==> initialized at 0 at the beginning of the prgm
	int binresult;
	BOOL AllFail=TRUE;
	BOOL AllOpen=TRUE;

	int CountDieOnBestSite=0;

	for(int i=0;i<ptrApp->ProbeInfo.NbDUT;i++)
	{
		if(DUT[i]>0&&DUT[i]<=6)
		{
			ResultWafInProgress.nb_Good[i]++;
			binresult=GOOD;
		}
		else if(DUT[i]>6&&DUT[i]<NB_BIN)
		{
			ResultWafInProgress.nb_Fail[i]++;
			binresult=DUT[i];
            if(DUT[i]>=30&&DUT[i]<=32)
                binresult=RETENTION;
            else if(DUT[i]==7||DUT[i]==8)
                binresult=LEAK;
		}
		else
			binresult=NOT_TESTED;


		switch(binresult)
		{
			case GOOD		:	ResultWafInProgress.GoodPerSite[i]++;
								ResultWafInProgress.OpenPerSite[i]=0;
								ResultWafInProgress.FailPerSite[i]=0;
								AllFail=FALSE;
								AllOpen=FALSE;
								break;
			case OPEN		:	ResultWafInProgress.Open++;
                                ResultWafInProgress.OpenPerSite[i]++;
								ResultWafInProgress.FailPerSite[i]++;
								break;
            case LEAK		:	ResultWafInProgress.Leakage++;
								ResultWafInProgress.FailPerSite[i]++;
								AllOpen=FALSE;
								break;
            case SHORT		:	ResultWafInProgress.Short++;
								ResultWafInProgress.FailPerSite[i]++;
								AllOpen=FALSE;
								break;
            case RETENTION	:	ResultWafInProgress.Retention++;
								ResultWafInProgress.FailPerSite[i]++;
								AllOpen=FALSE;
								break;
			case NOT_TESTED	:   break;
			default			:	ResultWafInProgress.FailPerSite[i]++;
								ResultWafInProgress.OpenPerSite[i]=0;
								AllOpen=FALSE;
								break;

		}

		if(DUT[i]== ResultWafInProgress.SpecificBin[0][0])
		{
			ResultWafInProgress.SpecificBin[0][1]++;
			AllOpen=FALSE;
		}
		
		else if(DUT[i]== ResultWafInProgress.SpecificBin[1][0])
		{
			ResultWafInProgress.SpecificBin[1][1]++;
			AllOpen=FALSE;
		}
		else if(DUT[i]== ResultWafInProgress.SpecificBin[2][0])
		{
			ResultWafInProgress.SpecificBin[2][1]++;
			AllOpen=FALSE;
		}

        double yield;
        CString s_yield;
		CString s_pass;

        if( (ResultWafInProgress.nb_Good[i]+ResultWafInProgress.nb_Fail[i])!=0)
        {
            yield=ResultWafInProgress.nb_Good[i]*100.0/(ResultWafInProgress.nb_Good[i]+ResultWafInProgress.nb_Fail[i]);
            s_yield.Format("%2.1f",yield);
			s_yield+="%";
			s_pass.Format("%d",ResultWafInProgress.nb_Good[i]);
        }
        else
            s_yield="0.0%";

        
		if(ptrApp->m_pModeless!=NULL)
		{
			ptrApp->YieldArray[i].SetWindowText(s_yield);
			ptrApp->PassArray[i].SetWindowText(s_pass);
			ptrApp->YieldArray[i].SetBackgroundColor(FALSE,0xFFFFFF);;
//			ptrApp->PassArray[i].SetBackgroundColor(FALSE,0xFFFFFF);;
		}
		
		if(ResultWafInProgress.GoodPerSite[i]>CountDieOnBestSite)
			CountDieOnBestSite=ResultWafInProgress.GoodPerSite[i];

	}
	
	if(AllOpen==TRUE)
		ResultWafInProgress.OpenGlobal++;
	else
		ResultWafInProgress.OpenGlobal=0;

	if(AllFail==TRUE)
		ResultWafInProgress.FailGlobal++;
	else
		ResultWafInProgress.FailGlobal=0;
		





	double result;
	CString my_string;

	//update good
	int TotalGoodDie=0;
    for(i=0;i<ptrApp->ProbeInfo.NbDUT;i++)
    {
		TotalGoodDie+=ResultWafInProgress.nb_Good[i];
    }
	my_string.Format("%d",TotalGoodDie);
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 1 ,my_string);

	//update bad
	int TotalFailDie=0;
    for(i=0;i<ptrApp->ProbeInfo.NbDUT;i++)
    {
		TotalFailDie+=ResultWafInProgress.nb_Fail[i];
    }
	my_string.Format("%d",TotalFailDie);
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 2 ,my_string);
	//update yield
	if(ptrApp->ProbeInfo.Tested!=0)
	{	result=(double)TotalGoodDie/ptrApp->ProbeInfo.Tested*100.0;
		my_string.Format("%5.2f",result);
	}
	else
		my_string="0.0%";
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 3 ,my_string);

	//update 07
	my_string.Format("%d",AllBin[7]);
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 4 ,my_string);

	//update 08
	my_string.Format("%d",AllBin[8]);
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 5 ,my_string);

	//update 09
	my_string.Format("%d",AllBin[9]);
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 6 ,my_string);

	//update 10
	my_string.Format("%d",AllBin[10]);
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 7 ,my_string);

	//update 11
	my_string.Format("%d",AllBin[11]);
	m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 8 ,my_string);

	int OffsetCol=0;
	if(ptrApp->ProbeInfo.RetentionMax>0)
	{
		OffsetCol=1;
		//Retention = bin 30, bin 31, bin 32
        int ret;
        ret = AllBin[30]+AllBin[31]+AllBin[32];
		my_string.Format("%d",ret);
		m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 9 ,my_string);
	}
	
  
	//update specific Bin x,y,z
	for(i=0;i<3;i++)
	{
		if(ptrApp->ProbeInfo.FollowBin[i][0]!=0)
		{
			my_string.Format("%d",ResultWafInProgress.SpecificBin[i][1]);
			m_wafer_liste.SetItemText( ptrApp->ProbeInfo.IndexWaferInProgress, 9+i+OffsetCol ,my_string);
		}
	}
	
	//check limits
	CString Message,AlarmMess="";
	BOOL PbLimit=FALSE;
	for (i=0;i<ptrApp->ProbeInfo.NbDUT;i++)
	{
		if(ResultWafInProgress.OpenPerSite[i]>=ptrApp->ProbeInfo.MaxOpenPerSite)
		{
			if(ptrApp->LanguageToUse=="FR")
				Message.Format("Trop d'OPEN sur le site %d\n",i);
			else
				Message.Format("Too much OPEN on  site %d\n",i);
			AlarmMess+=Message;
			PbLimit=TRUE;

		}

		if(ResultWafInProgress.FailPerSite[i]>=ptrApp->ProbeInfo.MaxFailPerSite)
		{
			if(ptrApp->LanguageToUse=="FR")
				Message.Format("Trop de FAIL sur le site %d\n",i);
			else
				Message.Format("Too much FAIL on  site %d\n",i);
			AlarmMess+=Message;
			PbLimit=TRUE;

		}

		if(ptrApp->m_pModeless!=NULL)
		{
			if(ResultWafInProgress.GoodPerSite[i]<=(CountDieOnBestSite-ptrApp->ProbeInfo.MaxDiffPerSite))
			{
					ptrApp->YieldArray[i].SetBackgroundColor(FALSE,0x0083ECFF);;
			}
		}

	}

	if(ResultWafInProgress.OpenGlobal>=ptrApp->ProbeInfo.MaxOpenGlobal)
	{
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("Trop d'OPEN consecutifs sur tous les sites\n");
		else
			Message.Format("Too much consecutive OPEN \n");
		AlarmMess+=Message;
		PbLimit=TRUE;
	}
	
	if(ResultWafInProgress.FailGlobal>=ptrApp->ProbeInfo.MaxFailGlobal)
	{
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("Trop de FAIL consecutifs sur tous les sites\n");
		else
			Message.Format("Too much consecutive FAIL \n");
		AlarmMess+=Message;
		PbLimit=TRUE;
	}

	if(ptrApp->ThreadStoreOracleError==TRUE)
	{
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("\nERREUR lors de la sauvegarde des resultats dans ORACLE du wafer precedent \
				Appeler l'engineering !!");
		else
			Message.Format("\nERROR during transfer in ORACLE for the previous wafer\
				Call engineering !!");

		AlarmMess+=Message;
		PbLimit=TRUE;
	}

	

	if(PbLimit==TRUE)
	{
	    CEdit* Activity=(CEdit*)GetDlgItem(IDC_ACTIVITE);
		if(ptrApp->LanguageToUse=="FR")
			Activity->SetWindowText("Depassement de seuil ...");
		else
			Activity->SetWindowText("Limit reached ...");

		int*	 TspStatus=&ptrApp->TspStatus; 
		int*	 ProberStatus=&ptrApp->ProberStatus; 

		if(ptrApp->ThreadStoreOracleError==TRUE)
		{
			if(ptrApp->LanguageToUse=="FR")
				ExecuteCmd("MEPb lors de la sauvegarde du mapping precedent !!\
				\nDepassement de seuil ==> voir sur le PC","MC",T30s);
			else
				ExecuteCmd("MEProblem during the last transfer in Oracle !!\
				\nLimit reached ==> check on the PC","MC",T30s);
			while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );
		}
		else
		{
			if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS" )
			{
				if(ptrApp->LanguageToUse=="FR")
					ExecuteCmd("MEDepassement de seuil ==> Voir sur le PC","MC",T30s);
				else
					ExecuteCmd("MELimit reached ==> Check on the PC","MC",T30s);
				while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );
			}
		}

		if(	 *ProberStatus!=PAUSE)
		{
			if (ptrApp->ProbeInfo.ProberType=="PRECIO")
			{
				ExecuteCmd("PAUSE","SRQ63",T30s,TEL_PRECIO);
			}
			else if (ptrApp->ProbeInfo.ProberType=="OPUS" )
			{
				ExecuteCmd("e","",T30s, TEL_PRECIO);
			}
			else //EG
			{
				ExecuteCmd("PA","MC",T30s);
				while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );
			}

			*ProberStatus=PAUSE;
		}

		//update the station status in Oracle
		UpdateStationStatus((HWND)this,"ALARM");

		AfxMessageBox(AlarmMess,MB_OK,0);
		ResetWaferInfo(FALSE);
	}



}

void CProbe::ResetWaferInfo(BOOL AllInfo)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//initialization before to start wafer test 
	int i;
	
    if(AllInfo==TRUE)
    {
        for(i=0;i<NB_BIN;i++)
		    AllBin[i]=0;
	    ptrApp->ProbeInfo.Tested=0;
	    BinBuffer.RemoveAll();

		for(i=0;i<MAX_NB_DUT;i++)
		{
			ResultWafInProgress.nb_Good[i]=0;
			ResultWafInProgress.nb_Fail[i]=0;
		}

	    
        ResultWafInProgress.Open=0;
        ResultWafInProgress.Short=0;
        ResultWafInProgress.Leakage=0;
        ResultWafInProgress.Retention=0;
        ptrApp->ProbeInfo.NbWaferLowYield=0;
 
		
        for(i=0;i<5;i++)
    	{
    		ResultWafInProgress.SpecificBin[i][0]=ptrApp->ProbeInfo.FollowBin[i][0];
    	}

        for(i=0;i<5;i++)
    	{
    		for(int j=0;j<2;j++)
    			ResultWafInProgress.SpecificBin[i][1]=0;
    	}

    
    }
    
	for(i=0;i<MAX_NB_DUT;i++)
		ResultWafInProgress.OpenPerSite[i]=0;
	
	ResultWafInProgress.OpenGlobal=0;
	
	for(i=0;i<MAX_NB_DUT;i++)
		ResultWafInProgress.FailPerSite[i]=0;
	
	ResultWafInProgress.FailGlobal=0;
	
	for(i=0;i<MAX_NB_DUT;i++)
		ResultWafInProgress.GoodPerSite[i]=0;
	
	
	


}

void CProbe::CheckEndWafer()
{

    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    

    CString EndWafMessage="";
    CString TempMess;
    BOOL AlarmWafer=FALSE;
	if(AllBin[10]>ptrApp->ProbeInfo.OpenMax)
    {
        if(ptrApp->LanguageToUse=="FR")
			TempMess.Format("Trop d'OPEN\t\t: Limite = %4d , Resultat = %4d\n",ptrApp->ProbeInfo.OpenMax,AllBin[10]);
        else
			TempMess.Format("Too much OPEN\t\t: Limit = %4d , Result = %4d\n",ptrApp->ProbeInfo.OpenMax,AllBin[10]);

		EndWafMessage+=TempMess;
        AlarmWafer=TRUE;
    }

    if(AllBin[11]>ptrApp->ProbeInfo.ShortMax)
    {
		if(ptrApp->LanguageToUse=="FR")
			TempMess.Format("Trop de SHORT\t\t: Limite = %4d , Resultat = %4d\n",ptrApp->ProbeInfo.ShortMax,AllBin[11]);
        else
			TempMess.Format("Too much SHORT\t\t: Limit = %4d , Result = %4d\n",ptrApp->ProbeInfo.ShortMax,AllBin[11]);

		EndWafMessage+=TempMess;
        AlarmWafer=TRUE;
    }
    if(AllBin[7]+AllBin[8]>ptrApp->ProbeInfo.LeakageMax)
    {
		if(ptrApp->LanguageToUse=="FR")
			TempMess.Format("Trop de LEAKAGE\t\t: Limite = %4d , Resultat = %4d\n",ptrApp->ProbeInfo.LeakageMax,AllBin[7]+AllBin[8]);
        else
			TempMess.Format("Too much LEAKAGE\t\t: Limit = %4d , Result = %4d\n",ptrApp->ProbeInfo.LeakageMax,AllBin[7]+AllBin[8]);

		EndWafMessage+=TempMess;
        AlarmWafer=TRUE;
    }
    if(ptrApp->ProbeInfo.RetentionMax!=0&&((AllBin[30]+AllBin[31]+AllBin[32])>ptrApp->ProbeInfo.RetentionMax))
    {
		
		if(ptrApp->LanguageToUse=="FR")
			TempMess.Format("Trop de RETENTION\t\t: Limite = %4d , Resultat = %4d\n",ptrApp->ProbeInfo.RetentionMax,AllBin[30]+AllBin[31]+AllBin[32]);
		else
			TempMess.Format("Too much RETENTION\t\t: Limit = %4d , Result = %4d\n",ptrApp->ProbeInfo.RetentionMax,AllBin[30]+AllBin[31]+AllBin[32]);

        EndWafMessage+=TempMess;
        AlarmWafer=TRUE;
    }
    
    for(int i=0;i<5;i++)
    {
        if( ( (ResultWafInProgress.SpecificBin[i][1]>ptrApp->ProbeInfo.FollowBin[i][1]) && ptrApp->ProbeInfo.FollowBin[i][0] )!=0)
        {
			if(ptrApp->LanguageToUse=="FR")
				TempMess.Format("Trop de Bin %4d\t\t: Limite = %4d , Resultat = %4d\n",ptrApp->ProbeInfo.FollowBin[i][0],ptrApp->ProbeInfo.FollowBin[i][1],ResultWafInProgress.SpecificBin[i][1]);
			else
				TempMess.Format("Too much BIN %4d\t\t: Limit = %4d , Result = %4d\n",ptrApp->ProbeInfo.FollowBin[i][0],ptrApp->ProbeInfo.FollowBin[i][1],ResultWafInProgress.SpecificBin[i][1]);

            EndWafMessage+=TempMess;
            AlarmWafer=TRUE;
        }
    }
    
  
	
	int TotalGoodDie=0;
    for(i=0;i<ptrApp->ProbeInfo.NbDUT;i++)
    {
		TotalGoodDie+=ResultWafInProgress.nb_Good[i];
    }
    if(TotalGoodDie<ptrApp->ProbeInfo.YieldMini)
    {
        ptrApp->ProbeInfo.NbWaferLowYield++;
     	if(ptrApp->LanguageToUse=="FR")
			TempMess.Format("Low Yield\t\t\t: Limite = %4d , Resultat = %4d\n",ptrApp->ProbeInfo.YieldMini,TotalGoodDie);
		else
			TempMess.Format("Low Yield\t\t\t: Limit = %4d , Result = %4d\n",ptrApp->ProbeInfo.YieldMini,TotalGoodDie);

        EndWafMessage+=TempMess;
        AlarmWafer=TRUE;
    }
    else
        ptrApp->ProbeInfo.NbWaferLowYield=0;
    





    int MaxPass=ResultWafInProgress.GoodPerSite[0];
    int MinPass=ResultWafInProgress.GoodPerSite[0];

    int site1=0;
    int site2=0;

    for(i=0;i<ptrApp->ProbeInfo.NbDUT;i++)
    {
        if( ResultWafInProgress.GoodPerSite[i]>MaxPass)
        {
            MaxPass=ResultWafInProgress.GoodPerSite[i];
            site1=i;
        }

        if( ResultWafInProgress.GoodPerSite[i]<MinPass)
        {
            MinPass=ResultWafInProgress.GoodPerSite[i];
            site2=i;
        }
    }


    if((MaxPass-MinPass)>ptrApp->ProbeInfo.MaxDiffPerSite)
    {
		if(ptrApp->LanguageToUse=="FR")
			TempMess.Format("Difference entre testeurs\t: Limite = %4d , site %2d = %4d - site %2d = %4d --> diff = %4d\n",ptrApp->ProbeInfo.MaxDiffPerSite,site1,ResultWafInProgress.GoodPerSite[site1],site2,ResultWafInProgress.GoodPerSite[site2],MaxPass-MinPass);
		else
			TempMess.Format("Difference testers\t: Limit = %4d , site %2d = %4d - site %2d = %4d --> diff = %4d\n",ptrApp->ProbeInfo.MaxDiffPerSite,site1,ResultWafInProgress.GoodPerSite[site1],site2,ResultWafInProgress.GoodPerSite[site2],MaxPass-MinPass);

        EndWafMessage+=TempMess;
        AlarmWafer=TRUE;
    }
 

    if(ptrApp->ProbeInfo.NbWaferLowYield==3)
    {
		if(ptrApp->LanguageToUse=="FR")
			TempMess.Format("3 Wafers Cons�cutifs ont un rendement inf�rieur a la sp�cification ==> METTRE LE LOT EN HOLD");
		else
			TempMess.Format("3 consecutive Wafers are low yield ==> HOLD THE LOT");
        EndWafMessage+=TempMess;
        AlarmWafer=TRUE;
        ptrApp->ProbeInfo.NbWaferLowYield=0;
    }

    
    if(AlarmWafer==TRUE)
	{
		UpdateStationStatus((HWND)this,"ALARM");
		CEdit* Activity=(CEdit*)GetDlgItem(IDC_ACTIVITE);
		Activity->SetWindowText("Alarme en fin de wafer ...");

		int*	 TspStatus=&ptrApp->TspStatus; 
		int*	 ProberStatus=&ptrApp->ProberStatus; 

		if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
		{

			if(ptrApp->LanguageToUse=="FR")
				ExecuteCmd("MEAlarme en fin de wafer ==> Voir sur le PC","MC",T30s);
			else
				ExecuteCmd("MEAlarm reached for this wafer ==> Check on the PC","MC",T30s);

			while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );
		}		
		if(*ProberStatus==FINWAFER && *ProberStatus!=PAUSE)
		{

			if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
			{
				ExecuteCmd("PA","MC",T30s);
				while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );
				*ProberStatus=PAUSE;

				Sleep(5000);
			}
		}

		//update the station status in Oracle
		UpdateStationStatus((HWND)this,"ALARM");


		AfxMessageBox(EndWafMessage,MB_OK,0);
		

		BOOL AbortRequested=FALSE;
		if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
		{
			CString TmpMess;
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Vous devez trouver la source du probl�me.\nS'il s'agit d'un probl�me de probe, corrigez le et relan�ez le lot.\nS'il s'agit d'un probl�me de produit, respectez les consignes de Hold.\nCONTINUER LE PROBE ?";
			else
				TmpMess="Try to find the source of this problem.\nIn case of hardware issue (Prb Card, LdBd, ...) you have to solve it and restart the probe \nIn case of product issue, follow the hold specification.\nCONTINUE PROBING ?";

			if(AfxMessageBox(TmpMess,MB_YESNO,0)==IDNO)
				AbortRequested=TRUE;
		}		
		
		//wait the end of unloading 
		if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
		{
			do
			{
				Sleep(4000);
				ExecuteCmd("?R","C",T30s);
				while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );

				if(ptrApp->DataFromPrb.Find("C-4S1")!=-1 )
					Sleep(2000);
			}while(ptrApp->DataFromPrb.Find("C-4S1")!=-1);	
		}

		int loop=0;
		
		if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
		{
			if(AbortRequested==TRUE)
				*ProberStatus=ARRET;
		}
		
		if(*ProberStatus!=ARRET && ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
		{
			do
			{
				Sleep(2000);
				ExecuteCmd("PA","MC",T30s);
				while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );

				if(ptrApp->DataFromPrb.Find("MF")!=-1 )
					Sleep(2000);
				loop++;
			}while(ptrApp->DataFromPrb.Find("MF")!=-1 && loop < 20);

			if (loop!=20)
				*ProberStatus=PROBE;	
			else
			{
				ExecuteCmd("MEUNABLE TO RESTART AUTOPROBE ==> PROBE ABORTED","MC",T30s);
				*ProberStatus=ARRET;
			}
		}
		ResetWaferInfo(FALSE);
	}



}

void CProbe::OnModification() 
{
	// TODO: Add your control notification handler code here
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	SetWindowPos(&wndNoTopMost, 0,0,0,0,SWP_NOMOVE |SWP_NOSIZE );
	
	
	CLimitesProbe dlgmodif;
	if(dlgmodif.DoModal()==IDOK)
	{
		//change limits in the window (value are updated in the "CLimitesProbe" Class
		CString LimitValue;
		LimitValue.Format("%d",ptrApp->ProbeInfo.YieldMini);
		m_yield_mini.SetWindowText(LimitValue);
		LimitValue.Format("%d",ptrApp->ProbeInfo.RetentionMax);
		m_Retention.SetWindowText(LimitValue);
		LimitValue.Format("%d",ptrApp->ProbeInfo.OpenMax);
		m_OpenMax.SetWindowText(LimitValue);
		LimitValue.Format("%d",ptrApp->ProbeInfo.ShortMax);
		m_ShortMax.SetWindowText(LimitValue);
		LimitValue.Format("%d",ptrApp->ProbeInfo.LeakageMax);
		m_LeakageMax.SetWindowText(LimitValue);
		LimitValue.Format("%d",ptrApp->ProbeInfo.MaxOpenPerSite);
		m_Open_Per_Site.SetWindowText(LimitValue);
		LimitValue.Format("%d",ptrApp->ProbeInfo.MaxFailPerSite);
		m_Max_Fail_Per_Site.SetWindowText(LimitValue);
		LimitValue.Format("%d",ptrApp->ProbeInfo.MaxDiffPerSite);
		m_Diff.SetWindowText(LimitValue);


		CString NumBin;
		CString Title;
		if(ptrApp->ProbeInfo.FollowBin[0][0]!=0)
		{
			NumBin.Format("%d",ptrApp->ProbeInfo.FollowBin[0][0]);
			Title="BIN ";
			Title+=NumBin;
			m_Caption_bin_x.SetWindowText(Title);
			LimitValue.Format("%d",ptrApp->ProbeInfo.FollowBin[0][1]);
			m_bin_x.SetWindowText(LimitValue);
		}
		else
		{
			m_Caption_bin_x.SetWindowText("...");
			m_bin_x.SetWindowText("...");
		}

		if(ptrApp->ProbeInfo.FollowBin[1][0]!=0)
		{
			NumBin.Format("%d",ptrApp->ProbeInfo.FollowBin[1][0]);
			Title="BIN ";
			Title+=NumBin;
			m_Caption_bin_y.SetWindowText(Title);
			LimitValue.Format("%d",ptrApp->ProbeInfo.FollowBin[1][1]);
			m_bin_y.SetWindowText(LimitValue);
		}
		else
		{
			m_Caption_bin_y.SetWindowText("...");
			m_bin_y.SetWindowText("...");
		}

    
		if(ptrApp->ProbeInfo.FollowBin[2][0]!=0)
		{
			NumBin.Format("%d",ptrApp->ProbeInfo.FollowBin[2][0]);
			Title="BIN ";
			Title+=NumBin;
			m_Caption_bin_z.SetWindowText(Title);
			LimitValue.Format("%d",ptrApp->ProbeInfo.FollowBin[2][1]);
			m_bin_z.SetWindowText(LimitValue);
		}
		else
		{
			m_Caption_bin_z.SetWindowText("...");
			m_bin_z.SetWindowText("...");
		}



	}
	else
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Aucunes modifications des limites ",MB_OK);
		else
			AfxMessageBox("Keep the old limits ",MB_OK);

	}
}

void CProbe::OnProberConfig() 
{
	// TODO: Add your control notification handler code here
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	SetWindowPos(&wndNoTopMost, 0,0,0,0,SWP_NOMOVE |SWP_NOSIZE );
	
	CProberConfig dlg;
	

	if(dlg.DoModal()!=IDOK)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Pas de Modification de la Configuration du prober ",MB_OK);
		else
			AfxMessageBox("Keep the old Prober configuration ",MB_OK);

	}

}

//DEL int CProbe::UpdateStationState(int StationState)
//DEL {
//DEL     CTspApp* ptrApp;
//DEL 	ptrApp=(CTspApp*)AfxGetApp( ); 
//DEL 
//DEL     //update status File in the station directory
//DEL   	CStdioFile StatusFile;
//DEL     
//DEL     char Path[255];
//DEL 
//DEL 
//DEL 	strcpy(Path,StationPath);
//DEL 	strcat(Path,"\\Status.cnf");
//DEL 
//DEL 
//DEL 	if(StationState==FIN)
//DEL 	{
//DEL 		CFile::Remove(Path);
//DEL 		return 1;
//DEL 	}
//DEL 
//DEL 
//DEL 
//DEL   if( !StatusFile.Open( Path, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
//DEL 	{
//DEL 		AfxMessageBox("Impossible de creer \"Status.cnf\" sur le server",MB_OK|MB_ICONSTOP);
//DEL 		return 0;
//DEL 	}
//DEL 
//DEL 	switch(StationState)
//DEL   {
//DEL 		case SETUP	:StatusFile.WriteString("SETUP");break;
//DEL 		case PROBE	:StatusFile.WriteString("PROBE");break;
//DEL 		case PAUSE	:StatusFile.WriteString("PAUSE");break;
//DEL 		case ALARME :StatusFile.WriteString("ALARME");break;
//DEL 	}
//DEL 
//DEL     StatusFile.Close();
//DEL 	return 1;
//DEL 
//DEL }

void CProbe::OnCancel() 
{
	// TODO: Add extra cleanup here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	if(ptrApp->ThreadStoreOracleRunning==TRUE)
    {
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Pour quitter proprement, le transfert doit etre termine\n==> Clicker sur OK et attendre la fin du transfert",MB_OK,0);
		else
			AfxMessageBox("Wait the end of the tranfer before to quit\n",MB_OK,0);

        return;
    }


    if(ptrApp->ProberStatus!=ARRET&&ptrApp->ProberStatus!=READY&&ptrApp->ProberStatus!=INIT&&ptrApp->ProberStatus!=FINWAFER)
    {
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Pour quitter proprement, le probe en cours doit �tre arr�t�\n==> Mettre le Prober en pause et arreter le probe",MB_OK,0);
		else
			AfxMessageBox("Probe must be stopped to quit\n==> Place the prober in PAUSE and STOP the probe",MB_OK,0);
		return;
    }
	UINT uExitCode=0;
	

	if(ptrApp->EngiModeAllowed)
	{
		char SendTst[20];
		strcpy(SendTst,"UNLOAD ");
		DWORD nbByteWrt;

		WriteFile(  ptrApp->hpipe,  // handle to file to write to
					SendTst,        // pointer to data to write to file
					strlen(SendTst),// number of bytes to write
					&nbByteWrt,		// pointer to number of bytes written
					NULL			// pointer to structure for overlapped I/O
				 );

		SetEvent(ptrApp->hvt_start);
		Sleep(5000);

	}
	TerminateProcess(	ptrApp->pi.hProcess,	// handle to the process 
						uExitCode 	// exit code for the process  
					);

	if(ptrApp->LanguageToUse=="FR")
		AfxMessageBox("Arret du Probe...\n",MB_OK|MB_ICONSTOP);
	else
		AfxMessageBox("PROBE ABORTED ...\n",MB_OK|MB_ICONSTOP);

	
	if(ptrApp->TransfertBar!=NULL)
		((CTransfetBar*)ptrApp->TransfertBar)->DestroyWindow();

	CDialog::OnCancel();
}

void CProbe::OnButtonShowBinning() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

/*	CPoint pt;
	for(int i=0;i<16;i++)
		for(int j=0;j<8;j++)
		{
			pt.x=j;
			pt.y=i;
			OffsetSiteCap.Add(pt);
		}

*/

	if(ptrApp->m_pModeless == NULL)
	{
		ptrApp->m_pModeless = new CBinningView(this);
		if (ptrApp->m_pModeless->Create() == TRUE)
			ptrApp->m_pModeless->ShowWindow( SW_SHOW );

	}
	else
	{
		//----------------------------------
/*		int DUT[MAX_NB_DUT];
		for(int i=0;i<8;i++)
		{
			TRACE("\n");

			for(int j=0;j<16;j++)
			{
				CString sBin;
				COLORREF color;
				sBin.Format("%d",rand()%250+1);
				DUT[i*16+j]=rand()%32+1;
				
				
				if (DUT[i*16+j]>=1&&DUT[i*16+j]<=6) color=0x0000FF00;
				else if (DUT[i*16+j]>=7&&DUT[i*16+j]<=255) color=0x000000FF;
				else color=0x007F7F7F;

				if(DUT[i*16+j]!=0) sBin.Format(" %d",DUT[i*16+j]);
				else sBin="...";
				ptrApp->BinArray[i*16+j].SetBkColor( color);
				ptrApp->BinArray[i*16+j].SetTextBkColor(color);
				ptrApp->BinArray[i*16+j].SetItemText( 0, 0, sBin);
				ptrApp->YieldArray[i*16+j].SetWindowText("97.5 %");
				ptrApp->PassArray[i*16+j].SetWindowText("351");
				TRACE("%d ",i*16+j);
			}
		}
*/		//----------------------------------
	

		ptrApp->m_pModeless->ShowWindow(SW_SHOW);

	}


}

void CProbe::OnButtonRework() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	if(ptrApp->LanguageToUse=="FR")
	{
		if(AfxMessageBox("LANCER LE REWORK !!!\nAttention, cette option ne doit pas etre utilisee\
			\navec un programme qui ne gere pas le rework !!!\
			\nEn cas de doute, contacter le Product Engineer",MB_YESNO|MB_ICONEXCLAMATION)==IDNO)
			return;
	}
	else
	{
		if(AfxMessageBox("START THE REWORK !!!\nBe Careful, don't use this option if the test program\
			\ndoesn't allow the rework !!!\
			\nIn case of doubt, please contact the Product Engineer.",MB_YESNO|MB_ICONEXCLAMATION)==IDNO)
			return;
	}




	int*	 ProberStatus=&ptrApp->ProberStatus;
	*ProberStatus=REWORK;

	CButton* BP_Continuer	=(CButton*)GetDlgItem(IDC_CONTINUER);
	CButton* BP_Arret		=(CButton*)GetDlgItem(IDC_ARRET_PROBE);

	BP_Continuer->ShowWindow( SW_HIDE);
	m_Rework_Button.ShowWindow(SW_HIDE);
	BP_Arret->ShowWindow( SW_HIDE);
	
    if(ResumeThread(ptrApp->HandleThreadProbe)== 0xFFFFFFFF)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Impossible de red�marrer le programme !!!",MB_OK);
		else
			AfxMessageBox("Unabable to restart the TSP !!!",MB_OK);

		*ProberStatus=ARRET;
	}
    
	    
	
}

void CProbe::OnCheckTesterEngi() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	CPasswordLimites dlgPassword;

	ptrApp->PwdLevelRequest=ENGIPWD;
	
	if(m_TesterEngiMode.GetCheck()==1)
	{
		if(dlgPassword.DoModal()!=IDOK)
		{
			m_TesterEngiMode.SetCheck(0);
			return;
		}
	}


	char SendTst[20];
	if(m_TesterEngiMode.GetCheck())
		strcpy(SendTst,"ENGIMODE1 ");
	else
		strcpy(SendTst,"ENGIMODE0 ");
	
	DWORD nbByteWrt;

	WriteFile(  ptrApp->hpipe,  // handle to file to write to
				SendTst,        // pointer to data to write to file
				strlen(SendTst),// number of bytes to write
				&nbByteWrt,		// pointer to number of bytes written
				NULL			// pointer to structure for overlapped I/O
			 );

	SetEvent(ptrApp->hvt_start);
	
}


void CProbe::ShowBinning( CProbe* parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	if(ptrApp->m_pModeless == NULL)
	{
		ptrApp->m_pModeless = new CBinningView(parent);
		if (ptrApp->m_pModeless->Create() == TRUE)
			ptrApp->m_pModeless->ShowWindow( SW_SHOW );

	}
	else
	{
		ptrApp->m_pModeless->ShowWindow(SW_SHOW);
	}

}

void CProbe::OnButtonProbeInstruction() 
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	
	
//	this->SetForegroundWindow();
	SetWindowPos(&wndNoTopMost, 0,0,0,0,SWP_NOMOVE |SWP_NOSIZE );
	
	//display the instruction sheet
	char PrbInstructionFile[512];
	char *ServerName;
	ServerName=getenv("SERVER_NAME");


	strcpy(PrbInstructionFile,ServerName);
	strcat(PrbInstructionFile,"\\Qpulse\\");
	strcat(PrbInstructionFile,ptrApp->ProbeInfo.Produit);
	strcat(PrbInstructionFile,"\\");
	strcat(PrbInstructionFile,ptrApp->ProbeInfo.Produit);
	strcat(PrbInstructionFile,"_");
	strcat(PrbInstructionFile,ptrApp->TesterTypNam);
	strcat(PrbInstructionFile,"_");
	if(ptrApp->ProbeInfo.ProbeOracle=="Prb_1")
		strcat(PrbInstructionFile,"Probe1");
	else if(ptrApp->ProbeInfo.ProbeOracle=="Prb_2")
		strcat(PrbInstructionFile,"Probe2");
	else
		strcat(PrbInstructionFile,ptrApp->ProbeInfo.ProbeOracle);
	strcat(PrbInstructionFile,".pdf");


//	strcpy(PrbInstructionFile,"d:\\Garantie_HSO_2004.pdf");
	if(ShellExecute((HWND)(this),"open", PrbInstructionFile, NULL,NULL, SW_SHOWDEFAULT)== (HINSTANCE)ERROR_FILE_NOT_FOUND)
	{
		if (ptrApp->LanguageToUse=="FR")
		{
			CString Message;
			Message.Format("Impossible de visualiser les instructions de probe \n(le Fichier %s n'existe pas)",PrbInstructionFile);
			AfxMessageBox(Message, MB_OK, 0);
		}
		else
		{
			CString Message;
			Message.Format("Unable to show the probe instruction \n(File %s does not exist)",PrbInstructionFile);
			AfxMessageBox(Message, MB_OK, 0);
		}
	}
	
}
