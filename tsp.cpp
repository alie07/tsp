// tsp.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "tsp.h"
#include "tspDlg.h"



#include "HardwareInfo.h"
#include "ProductInfo.h"
#include "Probe.h"
#include "WSInfoProbe.h"
#include "CheckProductInfo.h"
#include "Pwd.h"
#include "WsPrb.h"
#include "WsWaf.h"
#include "PRBCARDCODWRKSTREAM.h"
#include "PrbCard.h"
#include "TesterTyp.h"
#include "Tester.h"
#include "PrbCardFamily.h"
#include "ConfigStation.h"
#include "TestProgram.h"
#include "PrbTstMap.h"
#include "Fab.h"
#include "SetupPrb.h"
#include "TstStation.h"

#include "ProbConfig.h"
#include "AlarmBin.h"


#include <process.h>

#include <afxcmn.h>


#include "Product_Data.h"
#include "aes.h"



#define LOAD_UI	1	//0 to skip test prgm loading

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CTspApp

BEGIN_MESSAGE_MAP(CTspApp, CWinApp)
	//{{AFX_MSG_MAP(CTspApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTspApp construction

CTspApp::CTspApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CTspApp object

CTspApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CTspApp initialization

BOOL CTspApp::InitInstance()
{
	// Initialize OLE libraries
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}

	AfxEnableControlContainer();
	AfxInitRichEdit( );

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Parse the command line to see if launched as OLE server
	if (RunEmbedded() || RunAutomated())
	{
		// Register all OLE server (factories) as running.  This enables the
		//  OLE libraries to create objects from other applications.
		COleTemplateServer::RegisterAll();

		// Application was run with /Embedding or /Automation.  Don't show the
		//  main window in this case.
		return TRUE;
	}

	// When a server application is launched stand-alone, it is a good idea
	//  to update the system registry in case it has been damaged.

		
		
	COleObjectFactory::UpdateRegistryAll();


	// Parse command line for standard shell commands, DDE, file open
    if(m_lpCmdLine[0] != _T('\0'))
	{
		sscanf(m_lpCmdLine,"%s",ProbeInfo.NoWSPRB);
		Argument=TRUE;
	}
	else
	{
		if(LanguageToUse=="FR")
			AfxMessageBox("Demarrage du TSP sans le numero WorkStream\
					\nImpossible de lancer le probe\
					\n\n==>Cliquer sur OK pour quitter",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox("No Work Stream ID\
					\nUnable to start the probe\
					\n\n==>Clik on OK to quit",MB_OK|MB_ICONSTOP);

		return FALSE;
	}
	//CCommandLineInfo cmdInfo;
	//ParseCommandLine(cmdInfo);


	//copy the test program in the PC_hostname directory
	char  PCName[50];
	unsigned long  PCNameSize;
	GetComputerName(
			  PCName,  // address of name buffer
			  &PCNameSize     // address of size of name buffer
			);

	


	//------------------------
	//to retrieve testerFamily
	TesterName=PCName;
	//------------------------
	// to identify the site 
	PrimaryDBName=getenv("PRIMARY_ORASID");

	PrimaryDBName.MakeUpper();
	if(PrimaryDBName.Find("EKBPRB")!=-1)
		ProbeInfo.ProbeInstFormAllowed=TRUE;
	else
		ProbeInfo.ProbeInstFormAllowed=FALSE;


	//------------------------------------


	if(!SetCurrentDirectory("C:\\TspFile\\"))
	{
		if(SetCurrentDirectory("C:\\"))
		{
			if(!CreateDirectory("TspFile",NULL))
			{	

				if(LanguageToUse=="FR")
					AfxMessageBox("Impossible de creer le repertoire C:\\TspFile !!!\
						\nARRET DU TSP",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox("Unable to craete the directory C:\\TspFile !!!\
						\nTSP STOPPED",MB_OK|MB_ICONSTOP);
				return 0;
			}
		}
		else
		{	
			if(LanguageToUse=="FR")
				AfxMessageBox("Impossible d'acceder a C:\\ !!!\
					\nARRET DU TSP",MB_OK);
			else
				AfxMessageBox("Unable to access C:\\ !!!\
					\nTSP STOPPED",MB_OK);
			return 0;
		}
	}	

	char PCPathDir[255];
	strcpy(PCPathDir,SERVER_NAME);
	strcat(PCPathDir,PRGM_ACCES_STATION);
	strcat(PCPathDir,PCName);
	strcat(PCPathDir,"\\");


    CString RmCmd;
	RmCmd= "rmdir /S /Q ";
	RmCmd+=PCPathDir;
	system(RmCmd);
	
	if(!SetCurrentDirectory(PCPathDir) )
	{
		CString temp;
		temp=SERVER_NAME;
		temp+=PRGM_ACCES_STATION;

		if(SetCurrentDirectory(temp))
		{
			if(!CreateDirectory(PCName,NULL))
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Impossible de creer le repertoire : %s\nArret du probe",PCPathDir);
				else
					Message.Format("Unable to create the directory : %s\nProbe aborted",PCPathDir);
				AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
				return FALSE;
			}
		}
		else
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Impossible d'acceder au repertoire : %s\nArret du probe",temp);
			else
				Message.Format("Unable to access the directory : %s\nProbe aborted",temp);

			AfxMessageBox(Message,MB_OK);
			return FALSE;
		}

	}
	else
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Le repertoire : %s n'a pas ete detruit",PCPathDir);
		else
			Message.Format("Directory : %s has not been destroy\nProbe aborted",PCPathDir);

		AfxMessageBox(Message,MB_OK);
		return FALSE;

	}

	
	if(!OpenPrimaryDB(PrimaryDBName))// to acces orasvprb database
		return FALSE;


	//init password structure with all the pwd available in Oracle
	CPwd  PwdTable(&(PrimaryDBAcces));
		
	try
	{
	
		PwdTable.Open();

		if(PwdTable.GetRecordCount()==0)
		{
			if(LanguageToUse=="FR")
				AfxMessageBox("Pas de PassWord disponible dans la base Oracle",MB_OK);
			else
				AfxMessageBox("No PassWord available in Oracle DB",MB_OK);
			PwdTable.Close( );
			return FALSE;
		}

		PassWord.PwdLevel1=PwdTable.m_DBAPWD;
		PassWord.PwdLevel2=PwdTable.m_PRODSUSPWD;
		PassWord.PwdLevel3=PwdTable.m_ENGIPWD;
		PassWord.PwdLevel4=PwdTable.m_SUPERVISORPWD;
		ProbeInfo.CodeSite=PwdTable.m_CURRCODSITE;
		LanguageToUse=PwdTable.m_LANG;
		PwdTable.Close( );
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read PassWord Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		if(LanguageToUse=="FR")
			AfxMessageBox( "Impossible de lire la table  PassWord dans Oracle ...",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "Unable to read the password table in Oracle DB...",MB_OK|MB_ICONSTOP);
		return FALSE ;
	}
	

   
	//read the decimal separator in the setuprb table (X_Step field) to format the overtravel data to store with each wafer.
	ReadDecimalSeparator();

	//----------------------------------
	//  INIT INFO LOT ACCORDING WS TABLE
	//-----------------------------------------------------------
	//case 1 : the NoWSPRB is NOT given to the TSP as an argument
	//-----------------------------------------------------------
/*	if(Argument==FALSE)	
	{
		int ans;
		do
		{
			CWSInfoProbe dlgWSInfoProbe;
			CCheckProductInfo dlgCheckProductInfo;
			if(dlgWSInfoProbe.DoModal()==IDCANCEL)
				return FALSE;

			//skip the check if engi mode
			if(ProbeInfo.NoWSPrb=="0")
				ans=IDOK;
			else
				ans=dlgCheckProductInfo.DoModal(); 
		}while (ans==IDCANCEL  );
		//-----------------------------

		// for the smart domain, close orasvprb and open local DB
		if(LocalSite=="S")
		{
			PrimaryDBAcces.Close( );
			if(!OpenLocalDB(LocalSite))// to acces local database
				return FALSE;
		}


		//-------------------
		//-------------------
		//  INIT INFO LOT
		CProductInfo dlgProductInfo;
		if(dlgProductInfo.DoModal()==IDCANCEL)
			return FALSE;



		//---------------------
		//---------------------
		//  INIT INFO HARDWARE
		CHardwareInfo dlgHardwareInfo;
		if(dlgHardwareInfo.DoModal()==IDCANCEL)
			return FALSE;
	}
	//-------------------------------------------------------
	//case 2 : the NoWSPRB is given to the TSP as an argument
	//-------------------------------------------------------
	else	//read the NoWSPRB session from Oracle and init
			//all variables to start the probe
*/	

		
	{
		CWsPrb  WSData(&(PrimaryDBAcces));
		
		try
		{
		
			WSData.m_strFilter.Format(" NOWSPRB = '%s' and CODSITE = '%s' ",ProbeInfo.NoWSPRB,ProbeInfo.CodeSite);
			
			WSData.Open();

			if(WSData.GetRecordCount()==0)
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Pas de record WorkStream associe au numero : %s\
						\nImpossible de demarrer le probe",ProbeInfo.NoWSPRB);
				else
					Message.Format("No Work stream record attached to the number : %s\
						\nUnable to start the probe",ProbeInfo.NoWSPRB);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

	
			ProbeInfo.Produit		=WSData.m_PRODID.Left(WSData.m_PRODID.GetLength()-1);
			ProbeInfo.Revision		=WSData.m_PRODID.Right(1);
			ProbeInfo.Code			=WSData.m_PRODCOD;
			ProbeInfo.Lot			=WSData.m_FELOTID;
			ProbeInfo.ProbeOracle	=WSData.m_PRBTYPE;
			ProbeInfo.TabNumber		=WSData.m_TABNUMBER;


		
			ProbeInfo.Program		=WSData.m_FULLPROGNAM;
			ProbeInfo.NbrTester		=atoi(WSData.m_NBRTESTER);
			ProbeInfo.NbrCtrl		=atoi(WSData.m_NBRCTRL);

			ProbeInfo.FollowBin[0][1]=atoi(WSData.m_ALARMBIN1MAX);
			ProbeInfo.FollowBin[0][0]=atoi(WSData.m_ALARMBIN1NO);
			ProbeInfo.FollowBin[1][1]=atoi(WSData.m_ALARMBIN2MAX);
			ProbeInfo.FollowBin[1][0]=atoi(WSData.m_ALARMBIN2NO);
			ProbeInfo.FollowBin[2][1]=atoi(WSData.m_ALARMBIN3MAX);
			ProbeInfo.FollowBin[2][0]=atoi(WSData.m_ALARMBIN3NO);
			CapConf.Name=WSData.m_PRBCARDNAM;
			
			if(WSData.m_PRBCARDNO.GetLength()>0)
				CapConf.Num	=atoi(WSData.m_PRBCARDNO);
			else
				CapConf.Num=0;



			ProbeInfo.LDBDName	=WSData.m_LDBDNAM;
			if(WSData.m_LDBDNO.GetLength()>0)
				ProbeInfo.LDBDNo=atoi(WSData.m_LDBDNO);
			else
				ProbeInfo.LDBDNo=-1;

			if(WSData.m_SLAVELDBDNO.GetLength()>0)
				ProbeInfo.SlaveLDBDNo=atoi(WSData.m_SLAVELDBDNO);
			else
				ProbeInfo.SlaveLDBDNo=-1;

			ProbeInfo.CableName	=WSData.m_CABLENAM;
			if(WSData.m_CABLENO.GetLength()>0)
				ProbeInfo.CableNo=atoi(WSData.m_CABLENO);
			else
				ProbeInfo.CableNo=-1;



			ProbeInfo.Operator	=WSData.m_OPERATOR;
			ProbeInfo.Fab		=WSData.m_NOFAB;
			
			ProbeInfo.NoSetup	=WSData.m_NOSETUP;

			ProbeInfo.Potential	=atoi(WSData.m_NBRDIEWAF);

			ProbeInfo.RetentionMax	=atoi(WSData.m_MAXRETENTION);
			ProbeInfo.MaxOpenPerSite=atoi(WSData.m_CONSOPENPERSITE);
			ProbeInfo.MaxOpenGlobal	=atoi(WSData.m_CONSOPENGLOBAL);
			ProbeInfo.MaxFailPerSite=atoi(WSData.m_CONSFAILPERSITE);
			ProbeInfo.MaxFailGlobal	=atoi(WSData.m_CONSFAILGLOBAL);
			ProbeInfo.MaxDiffPerSite=atoi(WSData.m_DIFFMAXPERSITE);
			ProbeInfo.OpenMax		=atoi(WSData.m_MAXOPEN);
			ProbeInfo.LeakageMax	=atoi(WSData.m_MAXLEAK);
			ProbeInfo.ShortMax		=atoi(WSData.m_MAXSHORT);

	
			//probe parameters (for ASIC group)
			ProbeInfo.TstProgParam=WSData.m_TSTPROGPARAM;


			//yield min in die calculation
			double tmp;
			tmp=atol(WSData.m_YLDMIN)*ProbeInfo.Potential/100.0;
			ProbeInfo.YieldMini		=(int)tmp;
			ProbeInfo.ModeEngi		=(WSData.m_ENGIMOD_YN=="Y"?1:0);
		
    		//PMI Frequency
			if(WSData.m_PMIMETHOD.GetLength()>0)
				ProbeInfo.PMIFreq=atoi(WSData.m_PMIMETHOD);
			else
				ProbeInfo.PMIFreq=0;	//PMI on each wafer by default

    
			ProbeInfo.NbDUT=atoi(WSData.m_NBRSITES);
			CapConf.NbDUT=ProbeInfo.NbDUT;

			ProbeInfo.Tested=0;
			ProbeInfo.NbWaferLowYield=0;
			
			WSData.Close( );
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read WS record Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			StoreOracleError(Message);
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible de lire le record Work Stream dans Oracle ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to read the Work Stream record in Oracle DB ...",MB_OK|MB_ICONSTOP);

			return FALSE ;
		}

		//read noprbconfog to find the Alarm table to use
		CProbConfig ProbConfig(&(PrimaryDBAcces));

		try
		{
		
			ProbConfig.m_strFilter.Format(" CODSITE = '%s' AND PRODID = '%s%s' AND PRODCOD = '%s' AND PRBTYPE = '%s' AND NOFAB = '%s'",
			ProbeInfo.CodeSite,
			ProbeInfo.Produit,
			ProbeInfo.Revision,
			ProbeInfo.Code,
			ProbeInfo.ProbeOracle,
			ProbeInfo.Fab);

			if(ProbeInfo.TabNumber.GetLength()==0)
				ProbConfig.m_strFilter+="AND TABNUMBER IS NULL";
			else
			{
				CString TmpTab;
				TmpTab.Format(" AND TABNUMBER = '%s' ",ProbeInfo.TabNumber);
				ProbConfig.m_strFilter+=TmpTab;
			}

			ProbConfig.Open();

			if(ProbConfig.GetRecordCount()==0)
			{
				ProbeInfo.NoPrbConfig=-1;
			}
			else
			{
				if(ProbConfig.m_NOPRBCONFIG.GetLength()>0)
					ProbeInfo.NoPrbConfig=atoi(ProbConfig.m_NOPRBCONFIG);
				else
					ProbeInfo.NoPrbConfig=-1;
			}
			
			ProbConfig.Close();
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read PRBCONFIG  Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			StoreOracleError(Message);
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible de lire la table PRBCONFIG dans Oracle ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to read PRBCONFIG table in Oracle DB...",MB_OK|MB_ICONSTOP);
			return FALSE ;
		}
			
			
			
		ProbeInfo.Alarm.RemoveAll();
		
		if(ProbeInfo.NoPrbConfig!=-1)
		{
			CAlarmBin AlarmBin(&(PrimaryDBAcces));
			try
			{
			
				AlarmBin.m_strFilter.Format(" CODSITE = '%s' AND NOPRBCONFIG = '%d' ",	ProbeInfo.CodeSite,ProbeInfo.NoPrbConfig);
				AlarmBin.m_strSort.Format("BINALARM ASC");
				AlarmBin.Open();


				ALARM AlarmData;
				while(!AlarmBin.IsEOF() )
				{
					AlarmData.Bin=atoi(AlarmBin.m_BINALARM);
					AlarmData.Comment=AlarmBin.m_ALARMMESS;
					AlarmData.Limit=atoi(AlarmBin.m_MAXFAIL);
					AlarmData.Type=atoi(AlarmBin.m_ALARMTYPE);
					AlarmBin.m_CONSECUTIF_YN=='Y'?AlarmData.Consecutif=TRUE:AlarmData.Consecutif=FALSE;
					ProbeInfo.Alarm.Add(AlarmData);
					AlarmBin.MoveNext();
				}

			
				AlarmBin.Close( );

			}
			catch( CDBException *e)
			{
				CString Message;
				Message="Read ALARMBIN  Table\n";
				Message+=e->m_strStateNativeOrigin;
				Message+=e->m_strError;
				//store error in a file on the machine
				StoreOracleError(Message);
				if(LanguageToUse=="FR")
					AfxMessageBox( "Impossible de lire la table ALARMBIN dans Oracle ...",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox( "Unable to read ALARMBIN table in Oracle DB...",MB_OK|MB_ICONSTOP);
				return FALSE ;
			}

		}




		//read the fab Name in Oracle
		CFab  FabInfo(&(PrimaryDBAcces));
		
		try
		{
		
			FabInfo.m_strFilter.Format(" NOFAB = '%s' ",ProbeInfo.Fab);
			
			FabInfo.Open();

			if(FabInfo.GetRecordCount()==0)
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("La Fab  : %s n'est pas definie dans Oracle\
						\nImpossible de demarrer le probe",ProbeInfo.Fab);
				else
					Message.Format("The Fab  : %s is not defined in Oracle\
						\nUnable to start the probe",ProbeInfo.Fab);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

	
			ProbeInfo.FabName		=FabInfo.m_FABNAM;
			
			FabInfo.Close( );
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read FAB record Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			StoreOracleError(Message);
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible de lire le record FAB dans Oracle ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to read the FAB record in Oracle DB ...",MB_OK|MB_ICONSTOP);

			return FALSE ;
		}
		
	
		
		// Check if authentication key is necessary
		CProduct_Data Product_Data(&(PrimaryDBAcces));
		ProbeInfo.UseAuthentication=FALSE;
		try
		{
		
			CString RomOnlyMask;
			RomOnlyMask=ProbeInfo.Code;
			if(ProbeInfo.Code.GetLength()==5)
			{
				RomOnlyMask.SetAt(1,'-');
				RomOnlyMask.SetAt(2,'-');
				RomOnlyMask.SetAt(3,'-');
				RomOnlyMask.SetAt(4,'-');
			}
			else if(ProbeInfo.Code.GetLength()==6)
			{
				RomOnlyMask.SetAt(2,'-');
				RomOnlyMask.SetAt(3,'-');
				RomOnlyMask.SetAt(4,'-');
				RomOnlyMask.SetAt(5,'-');
			}


			Product_Data.m_strFilter.Format(" PRODID = '%s%s' AND PRODCOD = '%s'",ProbeInfo.Produit,ProbeInfo.Revision,RomOnlyMask);
			
			Product_Data.Open();

			if(Product_Data.GetRecordCount()!=0)
			{
				ProbeInfo.Data1		=Product_Data.m_DATA1;
				ProbeInfo.Data2		=Product_Data.m_DATA2;
			}
			else
			{
				ProbeInfo.Data1.Empty();
				ProbeInfo.Data2.Empty();
			}

			Product_Data.Close( );
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read PRODUCT_DATA Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			StoreOracleError(Message);
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible de lire le record PRODUCT_DATA dans Oracle ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to read the PRODUCT_DATA record in Oracle DB ...",MB_OK|MB_ICONSTOP);

			return FALSE ;
		}
		

		//Prepare DATA1 & DATA2
		if(ProbeInfo.Data1.GetLength()==64 && ProbeInfo.Data2.GetLength()==64 )
		{
			ProbeInfo.UseAuthentication=TRUE;
			CString TmpData1,TmpData2;
			TmpData1=ProbeInfo.Data1;
			TmpData2=ProbeInfo.Data2;

			for(int i=0;i<=62;i+=2)
			{
				TmpData1.SetAt(i,ProbeInfo.Data1.GetAt(i+1));
				TmpData1.SetAt(i+1,ProbeInfo.Data1.GetAt(i));
			}

			TmpData2.MakeReverse();

			ProbeInfo.Data1=TmpData1;
			ProbeInfo.Data2=TmpData2;
		}

		char c_Data2[512];
		char c_Data3[512];
		char c_FixedKey[] = "4CB162FE01AD0FCA3A2443793AFF53CC1D780DAA792357771B722F13202528FA";

		//AES encryption FixedKey encrypted with Data2 . Result in c_Data3
		strcpy(c_Data2,ProbeInfo.Data2);
		ComputeAES(c_FixedKey, c_Data3, c_Data2, "256", "ECB", "DIR_ENCRYPT", "256");
		ProbeInfo.Data3=c_Data3;

		
		//check probe card info
		if(CapConf.Name.GetLength()<2 || CapConf.Num==0)
		{
			CString TmpMess;
			if(LanguageToUse=="FR")
				TmpMess.Format("CAP mal definie  \nNom : %s\nNumero : %d", CapConf.Name,CapConf.Num);
			else
				TmpMess.Format("Prb Card not correctly defined\nName : %s\nNumber : %d", CapConf.Name,CapConf.Num);
		
			AfxMessageBox(TmpMess,MB_OK|MB_ICONSTOP);

			return FALSE ;
		}


		//-----------------------------
		CWsWaf  WSWaf(&(PrimaryDBAcces));
		
		try
		{
		
			WSWaf.m_strFilter.Format(" NOWSPRB = '%s' and CODSITE = '%s' ",ProbeInfo.NoWSPRB,ProbeInfo.CodeSite);
			WSWaf.m_strSort.Format(" WAFID ASC ");
			WSWaf.Open();

			if(WSWaf.GetRecordCount()==0)
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Pas de liste de wafers associe au numero WSNOPRB: %s\
						\nImpossible de demarrer le probe",ProbeInfo.NoWSPRB);
				else
					Message.Format("No wafer list attached to the WSNOPRB number : %s\
						\nUnable to start the probe",ProbeInfo.NoWSPRB);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

		
			int i=0;
			//init wafer list
			for(i=0;i<25;i++)
			{
				ProbeInfo.Waferlist[i]=0;
				ProbeInfo.PMIFlagPerWafer[i]=FALSE;
			}


			i=0;
			while(!WSWaf.IsEOF() )
			{
				//read the number of wafers
				if(WSWaf.m_WAFSEL_YN=="Y")
				{
					ProbeInfo.Waferlist[i]=atoi(WSWaf.m_WAFID);
					ProbeInfo.PMIFlagPerWafer[i]=FALSE;
					i++;
				}
				WSWaf.MoveNext();
			}
			ProbeInfo.NbWaferInLot=i;
			if(i==0)
			{
				if(LanguageToUse=="FR")
					AfxMessageBox( "Pas de wafer selectionne !!!\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox( "No wafer selected !!!\nPROBE ABORTED",MB_OK|MB_ICONSTOP);
				return FALSE;
			}
			WSWaf.Close( );

			//init the PMI per wafer
			//case ProbeInfo.PMIFreq = 0 ==> PMI on all wafer
			//case ProbeInfo.PMIFreq = 1 ==> PMI on FIRST 
			//case ProbeInfo.PMIFreq = 2 ==> PMI on FIRST, MIDDLE & LAST
			//case ProbeInfo.PMIFreq = 3 ==> PMI on 1/2 wafer
			//case ProbeInfo.PMIFreq = 4 ==> PMI on 1/3 wafer
			for(int id=0;id<ProbeInfo.NbWaferInLot;id++)
			{
				if(ProbeInfo.PMIFreq == 0)				//ALL Wafers
					ProbeInfo.PMIFlagPerWafer[id]=TRUE;
				else if(ProbeInfo.PMIFreq == 1)			//FIRST Wafer
				{
					ProbeInfo.PMIFlagPerWafer[0]=TRUE;
					break;
				}
				else if(ProbeInfo.PMIFreq == 2)			//FIRST, MIDDLE & LAST Wafer
				{
					ProbeInfo.PMIFlagPerWafer[0]=TRUE;
					ProbeInfo.PMIFlagPerWafer[(int)((ProbeInfo.NbWaferInLot-1)/2)]=TRUE;
					ProbeInfo.PMIFlagPerWafer[ProbeInfo.NbWaferInLot-1]=TRUE;
					break;
				}
				else if(ProbeInfo.PMIFreq == 3			// 1/2 wafer
					||  ProbeInfo.PMIFreq == 4			// 1/3 wafer
					||  ProbeInfo.PMIFreq == 5			// 1/4 wafer
					||  ProbeInfo.PMIFreq == 6			// 1/5 wafer
					||  ProbeInfo.PMIFreq == 7			// 1/6 wafer
					||  ProbeInfo.PMIFreq == 8			// 1/7 wafer
						)

				{
					if(id%(ProbeInfo.PMIFreq-1)==0) ProbeInfo.PMIFlagPerWafer[id]=TRUE;
				}

			}
			


		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read WS record Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			StoreOracleError(Message);
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible de lire le record Work Stream dans Oracle ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to read the Work Stream record in Oracle DB ...",MB_OK|MB_ICONSTOP);
			return FALSE ;
		}


		//----------------------------------------------
		if(!InitTesterFamily())
			return FALSE;

		ResetPrbTstMapInProgress(TesterName);


		CPRBCARDCODWRKSTREAM PrbCardCodWS(&(PrimaryDBAcces));
		
		try
		{
		
			PrbCardCodWS.m_strFilter.Format(" NBRSITES = '%d' AND TESTERFAMILY = '%s'",ProbeInfo.NbDUT,TesterFamily);
			PrbCardCodWS.Open();

			if(PrbCardCodWS.GetRecordCount()==0)
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Pas de CodeWS associe pour une CAP : %d sites\
						\nImpossible de demarrer le probe",ProbeInfo.NbDUT);
				else
					Message.Format("No Work Stream code attached for a Probe Card with : %d sites\
						\nUnable to start the probe",ProbeInfo.NbDUT);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

			ProbeInfo.CAP	=CapConf.Name;
			ProbeInfo.CAP	+="-";
			ProbeInfo.CAP	+=PrbCardCodWS.m_CODWRKSTREAM;
			ProbeInfo.CAP	+="-";
			CString Tmp;
			Tmp.Format("%02d",CapConf.Num);
			ProbeInfo.CAP	+=Tmp;
			
			PrbCardCodWS.Close( );
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read CodePrbCardWS  Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			StoreOracleError(Message);
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible de lire la table CodePrbCardWS dans Oracle ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to read CodePrbCardWS table in Oracle DB...",MB_OK|MB_ICONSTOP);
			return FALSE ;
		}




		//get prober name
		CTstStation TstStation(&(PrimaryDBAcces));
		
		try
		{
		
			TstStation.m_strSort="";
			TstStation.m_strFilter.Format("TESTERNAM = '%s' AND CODSITE = '%s' ",TesterName,ProbeInfo.CodeSite);
			TstStation.Open();

			if(TstStation.GetRecordCount()==0)
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Le testeur %s n'est pas defini\
						\nImpossible de demarrer le probe",TesterName);
				else
					Message.Format("Tester %s isn't defined\
						\nUnable to start the probe",TesterName);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

			ProbeInfo.ProberName= TstStation.m_PROBERNAM	;
			ProbeInfo.StationName= TstStation.m_STATIONNAM	;
			
			TstStation.Close( );
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read TstStation  Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			StoreOracleError(Message);
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible de lire la table TstStation dans Oracle ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to read TstStation table in Oracle DB...",MB_OK|MB_ICONSTOP);
			return FALSE ;
		}



	//---------------------------------------------



		//read root dir in tstprogram to know where the test program is stored
		if(ProbeInfo.Program.Find("\\")==-1)
		{
			if(!ReadRootPrgmDir())
				return 0;
		}

		
		//-----------------------------------------
		//check station config if we need 2 testers
		if(!CheckStationConfig())
		{
			if(LanguageToUse=="FR")
				AfxMessageBox("Probleme de configuration de la station de test",MB_OK);
			else
				AfxMessageBox("Problem with test station configuration",MB_OK);
			return 0;
		}

		
		if(!InitPrbCardInfo())
			return FALSE;
			


	}

	//--------------------
	//Close the local base
	PrimaryDBAcces.Close( );






	//-------------------------------------------------------
	//-------------------------------------------------------
	//  INSTALL TESTER TSP COMMUNICATION & START TEST PROGRAM
	//
	//install pipe for pilote/tester communication
	//-------------------------------------------------------
	HANDLE hpipe;
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	
	
	//---------------------------------------------------------------------
	//create synchro flags
	ptrApp->hvt_pipe_open	=CreateEvent(NULL,FALSE,FALSE,"pipe_open");
	ptrApp->hvt_start		=CreateEvent(NULL,FALSE,FALSE,"test_start");
	ptrApp->hvt_complete	=CreateEvent(NULL,FALSE,FALSE,"test_complete");
	ptrApp->hvt_data_ready	=CreateEvent(NULL,FALSE,FALSE,"data_ready");
	
	if(		ptrApp->hvt_pipe_open	==NULL 
		||	ptrApp->hvt_start		==NULL
		||	ptrApp->hvt_complete	==NULL
		||	ptrApp->hvt_data_ready	==NULL)
	{
	   CommunicationError(SYNCHRO_FLAG_ERROR);
	   return FALSE;
	}


	//---------------------------------------------------------------------
	// create pipe for TSP/Test_prgm communication 
	// the pipe communication is based on the NETBEUI protocol
	if((ptrApp->hpipe=  CreateNamedPipe("\\\\.\\PIPE\\comm_test",   // pointer to pipe name
										PIPE_ACCESS_DUPLEX,			// pipe open mode
										PIPE_TYPE_BYTE|PIPE_READMODE_BYTE|PIPE_WAIT,   // pipe-specific modes
										PIPE_UNLIMITED_INSTANCES,   // maximum number of instances
										4096,						// output buffer size, in bytes
										4096,						// input buffer size, in bytes
										PIPE_TIMEOUT,						// time-out time, in milliseconds
										NULL)						// pointer to security attributes
										) ==INVALID_HANDLE_VALUE)
	{						
		CommunicationError(CREATE_PIPE_ERROR);
		return FALSE;
	}

	hpipe=ptrApp->hpipe;


	
	
	//--------------------------------------------------------------------
	//start test prgm
	STARTUPINFO si;
	memset(&si,0,sizeof(si));
	si.cb=sizeof(si);

    char UICmd[512];





	CString SourcePrgm;
	CString DestPrgm;
	//copy the test prgm in the station directory


	if(ProbeInfo.Program.Find("\\")!=-1)
		SourcePrgm=ProbeInfo.Program;
	else
	{
		SourcePrgm=getenv("SERVER_NAME");
		SourcePrgm+=PRGM_ACCES;
		SourcePrgm+=ptrApp->ProbeInfo.RootPrgmDir;
		SourcePrgm+="\\";

		if(ProbeInfo.ProbeOracle=="Prb_1")
			SourcePrgm+="Probe1";
		else if(ProbeInfo.ProbeOracle=="Prb_2")
			SourcePrgm+="Probe2";
		else if(ProbeInfo.ProbeOracle=="Prb_3")
			SourcePrgm+="Probe3";
		else SourcePrgm+=ProbeInfo.ProbeOracle;

		SourcePrgm+="\\";
		SourcePrgm+=ptrApp->ProbeInfo.Program;
	}


	// modify PCPathDir to copy the test prgm on the local HardDisk
	// for a tester that is not a PT (ie VT and GT)
	// this feature is to be able to acces the test program 
	// from each controler

	//---------------------
	//check if the test prgm is compliant with the tester type


	//!!Javelin must be declared as family=MAVERICK & type=MAV_HD so we get the real type of tester with the name
	CString real_tester_type(PCName);
	if (real_tester_type.Find("J800")!=-1)
		real_tester_type="J800";
	else if (real_tester_type.Find("HD")!=-1)
		real_tester_type="MAV_HD";

	//!!21062023:LBs:Added NorthStar J800
//	if(ptrApp->TesterFamily=="JAVELIN" 
//		&& ptrApp->TesterTypNam=="J800" 
	if(ptrApp->TesterFamily=="MAVERICK" 
		&& ptrApp->TesterTypNam=="MAV_HD" 
		&& real_tester_type=="J800"
		&& ptrApp->ProbeInfo.NbrCtrl>4)
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Impossible de tester sur un JAVELIN \
				\nIl faut : %d CONTROLERS",ptrApp->ProbeInfo.NbrCtrl);
		else
			Message.Format("No way to test this product on a JAVELIN \
				\nIt needs : %d CONTROLERS",ptrApp->ProbeInfo.NbrCtrl);
		AfxMessageBox(Message,MB_OK);
		return FALSE;

	}

	if(ptrApp->TesterFamily=="MAVERICK" 
		&& ptrApp->TesterTypNam=="MAV_PT" 
		&& ptrApp->ProbeInfo.NbrCtrl>1)
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Impossible de tester sur un PT \
				\nIl faut : %d CONTROLERS",ptrApp->ProbeInfo.NbrCtrl);
		else
			Message.Format("No way to test this product on a PT \
				\nIt needs : %d CONTROLERS",ptrApp->ProbeInfo.NbrCtrl);
		AfxMessageBox(Message,MB_OK);
		return FALSE;

	}

	if(ptrApp->TesterFamily=="MAVERICK" 
		&& ptrApp->TesterTypNam=="MAV_HD" 
		&& ptrApp->ProbeInfo.NbrCtrl>4)
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Impossible de tester sur un HD \
				\nIl faut : %d CONTROLERS",ptrApp->ProbeInfo.NbrCtrl);
		else
			Message.Format("No way to test this product on a HD \
				\nIt needs : %d CONTROLERS",ptrApp->ProbeInfo.NbrCtrl);
		AfxMessageBox(Message,MB_OK);
		return FALSE;

	}

	if(ptrApp->TesterFamily=="MAVERICK" && ptrApp->TesterTypNam!="MAV_PT" && real_tester_type!="J800") //!!Tester type based over the host name for J800
	{

		//create the directory E:\Production if it doesn't exist
		if(!SetCurrentDirectory("E:\\Production") )
		{
			CString temp;
			temp="E:\\";

			if(SetCurrentDirectory(temp))
			{
				if(!CreateDirectory("Production",NULL))
				{
					CString Message;
					if(LanguageToUse=="FR")
						Message.Format("Impossible de creer le repertoire : %s","Production");
					else
						Message.Format("Unable to create the directoty : %s","Production");
					AfxMessageBox(Message,MB_OK);
					return FALSE;
				}
			}
			else
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Impossible d'acceder au repertoire : %s",temp);
				else
					Message.Format("Unable to access the directory : %s",temp);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

		}
		//-------------

		//create and flush the directory testprgm
		strcpy(PCPathDir,"E:\\Production\\TstPrgm\\");
		
		CString RmCmd;
		RmCmd= "rmdir /S /Q ";
		RmCmd+=PCPathDir;
		system(RmCmd);
		
		if(!SetCurrentDirectory(PCPathDir) )
		{
			CString temp;
			temp="E:\\Production";

			if(SetCurrentDirectory(temp))
			{
				if(!CreateDirectory("TstPrgm",NULL))
				{
					CString Message;
					if(LanguageToUse=="FR")
						Message.Format("Impossible de creer le repertoire : %s","TstPrgm");
					else
						Message.Format("Unable to create the directory : %s","TstPrgm");
					AfxMessageBox(Message,MB_OK);
					return FALSE;
				}
			}
			else
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Impossible d'acceder au repertoire : %s",temp);
				else
					Message.Format("Unable to access the directory : %s",temp);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

		}
		else
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Le repertoire : %s n'a pas ete detruit",PCPathDir);
			else
				Message.Format("Directory : %s has not been destroy\nProbe aborted",PCPathDir);

			AfxMessageBox(Message,MB_OK);
			return FALSE;

		}
	}
//	else if(ptrApp->TesterFamily=="JAVELIN" && ptrApp->TesterTypNam=="J800")
	else if(real_tester_type=="J800") //!!Tester type based over the name for J800
	{

		//create the directory E:\Production if it doesn't exist
		if(!SetCurrentDirectory("D:\\Production") )
		{
			CString temp;
			temp="D:\\";

			if(SetCurrentDirectory(temp))
			{
				if(!CreateDirectory("Production",NULL))
				{
					CString Message;
					if(LanguageToUse=="FR")
						Message.Format("Impossible de creer le repertoire : %s","Production");
					else
						Message.Format("Unable to create the directoty : %s","Production");
					AfxMessageBox(Message,MB_OK);
					return FALSE;
				}
			}
			else
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Impossible d'acceder au repertoire : %s",temp);
				else
					Message.Format("Unable to access the directory : %s",temp);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

		}
		//-------------

		//create and flush the directory testprgm
		strcpy(PCPathDir,"D:\\Production\\TstPrgm\\");
		
		CString RmCmd;
		RmCmd= "rmdir /S /Q ";
		RmCmd+=PCPathDir;
		system(RmCmd);
		
		if(!SetCurrentDirectory(PCPathDir) )
		{
			CString temp;
			temp="D:\\Production";

			if(SetCurrentDirectory(temp))
			{
				if(!CreateDirectory("TstPrgm",NULL))
				{
					CString Message;
					if(LanguageToUse=="FR")
						Message.Format("Impossible de creer le repertoire : %s","TstPrgm");
					else
						Message.Format("Unable to create the directory : %s","TstPrgm");
					AfxMessageBox(Message,MB_OK);
					return FALSE;
				}
			}
			else
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("Impossible d'acceder au repertoire : %s",temp);
				else
					Message.Format("Unable to access the directory : %s",temp);
				AfxMessageBox(Message,MB_OK);
				return FALSE;
			}

		}
		else
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Le repertoire : %s n'a pas ete detruit",PCPathDir);
			else
				Message.Format("Directory : %s has not been destroy\nProbe aborted",PCPathDir);

			AfxMessageBox(Message,MB_OK);
			return FALSE;

		}
	}
	//---------------------------------

	CString TmpPrgmName;
	if(ProbeInfo.Program.Find("\\")!=-1)
	{
		TmpPrgmName=ptrApp->ProbeInfo.Program;
		TmpPrgmName.MakeReverse();
		TmpPrgmName=TmpPrgmName.Left(TmpPrgmName.Find("\\"));
		TmpPrgmName.MakeReverse();
		DestPrgm=PCPathDir;
		DestPrgm+=TmpPrgmName;
	}
	else
	{
		DestPrgm=PCPathDir;
		DestPrgm+=ptrApp->ProbeInfo.Program;
	}
	



	if(!CopyFile(SourcePrgm, DestPrgm, FALSE 	))
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Impossible de copier  : \nsource = %s\ndest = %s",SourcePrgm,DestPrgm);
		else
			Message.Format("Unable to copy  : \nsource = %s\ndest = %s",SourcePrgm,DestPrgm);
		AfxMessageBox(Message,MB_OK);
		return FALSE;
	}
	if(!SetCurrentDirectory(PCPathDir))
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Impossible d'acceder a   : %s",PCPathDir);
		else
			Message.Format("Unable to access  : %s",PCPathDir);
		AfxMessageBox(Message,MB_OK);
		return FALSE;
	}
	
	char Cmd[255];
	
	SetCurrentDirectory(PCPathDir);

	strcpy(Cmd,"unzip -o "  );
	strcat(Cmd,PCPathDir );
	if(ProbeInfo.Program.Find("\\")!=-1)
		strcat(Cmd,TmpPrgmName);
	else
		strcat(Cmd,ptrApp->ProbeInfo.Program);
	strcat(Cmd," -d ");
	strcat(Cmd,PCPathDir );
	
	if(system(Cmd)!=0)  
	{
		CString Message;
		Message.Format("Unzip ERROR   : %s\nCmd = %s",DestPrgm, Cmd);
		AfxMessageBox(Message,MB_OK);
		return FALSE;
	}

    

	WaitMavConnexion = new CWaitMav(NULL);
	WaitMavConnexion->Create(IDD_WAIT_MAV);
	((CWaitMav*)WaitMavConnexion)->ShowWindow(SW_SHOW);
	
//	if(ptrApp->TesterFamily=="NORTHSTAR")
	//!!J800 declared as MAVERICK - MAV_HD, differentiated with variable real_tester_type
	if(real_tester_type=="J800")
	{
		CString m_TXPath;
		CString m_tx_release;
		char * tx_path;
		
		tx_path = getenv("TXPATH");
		m_TXPath = CString(tx_path);

		if(m_TXPath != "")
		{
			char *release = strrchr(m_TXPath, '\\');
			m_tx_release = CString(release+1);
		}
		else
			m_tx_release = "0";
	
		//Initialize command line with TestXentral path
		strcpy(UICmd,m_TXPath);

		strcat(UICmd, "\\Bin\\TestXentral.exe");

		//Add program to be loaded
		strcat(UICmd, " /ldpgm:");
	}

	//If tester is a HD, we have to execute GetIpAddrs.exe to know the IP address
	//for each controller
	else if(ptrApp->TesterFamily=="MAVERICK" && ptrApp->TesterTypNam=="MAV_HD")
	{
		if(ptrApp->ProbeInfo.NbrCtrl == 0)
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Erreur !!! nombre de controleur a charger = %d\nRenseigner oracle",ptrApp->ProbeInfo.NbrCtrl);
			else
				Message.Format("Error !!! Number of controller to load = %d\nFill Oracle",ptrApp->ProbeInfo.NbrCtrl);
    
			AfxMessageBox(Message,MB_OK);
			return FALSE;  
		}

		CString CurRelease;
		CurRelease=NexTestRelease(); //Find the release used
		if(operator !=(CurRelease,"NOT_FOUND"))
			CurRelease += "\\Utils\\";
		else 
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Impossible de lire la release de Nextest  : %s",CurRelease);
			else
				Message.Format("Unable to read the Nextest Release  : %s",CurRelease);
			AfxMessageBox(Message,MB_OK);
			return FALSE;
		}

		SetCurrentDirectory(CurRelease);
		char IPcmd[512]="GetIpAddrs.exe > C:\\TspFile\\CtrIpAddress.txt";
		if(system(IPcmd)!=0)  
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("GetIpAddrs.exe ERREUR   : %s",IPcmd);
			else
				Message.Format("GetIpAddrs.exe ERROR   : %s",IPcmd);
			AfxMessageBox(Message,MB_OK);
			return FALSE;
		}

		//Retrieve the IP address for all sites controller
		CStringArray Ip_Site;
		if(!RetrieveCtrlAddress(&Ip_Site)) return false;

		if(ptrApp->ProbeInfo.NbrCtrl > Ip_Site.GetSize() )
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("%d controleurs a charger pour %d controleurs dans le testeur !!!",ptrApp->ProbeInfo.NbrCtrl,Ip_Site.GetSize());
			else
				Message.Format("%d Controller to load and only %d Controller inside tester !!!",ptrApp->ProbeInfo.NbrCtrl,Ip_Site.GetSize() );
			AfxMessageBox(Message,MB_OK);
			return FALSE;
		}

		//To know the controller to load
		if(CurRelease.Find("h1.0")!=-1)
		{
			strcpy(UICmd,"ui /NOLOGO /C=clear /CS=1 ");
			int i=1;
			CString Controler="";
			CString temp;
			do
			{			
				CString Id;
				Id.Format("%d ",i-1);// Id of Controller (i.e. 0,1,2...)
				CString NumCtrl = Ip_Site.GetAt(i-1);// address of controller (i.e. 10.1.1.4)
				temp="/C=\"";
				temp+=Id;
				Controler+=temp;
				Controler+=NumCtrl;
				Controler+="\" ";
				i++;
			}while(i<=ptrApp->ProbeInfo.NbrCtrl);
			strcat(UICmd,Controler);

		}
		else
		{
			strcpy(UICmd,"ui /C=clear ");
			int i=1;
			CString Controler="/C=";
			do
			{			
				CString Tmp;
				Tmp.Format("1_%d",i);// Id of Controller (i.e. 0,1,2...)
				Controler+=Tmp;
				i++;
				if(i<=ptrApp->ProbeInfo.NbrCtrl)
					Controler+=",";
			}while(i<=ptrApp->ProbeInfo.NbrCtrl);
			strcat(UICmd,Controler);
			strcat(UICmd," /NOLOGO /CS=1 ");

		}	
	
	
	
	}

	//if we use a VT or GT tester, we have to know the number of site per controler
	//this information is in the Oracle Database for each test prgm
	else if(ptrApp->TesterFamily=="MAVERICK" 
		&& (ptrApp->TesterTypNam!="MAV_PT" || ptrApp->ProbeInfo.NbrCtrl>1))
	{
		strcpy(UICmd,"ui /NOLOGO /C=clear ");
		int i=1;
		CString Controler="";
		CString temp;
		do
		{			
			CString NumCtrl;
			temp="/C=10.1.1.";
			NumCtrl.Format("%d ",i);
			Controler+=temp;
			Controler+=NumCtrl;
			i++;
		}while(i<=ptrApp->ProbeInfo.NbrCtrl);
		strcat(UICmd,Controler);
		
	}
	else if(ptrApp->TesterFamily=="MAVERICK" 
		&& ptrApp->TesterTypNam=="MAV_PT") //PT case
	{
		strcpy(UICmd,"ui /NOLOGO /C=clear /C=localhost ");
	
		if(ptrApp->ProbeInfo.NbrTester==2)
		{
			strcat(UICmd,"/C=");
			strcat(UICmd,ptrApp->HardWareID.SlaveTesterID);
			strcat(UICmd," ");
		}
	}
	
	if(ptrApp->TesterFamily=="MAVERICK" && real_tester_type!="J800")
	{
		strcat(UICmd,"/HT=40000 /MT=40000 ");

		if(ptrApp->ProbeInfo.ModeEngi==TRUE)
			strcat(UICmd,"/E ");
	}

	strcat(UICmd,PCPathDir);
	strcat(UICmd,"debug\\");
	//add program name without the ".zip" extention
	if(ProbeInfo.Program.Find("\\")!=-1)
		strcat(UICmd,TmpPrgmName.Left(TmpPrgmName.GetLength()-4));
	else
		strcat(UICmd,ptrApp->ProbeInfo.Program.Left(ptrApp->ProbeInfo.Program.GetLength()-4));
	strcat(UICmd,".exe");

	CString tmp;
	tmp=UICmd;

	if(ProbeInfo.Program.Find("\\")!=-1)
		ptrApp->ProbeInfo.Program=TmpPrgmName;

	if(CreateProcess	(	NULL,UICmd,
                        NULL,
						NULL,
						TRUE,
						CREATE_DEFAULT_ERROR_MODE,
						NULL,
						NULL,
						&si,
						&pi	)==FALSE)
	{
		LPVOID lpMsgBuf;
		FormatMessage( 
			FORMAT_MESSAGE_ALLOCATE_BUFFER | 
			FORMAT_MESSAGE_FROM_SYSTEM | 
			FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
			(LPTSTR) &lpMsgBuf,
			0,
			NULL 
		);
		AfxMessageBox(tmp,MB_OK);
		MessageBox( NULL, (LPCTSTR)lpMsgBuf, "START_TEST_PRGM_ERROR", MB_OK | MB_ICONINFORMATION );
		LocalFree( lpMsgBuf );
		CommunicationError(START_TEST_PRGM_ERROR);
		WaitMavConnexion->DestroyWindow();
		return FALSE;
	}
  




	//---------------------------------------------------------------------
	//synchronisation (wait until the pipe is open in the test prgm)
	if(WaitForSingleObject(ptrApp->hvt_pipe_open,PRGM_LOADING_TIMEOUT)!=WAIT_OBJECT_0)
	{
		CommunicationError(TIMEOUT_OPEN_PIPE_ERROR);
		WaitMavConnexion->DestroyWindow();
		return FALSE;
	}


	((CWaitMav*)WaitMavConnexion)->ShowWindow(SW_HIDE);

	
	//***********************
	//don't seem to be useful
	//---------------------------------------------------------------------
	//connect the pipe and wait the connexion in the test prgm
//	BOOL toto=ConnectNamedPipe(ptrApp->hpipe,NULL);
//	if(toto==FALSE)
//	{
//		CommunicationError(CONNECT_PIPE_ERROR);
//		return FALSE;
//	} 
	
	// End of the installation for the communication TSP/TestPrgm
	//-----------------------------------------------------------

	//---------------------------------------------------------------------
	//synchronisation (wait until the data nbBoard,nb_site & dutpersite are ready)
	if(WaitForSingleObject(ptrApp->hvt_data_ready,10000)==WAIT_TIMEOUT)
	{
		CommunicationError(COMMUNICATION_ERROR);
		WaitMavConnexion->DestroyWindow();
		return FALSE;
	}



	//**************************************************************
	//to see how many sites are active & Dut Per Site number
	// Read these datas from the tester through the pipe
	DWORD nbByteRead;
	ReadFile(	hpipe,					// handle of file to read
				DataFromTst,			// pointer to buffer that receives data
				4096,					// number of bytes to read
				&nbByteRead,			// pointer to number of bytes read
				NULL					// pointer to structure for data
				);
	//extract values
	sscanf(DataFromTst,"%d %d %d %s %d",&NbBoard,&Nb_Site,&DutPerSiteMax,ptrApp->FlagMapCod,&ptrApp->EngiModeAllowed);
	CString Tmp(DataFromTst);

	if(Tmp.Find("ENDWAF_REQUESTED")!=-1)//it means that the prgm request an ENDWAFER to create the LFG file for UREAD
	{
		ptrApp->ProbeInfo.EndOfWaferRequested=TRUE;
	}
	else
		ptrApp->ProbeInfo.EndOfWaferRequested=FALSE;

	if(Tmp.Find("TIMEOUT_")!=-1)//it means that the prgm send the timeout to use
	{
		Tmp=Tmp.Right(Tmp.GetLength()-Tmp.Find("TIMEOUT_"));	
		if(Tmp.Find(" ")!=-1)
			Tmp=Tmp.Left(Tmp.Find(" "));//space
		else if(Tmp.Find("	")!=-1)
			Tmp=Tmp.Left(Tmp.Find("	"));//tab

		Tmp=Tmp.Right(Tmp.GetLength()-8);

		TstPrgmTimeOut=atoi(Tmp)*60000; //receive in mn and convert it in ms
		TimeOutFromPrgm=TRUE;
	}
	else
	{
		TimeOutFromPrgm=FALSE;

	}



	//flush the pipe (if I don't flush it , it is full after about 20 Dice)
	FlushFileBuffers(ptrApp->hpipe);
	//----------------------------------------------------------------------
	SetEvent(ptrApp->hvt_complete);


	if(strcmp(ptrApp->FlagMapCod,"TRUE")==0)
	{
		char MapCodNum[5];
		char MapCodName[256];
		char MapCodUnit[5];
		
		//init MapCodDefinition array
		for (int i =0; i < MAX_MAPCOD; i++)
			for (int j=0;j<3;j++)
				MapCodDefinition[i][j]="";
		
		int CountMapCod=0;
		BOOL end_of_read = FALSE;
		do
		{
			//read MapCodDefinition
			//---------------------------------------------------------------------
			//synchronisation (wait until the data nbBoard,nb_site & dutpersite are ready)
			if(WaitForSingleObject(ptrApp->hvt_data_ready,10000)==WAIT_TIMEOUT)
			{
				CommunicationError(COMMUNICATION_ERROR);
				WaitMavConnexion->DestroyWindow();
				return FALSE;
			}


			//**************************************************************
			//to see how many sites are active & Dut Per Site number
			// Read these datas from the tester through the pipe
			DWORD nbByteRead;
			ReadFile(	hpipe,					// handle of file to read
						DataFromTst,			// pointer to buffer that receives data
						4096,					// number of bytes to read
						&nbByteRead,			// pointer to number of bytes read
						NULL					// pointer to structure for data
						);
			//extract values
			DataFromTst[nbByteRead] = '\0';
			//flush the pipe (if I don't flush it , it is full after about 20 Dice)
			FlushFileBuffers(ptrApp->hpipe);
			sscanf(DataFromTst,"%s	%s	%s	",MapCodNum,MapCodName,MapCodUnit);	
			//----------------------------------------------------------------------
			SetEvent(ptrApp->hvt_complete);

			if(strstr(DataFromTst, "EndMapCod") != NULL) // End of Mapcod
			{
				end_of_read = TRUE;
			}
			else
			{
				MapCodDefinition[CountMapCod][0]=MapCodNum;
				MapCodDefinition[CountMapCod][1]=MapCodName;
				
				CString TmpMapCodUnit;
				TmpMapCodUnit=MapCodUnit;
				
				if(TmpMapCodUnit.FindOneOf("munp")==0 && TmpMapCodUnit.GetLength()==2)
					MapCodDefinition[CountMapCod][2] = TmpMapCodUnit.GetAt(1);
			
				else if(MapCodUnit!="NC")
					MapCodDefinition[CountMapCod][2]=TmpMapCodUnit;

				CountMapCod++;
			}


		}while( !end_of_read );

	}



	WaitMavConnexion->DestroyWindow();

 
//end if no UI to load




	//----------------------------------------------------------------------
	//----------------------------------------------------------------------
	//  START INTERFACE PROBE WINDOW
	CProbe dlgProbe;

	m_pMainWnd = &dlgProbe;
	int nResponse = dlgProbe.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}


	//-----------------------
	//CLOSE LOCAL BASE IF OPEN
	if(PrimaryDBAcces.IsOpen())
		PrimaryDBAcces.Close( );

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}









void CTspApp::CommunicationError(int nError)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	switch(nError)
	{
		case (SYNCHRO_FLAG_ERROR)		: 	if(LanguageToUse=="FR")
												AfxMessageBox( "Impossible de creer les flags de synchronisation",MB_OK,0 );
											else
												AfxMessageBox( "Unable to create synchro flags",MB_OK,0 );
											break;

		case (CREATE_PIPE_ERROR)		:	if(LanguageToUse=="FR")
												AfxMessageBox( "Impossible d'ouvrir le pipe de communication",MB_OK,0 );
											else
												AfxMessageBox( "Unable to open communication pipe",MB_OK,0 );
											break;

		case (START_TEST_PRGM_ERROR)	:	if(LanguageToUse=="FR")
												AfxMessageBox( "Impossible de lancer le programme de test",MB_OK,0 );
											else
												AfxMessageBox( "Unable to  start the test program",MB_OK,0 );
											break;

		case (TIMEOUT_OPEN_PIPE_ERROR)	:	if(LanguageToUse=="FR")
												AfxMessageBox( "TIMEOUT lors de la connection du pipe",MB_OK,0 );
											else
												AfxMessageBox( "TIMEOUT during pipe  connexion ",MB_OK,0 );
											break;

		case (CONNECT_PIPE_ERROR)		:	if(LanguageToUse=="FR")
												AfxMessageBox( "ERREUR lors de la connection du pipe",MB_OK,0 );
											else
												AfxMessageBox( "ERROR during pipe  connexion",MB_OK,0 );
											break;
  	
		case (COMMUNICATION_ERROR)		:	if(LanguageToUse=="FR")
												AfxMessageBox( "ERREUR lors de la communication du pipe",MB_OK,0 );
											else
												AfxMessageBox( "ERROR during pipe communication",MB_OK,0 );
											break;
											

	}
	DisconnectNamedPipe( ptrApp->hpipe);// handle to named pipe 
	((CWaitMav*)WaitMavConnexion)->ShowWindow(SW_HIDE);
	if(LanguageToUse=="FR")
		AfxMessageBox( "Fermeture du programme",MB_OK,0 );
	else
		AfxMessageBox( "TSP ABORTED",MB_OK,0 );
	

}


BOOL CTspApp::OpenPrimaryDB(CString PrimaryDBName)
{
	
	try
	{
		if(!PrimaryDBAcces.OpenEx(_T( "DSN=") + PrimaryDBName +_T(";UID=ATPG;PWD=es2_gen;DBQ=") + PrimaryDBName + _T(";DBA=W;APA=T;FEN=T;QTO=T;FRC=3;FDL=8;LOB=T;RST=T;FRL=F;MTS=F;CSR=F;PFC=10;TLO=0;" ),CDatabase::noOdbcDialog   ))
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("ACCES IMPOSSIBLE A LA BASE ORACLE : %s\n\nARRET DU PROBE",PrimaryDBName);
			else
				Message.Format("UNABLE TO ACCESS ORACLE DB : %s\n\nPROBE ABORTED",PrimaryDBName);
			AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="OPEN Local Database\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		StoreOracleError(Message);
		if(LanguageToUse=="FR")
			Message+="\nIMPOSSIBLE D'ACCEDER A LA BASE ORACLE : ";
		else
			Message+="\nUNABLE TO ACCESS ORACLE DB : ";
		Message+=PrimaryDBName;
		if(LanguageToUse=="FR")
			Message+="\n\nARRET DU PROBE";
		else
			Message+="\n\nPROBE ABORTED";
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return FALSE;
	}
	
	return TRUE;
}



void CTspApp::StoreOracleError(CString Message)
{
	CStdioFile FileError;

	CTime t = CTime::GetCurrentTime();
    CString CurrentDate;
   
	CString Path1,Path2;
	Path1=getenv("SERVER_NAME");
	Path1+=STATION_ACCES;
	Path1+="OraError\\";
	Path1+="OraError_";
	Path1+=TesterName;
	Path1+=".log";

	Path2="C:\\TspFile\\OraError.log";
    
	
	CurrentDate=t.Format("%A %B %d %Y  -- %Hh %Mmn %Ss\n");
	

	// try to create OraError_xxxx.log file on the server.
	// if error, try to create it on the PC
	if( !FileError.Open( Path1, CFile::modeWrite | CFile::shareDenyNone | CFile::typeText ) ) 
	{
		if( !FileError.Open( Path1, CFile::modeCreate |CFile::modeWrite | CFile::shareDenyNone | CFile::typeText ) ) 
		{
			if( !FileError.Open( Path2, CFile::modeWrite | CFile::shareDenyNone | CFile::typeText ) ) 
			{
				if( !FileError.Open( Path2, CFile::modeCreate |CFile::modeWrite | CFile::shareDenyNone | CFile::typeText ) ) 
				{
					return;
				}
			}
		}
	}

	FileError.SeekToEnd();
	FileError.WriteString(CurrentDate);
	FileError.WriteString(Message);
	FileError.WriteString("\n");
	FileError.Close();

}



BOOL CTspApp::InitPrbCardInfo()
{
	
	//read probeCard Family
	CPrbCardFamily CAPFamily(&(PrimaryDBAcces));
	
	try
	{
		CAPFamily.m_strSort="";
		CString Filter;	

		Filter.Format("PRBCARDNAM = '%s' AND TESTERFAMILY = '%s' AND NBRSITES = '%d' \
						AND TESTERTYPNAM = '%s' " ,
									CapConf.Name,
									TesterFamily,
									CapConf.NbDUT,
									TesterTypNam);
		
		CAPFamily.m_strFilter=Filter;

		if(!CAPFamily.Open() )
		{
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to open ORACLE DB ...",MB_OK|MB_ICONSTOP);
			return FALSE;
		}
		if(CAPFamily.GetRecordCount()!=0)
		{
			CapConf.Orientation=CAPFamily.m_FLATPOS;
			CapConf.StoredConfig=CAPFamily.m_PRBCARDCONF;
			CapConf.PrbCardID=CAPFamily.m_PRBCARDID;
			CapConf.CleaningMethod= CAPFamily.m_CLEANINGMETHOD;
			CapConf.PadSetToUse= CAPFamily.m_PADSETTOUSE;

			CAPFamily.Close();

		}
		else
		{
			CAPFamily.Close();
			Filter.Format("m_PRBCARDID = '%s' AND TESTERFAMILY = '%s' AND NBRSITES = '%d' " ,
									CapConf.PrbCardID,
									TesterFamily,
									CapConf.NbDUT);
			CAPFamily.m_strFilter=Filter;
			if(!CAPFamily.Open() )
			{
				if(LanguageToUse=="FR")
					AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox( "Unable to open ORACLE DB ...",MB_OK|MB_ICONSTOP);
				return FALSE;
			}
			if(CAPFamily.GetRecordCount()!=0)
			{
				CapConf.Orientation=CAPFamily.m_FLATPOS;
				CapConf.StoredConfig=CAPFamily.m_PRBCARDCONF;
				CAPFamily.Close();

			}
			else
			{
				CString Message;
				if(LanguageToUse=="FR")
					Message.Format("La Famille de CAP : %s pour %s type %s n'est pas definit dans Oracle\
						\nARRET DU PROBE !!",CapConf.Name,TesterFamily,TesterTypNam); 
				else
					Message.Format("Probe Card family : %s for tester %s type %s is not defined in Oracle DB\
						\nPROBE ABORTED !!",CapConf.Name,TesterFamily,TesterTypNam); 
				AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
				CAPFamily.Close();
				return FALSE;
			}
		}
		
		//store the pbdcardfamily acces to be able to retrieve it at the end of the probe
		//to update PRBCARDCONF
		CapConf.PrbCardFamilyFilter=Filter;

	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read CPrbCardFamily  Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		if(LanguageToUse=="FR")
			AfxMessageBox( "Impossible d'acceder aux infos de la Probe Card Family dans Oracle ...\
				\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "Unable to access probe Card informations in Oracle DB ...\
				\nPROBE ABORTED !!",MB_OK|MB_ICONSTOP);
		return FALSE ;
	}

	//---------------------------------


	//-----------------------
	// read probe card info
	CPrbCard CAP(&(PrimaryDBAcces));
	
	try
	{
		CAP.m_strSort="";
		CString Filter;	
		Filter.Format("PRBCARDID = '%s' AND PRBCARDNO = '%d'" ,
									CapConf.PrbCardID,
									CapConf.Num);
		
		CAP.m_strFilter=Filter;

		if(!CAP.Open() )
		{
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to open ORACLE DB ...",MB_OK|MB_ICONSTOP);
			return FALSE;
		}
		if(CAP.GetRecordCount()!=0)
		{
			CapConf.CurrTchCnt=atoi(CAP.m_CURRCOUNTTOUCH);
			CapConf.CleanCAPValue= atoi(CAP.m_CLEANUPFREQ);
			CapConf.Overtravel=atoi(CAP.m_OVERTRAVEL);
			CapConf.MaxTchCnt=atoi(CAP.m_MAXCOUNTTOUCH);
			CAP.Close();

		}
		else
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("La CAP %s No : %d Nbr DUT : %d n'est pas definit dans Oracle\
					\nARRET DU PROBE !!",CapConf.Name,CapConf.Num,CapConf.NbDUT); 
			else
				Message.Format("Probe Card  %s  No : %d Nbr DUT : %d not defined in Oracle DB\
					\nPROBE ABORTED !!",CapConf.Name,CapConf.Num,CapConf.NbDUT); 
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			CAP.Close();
			return FALSE;
		}
	
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read CodePrbCardWS  Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		if(LanguageToUse=="FR")
			AfxMessageBox( "Impossible d'acceder aux infos de la CAP dans Oracle ...\
				\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "Unable to access probe card informations in Oracle DB...\
				\nPROBE ABORTED !!",MB_OK|MB_ICONSTOP);
		return FALSE ;
	}

	return TRUE;

}










BOOL CTspApp::InitTesterFamily()
{
	//-----------------------
	//search the TesterTypNam
	CTester Tester(&(PrimaryDBAcces));

	Tester.m_strSort="";
	Tester.m_strFilter.Format("TESTERNAM = '%s' AND CODSITE = '%s' ",TesterName,ProbeInfo.CodeSite);
	
	
//	CString SQLCmd;

//	SQLCmd.Format("SELECT \"TESTERTYPNAM\"  from \"ATPG\".\"TESTER\" \
//						WHERE	\"TESTERNAM\" = '%s' \
//							AND \"CODSITE\" = '%s' ",TesterName
//													,ProbeInfo.CodeSite);

	try
	{
		if(!Tester.Open()  )
		{
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible d'ouvrir ORACLE ...\
					\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to open ORACLE DB...\
					\nPROBE ABORTED !!",MB_OK|MB_ICONSTOP);
			return FALSE;
		}
		
		if(Tester.GetRecordCount()==0)
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Le testeur %s n'existe pas dans Oracle\
					\nARRET DU PROBE !!",TesterName); 
			else
				Message.Format("Teter %s is not defined in Oracle DB\
					\nPROBE ABORTED!!",TesterName); 
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			Tester.Close();
			return FALSE;
		}

		TesterTypNam=Tester.m_TESTERTYPNAM;
		Tester.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read Tester Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		if(LanguageToUse=="FR")
			AfxMessageBox( "Impossible d'acceder a la table tester ...\
				\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "Unable to access tester table ...\
				\nPROBE ABORTED !!",MB_OK|MB_ICONSTOP);

		return FALSE;
	}
	//------------------------

	
	//-----------------------
	//search the TesterFamily
	CTesterTyp TesterTyp(&(PrimaryDBAcces));
	TesterTyp.m_strSort="";
	CString Filter;
	Filter.Format("TESTERTYPNAM = '%s'" ,TesterTypNam);
	TesterTyp.m_strFilter=Filter;
	try
	{
		if(!TesterTyp.Open() )
		{
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to open ORACLE DB...",MB_OK|MB_ICONSTOP);
			return FALSE;
		}
		
		if(TesterTyp.GetRecordCount()==0)
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Le type du testeur %s n'est pas definit dans Oracle\
					\nARRET DU PROBE !!",TesterName); 
			else
				Message.Format("Tester type %s not defined in Oracle DB\
					\nPROBE ABORTED!!",TesterName); 
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			TesterTyp.Close();
			return FALSE;
		}
		TesterFamily=TesterTyp.m_TESTERFAMILY;
		TesterTyp.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read TesterTyp Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		if(LanguageToUse=="FR")
			AfxMessageBox( "Impossible d'acceder a la table TesterTyp ...\
				\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "Unable to access TesterTyp table ...\
				\nPROBE ABORTED !!",MB_OK|MB_ICONSTOP);
		return FALSE;
	}
	//------------------------

	return TRUE;


}


int CTspApp::CheckStationConfig()
{
	
	if(ProbeInfo.NbrTester==2)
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
					if(LanguageToUse=="FR")
						AfxMessageBox("Impossible de creer le repertoire C:\\TspFile !!!",MB_OK);
					else
						AfxMessageBox("Unable to create the directoty C:\\TspFile !!!",MB_OK);
					return 0;
				}
			}
			else
			{	
				if(LanguageToUse=="FR")
					AfxMessageBox("Impossible d'acceder a C:\\ !!!",MB_OK);
				else
					AfxMessageBox("Unable to access C:\\ !!!",MB_OK);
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
				if(LanguageToUse=="FR")
					Message.Format("La derniere configuration en mode DUAL utilisait le testeur : %s\
						\n\n\nEST-CE CORRECT ?",rString);
				else
					Message.Format("The last configuration for DUAL mode used the tester : %s\
						\n\n\nIS IT CORRECT ?",rString);
				if(AfxMessageBox(Message,MB_YESNO)==IDNO)
					ConfToDo=TRUE;
				else
					HardWareID.SlaveTesterID=rString;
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
				if(LanguageToUse=="FR")
					AfxMessageBox("Impossible de sauver la configuration de la station\
						\nLe probe peut continuer.",MB_OK);
				else
					AfxMessageBox("Warning : Unable to save test station configuration\
						\nYou can continue the probe.",MB_OK);
			}
			else
			{
				FileConf.WriteString(HardWareID.SlaveTesterID);
				FileConf.Close();
			}

		}
	}
	return 1;


}

BOOL CTspApp::ResetPrbTstMapInProgress(CString TesterName)
{
	
	//read probeCard Family
	CPrbTstMap CPrbTstMap(&(PrimaryDBAcces));
	
	try
	{
		CPrbTstMap.m_strSort="";
		CString Filter;	

		Filter.Format("TESTERNAM = '%s' AND \"CODSITE\" = '%s' AND INPROGRESS_YN = 'Y'" ,TesterName,ProbeInfo.CodeSite);
		CPrbTstMap.m_strFilter=Filter;

		if(!CPrbTstMap.Open() )
		{
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to open ORACLE DB ...",MB_OK|MB_ICONSTOP);
			return FALSE;
		}
		if(CPrbTstMap.GetRecordCount()!=0)
		{
			do
			{
				CPrbTstMap.Edit();
				CPrbTstMap.m_INPROGRESS_YN="N";
				CPrbTstMap.Update();
				CPrbTstMap.MoveNext();
			}while(!CPrbTstMap.IsEOF());

		}
		CPrbTstMap.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Reset all PrbTstMap table (InProgress_YN = N)\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		return FALSE ;
	}
	return TRUE;
}



BOOL CTspApp::ReadRootPrgmDir()
{
	//search the Root dir to acces the testprgm
	CTestProgram TstPrgm(&(PrimaryDBAcces));

	
	
	CString SQLCmd;

	SQLCmd.Format("SELECT \"DATEREL\", \"PRGROOTDIR\"  from \"ATPG\".\"TSTPROGRAM\" \
						WHERE	\"PRODID\"			= '%s%s' \
							AND \"PRODCOD\"			= '%s' \
							AND \"PRBTYPE\"			= '%s' \
							AND \"TESTERFAMILY\"	= '%s' \
							AND \"NBRSITES\"		= '%d' " ,
									ProbeInfo.Produit,\
									ProbeInfo.Revision,\
									ProbeInfo.Code,\
									ProbeInfo.ProbeOracle,\
									TesterFamily,\
									ProbeInfo.NbDUT);



	try
	{
		if(!TstPrgm.Open(2,SQLCmd)  )
		{
			if(LanguageToUse=="FR")
				AfxMessageBox( "Impossible d'ouvrir ORACLE ...\
					\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox( "Unable to open ORACLE DB...\
					\nPROBE ABORTED!!",MB_OK|MB_ICONSTOP);
			return FALSE;
		}
		
		if(TstPrgm.GetRecordCount()==0)
		{
			CString Message;
			if(LanguageToUse=="FR")
				Message.Format("Pas de record TSTPROGRAM dans Oracle pour :\
								\nProduit	: %s%s \
								\nCode		: %s\
								\nProbe		: %s\
								\nNbr sites	: %d\
								\nTester	: %s\
								\nImpossible de demarrer le Probe !!!",
									ProbeInfo.Produit,\
									ProbeInfo.Revision,\
									ProbeInfo.Code,\
									ProbeInfo.ProbeOracle,\
									ProbeInfo.NbDUT,\
									TesterFamily);
			else
				Message.Format("No TSTPROGRAM record in oracle for  :\
								\nProduct	: %s%s \
								\nCustomer Code		: %s\
								\nProbe		: %s\
								\nNbr DUTs	: %d\
								\nTester	: %s\
								\nUnable to start the Probe !!!",
									ProbeInfo.Produit,\
									ProbeInfo.Revision,\
									ProbeInfo.Code,\
									ProbeInfo.ProbeOracle,\
									ProbeInfo.NbDUT,\
									TesterFamily);


				
			AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
			TstPrgm.Close();
			return FALSE;
		}

		ProbeInfo.RootPrgmDir=TstPrgm.m_PRBTYPE;
		TstPrgm.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read Tester Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		if(LanguageToUse=="FR")
			AfxMessageBox( "Impossible d'acceder a la table tstprogram ...\
				\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "Unable to access tstprogram table ...\
				\nPROBE ABORTED !!",MB_OK|MB_ICONSTOP);

		return FALSE;
	}
	if(ProbeInfo.RootPrgmDir.GetLength()==0)
	{
		if(LanguageToUse=="FR")
			AfxMessageBox( "Le champ PrgmRootDir de la table tstprogram est NULL...\
				\nARRET DU PROBE !!",MB_OK|MB_ICONSTOP);
		else
			AfxMessageBox( "The field PrgmRootDir in the tstprogram table is NULL...\
				\nPROBE ABORTED !!",MB_OK|MB_ICONSTOP);
	}

	return TRUE;
}

void CTspApp::ReadDecimalSeparator()
{
	//search the Root dir to acces the testprgm
	CSetupPrb SetupPrb(&(PrimaryDBAcces));
	ProbeInfo.DecimalSeparator.Empty();
	try
	{
		if(!SetupPrb.Open()  )
		{
			return ;
		}
		
		if(SetupPrb.GetRecordCount()!=0)
		{
			CString Sep;
			Sep.Empty();
			int CountMax=100;
			do
			{
				if(SetupPrb.m_XSTEP.FindOneOf(".,")==-1)
				{
					SetupPrb.MoveNext();
					CountMax--;
				}
				else
				{
					if(SetupPrb.m_XSTEP.Find(".")!=-1)
						Sep=".";
					else
						Sep=",";
				}

			}while(!SetupPrb.IsEOF() && Sep.IsEmpty() && CountMax >0);
			ProbeInfo.DecimalSeparator=Sep;
		}
		SetupPrb.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Read SetupPrb Table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		StoreOracleError(Message);
		return;
	}

	return;
}

//Find the release used by Nextest for HD tester
CString CTspApp::NexTestRelease()
{
	CString NextestRelease;
	char  ValueName[200];
	char lpSubKey[1000]="SOFTWARE\\NexTest";
	DWORD dwcValueName = 200,retCode, retValue,j;

	HKEY hKey1;
	retCode = RegOpenKeyEx (HKEY_LOCAL_MACHINE, //Open the registry
							lpSubKey,
							 0,
							 KEY_ENUMERATE_SUB_KEYS |
							 KEY_EXECUTE |
							 KEY_QUERY_VALUE,
							 &hKey1);

	if(retCode == ERROR_SUCCESS) //Base opened
	{
		for (j = 0, retValue = ERROR_SUCCESS; retValue == ERROR_SUCCESS; j++)
		{
			dwcValueName = 128;
			ValueName[0] = '\0';
			unsigned char  bData[200];
			unsigned long cbData=200;
			retValue = RegEnumValue(hKey1, j, ValueName,
									&dwcValueName,
									NULL,
									NULL,		//&dwType
									bData,		//&bData
									&cbData);	//&bcData
			if(retValue == ERROR_SUCCESS)
			{
				if(strcmp(ValueName,"CurrentRelease")==0)
				{
					NextestRelease=bData;
					RegCloseKey (hKey1); 
					return NextestRelease;
				}
			}
		}
	}

	RegCloseKey (hKey1); 
	return "NOT_FOUND";
}

bool CTspApp::RetrieveCtrlAddress(CStringArray *Ip_Site)
{
	CFile myfile;
	CStringArray HsbNbre;
	CString buf,NumCtrl,AdrrCtrl;
	int n;

	if(!SetCurrentDirectory("C:\\TspFile\\"))
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Impossible d'acceder au repertoire : C:\\TspFile\\");
		else
			Message.Format("Unable to access at directory : C:\\TspFile\\");
		AfxMessageBox(Message,MB_OK);
		return FALSE;
	}

	if(myfile.Open("CtrIpAddress.txt",CFile::modeRead))
	{
		CArchive ar(&myfile,CArchive::load);
		while(ar.ReadString(buf))
		{
			NumCtrl.Format("%s",buf);
			if(NumCtrl.Find("HSB") != -1) // to load only the site and not the ipc
			{
				n = NumCtrl.Find(" ",NumCtrl.Find("HSB"));
				NumCtrl=NumCtrl.Mid(n,NumCtrl.Find(')',n)-n);
				NumCtrl.Remove(' ');
				HsbNbre.Add(NumCtrl); //Number of controller
						
				AdrrCtrl.Format("%s",buf);
				n = AdrrCtrl.Find("10.1.1.");

				if(n != -1)
				{
					AdrrCtrl=AdrrCtrl.Mid(n,AdrrCtrl.Find(' ',n)-n);
					Ip_Site->Add(AdrrCtrl); //@ of controller
				}
				else
				{
					//simulation Mode
					n = AdrrCtrl.Find("127.0.0.");
					if(n != -1)
					{
						AdrrCtrl=AdrrCtrl.Mid(n,AdrrCtrl.Find(' ',n)-n);
						Ip_Site->Add(AdrrCtrl); //@ of controller
					}

				}
			}
		}
	}
	else
	{
		CString Message;
		if(LanguageToUse=="FR")
			Message.Format("Impossible d'ouvrir le fichier  : C:\\TspFile\\CtrIpAddress.txt");
		else
			Message.Format("Unable to open file  : C:\\TspFile\\CtrIpAddress.txt");
		AfxMessageBox(Message,MB_OK);
		return FALSE;
	}
	myfile.Close();

	//Sort the table if Controler number is not sorted
	int i=0,min,m;
	bool Flag;
	CString tmp;
	while(i<HsbNbre.GetSize())
	{
		Flag = false;
		min = atoi(HsbNbre.GetAt(i));
		for(int j = i; j<HsbNbre.GetSize() ; j++)
		{
			if(min > atoi(HsbNbre.GetAt(j)))
			{
				min = atoi(HsbNbre.GetAt(j));
				m=j;
				Flag=true;
			}
		}
		if(Flag)
		{
			tmp = HsbNbre.GetAt(i);
			HsbNbre.SetAt(i,HsbNbre.GetAt(m)); //Swap number of controler
			HsbNbre.SetAt(m,tmp);

			tmp = Ip_Site->GetAt(i);
			Ip_Site->SetAt(i,Ip_Site->GetAt(m)); //Swap @ of controler
			Ip_Site->SetAt(m,tmp);
		}
		i++;
	}
	return true;
}
