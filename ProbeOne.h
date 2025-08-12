//ProbeOne.h

//#include "define.h"

#include <decl-32.h>

#include "DualForString.h"
#include "Dual.h"
#include "PrbTstMap.h"
#include "FeLotWafMap.h"

#include "DiesMap.h"
#include "PrbCard.h"
#include "Tester.h"
#include "TransfetBar.h"
#include "PrbCardFamily.h"
#include "TstStation.h"
#include "PrbMarkInsp.h"
#include "SetupPrb.h"
#include "MapCod.h"
#include "Prober.h"
#include "SetupRecipe.h"
#include "Recipe.h"
#include "SetupSkippedDiceLst.h"


CArray  <WAFERMAP,WAFERMAP > WaferMap[2];



//int CheckAndRenameExistingfile(int wafer);
void WaitingEOT(HWND parent);
void ThreadProbeOne(HWND parent);
void OnEOT(HWND parent);
void CheckProberState(HWND parent,BOOL FlagLoadWafer=FALSE);
void ThreadStartLot(HWND parent);
int CheckProfileAndAlign(HWND parent);
int CheckWaferID(HWND parent,int WaferInProgress);
int Init_Prober_parameters(HWND parent);
void SendProber(CString Cmd,CString Expected,int Timout,HWND parent,CString Message,int ProberType=EG_4090);
void CreateFileHeader(HWND parent);
int LoadWaferProfileAlign(HWND parent);
int CreateSetupInProgress(int Wafer,HWND parent);
//int CreateWaferMap(int wafer,HWND parent);
BOOL CheckDirectory(char Path[],char basedir[],char namedir[]) ;

void UnloadAllWafers(HWND parent);
void WaitProberReady(HWND parent);
int DownLoadProberSetup(HWND parent,CString EGVersion,CString PadSetToUse,CString CleaningMethod,CArray<CPoint,CPoint>* SkipList);
void UpdateCAPinOracle(HWND parent);
void StoreResultsInOracle(HWND parent);
BOOL StoreSessionInOracle(HWND parent);
BOOL InitOvertravel(HWND parent);
BOOL CopyFileInDataMap(HWND parent);
void UpdateStationStatus(HWND parent, CString Status);
BOOL UpdateFileStationState(HWND parent,CString StationState);
BOOL ChuckTypeManagement(HWND parent);

//BOOL GlobalOpenRemoteDB(void);
BOOL GlobalOpenPrimaryDB(void);
BOOL GlobalOpenPrimaryDB2handler(void);
BOOL GlobalOpenPrimaryDB3handler(void);
BOOL GlobalOpenPrimaryDB4handler(void);
BOOL GlobalOpenPrimaryDB5handler(void);


BOOL UpdateLocalTable(HWND parent,BOOL EndSession);
BOOL UpdateProbeParam(HWND parent);
//BOOL UpdateRemoteTable();

BOOL StoreWaferMap(int wafer);
//BOOL CreateRemoteDiesMap(int wafer);

//BOOL CreateLocalFeLotWafMap(int wafer);
//BOOL CreateRemoteFeLotWafMap(int wafer);

BOOL CreateLocalPrbSession(HWND parent );
//BOOL CreateRemotePrbSession();
BOOL CreateLocalMapCod(HWND parent );

//time management
CTime GetOracleDate();

CString GetEGVersion(HWND parent);
BOOL ReadRecipeStatus(HWND parent,CString EGVersion,CString CleaningMethod,CString PadSet);
int OptimizedNoRecipe(HWND parent);
BOOL InitTchDwnList(HWND parent,int NoRecipe,CArray<CPoint,CPoint>* RecipeList);
BOOL InitProbeRecipe(HWND parent,CArray<CPoint,CPoint>* RecipeList);

//Skip List Management
BOOL ReadSkipList(HWND parent,CArray<CPoint,CPoint>* SkipList);
BOOL InitSkipList(HWND parent,CArray<CPoint,CPoint>* SkipList);


//time measurement
clock_t start_waf, finish_waf;
clock_t start_test, finish_test;
clock_t start_session, finish_session;
double WaferDuration;

//buffer for binning before to write in the CurrentmapFile
static CArray<CString,CString> BinBuffer;


CStdioFile WaferMapFile;
CStdioFile CurrWafFile;

//Variable to check the previous X & Y (to be able to catch "Abort on going test" on the prober
//TSP 3.1
/*CString	Previous_X_Y;
CString	PreviousTestResult;
*/



BOOL ResetDieForPMI(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* ReceivePrb=&ptrApp->DataFromPrb;

	int retry;

	do
	{
		retry=IDCANCEL;
		SendProber("$LSCL\"DieForPMI\"","MC",T30s,parent,"Reset \"DieForPmi\" List ...");
		if(*ReceivePrb=="MF")
		{
			retry=AfxMessageBox( "UNABLE TO FLUSH THE \"DieForPmi\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
		}
	}while(retry==IDRETRY);
	if(*ReceivePrb=="MF")
		return FALSE;
	else
		return TRUE;
}


BOOL InitPMIList(HWND parent,BOOL FirstCheck)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 TspStatus=&ptrApp->TspStatus; 
    int*     ProberStatus=&ptrApp->ProberStatus;
    HARDWAREID* HardWareID=&ptrApp->HardWareID;

	char CmdList[150];
	char newXY[10];
	CPoint XY;
	int i;
	int j;

	
	if(ptrApp->ProbeInfo.NbPMICoord==0)
	{
		
		if(FirstCheck)
		{
			ptrApp->ProbeInfo.PMIEnable=FALSE;
			CString Message;
			if(ptrApp->LanguageToUse=="FR")
				Message.Format("Pas de coordonnees de puce dans Oracle pour le PMI (Setup : \"%s\")\
					\nPrevenir l'engineering pour correction!!\
					\n\nVoulez vous continuer le probe sans PMI ?",ptrApp->ProbeInfo.NoSetup);
			else
				Message.Format("No die coordinate in Oracle for PMI (Setup : \"%s\")\
					\nInform engineering for correction!!\
					\n\nDo you want to continue without PMI ?",ptrApp->ProbeInfo.NoSetup);

			if(AfxMessageBox(Message,MB_YESNO)==IDNO)
			{
				*ProberStatus=READY;
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				return FALSE;
			}
		}
		return TRUE;
	}
	else
	{
		if(FirstCheck)
			ptrApp->ProbeInfo.PMIEnable=TRUE;

		int indexPMI=ptrApp->ProbeInfo.NbPMICoord;
		do
		{

			indexPMI--;

			i=0;
			j=0;
			strcpy(CmdList,"$LSAD\"DieForPMI\"");
			do
			{
				XY=((CProbe*)parent)->OffsetSiteCap.GetAt(i);
				sprintf(newXY,"X%dY%d",XY.x+ptrApp->ProbeInfo.PMICoord[indexPMI].x,XY.y+ptrApp->ProbeInfo.PMICoord[indexPMI].y);
				strcat(CmdList,newXY);
				j++;
				if(j==9)
				{
					SendProber(CmdList,"MC",T30s,parent,"Init \"DieForPMI\" List ...");
					strcpy(CmdList,"$LSAD\"DieForPMI\"");
					j=0;
				}
				i++;
				


			}while(i<((CProbe*)parent)->OffsetSiteCap.GetSize());

			if(j!=0)
				SendProber(CmdList,"MC",T30s,parent,"Init \"DieForPMI\" List ...");
			
			
		}while(indexPMI!=0);	
	}
	return TRUE;
}


void ThreadStartLot(HWND parent)
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 TspStatus=&ptrApp->TspStatus; 
    int*     ProberStatus=&ptrApp->ProberStatus;
    HARDWAREID* HardWareID=&ptrApp->HardWareID;

	
	//time measurement 
	start_session = clock();
	ptrApp->ProbeInfo.ProbeParam="";	
	
	//init flag for oracle acces
	ptrApp->ThreadStoreOracleRunning=FALSE;

   	if(!((CProbe*)parent)->init_GPIB(parent))
	{
		*ProberStatus=READY;
		((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
		((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
		return;
	}

	//----------------------------------------------------
	//read prober_parameters file and execute each command
	// this file is located on the server in the /Prober directory
//	Init_Prober_parameters(parent);
	


	//**************
	// Ask Prober ID
	char tempProberID[10];
	char tempStationID[10];
	if(ptrApp->ProbeInfo.ProberName.Find("EG")!=-1)
	{
		SendProber("ID","EG-",T30s, parent,"Prober Identification ...");
    
		//check station ID
		char IDFromProber[255];
		strcpy(IDFromProber,*ReceivePrb);
		char* beginID;

		if(strstr(IDFromProber,"EG-")==NULL || strstr(IDFromProber,"St-")==NULL)
		{
			CString Message;
			if(ptrApp->LanguageToUse=="FR")
				Message.Format("Numero (ou format) du Prober ou de la Station Incorrect \nValeur retourner par le prober : %s",*ReceivePrb);
			else
				Message.Format("Number (or format) for Prober or test Station is not correct \nValue returned : %s",*ReceivePrb);
			AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
			*ProberStatus=READY;
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);

			return;
		}
		beginID=strstr(IDFromProber,"EG-");
		sscanf(beginID,"%s %s",tempProberID,tempStationID);

		ptrApp->HardWareID.StationID.Format("%s",tempStationID);
		ptrApp->HardWareID.StationID.MakeUpper();
		ptrApp->HardWareID.ProberID.Format("%s",tempProberID);

	}
	else
	{
		ptrApp->HardWareID.StationID.Format("%s",ptrApp->ProbeInfo.StationName);
		ptrApp->HardWareID.StationID.MakeUpper();
		ptrApp->HardWareID.ProberID.Format("%s",ptrApp->ProbeInfo.ProberName);
		strcpy(tempStationID,ptrApp->HardWareID.StationID);
	}



	ptrApp->HardWareID.TesterID.Format("%s",ptrApp->TesterName);

	CString TesterIDForDisplay;
	if(ptrApp->ProbeInfo.NbrTester > 1)
		TesterIDForDisplay.Format("%s + %s",ptrApp->TesterName,ptrApp->HardWareID.SlaveTesterID);
	else
		TesterIDForDisplay.Format("%s",ptrApp->TesterName);




















    //update ID information on the PROBE view
    CEdit* Station  =(CEdit*)((CProbe*)parent)->GetDlgItem(IDC_STATION);
    CEdit* Tester   =(CEdit*)((CProbe*)parent)->GetDlgItem(IDC_TESTER);
    CEdit* Prober   =(CEdit*)((CProbe*)parent)->GetDlgItem(IDC_PROBER);
    
	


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

     
    Station->SetWindowText(HardWareID->StationID);
    Station->SetFont( &my_font, TRUE );

    Tester->SetWindowText(TesterIDForDisplay);
    Tester->SetFont( &my_font, TRUE );

    Prober->SetWindowText(HardWareID->ProberID);
    Prober->SetFont( &my_font, TRUE );


	UpdateStationStatus(parent,"SETUP");


	
	//***************************************
	//define the way to store current mapping
    CString StationPath;
	StationPath=SERVER_NAME;
    StationPath+=STATION_ACCES;
    StationPath+=HardWareID->StationID;
    strcpy(((CProbe*)parent)->StationPath,StationPath);
	char ch_StationPath[100];
	strcpy(ch_StationPath,StationPath);

	char temp[255];
	strcpy(temp,SERVER_NAME);
	strcat(temp,STATION_ACCES);


	if(!CheckDirectory(ch_StationPath,temp,tempStationID ))
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Impossible de creer le directory de la station sur le server",MB_OK);
		else
			AfxMessageBox("Unable to create the station directory on the server",MB_OK);
        *ProberStatus=READY;
		((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
		((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
		return ; 
	}
	
    StationPath+="\\CurrentMapp.txt";
	//strcpy(((CProbe*)parent)->pCurrentMapp,"\\\\PCS_155\\MyServer\\STATION\\ST_01\\CurrentMapp.txt");
    strcpy(((CProbe*)parent)->pCurrentMappRemote,StationPath);


	//!!27022019:LBs:Added creation of local directory
	CString LocalDir;
	//E:\Tsp will be the directory where to save local currentmap
	//!!Changed to D: because J800 doesn't have E: drive...
	LocalDir=LOCALMAP_PATH;
	//create LocalDir directory on the local E Drive
	if(!SetCurrentDirectory(LocalDir))
	{
		if(SetCurrentDirectory(LOCALMAP_DRIVE))
		{
			if(!CreateDirectory(LOCALMAP_DIR,NULL))
			{	
				AfxMessageBox("Unable to create directory D:\\Tsp !!!",MB_OK);
				return ;
			}
		}
		else
		{	
			AfxMessageBox("Unable to access D:\\ !!!",MB_OK);
			return ;
		}
	}	
    LocalDir+="\\CurrentMapp.txt";
    strcpy(((CProbe*)parent)->pCurrentMappLocal,LocalDir);



	//------------------------------------
	//SET METHOD for GPIB enhanced protocol
	//SendProber("SM15M1010111111110","MC",T30s, parent);

    //check if setup is correct
	//check EG revision 
	CString EGVersion;
	EGVersion=GetEGVersion(parent);
	CString TmpMess;
	BOOL ErrorFlag=FALSE;

	if(EGVersion=="UNKNOWN")
	{
		TmpMess.Format("Prober : %s is not defined in Oracle (Prober Table)\nContact engineering !!",ptrApp->HardWareID.ProberID);
		ErrorFlag=TRUE;
	}
	else if(EGVersion.GetLength()==0)
	{
		TmpMess.Format("No EG version in Oracle (Prober Table) for Prober : %s \nContact engineering !!",ptrApp->HardWareID.ProberID);
		ErrorFlag=TRUE;
	}
	else if(EGVersion.GetAt(0) != '6' 
		&&  EGVersion.GetAt(0) != '7' 
		&&  EGVersion.GetAt(0) != '9' 
		&&  EGVersion.GetAt(0) != '2'  //2 is for OPUS prober
		&&  EGVersion.GetAt(0) != '1') //1 is for TEL  prober
	{
		TmpMess.Format("EG version : %s is not a correct value for Prober : %s \nContact engineering !!",EGVersion,ptrApp->HardWareID.ProberID);
		ErrorFlag=TRUE;
	}

	if(ErrorFlag==TRUE)
	{
		AfxMessageBox(TmpMess,MB_OK);
		*ProberStatus=READY;
		((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
		((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
		return;
	}
	
	CString EGSetupVersion;
	///use first digit for rev 6 & 7 and the full description for EG9

	/*	removed in TSP4.74 to manage EG 7 release in ASE
	if((EGVersion.GetAt(0)=='6' || EGVersion.GetAt(0)=='7'))&& (||) 
		EGSetupVersion='6';
	else
	*/
	
	// Restore EG6 & 7 compatibility for Rousset and EKB
//	if(		(EGVersion.GetAt(0)=='6' || EGVersion.GetAt(0)=='7') 
//		&&	(ptrApp->ProbeInfo.CodeSite =='R' || ptrApp->ProbeInfo.CodeSite =='E' )
//		)
//		EGSetupVersion='6';
//	else
		//!!21092022:LBs:Issue with setup v7 on EGv7: Set EGSetupVersion with actual version
		//					... then manage retro-compatibility in dedicated function
		EGSetupVersion=EGVersion;

 
	
	

	
	
	
	//in startlot
	if(ptrApp->DownLoadFlag==TRUE && ptrApp->ProbeInfo.ProberType.Find("4090")!=-1  && ptrApp->ProbeInfo.ProberType!= "PRECIO" && ptrApp->ProbeInfo.ProberType!= "OPUS" )
	{

		//check if there is a skip list in Oracle for the selected setup.
		CArray<CPoint,CPoint> SkipList;
		ReadSkipList( parent,&SkipList);

		//compare the setup expected with the current setup
		SendProber("$?PDCU","?",T30s, parent,"Identification du setup charge sur le prober ...");
		if(ptrApp->ProbeInfo.SetupProber!=ReceivePrb->Mid(1,ReceivePrb->GetLength()-2))
		{
			CString TmpMess;
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Votre Setup Prober est incorrect (Mauvais produit ou mauvaise revision)\n\nCommencer le chargement du setup reseau";
			else
				TmpMess="Setup prober is not correct (Bad product or revision)\n\nStart the download";

			if(AfxMessageBox(TmpMess,MB_OKCANCEL)==IDCANCEL)
			{
				*ProberStatus=READY;
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				return;

			}
			ptrApp->DownLoadFlag=TRUE;
		}
		else 
			ptrApp->DownLoadFlag=FALSE;


		
		//download prober setup
		if(ptrApp->DownLoadFlag==TRUE)
		{
			if(DownLoadProberSetup(parent,EGSetupVersion,ptrApp->CapConf.PadSetToUse,ptrApp->CapConf.CleaningMethod,&SkipList)==0)
			{
				*ProberStatus=READY;
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				return;
			}
			else
			{
				CString TmpMess;
				if(ptrApp->LanguageToUse=="FR")
					TmpMess="INSTALLER LA CARTE A POINTES AVANT DE CONTINUER \n\n";
				else
					TmpMess="INSTALL PROBE CARD BEFORE TO CONTINUE\n\n";

				if(AfxMessageBox(TmpMess,MB_OKCANCEL)==IDCANCEL)
				{
					*ProberStatus=READY;
					((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
					((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
					return;
				}

			}
		}
		else
		{
			if(SkipList.GetSize()>0)
			{
				if(!InitSkipList(parent,&SkipList))
				{
					*ProberStatus=READY;
					((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
					((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
					return;
				}
			}

			CString TmpMess;
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="LE SETUP PROBER EST CORRECT.\nLA CARTE A POINTES DOIT ETRE INSTALLEE AVANT DE CONTINUER \n\nAppuyer sur OK si l'installation est correcte\n";
			else
				TmpMess="SETUP PROBER IS CORRECT.\nPROBE CARD HAS TO BE INSTALLED BEFORE TO CONTINUE \n\nClick OK if installation is correct\n";
			
	


			if(AfxMessageBox(TmpMess,MB_OKCANCEL)==IDCANCEL)
			{
				*ProberStatus=READY;
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				return;
			}
		}

	}
	else if(ptrApp->ProbeInfo.ProberType.Find("4090")!=-1 )
	{
		CString TmpMess;
		if(ptrApp->LanguageToUse=="FR")
			TmpMess="ATTENTION, VOUS UTILISEZ UN SETUP NON RECONNU PAR LE RESEAU.\nLA CARTE A POINTES DOIT ETRE INSTALLEE AVANT DE CONTINUER \n\nAppuyer sur OK si l'installation est correcte\n";
		else
			TmpMess="ATTENTION, YOUR SETUP IS NOT RECOGNIZE BY ORACLE.\nPROBE CARD HAS TO BE INSTALLED BEFORE TO CONTINUE \n\nClick OK if installation is correct\n";

		if(AfxMessageBox(TmpMess,MB_OKCANCEL)==IDCANCEL)
		{
			*ProberStatus=READY;
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
			return;
		}
	}
	else if(ptrApp->ProbeInfo.ProberType== "PRECIO" || ptrApp->ProbeInfo.ProberType == "OPUS" )
	{

		//get Setup prober name
		CSetupPrb SetupPrb(&(ptrApp->PrimaryDBAcces));
		
		if(!GlobalOpenPrimaryDB())
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Acces Impossible a la base ORACLE pour identification du setup prober\
				\nImpossible de demarrer le probe !!",MB_OK);
			else
				AfxMessageBox("Unable to access ORACLE DB to identify the prober setup\
				\nPROBE ABORTED !!",MB_OK);

			return ;
		}

		try
		{
		
			SetupPrb.m_strSort="";
			SetupPrb.m_strFilter.Format("NOSETUP = '%s' AND CODSITE = '%s' AND EG_VERSION = '%s' AND PADSET = '%s' and EG_VERSION='%s'",
				ptrApp->ProbeInfo.NoSetup,ptrApp->ProbeInfo.CodeSite,EGSetupVersion,ptrApp->CapConf.PadSetToUse,EGSetupVersion);//,ptrApp->CapConf.CleaningMethod);

			SetupPrb.Open();

			if(SetupPrb.GetRecordCount()==0)
			{
				CString Message;
				Message.Format("Setup prober %s isn't defined\
						\nUnable to start the probe",ptrApp->ProbeInfo.NoSetup);

				ptrApp->PrimaryDBAcces.Close(); //added to solve access issue

				AfxMessageBox(Message,MB_OK);
				return;
			}

			ptrApp->ProbeInfo.SetupProber= SetupPrb.m_PROBERSETUPNAM;
			
			SetupPrb.Close( );
			ptrApp->PrimaryDBAcces.Close(); //added to solve access issue

		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Read SetupPrb  Table\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			ptrApp->StoreOracleError(Message);

			ptrApp->PrimaryDBAcces.Close(); //added to solve access issue

			AfxMessageBox( "Unable to read SetupPrb table in Oracle DB...",MB_OK|MB_ICONSTOP);
			return  ;
		}



	//---------------------------------------------
		if(ptrApp->ProbeInfo.ProberType == "PRECIO")
			SendProber("RSTAT","SRQ52",T30s, parent,"START PROBE...",TEL_PRECIO);
//		AfxMessageBox(*ReceivePrb,MB_OK);


		//set lot number : used to save the results on the network under this "LotName" directory 
		// OCR Id is part of the data created under this directory
		if(ptrApp->ProbeInfo.ProberType == "PRECIO")
		{
			CString Cmd;
			Cmd.Format("L101%s",ptrApp->ProbeInfo.Lot);
			for(int i=Cmd.GetLength();i<24;i++)
				Cmd+=" ";
			SendProber(Cmd,"SRQ59",T30s, parent,"Init Lot Id on the prober...",TEL_PRECIO);

			ptrApp->ProbeInfo.FirstWaf=TRUE;

			//ajouter SRQ4a au milieu
			Cmd.Format("N%s",ptrApp->ProbeInfo.SetupProber);
			//SendProber("N59Z13- -2-S 12345 S0","SRQ59+SRQ4a+SRQ46",T30s, parent,"START PROBE...",TEL_PRECIO);
			SendProber(Cmd,"SRQ59",T30s, parent,"START PROBE...",TEL_PRECIO);

			if(*ReceivePrb=="5a")
			{
				CString Message;
				Message.Format("0x5a received. Probe Aborted by Prober-Step1\nCHECK IF SETUP PROBER %s IS AVAILABLE ON THE FTP SERVER",ptrApp->ProbeInfo.SetupProber);
				AfxMessageBox(Message,MB_OK);
				return;
			}
			

			
			//Add wafer selection here 
			//Cassette MAP must be ON ==> wait for SRQ70
			//ask cassette map : ?CS,1 ==> will receive : 1111111111111111111111111 with a 0 on empty slots 
			//Set wafers to probe : CS,1,1111111111111111111111111 with 0 on wafers to test
			//Wait SRQ59
			
			SendProber("","SRQ70",T30s, parent,"Check if Cassette Map is ON...",TEL_PRECIO);
			if(*ReceivePrb!="70")
			{
				AfxMessageBox("CASSETTE MAP must be set at YES in the setup\nSee : SETUP + OPERATION PARAMETERS + GPIB\n\n-------------   PROBE ABORTED -------------",MB_OK);
				SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
				return;
			}
			
			SendProber("?CS,1","?",T30s, parent,"Ask Cassette Map detail...",TEL_PRECIO);
			
			if(ReceivePrb->GetLength()!=25)
			{
				CString TmpMess;
				TmpMess.Format("Received : %s - It is not the format expected for Cassette map.\nCheck with engineering\n\n --------- PROBE ABORTED ---------",*ReceivePrb);
				AfxMessageBox(TmpMess,MB_OK);
				SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
				return;
			}

			//Prepare wafer list
			CString WaferListFromProber	=*ReceivePrb;
			CString WaferToTest			="1111111111111111111111111";
			CString MessErrorList;
			BOOL WaferListError=FALSE;
			for(i=0;i<25;i++)
			{
				if(WaferListFromProber.GetAt(ptrApp->ProbeInfo.Waferlist[i]-1)!='1')
				{
					CString Tmp;
					Tmp.Format("Wafer : %02d is missing\n",ptrApp->ProbeInfo.Waferlist[i]);
					MessErrorList+=Tmp;
					WaferListError=TRUE;
				}

				WaferToTest.SetAt(ptrApp->ProbeInfo.Waferlist[i]-1,'0');
			}
			if(WaferListError==TRUE)
			{
				MessErrorList+="---------- PROBE ABORTED  --------------";
				AfxMessageBox(MessErrorList,MB_OK);
				SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
				return;

			}
			Cmd.Format("CS,1,%s",WaferToTest);
			SendProber(Cmd,"SRQ59",T30s, parent,"Init wafer list...",TEL_PRECIO);
		}

		//start com for OPUS prober
		SendProber("","SRQ4a",T300s, parent,"Wait Initial Wafer Of lot...",TEL_PRECIO);
		if(*ReceivePrb=="5a")
		{
			AfxMessageBox("0x5a received. Probe Aborted by Prober-Step2",MB_OK);
			return;
		}
		if(*ReceivePrb!="46") //!!LBs:Sometimes we receive 46 when we wait for 4a before, so if we have received already 46, no need to wait for it again
		{
			SendProber("","SRQ46",T30s, parent,"Wait Initial Die Of Wafer...",TEL_PRECIO);
		}
		if(*ReceivePrb=="5a")
		{
			AfxMessageBox("0x5a received. Probe Aborted by Prober-Step3",MB_OK);
			return;
		}

		
		
		//		AfxMessageBox(*ReceivePrb,MB_OK);

		
//		SendProber("f2","?",T30s, parent,"Read Prober Temperature...",TEL_PRECIO);
//		SendProber("h-020","SRQ59",T30s, parent,"Set Prober Temperature...",TEL_PRECIO);

//		SendProber("?V2","?",T30s, parent,"Read Prober Name...",TEL_PRECIO);
//		AfxMessageBox(*ReceivePrb,MB_OK);



/*		SendProber(Cmd,"SRQ59",T30s, parent,"START PROBE...",TEL_PRECIO);
		SendProber("aNS","SRQ59+SRQ70",T30s, parent,"Read Cassette info...",TEL_PRECIO);
		SendProber("?CS,1","?",T30s, parent,"Read Cassette info...",TEL_PRECIO);
		AfxMessageBox(*ReceivePrb,MB_OK);
		SendProber("CS,1,1111111111110111111111111","SRQ59",T30s, parent,"Write Cassette info...",TEL_PRECIO);
		SendProber("?CS,1","?",T30s, parent,"Read Cassette info...",TEL_PRECIO);
		SendProber("CS,1,1111111111111011111111111","SRQ59",T30s, parent,"Write Cassette info...",TEL_PRECIO);
		SendProber("?CS,1","?",T30s, parent,"Read Cassette info...",TEL_PRECIO);
		SendProber("","SRQ4a",T30s, parent,"Start the lot ...",TEL_PRECIO);
		SendProber("","SRQ46",T30s, parent,"On initial die...",TEL_PRECIO);
*/
	}
	

	

	//***************
	// Ask CAP Config
	if(ptrApp->ProbeInfo.ProberType.Find("4090")!=-1)
	{
		SendProber("$?PCOF","N",T30s, parent,"Probe Card Parametres  ...");
		//update CAP struct whith the config returned by the prober
		ptrApp->CapConf.Config = *ReceivePrb;
	}
	else if (ptrApp->ProbeInfo.ProberType== "PRECIO" || ptrApp->ProbeInfo.ProberType == "OPUS")
	{
		SendProber("G","?",T30s, parent,"READ Prbcard config...",TEL_PRECIO);
		CString Tmp;
		Tmp=*ReceivePrb;


		CString TmpPrbCardConf;
		if(ptrApp->ProbeInfo.ProberType== "PRECIO" || ptrApp->ProbeInfo.ProberType == "OPUS")
		{
			if(Tmp.GetAt(62)=='F')
			{
				SendProber("G#003","?",T30s, parent,"READ Prbcard shape...",TEL_PRECIO);
				int x,y;
				CString FirstPos;
				CString Direction;

				sscanf(*ReceivePrb,"F%2d%2d",&x,&y);

				FirstPos=ReceivePrb->Mid(5,2);
				Direction=ReceivePrb->Mid(7,1);

				//check if format is free + First Die = Upper left 
				//!!06072020:LBs: "LU" appears only when x or y > 1 (see TEL manual) + Separated error message in case of 'F' not received
				if(ReceivePrb->GetAt(0)!='F')
				{
					CString Mess;
					Mess.Format("'F' not received in answer at 'G#003'!!!!\n Received: %s\nProbe Aborted", *ReceivePrb);
					AfxMessageBox(Mess,MB_OK);
					if(ptrApp->ProbeInfo.ProberType== "PRECIO")
						SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
					else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
						SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);

					return;
				}

				//!!230223:LBs:Updated verification to accept LN or NU i/o only LU
				//if((x > 1 || y > 1) &&  FirstPos!="LU")
				if( (x > 1 && y > 1 &&  FirstPos!="LU") ||  // Left up is origin when x>1 & y>1
					(x > 1 && y == 1 &&  FirstPos!="LN") || // Left is origin on a horizontal prb card
					(x == 1 && y > 1 &&  FirstPos!="NU") )   // Up is origin on a vertical prb card
				{
					CString Mess;
					Mess.Format("PrbCard %s is not compatible with this TSP !!!!\nLU or LN or NU not found in answer\nProbe Aborted", *ReceivePrb);
					AfxMessageBox(Mess,MB_OK);
					if(ptrApp->ProbeInfo.ProberType== "PRECIO")
						SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
					else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
						SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);

					return;
				}

				//F0408LUY
				int MaxDut=x*y;
				TmpPrbCardConf.Format("N%d",MaxDut);

				if(Direction == 'Y')
				{
					for(int PosX=0;PosX<x;PosX++)
					{
						for(int PosY=0;PosY<y;PosY++)
						{
							CString TmpCoord;
							TmpCoord.Format("X%dY%d",PosX,PosY);
							TmpPrbCardConf+=TmpCoord;
						
						}
					}
				}
				else if(Direction == 'X')
				{
					for(int PosY=0;PosY<y;PosY++)
					{
						for(int PosX=0;PosX<x;PosX++)
						{
							CString TmpCoord;
							TmpCoord.Format("X%dY%d",PosX,PosY);
							TmpPrbCardConf+=TmpCoord;
						
						}
					}
				}
			}
//			else//!!LBs:TODO:Debug in case 'F' not received: Maybe accept 'M'?
//			{
				//AfxMessageBox(TmpPrbCardConf,MB_OK);

				//ptrApp->CapConf.Config = "N32X0Y0X0Y1X0Y2X0Y3X0Y4X0Y5X0Y6X0Y7X1Y0X1Y1X1Y2X1Y3X1Y4X1Y5X1Y6X1Y7X2Y0X2Y1X2Y2X2Y3X2Y4X2Y5X2Y6X2Y7X3Y0X3Y1X3Y2X3Y3X3Y4X3Y5X3Y6X3Y7";
//			}		
		}
//		else if(ptrApp->ProbeInfo.ProberType == "OPUS")
//		{
//			//!!LBs:TODO:Debug & modify this part!!!
//
//			//for debug only due to format issue after G cmd
//			CString msg;
//			msg.Format("DEBUG OPUS prober, received after G cmd: %s\n!!!! WORKAROUND !!!!!!! CapConf will be set with value from TSP to pass verification!!!!", Tmp);
//			AfxMessageBox(msg);
//			//TmpPrbCardConf="N32X0Y0X0Y1X0Y2X0Y3X0Y4X0Y5X0Y6X0Y7X1Y0X1Y1X1Y2X1Y3X1Y4X1Y5X1Y6X1Y7X2Y0X2Y1X2Y2X2Y3X2Y4X2Y5X2Y6X2Y7X3Y0X3Y1X3Y2X3Y3X3Y4X3Y5X3Y6X3Y7";
//
//			//**********************!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*************************************
//			//!!!!! WORKAROUND !!!!!!! Load config from TSP : Probe card config check will always pass !!!!!!!!!!!!!!!!!!!
//			TmpPrbCardConf=ptrApp->CapConf.StoredConfig;
//			//**********************!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*************************************
//
//		}
		ptrApp->CapConf.Config =TmpPrbCardConf;
		*ReceivePrb=ptrApp->CapConf.Config;
	}

	//Check if the PRBCARD config is stored in Oracle
	if(ptrApp->CapConf.StoredConfig.GetLength()<4)
	{
		CString Message;
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("----------- VALIDATION DE LA CONFIGURATION CAP -----------\
					\n\nProber Config \t: %s\
					  \nATTENTION : La sauvegarde dans Oracle aura lieu a la fin du premier wafer.\
					  \n\nEst-ce correct ?",ptrApp->CapConf.Config);
		else
			Message.Format("----------- PROBE CARD CONFIGURATION VALIDATION  -----------\
					\n\nProber Config \t: %s\
					  \nATTENTION : The configuration will be save in Oracle DB at the end of the first wafer.\
					  \n\nIs it correct ?",ptrApp->CapConf.Config);
		if(AfxMessageBox(Message,MB_YESNO)==IDNO)
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Reprendre l'install ProbeCard et relancer le probe",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("Re-install the probe card and restart the probe",MB_OK|MB_ICONSTOP);
			*ProberStatus=READY; 
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);

			if(ptrApp->ProbeInfo.ProberType== "PRECIO")
				SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
			else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
				SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);

			
			return;
		}

	}


	//compare the prober PRBCARD config with the Oracle config
    CString Message;

	if( ptrApp->CapConf.StoredConfig.GetLength()> 4 
		&& ptrApp->CapConf.Config != ptrApp->CapConf.StoredConfig)

	{
		if(ptrApp->LanguageToUse=="FR")
		{
			Message.Format("PROBLEME DE CONFIGURATION DE LA CARTE A POINTES\
				\n\nProber Config \t: %s\
				\nInfo Oracle \t: %s",ptrApp->CapConf.Config,ptrApp->CapConf.StoredConfig);
			Message+="\n\nContacter l'engineering";
		}
		else

		{
			Message.Format("PROBE CARD CONFIGURATION ISSUE\
				\n\nProber Config \t: %s\
				\nOracle Info\t:%s",ptrApp->CapConf.Config,ptrApp->CapConf.StoredConfig);
			Message+="\n\nContact engineering";
		}
		

		AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
		
		if(ptrApp->ProbeInfo.ProberType== "PRECIO")
			SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
		else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
			SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
		
		*ProberStatus=READY; 
		((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
		((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
		return;
	}



	CString ExtractData;
	CString OneDutCoord;
	int pos1,pos2,posY;
	CPoint DUT;

	ptrApp->CapConf.CAPWidth=0;
	ptrApp->CapConf.CAPHeight=0;

	((CProbe*)parent)->OffsetSiteCap.RemoveAll();
	ptrApp->CapConf.PrcCardConfig=*ReceivePrb;
	pos1=ReceivePrb->Find("X");
	ExtractData=ReceivePrb->Right(ReceivePrb->GetLength()-pos1-1);
	do
	{
			 
		pos2=ExtractData.Find("X");
		if(pos2!=-1)
		{
			OneDutCoord= ExtractData.Left(pos2);
			ExtractData=ExtractData.Right(ExtractData.GetLength()-pos2-1);
			pos1=pos2;
		}
		else
		{
			OneDutCoord= ExtractData;
		}
		posY=OneDutCoord.Find("Y");
		DUT.x=atoi(OneDutCoord.Left(OneDutCoord.GetLength()-posY-1));
		DUT.y=atoi( OneDutCoord.Right(OneDutCoord.GetLength()-posY-1));
		
		if(DUT.x> ptrApp->CapConf.CAPWidth)
			ptrApp->CapConf.CAPWidth=DUT.x;
		if(DUT.y> ptrApp->CapConf.CAPHeight)
			ptrApp->CapConf.CAPHeight=DUT.y;

		
		((CProbe*)parent)->OffsetSiteCap.Add(DUT);
	}while(pos2!=-1);	
	
   //check install probe card parameter with operator informations
    if( (  (int) ((CProbe*)parent)->OffsetSiteCap.GetSize( ) ) != ptrApp->ProbeInfo.NbDUT)
	{
        if(ptrApp->LanguageToUse=="FR")
			Message.Format("Install Probe Card = %d site(s)\nNombre de sites d�finis par l'op�rateur = %d site(s)",
	        ((CProbe*)parent)->OffsetSiteCap.GetSize( ),ptrApp->ProbeInfo.NbDUT);
		else
			Message.Format("Install Probe Card = %d site(s)\nDUT Number defined in probe_data = %d site(s)",
	        ((CProbe*)parent)->OffsetSiteCap.GetSize( ),ptrApp->ProbeInfo.NbDUT);
	
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
		*ProberStatus=READY; 
		((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
	 	((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);

		if(ptrApp->ProbeInfo.ProberType== "PRECIO")
			SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
		else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
			SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
		
		return;
	}

	((CProbe*)parent)->m_ShowBinning.EnableWindow(TRUE);	


	//If prober is an EG6, check if the cleaning method is correct 
	if(EGVersion.GetAt(0)=='6' )
	{

		//as EG6 is not able to manage CW + SP automatically, it has to be check and setup
		//before to start the probe
		SendProber("?MD14S0","W",T30s,parent,"check for cleaning wafer in AUX TRAY 1  ...");
		do
		{
			int Ans;
			//if the scrubing pad must be used, remove the cleaning Wafer
			if(ReceivePrb->Find("W1")==0 && ptrApp->CapConf.CleaningMethod=="SP") 
			{
				if(ptrApp->LanguageToUse=="FR")
					Ans=AfxMessageBox("La Probe Card utilisee sera nettoy�e sur le SCRUBING PAD.\nLe Wafer de nettoyage doit donc etre retir�\
					\nDecharger le Wafer de nettoyage et clicker sur OK pour continuer",MB_OKCANCEL|MB_ICONEXCLAMATION);
				else
					Ans=AfxMessageBox("The Probe Card used will be cleaned on the SCRUBING PAD.\nPlease remove the cleaning wafer\
					\nUnload the cleaning wafer and click OK to continue",MB_OKCANCEL|MB_ICONEXCLAMATION);

				if(Ans==IDCANCEL)
				{
					*ProberStatus=READY; 
					((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
	 				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
					return;
				}

			}
			//If cleaning wafer is necessary but not present
			else if(ReceivePrb->Find("W0")==0 && ptrApp->CapConf.CleaningMethod=="CW")
			//	AfxMessageBox("Load the cleaning Wafer in the Aux tray\n(in the slot UNDER the cassette)\nClick OK when the wafer is loaded",MB_OK);
			{
				if(ptrApp->LanguageToUse=="FR")
					Ans=AfxMessageBox("La Probe Card utilisee sera nettoy�e sur le WAFER DE NETTOYAGE.\nLe Wafer de nettoyage doit donc etre charge sous la casette\n<EXIT> + <SETUP> + <CLEANING WAFER>\
					\nCharger le Wafer de nettoyage et clicker sur OK pour continuer",MB_OKCANCEL|MB_ICONEXCLAMATION);
				else
					Ans=AfxMessageBox("The Probe Card used will be cleaned an the CLEANING WAFER.\nThe cleaning wafer have to be loaded under the casette\n<EXIT> + <SETUP> + <CLEANING WAFER>\
					\nLoad the CLEANING WAFER and click OK to continue",MB_OKCANCEL|MB_ICONEXCLAMATION);

				if(Ans==IDCANCEL)
				{
					*ProberStatus=READY; 
					((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
	 				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
					return;
				}

			}

			SendProber("?MD14S0","W",T30s,parent,"Check for cleaning wafer in AUX TRAY 1  ...");
		}while(ReceivePrb->Find("W0")==0 && ptrApp->CapConf.CleaningMethod=="CW" 
			|| ReceivePrb->Find("W1")==0 && ptrApp->CapConf.CleaningMethod=="SP");

	}
	

	BOOL UseProbingRecipe=TRUE;

	if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
	{

		//check if an optimized setup recipe can be used
		BOOL RecipeAllowed=ReadRecipeStatus(parent, EGSetupVersion, ptrApp->CapConf.CleaningMethod,ptrApp->CapConf.PadSetToUse);	
		//Retro-compatibility: If not RecipeAllowed, it may be due to wrong EGVersion, so let's try again with EGVersion == '6'
		if(!RecipeAllowed && EGSetupVersion == '7')
		{
			RecipeAllowed=ReadRecipeStatus(parent, '6', ptrApp->CapConf.CleaningMethod,ptrApp->CapConf.PadSetToUse);	
		}

		//EG setup prober loaded ==> check if it can be optimized
		if(ptrApp->Setup_State==TRUE && ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
		{
				
			int NoRecipe=-1;
			CString RecipeType;

			RecipeType="STD";
			if(RecipeAllowed && ptrApp->ProbeInfo.SetupRecipeSelected==-1)
			{
				NoRecipe=OptimizedNoRecipe(parent);
				if(NoRecipe!=-1)	// ie an optimized recipe exists
					RecipeType="OPT";
			}
			else
			{	
				NoRecipe=ptrApp->ProbeInfo.SetupRecipeSelected;
				RecipeType="ENGI";
			}



			CArray<CPoint,CPoint> RecipeList;

			if(NoRecipe!=-1)
			{
				if(InitTchDwnList(parent,NoRecipe,&RecipeList))
				{
					if(InitProbeRecipe(parent,&RecipeList))
						UseProbingRecipe=FALSE;
				}
				else
				{
					if(RecipeType=="OPT")
					{
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox("Impossible d'utiliser le probe optimize\nLe probe va continuer avec la recette standard",MB_OK);
						else
							AfxMessageBox("Unable to use the optimized probe recipe\nProbe will continue with standard recipe",MB_OK);

					}
					else if(RecipeType=="ENGI")
					{
						if(ptrApp->LanguageToUse=="FR")
						{
							CString Mess;
							Mess.Format("Impossible d'utiliser la recette %s\nLe probe va continuer avec la recette standard","PROBING");
							AfxMessageBox(Mess,MB_OK);
						}
						else
						{
							CString Mess;
							Mess.Format("Unable to use the Recipe : %s\nProbe will continue with standard recipe","PROBING");
							AfxMessageBox(Mess,MB_OK);
						}

					}

				}
				
			}
		}//end of optimized or sampled list download
		//----------------------------------------------------------
		else //check setup id to store it in Oracle
		{
			//extract CleaningMethod & PadSet in the ProberSetupName
			// 2 cases :
			//	 12345-X-7-N 9876			==> Default is : Use scrubing pad + PadSet 0
			//	 12345-X-7-N 9876 SP S0		==> SP or CW + PadSet Id
			
			SendProber("$?PDCU","?",T30s, parent,"Identification du setup charge sur le prober ...");
			CString IdSetupLoaded=*ReceivePrb;

			IdSetupLoaded=IdSetupLoaded.Left(IdSetupLoaded.GetLength()-1);
			IdSetupLoaded=IdSetupLoaded.Right(IdSetupLoaded.GetLength()-IdSetupLoaded.Find("-")-1);
			IdSetupLoaded=IdSetupLoaded.Right(IdSetupLoaded.GetLength()-IdSetupLoaded.Find("-")-1);
			IdSetupLoaded=IdSetupLoaded.Right(IdSetupLoaded.GetLength()-IdSetupLoaded.Find("-")-1);
			IdSetupLoaded=IdSetupLoaded.Right(IdSetupLoaded.GetLength()-IdSetupLoaded.Find(" ")-1);
			if(IdSetupLoaded.Find(" ")!=-1)
				IdSetupLoaded=IdSetupLoaded.Left(IdSetupLoaded.Find(" "));

			ptrApp->ProbeInfo.NoSetup=IdSetupLoaded;
		}
		
		if(UseProbingRecipe ) // ==> there is no optimized recipe available
		{
			//choose Probing recipe in the prober's setup 
			int retry;
			do
			{
				retry=IDCANCEL;
				SendProber("$LRLD\"PROBING\"","MC",T30s,parent,"Load \"PROBING\" recipe ...");
				if(*ReceivePrb=="MF")
				{
					retry=AfxMessageBox( "UNABLE TO LOAD PROBING RECIPE !!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
				}
			}while(retry==IDRETRY);
			if(*ReceivePrb=="MF")
			{
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("Impossible de prober sans cette recette\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox("No way to probe without this recipe\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
				*ProberStatus=READY; 
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				return;
			}

		
		
			//Reset PROBEOPT list in the prober's setup if it exists ==> ie RecipeAllowed is TRUE
			if(RecipeAllowed && ptrApp->Setup_State)
			{
				do
				{
					retry=IDCANCEL;
					SendProber("$LSCL\"PROBEOPT\"","MC",T30s,parent,"Reset \"PROBEOPT\" List ...");
					if(*ReceivePrb=="MF")
					{
						if(ptrApp->LanguageToUse=="FR")
							retry=AfxMessageBox( "IMPOSSIBLE DE PURGER \"PROBEOPT\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
						else
							retry=AfxMessageBox( "UNABLE TO FLUSH THE \"PROBEOPT\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );

					}
				}while(retry==IDRETRY);
				if(*ReceivePrb=="MF")
				{
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox("Impossible de prober sans purger la liste \"PROBEOPT\"\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
					else
						AfxMessageBox("No way to probe if \"PROBEOPT\" list is not empty\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
					*ProberStatus=READY; 
					((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
					((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
					return;
				}	
			}
		}



		//Reset GoodDie list in the prober's setup 
		int retry;
		do
		{
			retry=IDCANCEL;
			SendProber("$LSCL\"GoodDie\"","MC",T30s,parent,"Reset \"GoodDie\" List ...");
			if(*ReceivePrb=="MF")
			{
				if(ptrApp->LanguageToUse=="FR")
					retry=AfxMessageBox( "IMPOSSIBLE DE PURGER \"GoodDie\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
				else
					retry=AfxMessageBox( "UNABLE TO FLUSH THE \"GoodDie\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );

			}
		}while(retry==IDRETRY);
		if(*ReceivePrb=="MF")
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Impossible de prober sans purger la liste \"GoodDie\"\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("No way to probe if \"GoodDie\" list is not empty\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
			*ProberStatus=READY; 
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
			return;
		}


		//Reset DieForPMI list in the prober's setup 
		if(!ResetDieForPMI(parent))
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Impossible de prober sans purger la liste \"DieForPmi\"\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("No way to probe if \"DieForPmi\" list is not empty\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
			
			*ProberStatus=READY; 
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
			return;
		}




		//init the DieForPmi list with the Probecard config and the xypmi table
		ptrApp->ProbeInfo.NbPMICoord=0;

		if(ptrApp->PMI_State==TRUE)
		{

			//-------------------------------
			//OPEN PRIMARY DATABASE IF CLOSED
			if(!ptrApp->PrimaryDBAcces.IsOpen())
			{
				if(!GlobalOpenPrimaryDB())
				{
					if(ptrApp->LanguageToUse=="FR")
						SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA STATION DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
					else
						SendProber("MEUNABLE TO UPDATE TEST STATION IN ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
					return ;
				}
			}


			CPrbMarkInsp PrbMarkInsp(&(ptrApp->PrimaryDBAcces));
			PrbMarkInsp.m_strFilter.Format("NOSETUP = '%s' AND CODSITE = '%s'",ptrApp->ProbeInfo.NoSetup,ptrApp->ProbeInfo.CodeSite);
		
			try
			{
				PrbMarkInsp.Open();
					
				while(!PrbMarkInsp.IsEOF() && ptrApp->ProbeInfo.NbPMICoord<10)
				{
					ptrApp->ProbeInfo.PMICoord[ptrApp->ProbeInfo.NbPMICoord].x=atoi(PrbMarkInsp.m_XPMIIND);
					ptrApp->ProbeInfo.PMICoord[ptrApp->ProbeInfo.NbPMICoord].y=atoi(PrbMarkInsp.m_YPMIIND);
					ptrApp->ProbeInfo.NbPMICoord++;		
					PrbMarkInsp.MoveNext();
				}
				PrbMarkInsp.Close();
				ptrApp->PrimaryDBAcces.Close();
			}
			catch( CDBException *e)
			{
				CString Message;
				Message="Read PMI Table\n";
				Message+=e->m_strStateNativeOrigin;
				Message+=e->m_strError;
				//store error in a file on the machine
				ptrApp->StoreOracleError(Message);
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox( "Impossible de lire la table des PMI dans Oracle ...",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox( "Unable to read the PMI table in Oracle ...",MB_OK|MB_ICONSTOP);
				PrbMarkInsp.Close();
				ptrApp->PrimaryDBAcces.Close();
				*ProberStatus=READY;
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				return ;
			}
		
			
				

			//--------------------
			// init DieForPmi list

			if(!InitPMIList(parent,TRUE)) //TRUE is for FirstCheck
				return;
		}

	}
	
	//init OCR according setup prober value && Chuck Type Management
	if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
	{
		if(!ChuckTypeManagement(parent)) return;	


		//init overtravel, nbTch, cleanCAPFreq, PMI IDI summary
		CString Cmd;
		Cmd.Format("SP5ZM%d",ptrApp->CapConf.Overtravel);
		SendProber(Cmd,"MC",T30s,parent,"Init OVERTRAVEL ...");

		Cmd.Format("SP19C%d",ptrApp->CapConf.CurrTchCnt);
		SendProber(Cmd,"MC",T30s,parent,"Init touchdowns counter...");


	/*	if(ptrApp->TesterTypNam=="MAV_HD" && ptrApp->CapConf.NbDUT>=32)
			Cmd.Format("SM12C%dW1",ptrApp->CapConf.CleanCAPValue);
		else
			Cmd.Format("SM12C%dW0",ptrApp->CapConf.CleanCAPValue);
	*/

		if(ptrApp->CapConf.CleaningMethod=="CW")
			Cmd.Format("SM12C%dW1",ptrApp->CapConf.CleanCAPValue); //set the wafer frequency for PrbCard cleaning
		else
			Cmd.Format("SM12C%dW0",ptrApp->CapConf.CleanCAPValue); //set the TouchDown frequency for PrbCard cleaning
		
		
		
		SendProber(Cmd,"MC",T30s,parent,"Init Prb Card cleaning Frequency ...");

		SendProber("SM50R0","MC",T30s,parent,"Use Z only for cleaning ...");

		Cmd.Format("$QCSTL%2.2fT5",ptrApp->CapConf.Overtravel/10.0);
		SendProber(Cmd,"MC",T30s, parent,"Init Cleaning Parameters ...");

		SendProber("CMW1T1","MC",T30s,parent,"Init PMI IDI summary ...");

	}
	else if(ptrApp->ProbeInfo.ProberType == "PRECIO")//Apply overdrive for TEL prober ==> unit is um i/o 1/10 mil
	{
		int OverDrive = (int)(ptrApp->CapConf.Overtravel/10.0*25.0);
		if(OverDrive>150)
			OverDrive=150;



		//Overtravel for debug only
		//OverDrive=-100;



		CString Cmd;
		Cmd.Format("aAD003,%d",OverDrive);
		//SendProber("aAD003,-240","SRQ59",T30s, parent," Wrt OverDrive.",TEL_PRECIO); //SRQ53 si pb limit
		SendProber(Cmd,"SRQ59",T30s, parent," Init OverTravel.",TEL_PRECIO); //SRQ53 si pb limit

	}

	//*********************************************************
	// Active a new thread which manage the probe for the lot
	HANDLE id;
    if( (id=CreateThread(	
		NULL,									// pointer to thread security attributes  
		0,										// initial thread stack size, in bytes 
		(LPTHREAD_START_ROUTINE) ThreadProbeOne,//LPTHREAD_START_ROUTINE lpStartAddress,	// pointer to thread function 
		parent,									// argument for new thread 
		CREATE_NEW|THREAD_SUSPEND_RESUME ,      // creation flags 
		NULL										// pointer to returned thread identifier 
		))==NULL)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("IMPOSSIBLE DE CREER LE THREAD DE PROBE\nPrevenir l'engineering !!!",MB_OK,0);
		else
			AfxMessageBox("UNABLE TO CREATE THE PROBE THREAD \n Call engineering !!!",MB_OK,0);
			
		((CProbe*)parent)->CurrentMapp.Close();
			

		if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
		{
			SendProber("AP","",Tnone,parent,"Abort Auto Probe ...");
		}
		else if(ptrApp->ProbeInfo.ProberType== "PRECIO")
			SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
		else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
			SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);


		ptrApp->ProberStatus=READY;
	}

    ptrApp->HandleThreadProbe=id;

}

void CreateCurrWafMapHeader(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//create CurrMap file Header
    char myString[256];

	CTime t = GetOracleDate();
	CString CurrentDate;
	CString CurrentMonth;
	CurrentMonth=t.Format("%B");
	CurrentMonth=CurrentMonth.Left(3);
	CurrentDate=t.Format("%d");
	CurrentDate+="-";
	CurrentDate+=CurrentMonth;
	CurrentDate+="-";
	CurrentDate+=t.Format("%y");
	sprintf(myString,"Date: %s\n",CurrentDate);
    ((CProbe*)parent)->CurrentMapp.WriteString(myString);
    
    sprintf(myString,"NoPrb: %I64d\n",ptrApp->ProbeInfo.NoPrb);
    ((CProbe*)parent)->CurrentMapp.WriteString(myString);
   
    sprintf(myString,"SiteSeparator: #\n");
    ((CProbe*)parent)->CurrentMapp.WriteString(myString);
   
    sprintf(myString,"FirstDieOffset: %d\n",FIRSTDIEOFFSET);
    ((CProbe*)parent)->CurrentMapp.WriteString(myString);

	sprintf(myString,"Waf: %d\n",ptrApp->ProbeInfo.Waferlist[ptrApp->ProbeInfo.IndexWaferInProgress]);
    ((CProbe*)parent)->CurrentMapp.WriteString(myString);
    
	((CProbe*)parent)->CurrentMapp.Close();
	//---------------------------------------------------------------
}


BOOL CopyCurrentMapLocalToRemote(HWND parent)
{
	return(CopyFile( ((CProbe*)parent)->pCurrentMappLocal,((CProbe*)parent)->pCurrentMappRemote,FALSE));
}

void ThreadProbeOne(HWND parent)
{
	// TODO: Add your control notification handler code here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	

 	char* SendTst=ptrApp->DataToTst;
	char* ReceiveTst=ptrApp->DataFromTst;

	int*	 TspStatus=&ptrApp->TspStatus; 
    int*     ProberStatus=&ptrApp->ProberStatus;
	int*	 ImmediateSTOP=&ptrApp->ImmediateSTOP;


	ImmediateSTOP=FALSE;

	CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;

	DWORD nbByteWrt;
    int index=0;
    int WaferInProgress;

    CEdit* Activity=(CEdit*)((CProbe*)parent)->GetDlgItem(IDC_ACTIVITE);
 
    //-------------------------------------------------------------
	//to be able to create the probesession in oracle only one time
	//at the beginning of the first wafer
	BOOL b_FirstWafer = TRUE;
	//-------------------------------------------------------------


	if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
	{
		//ask setup prober name
		SendProber("$?PDCU","-",T30s, parent,"Setup Prober identification ..." );
		ptrApp->ProbeInfo.SetupProber=*ReceivePrb;
		//Set die size unit=metric
		SendProber("$EXDU1","MC",T30s, parent,"Set Die Size Unit = Metric ... ");
		//Ask Die size
		SendProber("?SP29","SP29",T30s, parent,"Read Die size ...");

		CString ExtractData;
		int pos1,pos2;
		double x_DieSize;
		double y_DieSize;


		pos1=ReceivePrb->Find("X");
		ExtractData=ReceivePrb->Right(ReceivePrb->GetLength()-pos1-1);
		pos2=ExtractData.Find("Y");
		x_DieSize=atol(ExtractData.Left(pos2))/1000.0;
		ptrApp->ProbeInfo.X_Step.Format("%5.3f",x_DieSize);

		
		y_DieSize=atol(ExtractData.Right(ExtractData.GetLength()-pos2-1))/1000.0;
		ptrApp->ProbeInfo.Y_Step.Format("%5.3f",y_DieSize);
	}

	CString TmpCode;
	TmpCode=ptrApp->ProbeInfo.Code;
	
	//check if code is correct
	if(		ptrApp->ProbeInfo.Code.GetLength()!=2
		&&	ptrApp->ProbeInfo.Code.GetLength()!=5
		&&	ptrApp->ProbeInfo.Code.GetLength()!=6)
	{
		CString Message;
		if(ptrApp->LanguageToUse=="FR")
		{
			Message.Format("Le code produit n'est pas correct.\n4 cas sont acceptes :\
					\nCas 1 : Pas de code		==> ProdCod = \"--\"\
					\nCas 2 : Ancien codage		==> ProdCod = \"XX\"\
					\nCas 3 : Nouveau codage	==> ProdCod = \"RFFEE\"\
					\nCas 4 : Nouveau codage	==> ProdCod = \"RRFFEE\"\
					\n\nProdCod  Actuel = %s\
					\n\n==> ARRET DU PROBE ...",ptrApp->ProbeInfo.Code);
			AfxMessageBox(Message,MB_OK|MB_ICONSTOP);

		}
		else
		{
			Message.Format("Product Code is not correct.\n4 cases are correct :\
					\nCase 1 : No code	==> ProdCod = \"--\"\
					\nCase 2 : Old code	==> ProdCod = \"XX\"\
					\nCase 3 : New code	==> ProdCod = \"RFFEE\"\
					\nCase 4 : New code	==> ProdCod = \"RRFFEE\"\
					\n\nCurrent ProdCod = %s\
					\n\n==> PROBE ABORTED ...",ptrApp->ProbeInfo.Code);
			AfxMessageBox(Message,MB_OK|MB_ICONSTOP);


		}
		*ProberStatus=READY;
		((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
		((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
		return;
	}

	//case 1 : ptrApp->ProbeInfo.Code=="--" ==> nothing to code
	if(ptrApp->ProbeInfo.Code=="--")
	{
		ptrApp->ProbeInfo.CodeRom="-";
		ptrApp->ProbeInfo.CodeFlash="--";
		ptrApp->ProbeInfo.CodeEE="--";
	}

	//case 2 : ptrApp->ProbeInfo.Code=="xx" ==> Old code
	else if(ptrApp->ProbeInfo.Code.GetLength()==2)
	{
		ptrApp->ProbeInfo.CodeRom="-";
		ptrApp->ProbeInfo.CodeFlash="--";
		ptrApp->ProbeInfo.CodeEE=TmpCode;
	}
	//case 3 : ptrApp->ProbeInfo.Code=="xyyzz" ==> New code
	else if(ptrApp->ProbeInfo.Code.GetLength()==5)
	{
		ptrApp->ProbeInfo.CodeRom=TmpCode.GetAt(0);
		ptrApp->ProbeInfo.CodeFlash=TmpCode.Mid(1,2);
		ptrApp->ProbeInfo.CodeEE=TmpCode.Right(2);
	}// 6 digits format : RRFFEE
	else if(ptrApp->ProbeInfo.Code.GetLength()==6)
	{
		ptrApp->ProbeInfo.CodeRom=TmpCode.Left(2);
		ptrApp->ProbeInfo.CodeFlash=TmpCode.Mid(2,2);
		ptrApp->ProbeInfo.CodeEE=TmpCode.Right(2);
	}



	if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
	{

		if(!InitOvertravel(parent))
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("ARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("PROBE ABORTED...",MB_OK|MB_ICONSTOP);
			*ProberStatus=ARRET;
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
			return;
		}

		//-----------------------
		//wait prober ready state
		do
		{
			SendProber("?R","C",T30s, parent,"Wait Prober Ready...");
			if(ReceivePrb->Find("C0S0")==-1 )
			{
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("ATTENTION, LE PROBER DOIT ETRE READY POUR DEMARRER LE PROBE !!",MB_OK);
				else
					AfxMessageBox("ATTENTION, PROBER HAS TO BE READY TO START THE PROBE !!",MB_OK);
			}
		}while(ReceivePrb->Find("C0S0")==-1);

 	}
   
	BOOL WaitFor_0x5a=FALSE;
	do
    {
		//reset mapping
		WaferMap[index%2].RemoveAll();

		if (ptrApp->ProbeInfo.ProberType=="PRECIO" || ptrApp->ProbeInfo.ProberType == "OPUS" )
		{
			if(b_FirstWafer==FALSE && *ProberStatus!=ABORTLOT)	
				SendProber("U","SRQ46",T30s, parent,"Load Next WAFER...",TEL_PRECIO);

			//check end of lot
			if(*ReceivePrb=="48" || *ReceivePrb=="5a")
			{
				if(*ReceivePrb=="48")
					WaitFor_0x5a=TRUE;
				
				break;
			}
		}
        

		// && Chuck Type Management
		if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
		{
			if(!ChuckTypeManagement(parent)) return;	
		}

        //define which wafer is in probe
        WaferInProgress=ptrApp->ProbeInfo.Waferlist[index];
		ptrApp->ProbeInfo.IndexWaferInProgress=index;

		if (ptrApp->ProbeInfo.ProberType=="PRECIO"  || ptrApp->ProbeInfo.ProberType == "OPUS" )
		{
			if(!CheckWaferID(parent ,WaferInProgress))
			{
				if(ptrApp->ProbeInfo.ProberType== "PRECIO")
					SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
				else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
					SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);

				*ProberStatus=ARRET;
				return;
			}
		}

        //Create SetupInProgress.txt file in the station directory
	    if(!CreateSetupInProgress(ptrApp->ProbeInfo.Waferlist[index],parent) )
	    {
			if(ptrApp->LanguageToUse=="FR")
			{
				if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS" )
				{
					SendProber("MEIMPOSSIBLE D'ACCEDER AU FICHIER SETUPINPROGRESS.TXT","MC",Tnone, parent,"Erreur fichier SetupInProgress.txt ...");
				}
				AfxMessageBox("IMPOSSIBLE D'ACCEDER AU FICHIER SETUPINPROGRESS.TXT\nARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
			}
			else
			{
				if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS" )
				{
					SendProber("MEUNABLE TO ACCESS THE FILE  SETUPINPROGRESS.TXT","MC",Tnone, parent,"Error to access SetupInProgress.txt ...");
				}
				AfxMessageBox("UNABLE TO ACCESS THE FILE  SETUPINPROGRESS.TXT\nABORT PROBE ...",MB_OK|MB_ICONSTOP);

			}
			*ProberStatus=ARRET;
		    return;
	    }

/*
	    //Check profile and autoalign
	    if(!CheckProfileAndAlign(parent) )
	    {
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("RETOUR A l'ECRAN DE DEMARRAGE ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("RETURN TO THE START WINDOW ...",MB_OK|MB_ICONSTOP);
			*ProberStatus=READY;
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
		    return;
	    }
*//*	    

*/


	    //******************
	    // Move to First Die
//	    SendProber("MF","MC",T30s,parent,"Move to FIRST ...");
//	    while(*TspStatus==TSPWaitAnswer);
	    
		
		
		
		//**********************
	    // Start AutoProbe
		if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
		{
			SendProber("?R","C",T30s, parent,"Ask prober status...");
			if(ReceivePrb->Find("C0")!=-1 && index==0)
				SendProber("BA","",T30s,parent,"Mode Auto Probe ...");
			else if(ReceivePrb->Find("C-4")!=-1 && index!=0)
				SendProber("PA","MC",T30s,parent,"Mode Auto Probe ...");


			*ProberStatus=LOAD;
			UpdateStationStatus(parent,"LOAD");
			SendProber("?R","C",T30s, parent,"System is waiting  ...");
			int Step=-1;
			do
			{
				if(ReceivePrb->Find("TFX")==-1 && ReceivePrb->Find("TSX")==-1 )
				{
					Sleep(4000);
					*ProberStatus=LOAD;
					if      (Step==0)	SendProber("?R","C",T30s, parent,"System is waiting  ...");
					else if	(Step==1)	SendProber("?R","C",T30s, parent,"System is UnLoading a wafer  ...");
					else if	(Step==2)	SendProber("?R","C",T30s, parent,"System is Loading a wafer  ...");
					else if	(Step==3)	SendProber("?R","C",T30s, parent,"System is Auto Aligning a wafer  ...");
					else if	(Step==4)	SendProber("?R","C",T30s, parent,"System is running Align Scan  ...");
					else if	(Step==5)	SendProber("?R","C",T30s, parent,"System is Profiling  ...");
					else if	(Step==7)	SendProber("?R","C",T30s, parent,"System is Probing a wafer  ...");
					else if	(Step==8)	SendProber("?R","C",T30s, parent,"System is Probing a wafer  ...");
					else if	(Step==9)	SendProber("?R","C",T30s, parent,"System is Probing a wafer  ...");
					else           		SendProber("?R","C",T30s, parent,"System is Busy  ...");
				
					if(ReceivePrb->Find("S0")!=-1) Step=0;
					if(ReceivePrb->Find("S1")!=-1) Step=1;
					if(ReceivePrb->Find("S2")!=-1) Step=2;
					if(ReceivePrb->Find("S3")!=-1) Step=3;
					if(ReceivePrb->Find("S4")!=-1) Step=4;
					if(ReceivePrb->Find("S5")!=-1) Step=5;
					if(ReceivePrb->Find("S7")!=-1) Step=7;
					if(ReceivePrb->Find("S8")!=-1) Step=8;
					if(ReceivePrb->Find("S9")!=-1) Step=9;

					if(ptrApp->ProberStatus!=LOAD )
					{
						CheckProberState(parent,TRUE);
					}			
				}
			}while( ReceivePrb->Find("C4S7")==-1 
					//&& ReceivePrb->Find("C4S8")==-1 
					//&& ReceivePrb->Find("C4S9")==-1 
					&&(ReceivePrb->Find("TFX")==-1) && (ReceivePrb->Find("TSX")==-1) && ptrApp->ProberStatus!=ARRET);
		
		}
		
		if(ptrApp->ProberStatus==ARRET)
			break;


//		while(*TspStatus==TSPWaitAnswer);
		if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
		{
			if(ReceivePrb->Find("TFX")==-1 && ReceivePrb->Find("TSX")==-1)
				SendProber("","TFX",T60s,parent,"Wait test start ...");		
			*ProberStatus=PROBE;
		}
		
		start_waf = clock();

		CString SaveTFXString;
		if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
		{
			SaveTFXString=*ReceivePrb;
			if(ReceivePrb->Find("TFX")==-1 && ReceivePrb->Find("TSX")==-1 )
			{
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("Chaine de debut de probe (TFX) non recue\nControler le prober...",MB_OK);
				else
					AfxMessageBox("String \"TFX\" not received\nCheck the prober state ...",MB_OK);
				
				*ProberStatus=READY;
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				UpdateStationStatus(parent,"IDLE");
				return;
			}
			//Check Wafer Id
			if(!CheckWaferID(parent ,WaferInProgress))
			{
				if(index==0)
				{
					SendProber("AP","MC",T30s,parent,"Abort Probe ...");
					UpdateStationStatus(parent,"IDLE");
					*ProberStatus=READY;
					if(ptrApp->LanguageToUse=="FR" )
						AfxMessageBox("RETOUR A l'ECRAN DE DEMARRAGE ...\nCORRIGER LE PROBLEME ET REDEMARRER LE PROBE",MB_OK|MB_ICONSTOP);
					else
						AfxMessageBox("RETURN TO THE START WINDOW ...\nLOAD THE EXPECTED WAFER AND RESTART THE PROBE",MB_OK|MB_ICONSTOP);
					((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
					((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
					return;
				}
				SendProber("AP","MC",T30s,parent,"Abort Probe ...");
				if(ptrApp->LanguageToUse=="FR" )
					AfxMessageBox("CORRIGER LE PROBLEME ET REDEMARRER LE PROBE \nPROBE ABORTED...",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox("LOAD THE EXPECTED WAFER AND RESTART THE PROBE \nPROBE ABORTED...",MB_OK|MB_ICONSTOP);
				UpdateStationStatus(parent,"IDLE");
				*ProberStatus=ARRET;
			}
		}		

		if(ptrApp->ProberStatus==ARRET)
			break;

		if(index==0) //Sending Infos to Tst only for the 1st wafer
		{
			//send station number to the test program and product informations
//			strcpy(Path,((CProbe*)parent)->StationPath);
//			strcat(Path,"\\SetupInProgress.txt");
//			strcat(SendTst,Path);
			strcat(SendTst,"UNDEFINED");//remove the station Path information to gain space and send the PROBEPARAM 
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->ProbeInfo.Produit);
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->ProbeInfo.Revision);
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->ProbeInfo.CodeEE);
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->ProbeInfo.ProbeOracle);
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->ProbeInfo.Lot);
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->CapConf.PrcCardConfig);
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->ProbeInfo.CodeRom);
			strcat(SendTst," ");
			strcat(SendTst,ptrApp->ProbeInfo.CodeFlash);
			strcat(SendTst," ");
			strcat(SendTst,"FABNAME_Y ");//allow the tester to use the FabName sent by the TSP for SN purpose
			strcat(SendTst,ptrApp->ProbeInfo.FabName);
			strcat(SendTst," ");
			strcat(SendTst,"PROBEPARAM_Y ");//allow the tester to send the probe parameter to the TSP for storage in the prbtstmap session
		
			strcat(SendTst,"TABNUMBER_Y ");//allow the tester to use the TabNumber sent by the TSP for SN purpose
			strcat(SendTst,ptrApp->ProbeInfo.TabNumber);
			strcat(SendTst," ");

			if(!ptrApp->ProbeInfo.TstProgParam.IsEmpty())		
			{
				strcat(SendTst,"TSTPROGPARAM_Y ");//allow the tester to send the probe parameter to the TSP for storage in the prbtstmap session
				strcat(SendTst,ptrApp->ProbeInfo.TstProgParam);//to send parameters to the test prgm (ASIC need)
				strcat(SendTst,"ENDTSTPROGPARAM ");
			}
			strcat(SendTst,"CHUCKTEMP_Y ");//allow the tester to send the probe parameter to the TSP for storage in the prbtstmap session
			strcat(SendTst,ptrApp->ProbeInfo.ChuckTemperature);//to send parameters to the test prgm (ASIC need)
			strcat(SendTst," ");


			//Add Authentication Flag if it is necessary
			if(ptrApp->ProbeInfo.UseAuthentication==TRUE)
			{
				strcat(SendTst,"AUTHENT_Y ");//allow the tester to send authentication parameters
				strcat(SendTst," ");
				strcat(SendTst,ptrApp->ProbeInfo.Data1);
				strcat(SendTst," ");
				strcat(SendTst,ptrApp->ProbeInfo.Data2);
				strcat(SendTst," ");
				strcat(SendTst,ptrApp->ProbeInfo.Data3);
				strcat(SendTst," ");
			}

			//restore ptrApp->ProbeInfo.Code for PRODCOD field in Oracle purpose
			ptrApp->ProbeInfo.Code=TmpCode;

			//**********************************************************************
			//flush the pipe (if I don't flush it , it is full after about 20 Dices)


			WriteFile(  ptrApp->hpipe,  // handle to file to write to
						SendTst,        // pointer to data to write to file
						strlen(SendTst),// number of bytes to write
						&nbByteWrt,		// pointer to number of bytes written
						NULL			// pointer to structure for overlapped I/O
					 );


			Activity->SetWindowText("Send Probe Parameters to the tester...");

			SetEvent(ptrApp->hvt_start);
			WaitForSingleObject(ptrApp->hvt_complete,INFINITE);

			Activity->SetWindowText("Create probe session in ORACLE...");
		}
		
		if (ptrApp->ProbeInfo.ProberName.Find("EG")!=-1 )
			*ReceivePrb=SaveTFXString;
		
		
		//-----------------------------------------
		//-------tsp 3.1
/*		Previous_X_Y=*ReceivePrb;
		PreviousTestResult="";
*/

		UpdateStationStatus(parent,ptrApp->ProbeInfo.ProbeOracle);
	    

    

	    //*************************************************************************
	    // this loop :	send the number of DUTs under test to the tester
	    //				Wait the end of the test
	    //				send the binning to the prober
	    //				receive the new X and Y position in the string : ReceivePrb 
		
		
		//initialization before to start wafer test 
		((CProbe*)parent)->ResetWaferInfo(TRUE);

		CString temp;
		temp.Format("%d",WaferInProgress);
		strcpy(SendTst,"STARTWAFER ");
		strcat(SendTst,temp);
		strcat(SendTst," ");

		WriteFile(  ptrApp->hpipe,  // handle to file to write to
					SendTst,        // pointer to data to write to file
					strlen(SendTst),// number of bytes to write
					&nbByteWrt,		// pointer to number of bytes written
					NULL			// pointer to structure for overlapped I/O
				 );

		SetEvent(ptrApp->hvt_start);
		WaitForSingleObject(ptrApp->hvt_complete,INFINITE);


		//------------------------------------------------------
		//create the probe session at the beginning of the probe
		if(b_FirstWafer==TRUE)
		{
			if(!StoreSessionInOracle(parent) )
			{
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("ARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
				else
					AfxMessageBox("PROBE ABORTED...",MB_OK|MB_ICONSTOP);
				*ProberStatus=ARRET;
				((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
				((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
				return;
			}
			b_FirstWafer = FALSE;
		}
		//-------------------------------------------------------

    
	    if( !((CProbe*)parent)->CurrentMapp.Open( ((CProbe*)parent)->pCurrentMappLocal, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
	    {
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Impossible de creer CurrentMapp.txt \n\nARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("Unable to create CurrentMapp.txt \n\nPROBE ABORTED...",MB_OK|MB_ICONSTOP);
			
			*ProberStatus=ARRET;
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
		    return;
	    }

		CreateCurrWafMapHeader(parent);		

		do
	    {
			//-----------------------------------------
			//-------tsp 3.1
			//check if the receivePrb string is correct.
			//it should contain X & Y, otherwise the TSP place the prober in the PAUSE mode
	   		
			start_test = clock();

			int XCoord;
			int YCoord;

			int Mask;

			//0,13835198792770519040TFX6Y-2 
			if (ptrApp->ProbeInfo.ProberType=="PRECIO" || ptrApp->ProbeInfo.ProberType == "OPUS")
			{
				ptrApp->ProberStatus=PROBE;
				
				ptrApp->ProbeInfo.DutMask="";

				if(ptrApp->ProbeInfo.ProberType == "OPUS") //!!LBs:Bug on OPUS: first touchdown coordinates are wrong --> Send "Z" to get real coordinate
					SendProber("Z","",T30s, parent,"Z up",TEL_PRECIO); 

				SendProber("A","?",T30s, parent,"Coord request...",TEL_PRECIO);
				//sscanf(*ReceivePrb,"%04d%04d",&XCoord,&YCoord);
				//!!15122023:LBs:Added adaptation of format: accept with or without sign.
				//Default size is 3
				int sizeOfX = 3, sizeOfY = 3;
				//If there is a sign at first character, so X size is  = 4
				if (ReceivePrb->GetAt(0) == '+' || ReceivePrb->GetAt(0) == '-') {
					sizeOfX = 4;
				}
				//If there is a sign after X characters, so Y size is  = 4
				if (ReceivePrb->GetAt(sizeOfX) == '+' || ReceivePrb->GetAt(sizeOfX) == '-') {
					sizeOfY = 4;
				}
				XCoord = atoi(ReceivePrb->Left(sizeOfX));
				YCoord = atoi(ReceivePrb->Right(sizeOfY));
					
				SendProber("O","?",T30s, parent,"Test mask Request...",TEL_PRECIO);
				
				// 1 -	prepare a binary string "ptrApp->ProbeInfo.DutMask" with active DUT mask
				//		this string will be used in EOT to assign bin per DUT
				// 2 -	Prepare the different mask (32 bits per mask) 
				//		The different masks will be use to send the DUT mask to the tester like on EG prober


				int NbLoop;
				if(ptrApp->ProbeInfo.NbDUT%4 == 0)
					NbLoop=(int)ptrApp->ProbeInfo.NbDUT/4;
				else	
					NbLoop=(int)ptrApp->ProbeInfo.NbDUT/4+1;

				
				unsigned __int32 iDutMask=0;
				unsigned __int32 iDutMask1=0;
				unsigned __int32 iDutMask2=0;
				unsigned __int32 iDutMask3=0;

				for(int i=0;i<NbLoop;i++) //up to Maxdut/4 rounded at mod4 superior
				{	
					Mask=ReceivePrb->GetAt(i)-'@';
					for(int dut=0;dut<4;dut++)
					{
						if((Mask&(1<<dut))!=0)
							ptrApp->ProbeInfo.DutMask+="1";
						else
							ptrApp->ProbeInfo.DutMask+="0";
					
						if((Mask&(1<<dut))!=0)
						{
							if(i<8)
								iDutMask|=1<<(dut+i*4);
							else if(i<16)
								iDutMask1|=1<<(dut+i*4);
							else if(i<24)
								iDutMask2|=1<<(dut+i*4);
							else if(i<32)
								iDutMask3|=1<<(dut+i*4);
						}
					}					
				}

/*				unsigned __int32 iDutMask=0;
				unsigned __int32 iDutMask1=0;
				unsigned __int32 iDutMask2=0;
				unsigned __int32 iDutMask3=0;

				for( i=0;i<8;i++)
				{
					Mask=ReceivePrb->GetAt(i)-'@';
					for(int dut=0;dut<4;dut++)
					{
						if((Mask&(1<<dut))!=0)
							iDutMask|=1<<(dut+i*4);
					}
				}
				
				for( i=0;i<8;i++)
				{
					Mask=ReceivePrb->GetAt(i)-'@';
					for(int dut=0;dut<4;dut++)
					{
						if((Mask&(1<<dut))!=0)
							iDutMask|=1<<(dut+i*4);
					}
				}
				for( i=8;i<16;i++)
				{
					Mask=ReceivePrb->GetAt(i)-'@';
					for(int dut=0;dut<4;dut++)
					{
						if((Mask&(1<<dut))!=0)
							iDutMask1|=1<<(dut+i*4);
					}
				}
				for( i=16;i<24;i++)
				{
					Mask=ReceivePrb->GetAt(i)-'@';
					for(int dut=0;dut<4;dut++)
					{
						if((Mask&(1<<dut))!=0)
							iDutMask2|=1<<(dut+i*4);
					}
				}
				for( i=24;i<32;i++)
				{
					Mask=ReceivePrb->GetAt(i)-'@';
					for(int dut=0;dut<4;dut++)
					{
						if((Mask&(1<<dut))!=0)
							iDutMask3|=1<<(dut+i*4);
					}
				}
*/			
				
				//build a received string as it is received from EG prober to keep standard mask decoding
				//1			TSXxYy
				//2..32		TSXxYy,Mask
				//33..64	TSXxYy,mask1,mask2
				//65..128	TSXxYy,mask1,mask2,mask3,mask4
				
				
				if(ptrApp->ProbeInfo.NbDUT==1)
				ReceivePrb->Format("TSX%dY%d,%u",XCoord,YCoord,iDutMask);			
				else if(ptrApp->ProbeInfo.NbDUT>1 && ptrApp->ProbeInfo.NbDUT<=32)
					ReceivePrb->Format("TSX%dY%d,%u",XCoord,YCoord,iDutMask);			
				else if(ptrApp->ProbeInfo.NbDUT>32 && ptrApp->ProbeInfo.NbDUT<=64)
					ReceivePrb->Format("TSX%dY%d,%u,%u",XCoord,YCoord,iDutMask,iDutMask1);			
				else if(ptrApp->ProbeInfo.NbDUT>64 && ptrApp->ProbeInfo.NbDUT<=128)
					ReceivePrb->Format("TSX%dY%d,%u,%u,%u,%u",XCoord,YCoord,iDutMask,iDutMask1,iDutMask2,iDutMask3);			
				else if(ptrApp->ProbeInfo.NbDUT>128)
				{
					//this config is not available
					CString Mess;
					Mess.Format("Unable to probe by %d\nTest Aborted !!\n\n!!!! TSP will STOP !!!!",ptrApp->ProbeInfo.NbDUT);
					AfxMessageBox( Mess,MB_OK); 
					exit(0);
				}
			}	




			//*****************************************************
		    //extract DutMask from ReceivePrb and send it to tester
			//and add X + Y coord. 
		    if(ptrApp->ProbeInfo.NbDUT==1)
			{
				strcpy(SendTst,"1");
				strcat(SendTst,*ReceivePrb);
			}
			else if (ptrApp->ProbeInfo.NbDUT<=32)
			{
				strcpy(SendTst,ReceivePrb->Right(ReceivePrb->GetLength()-ReceivePrb->Find(",")-1));
				strcat(SendTst,ReceivePrb->Left(ReceivePrb->Find(",")));
			}
			else if (ptrApp->ProbeInfo.NbDUT<=64)
			{
				CString Tmp;
				CString Mask1_32;
				CString Mask32_64;


				Tmp=ReceivePrb->Right(ReceivePrb->GetLength()-ReceivePrb->Find(",")-1);
				Mask1_32=Tmp.Left(Tmp.Find(","));
				Mask32_64=Tmp.Right(Tmp.GetLength()-Tmp.Find(",")-1);

				unsigned __int64 Mask1;
				unsigned __int64 Mask2;

				Mask1=_atoi64(Mask1_32);
				Mask2=_atoi64(Mask32_64);

				Mask2=(Mask2<<32)|Mask1;

				Tmp.Format("%I64u",Mask2);

				strcpy(SendTst,Tmp);
				strcat(SendTst,ReceivePrb->Left(ReceivePrb->Find(",")));
			}
			else if (ptrApp->ProbeInfo.NbDUT<=128)
			{
				CString tmp;

				unsigned __int64 Mask1=0;
				unsigned __int64 Mask2=0;
				unsigned __int64 Mask3=0;
				unsigned __int64 Mask4=0;

				CString Mask1_32;
				CString Mask32_64;
				CString Mask65_96;
				CString Mask97_128;

				tmp=ReceivePrb->Right(ReceivePrb->GetLength()-ReceivePrb->Find(",")-1);
				Mask1_32=tmp.Left(tmp.Find(","));
				Mask1=_atoi64(Mask1_32);
				if(tmp.Find(",")!=-1)
				{
					tmp=tmp.Right(tmp.GetLength()-tmp.Find(",")-1);
					if(tmp.Find(",")!=-1)
						Mask32_64=tmp.Left(tmp.Find(","));
					else
						Mask32_64=tmp;
					Mask2=_atoi64(Mask32_64);
					if(tmp.Find(",")!=-1)
					{
						tmp=tmp.Right(tmp.GetLength()-tmp.Find(",")-1);
						if(tmp.Find(",")!=-1)
							Mask65_96=tmp.Left(tmp.Find(","));
						else
							Mask65_96=tmp;
						Mask3=_atoi64(Mask65_96);
						if(tmp.Find(",")!=-1)
						{
							tmp=tmp.Right(tmp.GetLength()-tmp.Find(",")-1);
							Mask97_128=tmp;
							Mask4=_atoi64(Mask97_128);
						}
					}
				}

				Mask2=(Mask2<<32)|Mask1;
				Mask4=(Mask4<<32)|Mask3;

				tmp.Format("%I64u,%I64u",Mask2,Mask4);

				strcpy(SendTst,tmp);
				strcat(SendTst,ReceivePrb->Left(ReceivePrb->Find(",")));
			}
			
//            unsigned __int64 mask=_atoi64(SendTst);

			strcat(SendTst," ");

			


			WriteFile(  ptrApp->hpipe,  // handle to file to write to
							SendTst,        // pointer to data to write to file
							strlen(SendTst),// number of bytes to write
							&nbByteWrt,		// pointer to number of bytes written
							NULL			// pointer to structure for overlapped I/O
						 );

				SetEvent(ptrApp->hvt_start);
			
			//follow tch counter
			ptrApp->CapConf.CurrTchCnt++;
			
			Activity->SetWindowText("Test in  progress ...");

			WaitingEOT(parent);
			
		    OnEOT(parent);
			//last OnEOT event is : 	SetEvent(ptrApp->hvt_complete);


			//TSP 3.1
			// solve issue when somebody push a button on the prober screen during the probe
			// ==> check if the prober sent X & Y
			// if not, flush the GPIB by sending the ?R Command
			// and place the prober in PAUSE

			if (ptrApp->ProbeInfo.ProberType=="PRECIO" || ptrApp->ProbeInfo.ProberType == "OPUS")
			{
				//STOP on prober management
				if(*ReceivePrb=="62")
				{
					SendProber("","SRQ47",T30s, parent,"Wait Restart on the Prober...",TEL_PRECIO);
					ptrApp->ProberStatus=PROBE;
				//	CString Tmp;
				//	Tmp.Format("Waiting for : SRQ47\nReceived : %s",*ReceivePrb);
				//	AfxMessageBox(Tmp,MB_OK);
				}

				if(*ReceivePrb=="5a")
				{
					ptrApp->ProberStatus=ABORTLOT;
					UpdateStationStatus(parent,"IDLE");
				}


			}


			if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
			{
				if(	(ptrApp->ProberStatus!=PROBE || ReceivePrb->Find("X")==-1 || ReceivePrb->Find("Y")==-1)
					&& *ReceivePrb!="PC" 
					)
				{
					if( ReceivePrb->Find("X")==-1 || ReceivePrb->Find("Y")==-1)
					{
						SendProber("?R","C",T30s,parent,"Check prober status ...");
						if(ptrApp->ProberStatus!=PAUSE)
						{
							SendProber("PA","MC",T30s,parent,"Place le prober en PAUSE ...");
							SendProber("?R","C",T30s,parent,"Check prober status ...");
						}
						CheckProberState(parent);
						
					}
					else
						CheckProberState(parent);
				}
			}
			else //PRECIO case
			{
				CheckProberState(parent);

			}


			//!!LBs:MakeUpper ReceivePrb to avoid any mistake in verification 4b vs 4B, etc...
			ReceivePrb->MakeUpper();

//			CString msg;
//			msg.Format("ReceivePrb = %s", *ReceivePrb);
//			AfxMessageBox(msg,MB_OK);


		}while(	  ((ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS") && *ReceivePrb!="PC" && *ProberStatus!=ARRET  ) 
				||(ptrApp->ProbeInfo.ProberType=="PRECIO" && *ReceivePrb!="4B" && *ReceivePrb!="5A"     )
				||(ptrApp->ProbeInfo.ProberType=="OPUS"   && *ReceivePrb!="4B" && *ReceivePrb!="5A" && *ReceivePrb!="48"    )  //LBs:Added condition 48 to stop
				);
		



		if(ptrApp->ProbeInfo.EndOfWaferRequested==TRUE)
		{
			strcpy(SendTst,"ENDWAFER ");
			strcat(SendTst," ");

			WriteFile(  ptrApp->hpipe,  // handle to file to write to
						SendTst,        // pointer to data to write to file
						strlen(SendTst),// number of bytes to write
						&nbByteWrt,		// pointer to number of bytes written
						NULL			// pointer to structure for overlapped I/O
					 );

			SetEvent(ptrApp->hvt_start);
			WaitForSingleObject(ptrApp->hvt_complete,INFINITE);
		}

		//per wafer overtravel storage
		if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS")
			SendProber("?SP5","SP5Z",T30s,parent,"Ask for Z Overtravel ...");
		CString Tmp;
		Tmp=*ReceivePrb;
		Tmp=Tmp.Right(Tmp.GetLength()-4);
        ptrApp->ProbeInfo.EndWafOvertravel=Tmp;


        BOOL FlagCreateSum=TRUE;

        if(*ProberStatus==ARRET || *ProberStatus==ABORTLOT)
        {
			CString TmpMess;
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Voulez vous sauvegarder les resultats de test ?";
			else
				TmpMess="Do you want to save test results ?";
            if(AfxMessageBox(TmpMess,MB_YESNO)==IDNO)
                 FlagCreateSum=FALSE;
        }


		int ans;
		do
		{
			if(ptrApp->ThreadStoreOracleRunning==TRUE)
			{
				if(ptrApp->LanguageToUse=="FR")
				{
					SendProber("MESAUVEGARDE DANS ORACLE TROP LONGUE !!!","MC",Tnone,parent,"Alarme ...");
					ans=AfxMessageBox("Le transfert du wafer precedent dans ORACLE n'est pas termine !!\
					\n Attendre le fin du transfert.\
					\n* Appuyer sur OK pour continuer le probe.\
					\n* Appuyer sur CANCEL pour arreter le probe apres la sauvegarde du wafer en cours",MB_OKCANCEL);

				}
				else
				{
					SendProber("MESTORING IN ORACLE TOO LONG !!!","MC",Tnone,parent,"Alarm ...");
					ans=AfxMessageBox("The transfer in oracle for the previous wafer is not finished !!\
					\n* Wait the end then click OK to continue the probe.\
					\n* Or click CANCEL to stop the probe at the end of the transfer (for the last wafer)",MB_OKCANCEL);

				}
				
			
				if(ans==IDCANCEL)
					*ProberStatus=ARRET;
			}
		}while(ptrApp->ThreadStoreOracleRunning==TRUE);

		if(ptrApp->ThreadStoreOracleRunning==FALSE)
			UpdateCAPinOracle(parent);

        if(FlagCreateSum==TRUE && ptrApp->ThreadStoreOracleRunning==FALSE)
        {
            ((CProbe*)parent)->m_activite.SetWindowText("Create summary ...");
		
			ptrApp->ThreadStoreOracleError=FALSE;
			ptrApp->ProbeInfo.IndexWaferToSave=ptrApp->ProbeInfo.IndexWaferInProgress;
		
			//*********************************************************
			// Active a new thread which manage storing in oracle db
			HANDLE id;
			if( (id=CreateThread(	
				NULL,									// pointer to thread security attributes  
				0,										// initial thread stack size, in bytes 
				(LPTHREAD_START_ROUTINE) StoreResultsInOracle,//LPTHREAD_START_ROUTINE lpStartAddress,	// pointer to thread function 
				parent,									// argument for new thread 
				CREATE_NEW|THREAD_SUSPEND_RESUME ,      // creation flags 
				NULL										// pointer to returned thread identifier 
				))==NULL)
			{
				AfxMessageBox("IMPOSSIBLE DE CREER LE THREAD DE STOCKAGE DES RESULTATS DANS ORACLE\nPrevenir l'engineering !!!",MB_OK,0);
				*ProberStatus=ARRET;
			}

			else 
				ptrApp->ThreadStoreOracleRunning=TRUE;
			

        }
		else if (ptrApp->ThreadStoreOracleRunning==TRUE)
		{
			AfxMessageBox("LA SAUVEGARDE DU WAFER PRECEDENT DANS ORACLE N'EST PAS ENCORE TERMINEE \
				Controler si les resultats sont corrects et relancer le probe\nPrevenir l'engineering pour verification du reseau !!!",MB_OK,0);
			SendProber("MESAUVEGARDE DANS ORACLE TROP LONGUE !!!","MC",Tnone,parent,"Alarme ...");
			*ProberStatus=ARRET;
			
		}
        
        //check wafer limits
        ((CProbe*)parent)->CheckEndWafer();

        CButton* ArretFinWaf =(CButton*)((CProbe*)parent)->GetDlgItem(IDC_CHECK_ARRET_FIN_WAFER);
        ((CProbe*)parent)->m_activite.SetWindowText("Check Arret Fin Wafer ...");
		if(ArretFinWaf->GetCheck()==1 && *ProberStatus!=ARRET)
        {
			ArretFinWaf->SetCheck(0);
			if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS" )
			{
				SendProber("PA","MC",T30s, parent,"prober pause ...");
				if(ptrApp->LanguageToUse=="FR")
					SendProber("MEARRET EN FIN DE WAFER PROGRAMME ...","MC",T30s, parent,"Message vers prober");
				else
					SendProber("MESTOP REQUIRED  ...","MC",T30s, parent,"prober message ...");
			}				

			if(AfxMessageBox(ptrApp->MessageArretFinWafer,MB_YESNO)==IDYES)
            {
				*ProberStatus=ARRET;
				if(ptrApp->LanguageToUse=="FR")
					((CProbe*)parent)->m_activite.SetWindowText("Arret du probe ...");
				else
					((CProbe*)parent)->m_activite.SetWindowText("Abort the probe ...");
				
				if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS")
				{
					SendProber("AP","MC",T30s, parent,"Probe aborted ...");
				}
				*ProberStatus=ARRET;
			}

        }

        
        index++;
		//if it is not the last wafer and the probe have to continue
//		if(ptrApp->ProbeInfo.Waferlist[index]!=0&&*ProberStatus!=ARRET
//			&&index<25)
//			LoadWaferProfileAlign(parent);


    }while(ptrApp->ProbeInfo.Waferlist[index]!=0
			&&*ProberStatus!=ARRET
			&&ptrApp->ThreadStoreOracleError==FALSE
			&&index<25);
  



	//gerer arret apres reception 4b et plus de wafer dans la liste !!!!!!!!!!!!!!!!!!!!!!!!!! 
	//will be treated by U below (can be VF if necessary)
	if ((ptrApp->ProbeInfo.ProberType=="PRECIO" || ptrApp->ProbeInfo.ProberType=="OPUS") && *ProberStatus!=ABORTLOT )
	{
		if(WaitFor_0x5a)
			SendProber("","SRQ5a",T30s, parent,"Wait End of Lot...",TEL_PRECIO);	
		else
			SendProber("U","SRQ5a",T30s, parent,"Wait End of Lot...",TEL_PRECIO);
	}

	
	//wait prober ready state
	if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS" )
	{
		do
		{
			SendProber("?R","C",T30s, parent,"Wait Prober Ready...");
			if(ReceivePrb->Find("C0")==-1 )
				Sleep(4000);
			
			if(		(ReceivePrb->Find("C4S8")!=-1 
					||ReceivePrb->Find("C4S2")!=-1
					||ReceivePrb->Find("C4S3")!=-1
					||ReceivePrb->Find("C4S5")!=-1
					||ReceivePrb->Find("C4S6")!=-1
					||ReceivePrb->Find("C4S7")!=-1
					)
				&&  ptrApp->ProbeInfo.Waferlist[index]==0
				)
				SendProber("AP","MC",T30s, parent,"Probe Aborted");

			if(ReceivePrb->Find("C-4")!=-1 )
				SendProber("AP","MC",T30s, parent,"Probe Aborted");

		}while(ReceivePrb->Find("C0")==-1);
	}
	*ProberStatus=READY;
	

	if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS" )
	{
		//unload wafer
		CString TmpMess;
		if(ptrApp->LanguageToUse=="FR")
			TmpMess="Voulez vous decharger les wafers ?";
		else
			TmpMess="Do you want to unload the wafers ?";

		if((ptrApp->ProbeInfo.Waferlist[index]==0 || index==25) && !ptrApp->ManuelAbort)
			UnloadAllWafers(parent);
		else if(AfxMessageBox(TmpMess,MB_YESNO)==IDYES)
			UnloadAllWafers(parent);
	}
	//check tch value
	if(ptrApp->CapConf.CurrTchCnt > ptrApp->CapConf.MaxTchCnt)
	{
		if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS" )
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEDEPASSEMENT DU NOMBRE DE TOUCHDOWN. CHANGER LA CAP.","MC",T30s, parent,"Message vers prober : depassement nb Tch CAP");
			else
				SendProber("METOUCHDOWNS LIMIT REACHED. CHANGE THE PROBE CARD.","MC",T30s, parent,"Message to prober : Touchdown limit reached ");
			while(*TspStatus==TSPWaitAnswer);
		}		
		CString Message;
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("DEPASSEMENT DU NOMBRE DE TOUCHDOWNS\nVALEUR COURANTE \t= %d\nLIMITE \t\t=%d\nCHANGER LA CAP AVANT DE RELANCER UN LOT",ptrApp->CapConf.CurrTchCnt,ptrApp->CapConf.MaxTchCnt);
		else
			Message.Format("TOUCHDOWNS LIMIT REACHED\nCURRENT VALUE \t= %d\nLIMIT \t\t=%d\nCHANGE THE PROBE CARD BEFORE TO RESTART A LOT",ptrApp->CapConf.CurrTchCnt,ptrApp->CapConf.MaxTchCnt);
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
	}


	if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS"  )
	{	
		if(ptrApp->LanguageToUse=="FR")
			SendProber("MEFIN DE PROBE ...","MC",T30s,parent,"Send Message...");
		else
			SendProber("MEEND OF PROBE ...","MC",T30s,parent,"Send Message...");
		while(*TspStatus==TSPWaitAnswer);
	}
	*ProberStatus=READY;

	do
	{
	}while(ptrApp->ThreadStoreOracleRunning==TRUE);

	UpdateStationStatus(parent,"IDLE");
	//update tester and prbtstmap (tsttime, inprogress_YN)
	UpdateLocalTable(parent,TRUE);						

	if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS" )
	{	
		//Reset LotId and Device type in the prober
		CString Cmd;
		Cmd.Format("RLUNKNOWN",ptrApp->ProbeInfo.Lot);
		SendProber(Cmd,"MC",T30s, parent,"SET Lot ID");
			
		Cmd.Format("RDUNKNOWN",ptrApp->ProbeInfo.Produit);
		SendProber(Cmd,"MC",T30s, parent,"SET Device");
	}

	
	((CProbe*)parent)->SetTimer(ENDOFPROBE,250,NULL);
	if(ptrApp->LanguageToUse=="FR")
		((CProbe*)parent)->m_activite.SetWindowText("PROBE TERMINE ...==> QUITTER POUR RELANCER UN LOT");
	else
		((CProbe*)parent)->m_activite.SetWindowText("END OF PROBE ...==> QUIT TO RESTART A LOT");
}




void WaitingEOT(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 


    
	if(	WaitForSingleObject(ptrApp->hvt_complete,ptrApp->TstPrgmTimeOut)!=WAIT_OBJECT_0)
		ptrApp->ProberStatus=TIMEOUT;

}



void OnEOT(HWND parent) 
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	
	CString MAPCODDataPerDUT [MAX_NB_DUT];
 	
	char* SendTst=ptrApp->DataToTst;
	char* ReceiveTst=ptrApp->DataFromTst;

	CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;

	//check timeout issue
    int*     ProberStatus=&ptrApp->ProberStatus;
	int*	 ImmediateSTOP=&ptrApp->ImmediateSTOP;

	if(ptrApp->ProberStatus==TIMEOUT)
		return;


	DWORD nbByteRead;

	//CEdit* Binning=(CEdit*)((CProbe*)parent)->GetDlgItem(IDC_EDIT_BINNING);
	
	//**************************************************************
	// Read the binning sent by the tester through the pipe
	ReadFile(	ptrApp->hpipe,			// handle of file to read
				ReceiveTst,				// pointer to buffer that receives data
				4096,					// number of bytes to read
				&nbByteRead,			// pointer to number of bytes read
				NULL					// pointer to structure for data
				);
	//****************************
	//fix the length of ReceiveTst
	ReceiveTst[nbByteRead]='\0'; 
	//**********************************************************************
	//flush the pipe (if I don't flush it , it is full after about 20 Dices)
	FlushFileBuffers(ptrApp->hpipe);

	//display binning
	//Binning->SetWindowText( ReceiveTst);

	//****************************************
	//prepare binning before sending to prober

	CString Binning;
	if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS" )
	{
		*SendPrb="ET";
		*SendPrb+=ReceiveTst;
	}
	else //PRECIO or OPUS Case
	{
		int BinArray[MAX_NB_DUT];
		for(int Loop=0;Loop<MAX_NB_DUT;Loop++)
			BinArray[Loop]=0;
	
		char* TmpBin;
		int Idx=0;
		char TmpReceiveTst[2048];
		strcpy(TmpReceiveTst,ReceiveTst);
		TmpBin=strtok(TmpReceiveTst,",");
		do
		{
			BinArray[Idx]=atoi(TmpBin);
			Idx++;
		}while ((TmpBin=strtok(NULL,","))!=NULL);
		

		Binning.Empty();

		CString OneBin;
		int NbActveDut=0;
		char PassFailMask;
		for(int DutNum=0;DutNum<ptrApp->ProbeInfo.NbDUT;DutNum++)
		{
			CString Tmp=ptrApp->ProbeInfo.DutMask.GetAt(DutNum);
			//first dut case ==> add 'C' letter in the cmd line 
			//'J"' means 0101 in the PASS/FAIL Mask

			//prepare P/F mask for 4 Dut
			if(DutNum%4==0)
			{
				PassFailMask='@';
				for(int Dut=0;Dut<4;Dut++)
				{
					if(BinArray[DutNum+Dut]<1 ||  BinArray[DutNum+Dut]>6)
						PassFailMask+=(1<<Dut);
				
				}
			}

			if(Tmp=="1")
			{
				NbActveDut++;
				if(NbActveDut==1)
					OneBin.Format("C%c%c%c@@@@@@",PassFailMask,(int)('@'+BinArray[DutNum]%16),(int)('@'+BinArray[DutNum]/16));
				else if(NbActveDut%4==1)
					OneBin.Format("%c%c%c@@@@@@",PassFailMask,(int)('@'+BinArray[DutNum]%16),(int)('@'+BinArray[DutNum]/16));
				else 
					OneBin.Format("%c%c@@@@@@"	,(int)('@'+BinArray[DutNum]%16),(int)('@'+BinArray[DutNum]/16));
				
				Binning+=OneBin;
			}
			else 
			{
				NbActveDut++;
				if(NbActveDut==1)
					OneBin.Format("C%c@@@@@@@@",PassFailMask);
				else if(NbActveDut%4==1)
					OneBin.Format("%c@@@@@@@@",PassFailMask);
				else
					OneBin.Format("@@@@@@@@");
				
				Binning+=OneBin;
			}

		}


		//!!06072020:LBs:different answer format in single mode
		if(NbActveDut>1)
		{
			int Mod4=NbActveDut%4;
			
			if(Mod4!=0)
			{
				for(int loop=0;loop<4-Mod4;loop++)
				{
					Binning+="@@@@@@@@";
				}
			}
		}
	}














	//*****************************************
	//extract X & Y and mask from prober answer
	CPoint Die,RefDie;
	int posX,posY,endY;
	
	posX=ReceivePrb->Find("X");
	posY=ReceivePrb->Find("Y");
	endY=ReceivePrb->Find(",");
	
	if(endY!=-1)
	{
		RefDie.x=atoi(ReceivePrb->Mid( posX+1, posY-posX-1 ));
		RefDie.y=atoi(ReceivePrb->Mid( posY+1, endY-posY-1 ));
	}
	else
	{
		RefDie.x=atoi(ReceivePrb->Mid( posX+1, posY-posX-1 ));
		RefDie.y=atoi(ReceivePrb->Mid( posY+1, ReceivePrb->GetLength()-posY-1));
	}


	CString tmp;
	int end,virgule;
	end=ReceivePrb->GetLength();
	virgule=ReceivePrb->Find(",");

	unsigned __int64 Mask1=0;
	unsigned __int64 Mask2=0;
	unsigned __int64 Mask3=0;
	unsigned __int64 Mask4=0;

	if (virgule!=-1)
	{
		if(ptrApp->ProbeInfo.NbDUT>32)
		{		
			CString Mask1_32;
			CString Mask33_64;
			CString Mask65_96;
			CString Mask97_128;

			tmp=ReceivePrb->Right(ReceivePrb->GetLength()-ReceivePrb->Find(",")-1);
			Mask1_32=tmp.Left(tmp.Find(","));
			Mask1=_atoi64(Mask1_32);
			if(tmp.Find(",")!=-1)
			{
				tmp=tmp.Right(tmp.GetLength()-tmp.Find(",")-1);
				if(tmp.Find(",")!=-1)
					Mask33_64=tmp.Left(tmp.Find(","));
				else
					Mask33_64=tmp;
				Mask2=_atoi64(Mask33_64);
				if(tmp.Find(",")!=-1)
				{
					tmp=tmp.Right(tmp.GetLength()-tmp.Find(",")-1);
					if(tmp.Find(",")!=-1)
						Mask65_96=tmp.Left(tmp.Find(","));
					else
						Mask65_96=tmp;
					Mask3=_atoi64(Mask65_96);
					if(tmp.Find(",")!=-1)
					{
						tmp=tmp.Right(tmp.GetLength()-tmp.Find(",")-1);
						Mask97_128=tmp;
						Mask4=_atoi64(Mask97_128);
					}
				}
			}

			Mask2=(Mask2<<32)|Mask1;
			Mask4=(Mask4<<32)|Mask3;

			Mask1=Mask2;
			Mask2=Mask4;
			tmp.Format("%I64u,%I64u",Mask1,Mask2);
		}
		else
		{
			tmp=ReceivePrb->Right(end-virgule-1);
			Mask1=_atoi64(tmp);
		}
	}
	else //single case
	{
		tmp="1";
		Mask1=_atoi64(tmp);
	}

	
	//unsigned __int64 mask12=_atoi64(tmp);

	


	CString TmpReceiveTst;


	//--------------------
	//Read MAPCOD
	if(strcmp(ptrApp->FlagMapCod,"TRUE")==0)
	{
		TmpReceiveTst=ReceiveTst;

		SetEvent(ptrApp->hvt_start);
		int DUTNum;
		for (DUTNum=0;DUTNum<MAX_NB_DUT;DUTNum++)
			MAPCODDataPerDUT[DUTNum]="";

		CString TmpDUTNum;
		CString TmpMapCod;

		do
		{
			WaitForSingleObject(ptrApp->hvt_data_ready,INFINITE);

			//**************************************************************
			// Read MAPCOD sent by the tester through the pipe for this DUT
			ReadFile(	ptrApp->hpipe,			// handle of file to read
						ReceiveTst,				// pointer to buffer that receives data
						4096,					// number of bytes to read
						&nbByteRead,			// pointer to number of bytes read
						NULL					// pointer to structure for data
						);
			//****************************
			//fix the length of ReceiveTst
			ReceiveTst[nbByteRead]='\0'; 
			//store MAPCOD for this DUT
			if(strcmp(ReceiveTst,"ENDMAPXFER")!=0)
			{
				if(strstr(ReceiveTst,"PROBEPARAM")!=NULL)
				{
					CString TmpParam;
					TmpParam=ReceiveTst;
					TmpParam=TmpParam.Right(TmpParam.GetLength()-10);
					TmpParam.TrimLeft();
					TmpParam=TmpParam.Left(TmpParam.Find("ENDPARAM"));
					TmpParam.TrimRight();
					ptrApp->ProbeInfo.ProbeParam=TmpParam;
					UpdateProbeParam(parent);
				
				}
				else
				{
					TmpMapCod=ReceiveTst;
					TmpDUTNum=TmpMapCod.Left(TmpMapCod.Find(" "));
					TmpMapCod=TmpMapCod.Mid(TmpMapCod.Find(" ")+1,TmpMapCod.GetLength()-11-TmpMapCod.Find(" "));
					
					MAPCODDataPerDUT[atoi(TmpDUTNum)]=TmpMapCod;
				}
			}
			//**********************************************************************
			//flush the pipe (if I don't flush it , it is full after about 20 Dices)
			FlushFileBuffers(ptrApp->hpipe);
			SetEvent(ptrApp->hvt_complete);
				
		}while (strcmp(ReceiveTst,"ENDMAPXFER")!=0);

		strcpy(ReceiveTst,TmpReceiveTst);

	}


	//******************************************************
	//Extract binning and construct the CurrentMapp.txt file
	int DutResult[MAX_NB_DUT];
	char* temp;
	
	unsigned __int64 ShiftDut=1;
	CString chaine;
	
	for(int j=0;j<MAX_NB_DUT;j++)
		DutResult[j]=0;
	

	temp=strtok(ReceiveTst,",");
	int i=0;
	WAFERMAP NewDie;
	int NumMask=0;
	do
	{
		unsigned __int64 mask;
		
		if(i>=MAX_NB_DUT)
		{
			if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("DUT NUM > 128 !!!!!!!!!!!!!!!!!!\nERREUR DANS LE PROGRAMME DE TEST\
						\n\nARRETER LE PROBE ET PREVENIR L'ENGINEERING",MB_OK);
				else
					AfxMessageBox("DUT NUM > 128 !!!!!!!!!!!!!!!!!!\nERROR IN THE TEST PROGRAM\
						\n\nSTOP THE PROBE AND INFORM ENGINEERING",MB_OK);
				continue;
		}
		switch(NumMask)
		{
			case 0 : mask=Mask1;break;//1 -->64
			case 1 : mask=Mask2;break;//65-->128
		}
		if (ShiftDut&mask)	//-->if the dut was tested
		{					//store dut into the file
			DutResult[i]=atoi(temp);
            if(DutResult[i]==0)
			{
//				SendProber("MERECEPTION BIN = 0 !!!!!!!!!!!!!!!,"MC",T30s, parent,"Erreur binning , reception du bin 0");
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("Reception Bin == 0 !!!!!!!!!!!!!!!!!!\nERREUR DANS LE PROGRAMME DE TEST\
						\n\nARRETER LE PROBE ET PREVENIR L'ENGINEERING",MB_OK);
				else
					AfxMessageBox("Reception Bin == 0 !!!!!!!!!!!!!!!!!!\nERROR IN THE TEST PROGRAM\
						\n\nSTOP THE PROBE AND INFORM ENGINEERING",MB_OK);
			}
/*          else if(DutResult[i]==255)
			{
				SendProber("METESTER ERROR ==> STOP THE PROBE","MC",T30s, parent,"Tester error");
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox("Reception Bin == 255 !!!!!!!!!!!!!!!!!!\nLE TESTEUR DOIT ETRE CONTROLE IMMEDIATEMENT\
						\n\nARRETER LE PROBE ET PREVENIR L'ENGINEERING",MB_OK);
				else
					AfxMessageBox("Reception Bin == 255 !!!!!!!!!!!!!!!!!!\nTESTER MUST BE CHECK IMMEDIATELY\
						\n\nSTOP THE PROBE AND INFORM ENGINEERING",MB_OK);
				*ProberStatus=ARRET;
				*ImmediateSTOP=TRUE;

				return;
			}
*/
            else
			{
				Die= RefDie+((CProbe*)parent)->OffsetSiteCap.GetAt(i);

				NewDie.X=Die.x+FIRSTDIEOFFSET;
				NewDie.Y=Die.y+FIRSTDIEOFFSET;
				NewDie.Bin=DutResult[i];
				NewDie.Dut=i;
				NewDie.IddFirst="";
				NewDie.iddStandby="";
				NewDie.Param=MAPCODDataPerDUT[i];
				
				//remove the die at the position (0,0)
				if(!(NewDie.X==FIRSTDIEOFFSET && NewDie.Y==FIRSTDIEOFFSET))
				{
					WaferMap[ptrApp->ProbeInfo.IndexWaferInProgress%2].Add(NewDie);
					chaine.Format("%02x%02x%02x#%03d|%s\n",Die.x+FIRSTDIEOFFSET,Die.y+FIRSTDIEOFFSET,DutResult[i],i,NewDie.Param) ;
					BinBuffer.Add(chaine);
					ptrApp->ProbeInfo.Tested++;
					((CProbe*)parent)->AllBin[DutResult[i]]++;
				}
			}
		}
       
	    i++;
		if(ShiftDut==0x8000000000000000)
		{
			ShiftDut=1;
			NumMask++;
		}
		else
			ShiftDut<<=1;

	}while ((temp=strtok(NULL,","))!=NULL);
	

    //send binning to the prober
//	PreviousTestResult=*SendPrb;
	if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
		SendProber(*SendPrb,"T",T30s, parent,"Binning ==> Prober");
	else
	{
		SendProber(Binning,"SRQ59",T30s, parent,"Send Binnning to prober...",TEL_PRECIO);
//TODO:receive 4b qat the end of wafer ==> to be treated
		
		SendProber("Q","SRQ47",T30s, parent,"Get Next coordinate...",TEL_PRECIO);
		if(*ReceivePrb=="62")
			ptrApp->ProberStatus=PAUSE;


	}

//	TRACE("ReceivePrb = %s\n",*ReceivePrb);

	//-------------------
	//store prober answer
	CString TempProberAns;
	TempProberAns=*ReceivePrb;
    //update binning view
    ((CProbe*)parent)->UpdateBinningView(DutResult);
   	//update wafer info
	((CProbe*)parent)->UpdateWaferInfo(DutResult);
	//restore prober answer
	*ReceivePrb=TempProberAns;
	//------------------------



    //wafer in progress test time
    double  duration;

	
    //store binning in the currentmap file (each 12 test or at the end of the wafer)
	int ans;
	int NbAttempt=0;
	BOOL CopyDone;

	if(BinBuffer.GetSize()>12 || *ReceivePrb=="PC" || *ReceivePrb=="4b" || *ReceivePrb=="4B")
	{
		do
		{
			ans=IDOK;
			if( !((CProbe*)parent)->CurrentMapp.Open( ((CProbe*)parent)->pCurrentMappLocal,  CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite )) 
			{
				//store X and Y before to send the message to the prober
				//and restore them after MC reception to solve bin 0 issue
				CString temp;
				if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType != "OPUS")
				{
					temp=*ReceivePrb;
					if(ptrApp->LanguageToUse=="FR")
						SendProber("MEIMPOSSIBLE D'ECRIRE DANS LE FICHIER CurrentMapp.txt ","MC",T30s, parent,"Erreur acces fichier");
					else
						SendProber("MEUNABLE TO WRITE IN THE FILE : CurrentMapp.txt ","MC",T30s, parent,"Error file acces ...");
					//restore prober answer
					*ReceivePrb=temp;
				}
	
				
				CString TmpMess;
				if(ptrApp->LanguageToUse=="FR")
					TmpMess="Impossible d'ecrire les resultats de test dans CurrentMapp.txt ";
				else
					TmpMess="Unable to write the test results in CurrentMapp.txt ";
				NbAttempt++;

				if(NbAttempt>3)
					ans=AfxMessageBox(TmpMess,MB_RETRYCANCEL);
				else
					ans=IDRETRY;
				
			}
			else
			{
				((CProbe*)parent)->CurrentMapp.SeekToEnd();
				for(int i=0;i<BinBuffer.GetSize();i++)
					((CProbe*)parent)->CurrentMapp.WriteString(BinBuffer.GetAt(i));
				
				
				BinBuffer.RemoveAll();
				if(*ReceivePrb=="PC" || *ReceivePrb=="4b" || *ReceivePrb=="4B")
				{
				    finish_waf = clock();
				    duration = (double)(finish_waf - start_waf) / CLOCKS_PER_SEC;
					WaferDuration=duration;
					CString TstTime;
					TstTime.Format("TstTime: %d",(__int32)duration);
					((CProbe*)parent)->CurrentMapp.WriteString(TstTime);
				}
				((CProbe*)parent)->CurrentMapp.Close();
			}
		}while( ans==IDRETRY);

		do
		{
			ans=IDOK;

			CopyDone = CopyCurrentMapLocalToRemote(parent);

			//Check copy to network only at end of wafer
			if((*ReceivePrb=="PC" || *ReceivePrb=="4b" || *ReceivePrb=="4B") && !CopyDone)
			{
				CString TmpMess;
				if(ptrApp->LanguageToUse=="FR")
					TmpMess="Impossible de synchroniser CurrentMapp.txt sur le r�seau";
				else
					TmpMess="Unable to synchronise CurrentMapp.txt to the network";
				NbAttempt++;

				if(NbAttempt>3)
					ans=AfxMessageBox(TmpMess,MB_RETRYCANCEL);
				else
					ans=IDRETRY;
			}

		}while( ans==IDRETRY);
		
		if(ans==IDCANCEL)	
		{
			*ProberStatus=ARRET;
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Impossible de continuer le probe",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("No way to continue the probe",MB_OK|MB_ICONSTOP);

		}

	}


    //wafer in progress test time
   
    finish_waf = clock();
    duration = (double)(finish_waf - start_waf) / CLOCKS_PER_SEC/60;

    div_t TestTime;
    TestTime=div((int)duration,60);
    CString s_Duration;
    s_Duration.Format("%2d h %02d mn",TestTime.quot,TestTime.rem);
    ((CProbe*)parent)->m_TestWaferDuration.SetWindowText(s_Duration);



    //test in progress test time
    finish_test = clock();
    duration = (double)(finish_test - start_test) / CLOCKS_PER_SEC;

    TestTime=div((int)duration,60);
    s_Duration.Format("%2d mn %02d s",TestTime.quot,TestTime.rem);
    ((CProbe*)parent)->m_TestDieDuration.SetWindowText(s_Duration);

//	TRACE("ReceivePrb2 = %s\n",*ReceivePrb);


}



void CheckProberState(HWND parent, BOOL FlagLoadWafer)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	
	CButton* BP_Continuer	=(CButton*)((CProbe*)parent)->GetDlgItem(IDC_CONTINUER);
	CButton* BP_Arret		=(CButton*)((CProbe*)parent)->GetDlgItem(IDC_ARRET_PROBE);
	CButton* BP_Rework		=(CButton*)((CProbe*)parent)->GetDlgItem(IDC_BUTTON_REWORK);
	CButton* BP_EngiMode	=(CButton*)((CProbe*)parent)->GetDlgItem(IDC_CHECK_TESTER_ENGI);

	CString* ReceivePrb=&ptrApp->DataFromPrb;


	switch (ptrApp->ProberStatus)
	{
		case PAUSE	:	//update the status file in the station directory
						if(ptrApp->ImmediateSTOP==TRUE)
							UpdateStationStatus(parent,"ALARM");
						else
							UpdateStationStatus(parent,"PAUSE");
					
						// rework cannot be used on TEL prober
						//if(!FlagLoadWafer && ptrApp->ImmediateSTOP==FALSE) 
						//	BP_Rework->ShowWindow(SW_SHOW);
						if(ptrApp->ImmediateSTOP==FALSE)
							BP_Continuer->ShowWindow( SW_SHOW);
						
						//!!25082021:LBs:Show button "Stop" on EG
						if(ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS")
							BP_Arret->ShowWindow( SW_SHOW);
						if(ptrApp->EngiModeAllowed==1)
						{
							BP_EngiMode->ShowWindow(SW_SHOW);
						}
						
						do
						{
                           	if (ptrApp->ProbeInfo.ProberType!="PRECIO" && ptrApp->ProbeInfo.ProberType!="OPUS" )
							{
								if( ptrApp->ImmediateSTOP==FALSE)
								{
									if(ptrApp->LanguageToUse=="FR")
										SendProber("MEPROBER EN PAUSE, RELANCER LE PROBE DEPUIS LE TESTEUR","MC",T30s,parent,"PROBER EN PAUSE");
									else
										SendProber("MEPROBER STATE = PAUSE, RESTART THE PROBE FROM THE PC","MC",T30s,parent,"PROBER  STATE = PAUSE");
								}
								else
								{
									if(ptrApp->LanguageToUse=="FR")
										SendProber("MEPROBER EN PAUSE, ARRETER LE PROBE DEPUIS LE TESTEUR","MC",T30s,parent,"PROBER EN PAUSE");
									else
										SendProber("MEPROBER STATE = PAUSE, STOP THE PROBE FROM THE PC","MC",T30s,parent,"PROBER  STATE = PAUSE");
								}
							}
                            //*********************
                            //*********************
                            SuspendThread(ptrApp->HandleThreadProbe);
                            //*********************
                            //*********************






							if(ptrApp->ProberStatus==CONTINUE)
							{	
								//Check profile and autoalign
							/*	if(!CheckProfileAndAlign(parent) )
								{
									if(ptrApp->LanguageToUse=="FR")
										AfxMessageBox("ARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
									else
										AfxMessageBox("PROBE ABORTED...",MB_OK|MB_ICONSTOP);
									ptrApp->ProberStatus=ARRET;
								}*/

							    //Check Wafer Id
							    //define which wafer is in probe
						        int WaferInProgress=ptrApp->ProbeInfo.Waferlist[ptrApp->ProbeInfo.IndexWaferInProgress];


								//continue
								if(FlagLoadWafer && ptrApp->ProbeInfo.ProberType!="PRECIO"  && ptrApp->ProbeInfo.ProberType!="OPUS" )
								{
									SendProber("PA","MC",T120s,parent,"Continue ...");
									ptrApp->ProberStatus=PROBE;
									UpdateStationStatus(parent,"LOAD");
								}
								else
								{
									//Precio is not able to send the wafer ID after PAUSE
									//if(!CheckWaferID(parent ,WaferInProgress))
									//{
									//	if(ptrApp->LanguageToUse=="FR")
									//		AfxMessageBox("ARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
									//	else
									//		AfxMessageBox("PROBE ABORTED...",MB_OK|MB_ICONSTOP);
									//	ptrApp->ProberStatus=ARRET;
									//}

									if(ptrApp->ProberStatus!=ARRET)
									{
										if (ptrApp->ProbeInfo.ProberType!="PRECIO"  && ptrApp->ProbeInfo.ProberType!="OPUS" )
											SendProber("PA","TAX",T30s,parent,"Continue ...");
										else
										{
											do
											{
												if (ptrApp->ProbeInfo.ProberType=="PRECIO")
													SendProber("RESUME","SRQ59",T30s, parent,"Wait Restart after PAUSE...",TEL_PRECIO);
												else if (ptrApp->ProbeInfo.ProberType=="OPUS" )
													SendProber("","SRQ59",T30s, parent,"Wait Restart after PAUSE...",TEL_PRECIO);
												Sleep(500);
											}while(*ReceivePrb=="62" );
												
										}

										ptrApp->ProberStatus=PROBE;
										UpdateStationStatus(parent,ptrApp->ProbeInfo.ProbeOracle);
									}
									else
									{
										//abort auto probe
										if (ptrApp->ProbeInfo.ProberType!="PRECIO"  && ptrApp->ProbeInfo.ProberType!="OPUS" )
											SendProber("AP","MC",T30s,parent,"Abort Probe ...");
										else if(ptrApp->ProbeInfo.ProberType== "PRECIO")
											SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
										else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
											SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);

										ptrApp->ProberStatus=ARRET;
										UpdateStationStatus(parent,"IDLE");
									}
								}
								
							}
							else if(ptrApp->ProberStatus==ARRET)
							{
								//abort auto probe
								if (ptrApp->ProbeInfo.ProberType!="PRECIO"  && ptrApp->ProbeInfo.ProberType!="OPUS" )
									SendProber("AP","MC",T30s,parent,"Abort Probe ...");
								else if(ptrApp->ProbeInfo.ProberType== "PRECIO")
									SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
								else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
									SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);

								ptrApp->ProberStatus=ARRET;
								UpdateStationStatus(parent,"IDLE");
							}
							else if(ptrApp->ProberStatus==REWORK) //not applicable on TEL (Button removed )!!!!!!!!!!!
							{	


								//cmd pour rwk = SM14Cd			d= 1 ==> Continue from last Die
								//								d= 2 ==> reprocess from start 





								//Check profile and autoalign
							/*	if(!CheckProfileAndAlign(parent) )
								{
									if(ptrApp->LanguageToUse=="FR")
										AfxMessageBox("ARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
									else
										AfxMessageBox("PROBE ABORTED...",MB_OK|MB_ICONSTOP);
									ptrApp->ProberStatus=ARRET;
								}*/

							    //Check Wafer Id
							    //define which wafer is in probe
						        int WaferInProgress=ptrApp->ProbeInfo.Waferlist[ptrApp->ProbeInfo.IndexWaferInProgress];


								if(!CheckWaferID(parent ,WaferInProgress))
								{
									if(ptrApp->LanguageToUse=="FR")
										AfxMessageBox("ARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
									else
										AfxMessageBox("PROBE ABORTED...",MB_OK|MB_ICONSTOP);
									ptrApp->ProberStatus=ARRET;
									break;
								}
								//Abort probe in progress
								SendProber("AP","MC",T30s,parent,"Abort Probe in progress ...");
								
								Sleep(3000);
								
								//-----------------------
								//wait prober ready state
								do
								{
									SendProber("?R","C",T30s, parent,"Wait Prober Ready...");
									if(ReceivePrb->Find("C0")==-1)
									{
										if(ptrApp->LanguageToUse=="FR")
											AfxMessageBox("ATTENTION, LE PROBER DOIT ETRE READY POUR DEMARRER LE PROBE !!",MB_OK);
										else
											AfxMessageBox("ATTENTION, PROBER HAS TO BE READY TO START THE PROBE !!",MB_OK);
									}
								}while(ReceivePrb->Find("C0")==-1);

							
								Sleep(2000);
								//restart the probe
								ptrApp->ProberStatus=PROBE;
					
								SendProber("BA","TFX",T120s,parent,"Continue ...");
								if(ptrApp->ProberStatus!=PROBE)
								{
									ptrApp->ProberStatus=ARRET;
									UpdateStationStatus(parent,"IDLE");
									if(ptrApp->LanguageToUse=="FR")
										AfxMessageBox("ERREUR LORS DE LA GESTION DU REWORK\nARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
									else
										AfxMessageBox("ERROR DURING REWORK MANAGEMENT\nPROBE ABORTED...",MB_OK|MB_ICONSTOP);

								}
								else
								{
								    if( !((CProbe*)parent)->CurrentMapp.Open( ((CProbe*)parent)->pCurrentMappLocal, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
									{
										if(ptrApp->LanguageToUse=="FR")
											AfxMessageBox("Impossible de creer CurrentMapp.txt sur le server\n\nARRET DU PROBE ...",MB_OK|MB_ICONSTOP);
										else
											AfxMessageBox("Unable to create CurrentMapp.txt on the server\n\nPROBE ABORTED...",MB_OK|MB_ICONSTOP);
										
										ptrApp->ProberStatus=ARRET;
										UpdateStationStatus(parent,"ALARM");
									}
									else
									{
										CreateCurrWafMapHeader(parent);		
										//reset data on the wafer in progress
										WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].RemoveAll();
										//initialization before to start wafer test 
										((CProbe*)parent)->ResetWaferInfo(TRUE);
										
										int DUTResults[MAX_NB_DUT];
										for(int i=0;i<MAX_NB_DUT;i++)
											DUTResults[i]=0;
										
										//update binning view
										((CProbe*)parent)->UpdateBinningView(DUTResults);
   										//update wafer info
										((CProbe*)parent)->UpdateWaferInfo(DUTResults);
										UpdateStationStatus(parent,ptrApp->ProbeInfo.ProbeOracle);
									}
								}
							}

						}while(ptrApp->ProberStatus!=PROBE && ptrApp->ProberStatus!=ARRET);
						if(ptrApp->ProberStatus!=ARRET)
						{
							BP_Continuer->ShowWindow( SW_HIDE);
							BP_Arret->ShowWindow( SW_HIDE);
							BP_Rework->ShowWindow(SW_HIDE);
							BP_EngiMode->ShowWindow(SW_HIDE);
						}
						break;

		case ALARME	:	//update the status file in the station directory
						UpdateStationStatus(parent,"ALARM");
							
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox("Alarme Prober\nCorriger l'erreur et appuyer sur OK pour continuer",MB_OK,0);
						else
							AfxMessageBox("Alarm on the Prober\nCheck it and click OK to continue",MB_OK,0);
						
						ptrApp->ProberStatus=PROBE;	
						if (ptrApp->ProbeInfo.ProberType!="PRECIO"  && ptrApp->ProbeInfo.ProberType!="OPUS" )
						{
							SendProber("CE","MC",T30s,parent,"Clear Error ...");
							Sleep(500);
							SendProber("?R","C",T30s,parent,"Check prober state ...");
						}
						break;

		case TIMEOUT :	//update the status file in the station directory
						UpdateStationStatus(parent,"ALARM");
						if(ptrApp->LanguageToUse=="FR")
						{
							//SendProber("METIMEOUT : PAS DE REPONSE DU TESTEUR","MC",T30s,parent,"PROBER EN PAUSE");
							AfxMessageBox("Timeout: Pas de reponse testeur\n==> ARRET DU PROBE  ",MB_OK|MB_ICONSTOP);
						}
						else
						{
							//SendProber("METIMEOUT : NO TESTER ANSWER","MC",T30s,parent,"PROBER STATE = PAUSE");
							AfxMessageBox("Timeout: No tester answer\n==> PROBE ABORTED ",MB_OK|MB_ICONSTOP);
						}

						
						
						if (ptrApp->ProbeInfo.ProberType!="PRECIO"  && ptrApp->ProbeInfo.ProberType!="OPUS")
							SendProber("AP","MC",T30s,parent,"Abort Probe ...");
						else if(ptrApp->ProbeInfo.ProberType== "PRECIO")
							SendProber("VF","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
						else if ( ptrApp->ProbeInfo.ProberType == "OPUS")
							SendProber("U","",T30s, parent,"Probe Aborted...",TEL_PRECIO);
				
						ptrApp->ProberStatus=ARRET;	
						
						break;

	}


}




//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
int CheckProfileAndAlign(HWND parent)
{

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 TspStatus=&ptrApp->TspStatus; 
    int*	 ProberStatus=&ptrApp->ProberStatus; 



	//---------------------------
	//CHECK IF A WAFER IS PRESENT
	SendProber("?R","C",T30s, parent,"Check Wafer Present ...");

	
	//check if there is a wafer on the chuck
	if(ReceivePrb->Find("W1")==-1 )
	{
		UpdateStationStatus(parent,"LOAD");
		SendProber("LO","MC",Tnone, parent,"Load Wafer ...");
	}

	do
	{
		SendProber("?R","C",T30s, parent,"Check Wafer Present ...");
		//check if there is a wafer on the chuck
		if(ReceivePrb->Find("W1")==-1)
		{
			CString TmpMess;
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Echec lors du chargement\nCharger un wafer manuellement\nVoulez vous continuer ?";
			else
				TmpMess="Loading issue\nLoad the wafer manualy\nDo you want to continue ?";
			if(AfxMessageBox(TmpMess,MB_YESNO,0)==IDNO)
				return 0;
		}

	}while(ReceivePrb->Find("W1")==-1 );	
	//----------------------------------


	//------------------------------
	//CHECK IF THE WAFER IS PROFILED
	SendProber("?R","C",T30s, parent,"Check Profilage Wafer ..." );
	
	//check if the wafer on the chuck is profiled
	if(ReceivePrb->Find("P1")==-1)
	{
		UpdateStationStatus(parent,"PROFILE");
		SendProber("PZ","MC",Tnone, parent,"Profile Wafer ...");
		
	}

	do
	{
		SendProber("?R","C",T30s, parent,"Check Profilage Wafer ...");
		
		if(ReceivePrb->Find("P1")==-1)
		{
			CString TmpMess;
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Echec lors du Profilage\nProfilez un wafer manuellement\nVoulez vous continuer ?";
			else
				TmpMess="Profiling issue\nProfile the wafer manualy\nDo you want to continue ?";
			if(AfxMessageBox(TmpMess,MB_YESNO,0)==IDNO)
				return 0;
		}	
	}while(ReceivePrb->Find("P1")==-1 );	
	//----------------------------------


	//------------------------------
	//CHECK IF THE WAFER IS ALIGNED
	SendProber("?R","C",T30s, parent,"Check alignement Wafer ...");
	
	//check if the wafer on the chuck is profiled
	if(ReceivePrb->Find("A1")==-1)
	{
		UpdateStationStatus(parent,"ALIGN");
		SendProber("AA","MC",Tnone, parent,"Alignement Wafer ...");
		
	}

	do
	{
		SendProber("?R","C",T30s, parent,"Check alignement Wafer ...");
		while(*TspStatus==TSPWaitAnswer);

		if(ReceivePrb->Find("A1")==-1)
		{
			CString TmpMess;
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Echec lors de l'alignement\nAlignez un wafer manuellement\nVoulez vous continuer ?";
			else
				TmpMess="Alignement issue\nAlign the wafer manualy\nDo you want to continue ?";
			if(AfxMessageBox(TmpMess,MB_YESNO,0)==IDNO)
				return 0;
		}	
	}while(ReceivePrb->Find("A1")==-1 );	

	return 1;

}


int CheckWaferID(HWND parent,int WaferInProgress)
{

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 TspStatus=&ptrApp->TspStatus; 
    int OCRState=FALSE;
    int IdState=NO_OK;

    CString LotRd;
    CString WaferRd;
																							//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	if (ptrApp->ProbeInfo.ProberType=="PRECIO" || ptrApp->ProbeInfo.ProberType == "OPUS" )	// to update with Read OCR cmd or read slot ID on PRECIO !!!!!!!!!!!!
	{

		if(ptrApp->OCR_State==TRUE)
        {
			SendProber("n","?",T30s, parent," Wafer ID...",TEL_PRECIO);
			ReceivePrb->TrimLeft();
			ReceivePrb->TrimRight();
			if(ReceivePrb->GetLength()==0)
			{
				CString Message;
				Message.Format("Identification Error.\nLot name empty !!!\n\n>>>>>>   CHECK THAT THE WAFER HAS BEEN LOADED USING OCR\n\nStarted lot : Lot %s, Wafer %02d\nOCR Prober       : empty\n",
                                ptrApp->ProbeInfo.Lot,WaferInProgress);
                AfxMessageBox(Message,MB_OK,0);
                return 0;
			}

			int separator;
			separator=ReceivePrb->FindOneOf("- .");
			if(separator==-1)
			{
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
				{
					//SendProber("MEERREUR IDENTIFICATION WAFER","MC",T30s, parent,"Erreur Identification");
					
					Message.Format("Pas de separateur \"-\" ou \" \" ou \".\" dans l'ID du wafer\
						\nErreur d'identification.\nSaisie Op�rateur : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
						ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}
				else
				{
					//SendProber("MEWAFER ID ERROR","MC",T30s, parent,"Wafer ID error");
					
					Message.Format("No separator  \"-\" or \" \" or \".\" in the wafer ID\
						\nIdentification Error.\nStarted lot : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
						ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}
           

				AfxMessageBox(Message,MB_OK,0);
				return 0;
                
			}

			if(ReceivePrb->GetLength()==10 && ReceivePrb->Find("-")==7)	//UMC Lot Id Format
			{
				LotRd=ReceivePrb->Left(5);
				WaferRd=ReceivePrb->Mid(5,2);
			}
			else //OK for FAB7 and TSMC
			{
				LotRd=ReceivePrb->Left(separator);
				WaferRd=ReceivePrb->Mid(separator+1,2);
			}
			if(     atoi(WaferRd)!=WaferInProgress
				||  LotRd!=ptrApp->ProbeInfo.Lot)
			{
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
				{
					//SendProber("MEERREUR IDENTIFICATION WAFER","MC",T30s, parent,"Erreur Identification");
					
					Message.Format("Erreur d'identification.\nSaisie Op�rateur : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}
				else
				{
					//SendProber("MEWAFER ID ERROR","MC",T30s, parent,"Wafer ID error");
					
					Message.Format("Identification Error.\nStarted lot : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);

				}
				AfxMessageBox(Message,MB_OK,0);
				return 0;
			}
		}
		else //read slot Id        
		{
			//SendProber("w","?",T30s, parent," Read Slot ID...",TEL_PRECIO);
            //WaferRd=*ReceivePrb;
			SendProber("S","?",T30s, parent," Read Slot ID...",TEL_PRECIO);
            WaferRd=ReceivePrb->Left(2);

            if( atoi(WaferRd)!=WaferInProgress)
            {
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
				{
					//SendProber("MEERREUR IDENTIFICATION WAFER","MC",T30s, parent,"Erreur Identification");
					
					Message.Format("Erreur d'identification.\nSaisie Op�rateur : Lot %s, Wafer %02d\nSLOT Prober       : Lot ......, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,WaferRd);
				}
				else
				{
					//SendProber("MEWAFER ID ERROR","MC",T30s, parent,"Wafer ID error");
					
					Message.Format("Identification Error.\nStarted Lot : Lot %s, Wafer %02d\nSLOT Prober       : Lot ......, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,WaferRd);
				}

                AfxMessageBox(Message,MB_OK,0);
                return 0;
                    
            }
		}
		return 1;
	
	}


		

	//---------------------------
	//CHECK IF OCR IS ENABLE
	SendProber("?O","OM",T30s, parent,"Check OCR ...");
    if(ReceivePrb->Find("B1")!=-1)
	    OCRState=TRUE;
    
	
    do//do  ... while is not used. Only one check (no retry allowned with autoprobe mode)
	{
        if(OCRState==TRUE)
        {
			if(ptrApp->LanguageToUse=="FR")
				SendProber("?W0","?",T30s, parent,"Lecture Wafer ID ...");
			else
				SendProber("?W0","?",T30s, parent,"Read Wafer ID ...");


			if(ReceivePrb->GetLength()<8 || ReceivePrb->FindOneOf("- .")==-1)
			{
                CString Message;
				if(ptrApp->LanguageToUse=="FR")
				{
					SendProber("MECONTROLER SI L'OCR EST ACTIF","MC",T30s, parent,"Send message ...");
					Message.Format("Erreur d'identification.\nFormat non conforme !!!\n\n>>>>>>   CONTROLER QUE LE WAFER A ETE CHARGE AVEC L'OCR ACTIF\n\nSaisie Op�rateur : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
                                ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}
				else
				{
					SendProber("MECHECK IF OCR IS VALID","MC",T30s, parent,"Send message ...");
					Message.Format("Identification Error.\nFormat non compatible !!!\n\n>>>>>>   CHECK THAT THE WAFER HAS BEEN LOADED USING OCR\n\nStarted lot : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
                                ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}

                AfxMessageBox(Message,MB_OK,0);
                return 0;
                    
            }
			int separator;
			separator=ReceivePrb->FindOneOf("- .");
			if(separator==-1)
			{
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
				{
					SendProber("MEERREUR IDENTIFICATION WAFER","MC",T30s, parent,"Erreur Identification");
					
                	Message.Format("Pas de separateur \"-\" ou \" \" ou \".\" dans l'ID du wafer\
						\nErreur d'identification.\nSaisie Op�rateur : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
                        ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}
				else
				{
					SendProber("MEWAFER ID ERROR","MC",T30s, parent,"Wafer ID error");
					
                	Message.Format("No separator  \"-\" or \" \" or \".\" in the wafer ID\
						\nIdentification Error.\nStarted lot : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
                        ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}
               

                AfxMessageBox(Message,MB_OK,0);
                return 0;
                    
            }

			if(ReceivePrb->GetLength()==10 && ReceivePrb->Find("-")==7)	//UMC Lot Id Format
			{
				LotRd=ReceivePrb->Left(5);
	            WaferRd=ReceivePrb->Mid(5,2);
			}
			else
			{
				LotRd=ReceivePrb->Left(separator);
	            WaferRd=ReceivePrb->Mid(separator+1,2);
			}
            if(     atoi(WaferRd)!=WaferInProgress
                ||  LotRd!=ptrApp->ProbeInfo.Lot)
            {
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
				{
					SendProber("MEERREUR IDENTIFICATION WAFER","MC",T30s, parent,"Erreur Identification");
					
					Message.Format("Erreur d'identification.\nSaisie Op�rateur : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);
				}
				else
				{
					SendProber("MEWAFER ID ERROR","MC",T30s, parent,"Wafer ID error");
					
					Message.Format("Identification Error.\nStarted lot : Lot %s, Wafer %02d\nOCR Prober       : Lot %s, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,LotRd,WaferRd);

				}
                AfxMessageBox(Message,MB_OK,0);
                return 0;
                    
            }
            else
                IdState=OK;
        }
        else// OCR disable ==> read slot number
        {
			if(ptrApp->LanguageToUse=="FR")
				SendProber("?MD12S0","W",T30s, parent,"Lecture num�ro de Slot du wafer ...");
			else
				SendProber("?MD12S0","W",T30s, parent,"Read the cassette slot Number ...");

            int pos1,pos2;
            pos1=ReceivePrb->Find("S");
            pos2=ReceivePrb->Find("E");
            WaferRd=ReceivePrb->Mid(pos1+1,pos2-pos1-1);

            if(     atoi(WaferRd)!=WaferInProgress)
            {
				CString Message;
				if(ptrApp->LanguageToUse=="FR")
				{
					SendProber("MEERREUR IDENTIFICATION WAFER","MC",T30s, parent,"Erreur Identification");
					
					Message.Format("Erreur d'identification.\nSaisie Op�rateur : Lot %s, Wafer %02d\nSLOT Prober       : Lot ......, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,WaferRd);
				}
				else
				{
					SendProber("MEWAFER ID ERROR","MC",T30s, parent,"Wafer ID error");
					
					Message.Format("Identification Error.\nStarted Lot : Lot %s, Wafer %02d\nSLOT Prober       : Lot ......, Wafer %s\n",
									ptrApp->ProbeInfo.Lot,WaferInProgress,WaferRd);
				}

                AfxMessageBox(Message,MB_OK,0);
                return 0;
                    
            }
            else
                IdState=OK;
        }
    }while(IdState!=OK);

	//init LotId and Device type in the prober for EG Mapping purpose
	CString Cmd;
	Cmd.Format("RL%s",ptrApp->ProbeInfo.Lot);
	SendProber(Cmd,"MC",T30s, parent,"SET LotID");
		
	Cmd.Format("RD%s",ptrApp->ProbeInfo.Produit);
	SendProber(Cmd,"MC",T30s, parent,"SET Device");

	return 1;

}






//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
int Init_Prober_parameters(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	int*	 TspStatus=&ptrApp->TspStatus; 
	int*	 ProberStatus=&ptrApp->ProberStatus; 



	CStdioFile InitVar;
	char InitFile[255];

	strcpy(InitFile,SERVER_NAME);
	strcat(InitFile,PROBER_ACCES);
	strcat(InitFile,"Prober_parameters.txt");
	
	if( !InitVar.Open( InitFile, CFile::modeRead | CFile::shareDenyNone | CFile::typeText ) ) 
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox( "impossible d'ouvrir le fichier : Prober_parameters.txt",MB_OK, 0 );
		else
			AfxMessageBox( "Unable to open the file  : Prober_parameters.txt",MB_OK, 0 );
		return 0;
	}

	
	BOOL end_flag;
	CString rString;
	char Cmd[50];
	do
	{
		end_flag = InitVar.ReadString(rString);
		if(rString.Find('#')!=0 && end_flag)
		{
			
			sscanf(rString,"%s",Cmd);
			SendProber(Cmd,"MC",T30s, parent,"Init Prober ...");
			
		}

	}while (end_flag !=0 );


	return 1;
}


void SendProber(CString Cmd,CString Expected,int Timout,HWND parent,CString Message,int ProberType)
{

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    CEdit* Activity=(CEdit*)((CProbe*)parent)->GetDlgItem(IDC_ACTIVITE);
	Activity->SetWindowText(Message);

	int*	 TspStatus=&ptrApp->TspStatus; 
	int*	 ProberStatus=&ptrApp->ProberStatus; 

	int retry;

	do
	{
		retry=IDCANCEL;
		((CProbe*)parent)->ExecuteCmd(Cmd,Expected,Timout,ProberType);

		while(	*TspStatus==TSPWaitAnswer && *TspStatus!=PROBERNoAnswer );

		CString TmpMess;
		switch(*ProberStatus)
		{
			case ERROR_PROBER  :	if(ptrApp->LanguageToUse=="FR")
										TmpMess="ERREUR !!!\nVoir sur le PROBER";
									else
										TmpMess="ERROR !!!\nCheck on the PROBER";

									retry=AfxMessageBox( TmpMess,MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
									*ProberStatus=CONTINUE;
									break;
					
			case ALARME			:	if(ptrApp->LanguageToUse=="FR")
										TmpMess="ALARME !!!\nVoir sur le PROBER";
									else
										TmpMess="ALARM !!!\nCheck on the PROBER";
									
									retry=AfxMessageBox( TmpMess,MB_OK|MB_ICONEXCLAMATION, 0 );
									//SendProber("CE","MC",T30s, parent);
									//((CProbe*)parent)->ExecuteCmd("?R","C",T30s);
									//Sleep(1000);
									*ProberStatus=CONTINUE;
									((CProbe*)parent)->ExecuteCmd("?R","C",T30s);
									while(	*TspStatus==TSPWaitAnswer && *TspStatus!=PROBERNoAnswer );
									Sleep(500);
									break;
			case ALARMEIDI		:	do
									{
										Sleep(2000);
										((CProbe*)parent)->ExecuteCmd("?R","C",T30s);
									}while(*ProberStatus!=PAUSE); 
									Sleep(500);
									break;
			case TIMEOUT		:	retry=AfxMessageBox( "PROBER TIMEOUT !!! Click on retry to resend the command",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
									//SendProber("E0","MC",T30s, parent);
									*ProberStatus=CONTINUE;
									break;
				
		}
	}while(retry==IDRETRY);
}




int LoadWaferProfileAlign(HWND parent)
{

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 TspStatus=&ptrApp->TspStatus; 


	CString TmpMess;

    //LOAD WAFER
	SendProber("LO","MC",Tnone, parent,"Load Wafer ...");
	do
	{
		SendProber("?R","C",T30s, parent,"Check Wafer present ...");
		

		//check if there is a wafer on the chuck
		if(ReceivePrb->Find("W1")==-1)
		{
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Echec lors du chargement\nCharger un wafer manuellement\nVoulez vous continuer ?";
			else
				TmpMess="Loading issue\nLoad the wafer manualy\nDo you want to continue ?";
			if(AfxMessageBox(TmpMess,MB_YESNO,0)==IDNO)
				return 0;
		}
	}while(ReceivePrb->Find("W1")==-1 );	
	//----------------------------------



    //PROFILE WAFER
	SendProber("PZ","MC",Tnone, parent,"Profil Wafer ...");
	do
	{
		SendProber("?R","C",T30s, parent,"Check Wafer Profiling  ...");

		if(ReceivePrb->Find("P1")==-1)
		{
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Echec lors du profilage\nProfiler le wafer manuellement\nVoulez vous continuer ?";
			else
				TmpMess="Profiling issue\nProfile the wafer manualy\nDo you want to continue ?";

			if(AfxMessageBox(TmpMess,MB_YESNO,0)==IDNO)
				return 0;
		}
	}while(ReceivePrb->Find("P1")==-1 );	
	//----------------------------------


	//------------------------------
	//ALIGN WAFER
	SendProber("AA","MC",Tnone, parent,"Align Wafer ...");
	do
	{
		SendProber("?R","C",T30s, parent,"Check Wafer Alignement  ...");
		while(*TspStatus==TSPWaitAnswer);

		if(ReceivePrb->Find("A1")==-1)
		{
			if(ptrApp->LanguageToUse=="FR")
				TmpMess="Echec lors de l'alignement\nAligner le wafer manuellement\nVoulez vous continuer ?";
			else
				TmpMess="Alignement Issue \nAlign the wafer manualy\nDo you want to continue ?";
			if(AfxMessageBox(TmpMess,MB_YESNO,0)==IDNO)
				return 0;
		}
	}while(ReceivePrb->Find("A1")==-1 );	

	return 1;

}


int CreateSetupInProgress(int wafer,HWND parent)
{

    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    //update SetupInProgress File in the station directory
  	CStdioFile SetupFile;
    
    char Path[255];

	//---------------------------------
	//check if the directory is correct
	//==> read the file "ProberID.cnf in the station directory to be sure that
	//    there is no possibility to have the same directory for 2 different stations
	//==> if there is no file ==>create it
	//    if the file existe, the prober ID has to be the same in the file compare to the 
	//    prober ID install on the station	

	CStdioFile ProberIDFile;
	strcpy(Path,((CProbe*)parent)->StationPath);
	strcat(Path,"\\ProberID.cnf");


	BOOL resu;
	CString ReadString;

	//read ProberId in the Probe Window
	CEdit* Prober   =(CEdit*)((CProbe*)parent)->GetDlgItem(IDC_PROBER);
	CString ProberID;
	Prober->GetWindowText(ProberID);


    if( !ProberIDFile.Open( Path, CFile::modeRead | CFile::typeText|CFile::shareDenyWrite ) ) 
	{
	    if( !ProberIDFile.Open( Path, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
		{
			CString Message;
			Message.Format("Impossible de creer le fichier d'identification de la station : \"%s\"\nCONTACTER L'ENGINEERING\n\nFIN DE PROBE",Path);
			AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
			return 0;
		}
		else//create the file
		{
			ProberIDFile.WriteString(ProberID);
			ProberIDFile.Close();
		}

	}
	else
	{
		resu=ProberIDFile.ReadString(ReadString);
		ProberIDFile.Close();
		if(resu==FALSE || ReadString!=ProberID)
		{
			CString Message;
			Message.Format("ERREUR D'IDENTIFICATION DE LA STATION\nANCIEN NOM = %s\nNOUVEAU NOM = %s\nIMPOSSIBLE DE LANCER LE PROBE DU LOT\n\nCONTACTER L'ENGINEERING",ReadString,ProberID);
			AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
			return 0;
		}
	}

	//---------------------------------------------


    strcpy(Path,((CProbe*)parent)->StationPath);
    strcat(Path,"\\SetupInProgress.txt");

    if( !SetupFile.Open( Path, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
	{
		AfxMessageBox("Impossible de creer \"SetupInProgress.txt\" sur le server",MB_OK|MB_ICONSTOP);
		return 0;
	}



    char myString[255];
    sprintf(myString,"Produit: %s\n",ptrApp->ProbeInfo.Produit);
    SetupFile.WriteString(myString);

	sprintf(myString,"Revision: %s\n",ptrApp->ProbeInfo.Revision);
    SetupFile.WriteString(myString);

	sprintf(myString,"Fab: %s\n",ptrApp->ProbeInfo.Fab);
    SetupFile.WriteString(myString);

	sprintf(myString,"Probe: %s\n",ptrApp->ProbeInfo.ProbeOracle);
    SetupFile.WriteString(myString);
    
    sprintf(myString,"Code: %s\n",ptrApp->ProbeInfo.Code);
    SetupFile.WriteString(myString);
 
    sprintf(myString,"LotId: %s\n",ptrApp->ProbeInfo.Lot);
    SetupFile.WriteString(myString);

    sprintf(myString,"Program: %s\n",ptrApp->ProbeInfo.Program);
    SetupFile.WriteString(myString);

    sprintf(myString,"XStep: %s\n",ptrApp->ProbeInfo.X_Step);
    SetupFile.WriteString(myString);

    sprintf(myString,"YStep: %s\n",ptrApp->ProbeInfo.Y_Step);
    SetupFile.WriteString(myString);


	sprintf(myString,"PrbCard: %s\n",ptrApp->ProbeInfo.CAP);
    SetupFile.WriteString(myString);

	sprintf(myString,"Operator: %s\n",ptrApp->ProbeInfo.Operator);
    SetupFile.WriteString(myString);
    
  	SetupFile.WriteString("WaferList: ");
    int i=0;
    do
    {
        if(ptrApp->ProbeInfo.Waferlist[i]!=0)
        {
            sprintf(myString,"%02d ",ptrApp->ProbeInfo.Waferlist[i]);
            SetupFile.WriteString(myString);
        }
        i++;
    }while(ptrApp->ProbeInfo.Waferlist[i]!=0 && i<MAX_NB_WAFER);
    SetupFile.WriteString("\n");

	sprintf(myString,"WaferInProgress: %02d\n",wafer);
    SetupFile.WriteString(myString);



    SetupFile.Close();
	return 1;
}

/*

int CreateWaferMap(int wafer,HWND parent)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 



	//store wafermap
	CDiesMap Mapping(&(ptrApp->PrimaryDBAcces));
	Mapping.m_strSort="";
	
	if( !Mapping.Open( ) )
	{
		if(ptrApp->LanguageToUse=="FR")
		{
			SendProber("MEPROBLEME D'ACCES A ORACLE","MC",Tnone, parent,"Erreur acces Oracle ...");
			AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
		}
		else
		{
			SendProber("MEUNABLE TO ACCESS ORACLE DB","MC",Tnone, parent,"Error Oracle acces ...");
			AfxMessageBox( "Unable to access ORACLE DB...",MB_OK|MB_ICONSTOP);
		}

		
		return 0;
	}
	
	CString myRead;
	BOOL resu;


 
    do
    {
        resu=CurrWafFile.ReadString(myRead);
               
    }while(resu!=FALSE&&myRead.Find("LdBd:")==-1);

	int x,y,bin,site;
    do
    {
        resu=CurrWafFile.ReadString(myRead);
        if(resu&&myRead.GetLength()>8)
        {
			Mapping.AddNew();
			Mapping.m_NOPRB.Format("%d",ptrApp->ProbeInfo.NoPrb);
			Mapping.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
			Mapping.m_WAFID.Format("%d",wafer);
			sscanf(myRead,"%2x%2x%2x%2x",&y,&x,&bin,&site);

			Mapping.m_YPOS.Format("%d",y);
			Mapping.m_XPOS.Format("%d",x);
			Mapping.m_BIN.Format("%d",bin);
			Mapping.m_SITENBR.Format("%d",site);
			Mapping.Update();
		}

        
    }while(resu);

	Mapping.Close();
	
    return 1;
}

*/
void StoreResultsInOracle(HWND parent)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	int wafer;
	int NextWaf;
	__int64 noprb;

	wafer=ptrApp->ProbeInfo.Waferlist[ptrApp->ProbeInfo.IndexWaferToSave];
	if( (ptrApp->ProbeInfo.IndexWaferToSave+1) < MAX_NB_WAFER )
		NextWaf=ptrApp->ProbeInfo.Waferlist[ptrApp->ProbeInfo.IndexWaferToSave+1];
	else
		NextWaf=0;

	noprb=ptrApp->ProbeInfo.NoPrb;

    CTime t = CTime::GetCurrentTime();



	//calculate test time for the file .orafail
	CString s_Duration;
	finish_waf = clock();
    s_Duration.Format("TstTim: %7.0f \n", WaferDuration );
    




	//----------------------------
	//prepare path for files acces
	char SourceFile[255];
	char DestFile[255];
	CString s_DestFile;

	
	strcpy(SourceFile,SERVER_NAME);
	strcat(SourceFile,STATION_ACCES);
	strcat(SourceFile,ptrApp->HardWareID.StationID);
	strcat(SourceFile,"\\CurrentMapp.txt");

	
	s_DestFile.Format("%s%s%s%d_",SERVER_NAME,DATA_MAP,ptrApp->ProbeInfo.CodeSite,
		ptrApp->ProbeInfo.NoPrb);
	
	char s_wafer[5];
	itoa(wafer,s_wafer,10);
	s_DestFile+=s_wafer;
	s_DestFile+=".orafail";
	strcpy(DestFile,s_DestFile);




	//close the database to be sure that it is reopen to write Diesmap data
	if(ptrApp->PrimaryDBAcces.IsOpen())
		ptrApp->PrimaryDBAcces.Close();


	//--------------------
	//check local DB Acces
	if(!GlobalOpenPrimaryDB())
	{
		//copy file result in data_map directory
/*		CStdioFile CurrWafMap;
	    if( !CurrWafMap.Open( DestFile, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Erreur lors de la copie du fichier dans le repertoire Orafail \
							\nRISQUE DE PERTE DES RESULTATS ==> ARRETEZ LE PROBE ET PREVENIR L'ENGINEERING !!",MB_OK);
			else
				AfxMessageBox("Error during Orafail file creation\
							\nRESULTS CAN BE LOST ==> STOP THE PROBE AND CHECK THE PROBLEM WITH ENGINEERING !!",MB_OK);
			ptrApp->ThreadStoreOracleRunning=FALSE;
			ptrApp->ThreadStoreOracleError=TRUE;
			((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
			return ;
		}
		else//create the file
		{	
			WAFERMAP OneDie;
			int NbDie=0;

			CString chaine;
			if(WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize()>0)
			{
				do
				{
					OneDie = WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetAt(NbDie);
					chaine.Format("%02x%02x%02x#%03d|%s\n",OneDie.X,OneDie.Y,OneDie.Bin,OneDie.Dut,OneDie.Param) ;
					CurrWafMap.WriteString(chaine);
					NbDie++;
				}while(NbDie<WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize());
				CurrWafMap.WriteString(s_Duration);
				CurrWafMap.Close();
			}
		}
*/
	
		if(! CopyFile(  SourceFile,DestFile,FALSE))
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Erreur lors de la copie du fichier dans le repertoire Orafail \
							\nRISQUE DE PERTE DES RESULTATS ==> ARRETEZ LE PROBE ET PREVENIR L'ENGINEERING !!",MB_OK);
			else
				AfxMessageBox("Error during Orafail file creation\
							\nRESULTS CAN BE LOST ==> STOP THE PROBE AND CHECK THE PROBLEM WITH ENGINEERING !!",MB_OK);
		}
		ptrApp->ThreadStoreOracleRunning=FALSE;
		((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
		return ;
	}

/*	if(!CreateLocalFeLotWafMap(wafer))//LOCAL SERVER
	{
		ptrApp->PrimaryDBAcces.Close();
		
		//copy file result in data_map directory
		CStdioFile CurrWafMap;
	    if( !CurrWafMap.Open( DestFile, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Erreur lors de la copie du fichier dans le repertoire Orafail \
							\nRISQUE DE PERTE DES RESULTATS ==> ARRETEZ LE PROBE ET PREVENIR L'ENGINEERING !!",MB_OK);
			else
				AfxMessageBox("Error during Orafail file creation\
							\nRESULTS CAN BE LOST ==> STOP THE PROBE AND CHECK THE PROBLEM WITH ENGINEERING !!",MB_OK);	
		
			ptrApp->ThreadStoreOracleRunning=FALSE;
			ptrApp->ThreadStoreOracleError=TRUE;
			((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
			return ;
		}
		else//create the file
		{	
			WAFERMAP OneDie;
			int NbDie=0;

			CString chaine;
			if(WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize()>0)
			{
				do
				{
					OneDie = WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetAt(NbDie);
					chaine.Format("%02x%02x%02x0%d|\n",OneDie.X,OneDie.Y,OneDie.Bin,OneDie.Dut) ;
					CurrWafMap.WriteString(chaine);
					NbDie++;
				}while(NbDie<WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize());
				CurrWafMap.WriteString(s_Duration);
				CurrWafMap.Close();
			}
		}
		ptrApp->ThreadStoreOracleRunning=FALSE;
		((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
		return ;



	}
*/
	//display the progress bar
	((CTransfetBar*)ptrApp->TransfertBar)->m_progress.SetRange( 0, 100 );
	((CTransfetBar*)ptrApp->TransfertBar)->m_progress.SetPos(0);
	((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_SHOW);

	if(StoreWaferMap(wafer)==FALSE)	//LOCAL SERVER
	{
		ptrApp->PrimaryDBAcces.Close();
		
		//copy file result in data_map directory
/*		CStdioFile CurrWafMap;
	    if( !CurrWafMap.Open( DestFile, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Erreur lors de la copie du fichier dans le repertoire Orafail \
							\nRISQUE DE PERTE DES RESULTATS ==> ARRETEZ LE PROBE ET PREVENIR L'ENGINEERING !!",MB_OK);
			else
				AfxMessageBox("Error during Orafail file creation\
							\nRESULTS CAN BE LOST ==> STOP THE PROBE AND CHECK THE PROBLEM WITH ENGINEERING !!",MB_OK);
				
			ptrApp->ThreadStoreOracleRunning=FALSE;
			ptrApp->ThreadStoreOracleError=TRUE;
			((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
			return ;
		}
		else//create the file
		{	
			WAFERMAP OneDie;
			int NbDie=0;

			CString chaine;
			if(WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize()>0)
			{
				do
				{
					OneDie = WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetAt(NbDie);
					chaine.Format("%02x%02x%02x#%03d|%s\n",OneDie.X,OneDie.Y,OneDie.Bin,OneDie.Dut,OneDie.Param) ;
					CurrWafMap.WriteString(chaine);
					NbDie++;
				}while(NbDie<WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize());
				CurrWafMap.WriteString(s_Duration);
				CurrWafMap.Close();
			}
		}
*/
		if(! CopyFile(  SourceFile,DestFile,FALSE))
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Erreur lors de la copie du fichier dans le repertoire Orafail \
							\nRISQUE DE PERTE DES RESULTATS ==> ARRETEZ LE PROBE ET PREVENIR L'ENGINEERING !!",MB_OK);
			else
				AfxMessageBox("Error during Orafail file creation\
							\nRESULTS CAN BE LOST ==> STOP THE PROBE AND CHECK THE PROBLEM WITH ENGINEERING !!",MB_OK);
		}


		ptrApp->ThreadStoreOracleRunning=FALSE;
		((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
		return ;
	}

	WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].RemoveAll();


	
	//if end of session
	if(NextWaf==0)
	{

		//set tester status to IDLE flag
		UpdateStationStatus(parent,"IDLE");

		if(!UpdateLocalTable(parent,TRUE))							//LOCAL SERVER
		{
			ptrApp->PrimaryDBAcces.Close();
			ptrApp->ThreadStoreOracleRunning=FALSE;
			((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
			return ;
		}
	}
	else
		UpdateLocalTable(parent,FALSE);						


	ptrApp->PrimaryDBAcces.Close();
	ptrApp->ThreadStoreOracleRunning=FALSE;
	((CTransfetBar*)ptrApp->TransfertBar)->ShowWindow(SW_HIDE);
	return ;
	
}


BOOL StoreSessionInOracle(HWND parent)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//--------------------
	//check Primary DB Acces
	if(!GlobalOpenPrimaryDB())
	{

		CString Message;
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("Acces Impossible a la base ORACLE : %s \
						\n\nIMPOSSIBLE DE DEMARRER LE PROBE !!",ptrApp->PrimaryDBName);
		else
			Message.Format("Unable to access ORACLE DB : %s \
						\n\nNO WAY TO START THE PROBE !!",ptrApp->PrimaryDBName);

		
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
		return FALSE;
		
	}


	//----------------------------
	//Create a new noprb

	//ask noprb for probe session identification    
	CDual Dual(&(ptrApp->PrimaryDBAcces));
	Dual.m_strSort="";
	CString SQLCmd;
	SQLCmd.Format("SELECT seqnoprb.nextval  from \"SYS\".\"DUAL\" ");
	try
	{
		Dual.Open(2,SQLCmd) ;
	}
	catch( CDBException *e)
	{
		ptrApp->PrimaryDBAcces.Close();

		CString Message;
		Message="Create New NoPrb\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		if(ptrApp->LanguageToUse=="FR")
			Message+="\nIMPOSSIBLE DE CREER UNE NOUVELLE SESSION DE PROBE DANS ORACLE\n\nARRET DU PROBE";
		else
			Message+="\nUNABLE TO CREATE THE NEW PROBE SESSION IN ORACLE DB\n\nPROBE ABORTED";
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return FALSE;
	}

	ptrApp->ProbeInfo.NoPrb=(__int64)Dual.m_C;
	Dual.Close();

														//PROBE SESSION
	if(!CreateLocalPrbSession(parent))	//LOCAL SERVER
	{
		ptrApp->PrimaryDBAcces.Close();
		return FALSE;
	}

	if(!CreateLocalMapCod(parent))	//LOCAL SERVER
	{
		ptrApp->PrimaryDBAcces.Close();
		return FALSE;
	}
	ptrApp->PrimaryDBAcces.Close();



	return TRUE;	

}




/*
void CreateFileHeader(HWND parent)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    CTime t = CTime::GetCurrentTime();
    CString CurrentDate;
    CString CurrentMonth;
    CurrentMonth=t.Format("%B");
    CurrentMonth=CurrentMonth.Left(3);
    CurrentDate=t.Format("%d");
	CurrentDate+="-";
    CurrentDate+=CurrentMonth;
	CurrentDate+="-";
    CurrentDate+=t.Format("%y");

    char myString[255];
    
    sprintf(myString,"Date: %s\n",CurrentDate);
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Tpg: %s\n","3.0.0");
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Oic: %s\n",TSPVER);
    WaferMapFile.WriteString(myString);

	sprintf(myString,"MapVersion: 2.1\n");
    WaferMapFile.WriteString(myString);

    
    sprintf(myString,"Testor: %s\n",ptrApp->HardWareID.TesterID);
    WaferMapFile.WriteString(myString);

    sprintf(myString,"Prober: %s\n",ptrApp->HardWareID.ProberID);
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Station: %s\n",ptrApp->HardWareID.StationID);
    WaferMapFile.WriteString(myString);


    sprintf(myString,"TestMode: PA\n");
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"MapCod[0]: \"SiteCAP0Based\"	Unit: \" \"\n");
    WaferMapFile.WriteString(myString);

    sprintf(myString,"LimitIddFrst: \n");
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"LimitIddStdy: \n");
    WaferMapFile.WriteString(myString);    
    
    sprintf(myString,"Operator: %s\n",ptrApp->ProbeInfo.Operator);
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"FeLot: %s\n",ptrApp->ProbeInfo.Lot);
    WaferMapFile.WriteString(myString);
    
    
    sprintf(myString,"ProdId: %s\n",ptrApp->ProbeInfo.Produit);
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Pos: %s\n",ptrApp->CapConf.Orientation);
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"PrbAuto: Y\n");
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Yld_min: %d\n",int(100.0*ptrApp->ProbeInfo.YieldMini/ptrApp->ProbeInfo.Potential));
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Plan: 0\n");
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Pass1: %d\n",ptrApp->ProbeInfo.Potential);
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"X_Step: %s\n",ptrApp->ProbeInfo.X_Step);
    WaferMapFile.WriteString(myString);
    
    sprintf(myString,"Y_Step: %s\n",ptrApp->ProbeInfo.Y_Step);
    WaferMapFile.WriteString(myString);
    
    WaferMapFile.WriteString("CoordOffset: 0x10\n");

}
*/


BOOL CheckDirectory(char Path[],char basedir[],char namedir[]) 
{
    //check if directory exists.
    //if not==> create it
    if(!SetCurrentDirectory(Path))
	{
		if(SetCurrentDirectory(basedir))
		{
			return CreateDirectory(namedir,NULL);
		}
		else return FALSE;
	}
    else
        return TRUE;
}



/*
int CheckAndRenameExistingfile(int wafer)
{
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    
    HANDLE fichier;
	WIN32_FIND_DATA data; 

    char WaferPath[255];
    char Probe[15];
    char myString[25];

    strcpy(WaferPath,DATA_ACCES);
    strcat(WaferPath,ptrApp->ProbeInfo.Produit);
    

    strcat(WaferPath,"\\");
    strcat(WaferPath,ptrApp->ProbeInfo.Revision );
    
    strcat(WaferPath,"\\");
    sprintf(Probe,"Probe_%d",ptrApp->ProbeInfo.Probe);
    strcat(WaferPath,Probe );

    if(ptrApp->ProbeInfo.Code!="...")
    {
        strcat(WaferPath,"\\");
        strcat(WaferPath,ptrApp->ProbeInfo.Code );
        
    } 
    //---------------------------------------------
    //FINAL path where we want to save the mapping
    strcat(WaferPath,"\\");
    strcat(WaferPath,ptrApp->ProbeInfo.Lot);

    //Try to acces the data for the specify lot
	if(!SetCurrentDirectory(WaferPath))
	    return 1;   // ==> there is no data for this lot on the server
                    // ==> there is no rework
    
    
    //we are in the lot directory ==> keep only the name to find 
    
    char BaseName[20];
    char WaferNameExpected[20];
    char ReworkName[20];

    strcpy(BaseName,ptrApp->ProbeInfo.Lot);
    sprintf(myString,"-%02d",wafer);
    strcat(BaseName,myString);//basename=0T0000-XX
    strcpy(WaferNameExpected,BaseName);
    strcat(BaseName,".*");//basename=0T0000-XX.*
    sprintf(myString,".P%d",ptrApp->ProbeInfo.Probe);
    strcat(WaferNameExpected,myString);//WaferNameExpected=0T0000-XX.Px

    strcpy(ReworkName,WaferNameExpected);
    strcat(ReworkName,"R");
    

	// Recherche du premier element contenu dans le repertoire
	if((fichier = FindFirstFile(BaseName,&data))==INVALID_HANDLE_VALUE)
        return 1; //==> there is no wafermap for this wafer

	// Search all file for this wafer
    BOOL FlagRwk=FALSE;
    BOOL Rework[25];
    char temp[25];
    
    for(int i=0;i<25;i++)
        Rework[i]=FALSE;

	do
	{
	    if(strcmp(data.cFileName,WaferNameExpected)==0)
            //this wafer was probed
		    FlagRwk=TRUE;
        
        //search how many rework we have for this wafer
    	if(strstr(data.cFileName,ReworkName)!=NULL)
        {
            strcpy(temp,data.cFileName);
            strrev(temp);
            strtok(temp,"R");
            strrev(temp);

            int Numero=atoi(temp);
            if(Numero>24)
            {
                AfxMessageBox("Impossible de cr�er le fichier de resultat.\nPlus de 24 rework sur ce wafer !!!",MB_OK);
                return 0;
            }
            Rework[Numero]=TRUE;
        
        }
 	}while( FindNextFile(fichier,&data));
	FindClose( fichier  );	

    if(FlagRwk==TRUE)
    {
        //search last rework
        int last_rwk=0;
        for(int i=1;i<25;i++)
        {
            if(Rework[i]==TRUE && i> last_rwk)
                last_rwk=i;
        }
        sprintf(myString,"%d",last_rwk+1);
        strcat(ReworkName,myString);
        //rename old summary as a rework
        CFile::Rename( WaferNameExpected, ReworkName );
    }
    return 1;
}
*/

void UnloadAllWafers(HWND parent)
{

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* SendPrb=&ptrApp->DataToPrb;
	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 TspStatus=&ptrApp->TspStatus; 


	SendProber("$MHRV","MC",T120s,parent,"Wafer is Recovering ...");

/*	//unload wafer on the chuck
	if(ptrApp->LanguageToUse=="FR")
		SendProber("?R","C",T30s, parent,"Check Wafer pr�sent sur le chuck...");
	else
		SendProber("?R","C",T30s, parent,"Check Wafer on the chuck...");
	
	if(ReceivePrb->Find("W1")!=-1)
	{
		SendProber("UL","MC",Tnone, parent,"Unload Wafer on the chuck ...");
	}

	//unload wafer on the quick loader
	SendProber("?MD11S0","W",T30s, parent,"Check Wafer on the quick loader...");
	if(ReceivePrb->Find("W1")!=-1)
	{
		SendProber("MWD11S0D0S0","MC",Tnone, parent,"Unload Wafer on the quick loader ...");
	}
*/
}





void WaitProberReady(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* ReceivePrb=&ptrApp->DataFromPrb;

    do
    {
        SendProber("?R","C",T30s, parent,"Wait Prober Ready...");
        if(ReceivePrb->Find("C0")==-1)
			Sleep(1000);
    }while(ReceivePrb->Find("C0")==-1);

}




int DownLoadProberSetup(HWND parent,CString EGVersion,CString PadSetToUse,CString CleaningMethod,CArray<CPoint,CPoint>* SkipList)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 TspStatus=&ptrApp->TspStatus; 

	CString Message;
	CString OneLineData;

    char Cmd [5][3]		={"DS","DO","DP","DB"};
    char Name[5][15]	={"SETUPIMG","OCRIMG","ALIGIMG","PMIIMG"};
	char ChkName[5][15]	={"CHKSUMSETUP","CHKSUMOCR","CHKSUMALIG","CHKSUMPMI"};
	
			
	//start Download
    for(int nb=0;nb<4;nb++)
    {
		WaitProberReady(parent);

		if(!GlobalOpenPrimaryDB())
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Acces Impossible a la base ORACLE pour telechargement du setup prober \
				\nImpossible de demarrer le probe !!",MB_OK);
			else
				AfxMessageBox("Unable to access ORACLE DB to download the prober setup \
				\nUnable to start the probe !!",MB_OK);
			return 0;
		}


		CSetupPrb SetupPrb(&(ptrApp->PrimaryDBAcces));
		CString SQLCmd;
		  
//		SQLCmd.Format("SELECT \"%s\",\"%s\" FROM \"ATPG\".\"SETUPPRB\" WHERE \"NOSETUP\" = '%s' AND \"CODSITE\" = '%s' AND \"EG_VERSION\" = '%s' AND \"PADSET\" = '%s' AND \"CLEANINGMETHOD\" = '%s' "  \
//						,Name[nb],ChkName[nb],ptrApp->ProbeInfo.NoSetup,ptrApp->ProbeInfo.CodeSite,EGVersion,PadSetToUse,CleaningMethod);

		
		SetupPrb.m_strFilter.Format("NOSETUP = '%s' AND CODSITE = '%s' AND EG_VERSION = '%s' AND PADSET = '%s' AND CLEANINGMETHOD = '%s'",
			ptrApp->ProbeInfo.NoSetup,ptrApp->ProbeInfo.CodeSite,EGVersion,PadSetToUse,CleaningMethod);
		
		
		CString OneLine;

		try
		{
			if(!SetupPrb.Open()  )
				return 0;
			
			if(SetupPrb.GetRecordCount()!=1)
			{
				//!!21092022:LBs:Check retro compatibility: If EGVersion == '7', then retry to find setups for EGVersion == '6'
				if(EGVersion == '7')
				{
					SetupPrb.Close();
					SetupPrb.m_strFilter.Format("NOSETUP = '%s' AND CODSITE = '%s' AND EG_VERSION = '%s' AND PADSET = '%s' AND CLEANINGMETHOD = '%s'",
					ptrApp->ProbeInfo.NoSetup,ptrApp->ProbeInfo.CodeSite,'6',PadSetToUse,CleaningMethod);

					if(!SetupPrb.Open()  )
						return 0;
						
					if(SetupPrb.GetRecordCount()!=1)
					{
						SetupPrb.Close();
						if(ptrApp->LanguageToUse=="FR")
							AfxMessageBox("Setup n'existe pas  (ou n'est pas unique dans Oracle)",MB_OK|MB_ICONSTOP);
						else
							AfxMessageBox("Setup doesn't exist  (or is not unique in Oracle DB)",MB_OK|MB_ICONSTOP);
						return 0;
					}
				}
				else
				{
					SetupPrb.Close();
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox("Setup n'existe pas  (ou n'est pas unique dans Oracle)",MB_OK|MB_ICONSTOP);
					else
						AfxMessageBox("Setup doesn't exist  (or is not unique in Oracle DB)",MB_OK|MB_ICONSTOP);
					return 0;
				}
			}
			
			__int64 SetupSize;
			switch(nb)
			{
				case 0:	SetupSize=SetupPrb.m_SETUPIMG.GetLength();break;
				case 1:	SetupSize=SetupPrb.m_OCRIMG.GetLength();break;
				case 2:	SetupSize=SetupPrb.m_ALIGIMG.GetLength();break;
				case 3:	SetupSize=SetupPrb.m_PMIIMG.GetLength();break;	
			}
			OneLine.Format("%I64u",SetupSize);
			SendProber(Cmd[nb],"",T30s,parent,Cmd[nb]);
			
			int avancement=0;
			int percent;

			CString previousline;

            do
            {
				avancement+=OneLine.GetLength();
				percent=(int)(100.0*avancement/SetupSize);
                Message.Format("Step : %d/4,  %s,  In Progress : %3d %s",nb+1,Name[nb],percent,"%");
                SendProber(OneLine,"",Tnone,parent,Message);

				while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );

				switch(nb)
				{
					case 0:	OneLine=SetupPrb.m_SETUPIMG.Left((SetupPrb.m_SETUPIMG.GetLength()>=64)?64:SetupPrb.m_SETUPIMG.GetLength());
							SetupPrb.m_SETUPIMG=SetupPrb.m_SETUPIMG.Right(SetupPrb.m_SETUPIMG.GetLength()-OneLine.GetLength());
							break;
					case 1:	OneLine=SetupPrb.m_OCRIMG.Left((SetupPrb.m_OCRIMG.GetLength()>=64)?64:SetupPrb.m_OCRIMG.GetLength());
							SetupPrb.m_OCRIMG=SetupPrb.m_OCRIMG.Right(SetupPrb.m_OCRIMG.GetLength()-OneLine.GetLength());
							break;
					case 2:	OneLine=SetupPrb.m_ALIGIMG.Left((SetupPrb.m_ALIGIMG.GetLength()>=64)?64:SetupPrb.m_ALIGIMG.GetLength());
							SetupPrb.m_ALIGIMG=SetupPrb.m_ALIGIMG.Right(SetupPrb.m_ALIGIMG.GetLength()-OneLine.GetLength());
							break;
					case 3:	OneLine=SetupPrb.m_PMIIMG.Left((SetupPrb.m_PMIIMG.GetLength()>=64)?64:SetupPrb.m_PMIIMG.GetLength());
							SetupPrb.m_PMIIMG=SetupPrb.m_PMIIMG.Right(SetupPrb.m_PMIIMG.GetLength()-OneLine.GetLength());
							break;	
				}
			}while(OneLine.GetLength()>0);
            
			//send chksum wich is in the m_WAFSIZE variable
			switch(nb)
			{
				case 0:	SendProber(SetupPrb.m_CHKSUMSETUP	,"",Tnone,parent,"Send CheckSum");break;
				case 1:	SendProber(SetupPrb.m_CHKSUMOCR	,"",Tnone,parent,"Send CheckSum");break;
				case 2:	SendProber(SetupPrb.m_CHKSUMALIG,"",Tnone,parent,"Send CheckSum");break;
				case 3:	SendProber(SetupPrb.m_CHKSUMPMI	,"",Tnone,parent,"Send CheckSum");break;	
			}
			

            SetupPrb.Close();

			SendProber("","MC",T30s,parent,"Wait Prober ...");
            
			if( *ReceivePrb=="MF")
			{
				Message.Format("Download error during  %s  ...\nTRANSFER ABORTED",Name[nb]);
				AfxMessageBox(Message,MB_OK);
				return 0;
			}				

            //Wait for prober ready
			WaitProberReady(parent); 
	

		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Error to acces Oracle";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			AfxMessageBox(Message,MB_OK);
			return 0;
		}
	}

	if(SkipList->GetSize()>0)
	{
		if(!InitSkipList(parent,SkipList))
			return 0;
	}


	//end without eror
	return 1;
	
/*

	//start Download
    for(int nb=0;nb<4;nb++)
    {
		WaitProberReady(parent);

		CString Message;
		CStdioFile fichier;
	    if( fichier.Open( PathFileName,CFile::modeRead | CFile::typeText|CFile::shareDenyRead |CFile::shareDenyWrite  ) )
	    {
			int FileSize=fichier.GetLength();
            SendProber(Cmd[nb],"",T30s,parent,Cmd[nb]);
            //SetupLength=atoi(*ReceivePrb);
            fichier.ReadString(SetupData);
            
			int avancement=0;
			int percent;
            do
            {
				avancement+=SetupData.GetLength();
				percent=(int)(100.0*avancement/FileSize);
                Message.Format("Etape : %d/4, Fichier : %s,  Avancement : %3d %s",nb+1,Name[nb],percent,"%");
                SendProber(SetupData,"",Tnone,parent,Message);
				while(	*TspStatus==TSPWaitAnswer&& *TspStatus!=PROBERNoAnswer );
				fichier.ReadString(SetupData);
				
            }while(strcmp(SetupData,Flag[nb])!=0);
            
            fichier.Close();


	        SendProber("","MC",T30s,parent,"Wait Prober ...");
            if( *ReceivePrb=="MF")
			{
				message.Format("Erreur de tranfert du fichier %s  ...\nTRANSFER ABORTED",Name[nb]);
				AfxMessageBox(message,MB_OK);
				TransferError=TRUE;
				break;
			}				

            //Wait for prober ready
			WaitProberReady(parent); 
		}
        else
        {
	        message.Format("Impossible d'ouvrir le fichier %s  ...\nTRANSFER ABORTED",Name[nb]);
            AfxMessageBox(message,MB_OK);
			TransferError=TRUE;
            break;
        }
    }
        

	if(TransferError==TRUE)
		return 0;
	else 
		return 1;

*/
}


void UpdateCAPinOracle(HWND parent)
{
	//there is 2 differents steps
	// 1 - update the tch counter
	// 2 - update the prbcardconfig in the probcardfamily if the field is NULL

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 


	if(!GlobalOpenPrimaryDB4handler())
	{
		/*if(ptrApp->LanguageToUse=="FR")
			SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA CAP DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
		else
			SendProber("MEUNABLE TO UPDATE PROBE CARD INFORMATIONS IN ORACLE","MC",Tnone, parent,"Update probe card error");
		*/
		return ;
	}


	//--------------------------
	// 1 - update the tch counter
	CPrbCard PrbCard(&(ptrApp->PrimaryDBAcces4handler));
	CString Filter;
	Filter.Format("PRBCARDID = '%s' \
					AND PRBCARDNO = '%d' ",				
						ptrApp->CapConf.PrbCardID,
						ptrApp->CapConf.Num);
	PrbCard.m_strFilter=Filter;
	PrbCard.m_strSort="";
		

	try
	{
		if(!PrbCard.Open() )
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA CAP DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
			else
				SendProber("MEUNABLE TO UPDATE PROBE CARD INFORMATIONS IN ORACLE","MC",Tnone, parent,"Update probe card error");	

			ptrApp->PrimaryDBAcces4handler.Close();
			return ;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Update CAP nb Tch\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		ptrApp->PrimaryDBAcces4handler.Close();
		return ;
	}
	PrbCard.Edit();

	PrbCard.m_CURRCOUNTTOUCH.Format("%d",ptrApp->CapConf.CurrTchCnt);
	
	try
	{
		if( !PrbCard.Update( ) )
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA CAP DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
			else
				SendProber("MEUNABLE TO UPDATE PROBE CARD INFORMATIONS IN ORACLE","MC",Tnone, parent,"Update probe card error");
			PrbCard.Close();
			ptrApp->PrimaryDBAcces4handler.Close();
			return ;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Update CAP  nb Tch\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		PrbCard.Close();
		ptrApp->PrimaryDBAcces4handler.Close();
		
		if(ptrApp->LanguageToUse=="FR")
			SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA CAP DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
		else
			SendProber("MEUNABLE TO UPDATE PROBE CARD INFORMATIONS IN ORACLE","MC",Tnone, parent,"Update probe card error");
		return ;
	}

	PrbCard.Close();


	//--------------------------------------------
	// 2 - init prbcardconf if the field is NULL
	CPrbCardFamily PrbCardFamily(&(ptrApp->PrimaryDBAcces4handler));

	PrbCardFamily.m_strFilter=ptrApp->CapConf.PrbCardFamilyFilter;
	PrbCardFamily.m_strSort="";


	try
	{
		if(!PrbCardFamily.Open() )
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA CONFIG CAP DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
			else
				SendProber("MEUNABLE TO UPDATE PROBE CARD CONFIGURATION IN ORACLE","MC",Tnone, parent,"Update probe card error");
			ptrApp->PrimaryDBAcces4handler.Close();
			return ;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Update CAP CONFIG\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		ptrApp->PrimaryDBAcces4handler.Close();
		return ;
	}
	

	//update CAP config according prober installation
	if(PrbCardFamily.m_PRBCARDCONF=="")
	{
		PrbCardFamily.Edit();
		PrbCardFamily.m_PRBCARDCONF=ptrApp->CapConf.Config;
		try
		{
			if( !PrbCardFamily.Update( ) )
			{
				if(ptrApp->LanguageToUse=="FR")
					SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA CONFIG CAP DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
				else
					SendProber("MEUNABLE TO UPDATE PROBE CARD CONFIGURATION IN ORACLE","MC",Tnone, parent,"Update probe card error");
				
				
				PrbCardFamily.Close();
				ptrApp->PrimaryDBAcces4handler.Close();
				return ;
			}
		}
		catch( CDBException *e)
		{
			CString Message;
			Message="Update CAP Config\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			//store error in a file on the machine
			ptrApp->StoreOracleError(Message);
			PrbCardFamily.Close();
			ptrApp->PrimaryDBAcces4handler.Close();
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA CAP DANS ORACLE","MC",Tnone, parent,"Mise a jour CAP impossible");
			else
				SendProber("MEUNABLE TO UPDATE PROBE CARD INFORMATIONS IN ORACLE","MC",Tnone, parent,"Update probe card error");
			return ;
		}
	}

	PrbCardFamily.Close();
	ptrApp->PrimaryDBAcces4handler.Close();

}

void UpdateStationStatus(HWND parent,CString Status)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString SaveReceivePrb;
	SaveReceivePrb = ptrApp->DataFromPrb;

	UpdateFileStationState(parent, Status);

	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces2handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB2handler())
		{
			/*if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA STATION DANS ORACLE","MC",Tnone, parent,"Mise a jour station impossible");
			else
				SendProber("MEUNABLE TO UPDATE TEST STATION STATUS IN ORACLE","MC",Tnone, parent,"Update Test station status error");
			*/
			//Restore context before return
			ptrApp->DataFromPrb = SaveReceivePrb;
			
			return ;
		}
	
	}
	


	CTstStation StationStatus(&(ptrApp->PrimaryDBAcces2handler));

	CString Filter;

	Filter.Format("STATIONNAM = '%s' AND CODSITE = '%s' ",				
						ptrApp->HardWareID.StationID,
						ptrApp->ProbeInfo.CodeSite);
	StationStatus.m_strFilter=Filter;
	StationStatus.m_strSort="";
		

	try
	{
		if(!StationStatus.Open() )
		{
			//if(ptrApp->LanguageToUse=="FR")
			//	SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA STATION DANS ORACLE","MC",Tnone, parent,"Mise a jour Station impossible");
			//else
			//	SendProber("MEUNABLE TO UPDATE TEST STATION STATUS IN ORACLE","MC",Tnone, parent,"Update Test station status error");

			//Restore context before return
			ptrApp->DataFromPrb = SaveReceivePrb;
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return ;
		}

		if(StationStatus.GetRecordCount()==0)
			//create a new test station
			StationStatus.AddNew();
		else
			//update existing station
			StationStatus.Edit();

	
		StationStatus.m_STATIONNAM= ptrApp->HardWareID.StationID;
		StationStatus.m_CODSITE= ptrApp->ProbeInfo.CodeSite;
		StationStatus.m_PROBERNAM= ptrApp->HardWareID.ProberID;
		StationStatus.m_TESTERNAM= ptrApp->HardWareID.TesterID;

		if(ptrApp->ProbeInfo.NbrTester==2)
			StationStatus.m_SLAVETESTERNAM= ptrApp->HardWareID.SlaveTesterID;
		else
			StationStatus.m_SLAVETESTERNAM="";

	
		StationStatus.m_CURNOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
	

		StationStatus.m_CURSTATUS=Status;

		if(!StationStatus.Update())
		{
			StationStatus.Close();
			//Restore context before return
			ptrApp->DataFromPrb = SaveReceivePrb;
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return ;
		}

		StationStatus.Close();
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Update Tester Status (LOCAL)\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		//if(ptrApp->LanguageToUse=="FR")
		//	SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA STATION DANS ORACLE","MC",Tnone, parent,"Mise a jour Station impossible");
		//else
		//	SendProber("MEUNABLE TO UPDATE TEST STATION STATUS IN ORACLE","MC",Tnone, parent,"Update Test station status error");
	}

	
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces2handler.Close();

	//Restore context
	ptrApp->DataFromPrb = SaveReceivePrb;

}

BOOL InitOvertravel(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	if(!GlobalOpenPrimaryDB5handler())
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Acces Impossible a la base ORACLE  pour init overtravel \
				\nImpossible de demarrer le probe !!",MB_OK);
		else
			AfxMessageBox("Unable to access ORACLE  for overtravel initialization \
				\nUnable to start the probe !!",MB_OK);
		return FALSE;
	}

	//init Oracle table
	CPrbCard CAPAcces(&(ptrApp->PrimaryDBAcces5handler));
	CString Filter;
	Filter.Format("PRBCARDID = '%s' \
					AND PRBCARDNO = '%d' ",				
						ptrApp->CapConf.PrbCardID,
						ptrApp->CapConf.Num);
	CAPAcces.m_strFilter=Filter;
	CAPAcces.m_strSort="";
		

	try
	{
		if(!CAPAcces.Open() )
		{
			if(ptrApp->LanguageToUse=="FR")
			{
				SendProber("MEPROBLEME D'ACCES A ORACLE","MC",Tnone, parent,"Erreur acces Oracle ...");
				AfxMessageBox( "Impossible d'ouvrir ORACLE pour init overtravel ...",MB_OK|MB_ICONSTOP);
			}
			else
			{
				SendProber("MEERROR DURING ORACLE ACCES ","MC",Tnone, parent,"Error Oracle acces ...");
				AfxMessageBox( "Unable to open ORACLE for overtravel initialization...",MB_OK|MB_ICONSTOP);

			}
			
			ptrApp->PrimaryDBAcces5handler.Close();
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		if(ptrApp->LanguageToUse=="FR")
			SendProber("MEIMPOSSIBLE DE LIRE L'OVERTRAVEL DE LA CAP DANS ORACLE","MC",Tnone, parent,"Lecture Overtravel impossible");
		else
			SendProber("MEUNABLE TO READ OVERTRAVEL VALUE IN ORACLE","MC",Tnone, parent,"Error to read avertravel value");
		CString Message;
		Message="Read Overtravel according the Probe Card selected\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		if(ptrApp->LanguageToUse=="FR")
			Message+="\nLECTURE OVERTRAVEL IMPOSSIBLE DANS LA BASE ORACLE\n\nARRET DU PROBE";
		else
			Message+="\nUNABLE TO READ OVERTRAVEL VALUE IN ORACLE DB\n\nPROBE ABORTED";
		AfxMessageBox(Message,MB_OK |MB_ICONSTOP);

		
		ptrApp->PrimaryDBAcces5handler.Close();
		return FALSE;
	}

	CString CmdOverTravel;
	CmdOverTravel="SP5Z";		
	CmdOverTravel+=CAPAcces.m_OVERTRAVEL;

	if(atoi(CAPAcces.m_OVERTRAVEL)> 70 || atoi(CAPAcces.m_OVERTRAVEL)<20)
	{
		CString Message;
		if(ptrApp->LanguageToUse=="FR")
		{
			Message.Format("Overtravel = %d ( 2 mils > Valeur > 7 mils) ==> ERREUR !!!",atoi(CAPAcces.m_OVERTRAVEL));
			SendProber("MEVALEUR OVERTRAVEL INCORRECTE","MC",Tnone, parent,"Erreur overtravel ...");
		}
		else
		{
			Message.Format("Overtravel = %d ( 2 mils > Value > 7 mils) ==> ERROR !!!",atoi(CAPAcces.m_OVERTRAVEL));
			SendProber("MEOVERTRAVEL VALUE INCORRECT","MC",Tnone, parent,"Error overtravel value ...");
		}

		AfxMessageBox( Message,MB_OK|MB_ICONSTOP);
		CAPAcces.Close();
		ptrApp->PrimaryDBAcces5handler.Close();
		return FALSE;
	}


	CAPAcces.Close();
	ptrApp->PrimaryDBAcces5handler.Close();

	return TRUE;


}


BOOL GlobalOpenPrimaryDB()
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//check if database is already open
	if(ptrApp->PrimaryDBAcces.IsOpen())
		return TRUE;
	try
	{
		if(!ptrApp->PrimaryDBAcces.OpenEx(_T( "DSN=") + ptrApp->PrimaryDBName +_T(";UID=ATPG;PWD=es2_gen;DBQ=") + ptrApp->PrimaryDBName + _T(";DBA=W;APA=T;FEN=T;QTO=T;FRC=3;FDL=8;LOB=T;RST=T;FRL=F;MTS=F;CSR=F;PFC=10;TLO=0;" ),CDatabase::noOdbcDialog   ))
		{
			CString Message;
			if(ptrApp->LanguageToUse=="FR")
				Message.Format("ACCES IMPOSSIBLE A LA BASE ORACLE : %s\n\nARRET DU PROBE",ptrApp->PrimaryDBName);
			else
				Message.Format("UNABLE TO ACCESS ORACLE DB : %s\n\nPROBE ABORTED",ptrApp->PrimaryDBName);
			//AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="OPEN Local Database\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		
		if(ptrApp->LanguageToUse=="FR")
		{
			Message+="\nIMPOSSIBLE D'ACCEDER A LA BASE ORACLE : ";
			Message+=ptrApp->PrimaryDBName;
			Message+="\n\nARRET DU PROBE";
		}
		else
		{
			Message+="\nUNABLE TO ACCESS ORACLE DB : ";
			Message+=ptrApp->PrimaryDBName;
			Message+="\n\nPROBE ABORTED";
		}

		//AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return FALSE;
	}
	
	return TRUE;

}

BOOL GlobalOpenPrimaryDB2handler()
{
	//this function is only used to update the teststationstatus.
	//if there is an error, we can continue the probe without message on the user interface
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//check if database is already open
	if(ptrApp->PrimaryDBAcces2handler.IsOpen())
		return TRUE;
	try
	{
		if(!ptrApp->PrimaryDBAcces2handler.OpenEx(_T( "DSN=") + ptrApp->PrimaryDBName +_T(";UID=ATPG;PWD=es2_gen;DBQ=") + ptrApp->PrimaryDBName + _T(";DBA=W;APA=T;FEN=T;QTO=T;FRC=3;FDL=8;LOB=T;RST=T;FRL=F;MTS=F;CSR=F;PFC=10;TLO=0;" ),CDatabase::noOdbcDialog   ))
		{
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="OPEN Local Database for test station status update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		return FALSE;
	}
	
	return TRUE;

}

BOOL GlobalOpenPrimaryDB3handler()
{
	//this function is only used to update the teststationstatus.
	//if there is an error, we can continue the probe without message on the user interface
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//check if database is already open
	if(ptrApp->PrimaryDBAcces3handler.IsOpen())
		return TRUE;
	try
	{
		if(!ptrApp->PrimaryDBAcces3handler.OpenEx(_T( "DSN=") + ptrApp->PrimaryDBName +_T(";UID=ATPG;PWD=es2_gen;DBQ=") + ptrApp->PrimaryDBName + _T(";DBA=W;APA=T;FEN=T;QTO=T;FRC=3;FDL=8;LOB=T;RST=T;FRL=F;MTS=F;CSR=F;PFC=10;TLO=0;" ),CDatabase::noOdbcDialog   ))
		{
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="OPEN Local Database for test station status update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		return FALSE;
	}
	
	return TRUE;

}

BOOL GlobalOpenPrimaryDB4handler()
{
	//this function is only used to update the teststationstatus.
	//if there is an error, we can continue the probe without message on the user interface
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//check if database is already open
	if(ptrApp->PrimaryDBAcces4handler.IsOpen())
		return TRUE;
	try
	{
		if(!ptrApp->PrimaryDBAcces4handler.OpenEx(_T( "DSN=") + ptrApp->PrimaryDBName +_T(";UID=ATPG;PWD=es2_gen;DBQ=") + ptrApp->PrimaryDBName + _T(";DBA=W;APA=T;FEN=T;QTO=T;FRC=3;FDL=8;LOB=T;RST=T;FRL=F;MTS=F;CSR=F;PFC=10;TLO=0;" ),CDatabase::noOdbcDialog   ))
		{
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="OPEN Local Database for test station status update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		return FALSE;
	}
	
	return TRUE;

}
BOOL GlobalOpenPrimaryDB5handler()
{
	//this function is only used to update the teststationstatus.
	//if there is an error, we can continue the probe without message on the user interface
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//check if database is already open
	if(ptrApp->PrimaryDBAcces5handler.IsOpen())
		return TRUE;
	try
	{
		if(!ptrApp->PrimaryDBAcces5handler.OpenEx(_T( "DSN=") + ptrApp->PrimaryDBName +_T(";UID=ATPG;PWD=es2_gen;DBQ=") + ptrApp->PrimaryDBName + _T(";DBA=W;APA=T;FEN=T;QTO=T;FRC=3;FDL=8;LOB=T;RST=T;FRL=F;MTS=F;CSR=F;PFC=10;TLO=0;" ),CDatabase::noOdbcDialog   ))
		{
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="OPEN Local Database for test station status update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		return FALSE;
	}
	
	return TRUE;

}

/*
BOOL GlobalOpenRemoteDB(void)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 


	try
	{
		if(!ptrApp->RemoteDBAcces.OpenEx(_T( "DSN=ORASVPRB;UID=ATPG;PWD=es2_gen;DBQ=orasvprb;DBA=W;APA=T;FEN=T;QTO=T;FRC=3;FDL=15;LOB=T;RST=T;FRL=F;MTS=F;CSR=F;PFC=10;TLO=0;" ),CDatabase::noOdbcDialog))
		{
			//disable the remote acces ==> keep the flag transfertToMaster = "N"
			return FALSE;

		}
		
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Open DataBase (REMOTE)\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);


		return FALSE;
	}

	return TRUE;

}
*/

/*
BOOL CreateRemotePrbSession()
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CTime t = CTime::GetCurrentTime();

	CPrbTstMap RemoteProbeSession(&(ptrApp->RemoteDBAcces));
	RemoteProbeSession.m_strSort="";


	try
	{
		if( !RemoteProbeSession.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="CreateRemotePrbSession : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);


		return FALSE;
	}

	
	RemoteProbeSession.AddNew();
	RemoteProbeSession.m_FELOTID=ptrApp->ProbeInfo.Lot;
	RemoteProbeSession.m_PRODID=ptrApp->ProbeInfo.Produit+ptrApp->ProbeInfo.Revision;
	RemoteProbeSession.m_PRODCOD=ptrApp->ProbeInfo.Code;
	
	RemoteProbeSession.m_PRBTYPE=ptrApp->ProbeInfo.ProbeOracle;
	RemoteProbeSession.m_NOPRB.Format("%d",ptrApp->ProbeInfo.NoPrb);
	RemoteProbeSession.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
	RemoteProbeSession.m_SENDTOMASTER_YN="Y";
	RemoteProbeSession.m_DATEPRB=t;
	RemoteProbeSession.m_NOSTATION=ptrApp->HardWareID.StationID.Right(ptrApp->HardWareID.StationID.GetLength()-3);
	RemoteProbeSession.m_PROBERNAM=ptrApp->HardWareID.ProberID.Right(ptrApp->HardWareID.ProberID.GetLength()-3);
	RemoteProbeSession.m_NBRWAFSTART.Format("%d",ptrApp->ProbeInfo.NbWaferInLot);
	
	RemoteProbeSession.m_INPROGRESS_YN="Y";

	RemoteProbeSession.m_NOSETUP=ptrApp->ProbeInfo.NoSetup;

	RemoteProbeSession.m_PROGNAM=ptrApp->ProbeInfo.Program;
	RemoteProbeSession.m_TESTERNAM=ptrApp->HardWareID.TesterID;

	if(ptrApp->ProbeInfo.NbrTester > 1)
		RemoteProbeSession.m_SLAVETESTERNAME=ptrApp->ProbeInfo.SecondTester;

	RemoteProbeSession.m_PRBCARDNAM=ptrApp->CapConf.Name;
	RemoteProbeSession.m_PRBCARDNAM+="-";
	RemoteProbeSession.m_PRBCARDNAM+=ptrApp->CapConf.CodeWS;
	RemoteProbeSession.m_PRBCARDNO.Format("%d",ptrApp->CapConf.Num);
	

	RemoteProbeSession.m_LDBDNAM=ptrApp->ProbeInfo.LDBD;
	RemoteProbeSession.m_OPERATOR=ptrApp->ProbeInfo.Operator;
	
	RemoteProbeSession.m_TSPVERS=TSPVER;
	
	RemoteProbeSession.m_TPGVERS="1.0";
	RemoteProbeSession.m_LIMIDDFRST="0";
	RemoteProbeSession.m_LIMIDDSTDY="0";

	try
	{
		if( !RemoteProbeSession.Update( ) )
		{
			RemoteProbeSession.Close();
			return FALSE;
		}
	}
	catch( CDBException *e)
	{

		RemoteProbeSession.Close();
		CString Message;
		Message="CreateRemotePrbSession : Update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}

	
	
	RemoteProbeSession.Close();
	return TRUE;
}
*/

BOOL CreateLocalPrbSession(HWND parent )
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	UpdateStationStatus(parent,ptrApp->ProbeInfo.ProbeOracle);

	CTime t = GetOracleDate();
	
	CPrbTstMap ProbeSession(&(ptrApp->PrimaryDBAcces));
	ProbeSession.m_strSort="";
	
	try
	{
		if( !ProbeSession.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		if(ptrApp->LanguageToUse=="FR")
			SendProber("MEIMPOSSIBLE DE CREER LA TABLE PRBTSTMAP","MC",Tnone, parent,"Erreur Oracle 1 (prbtstmap) ...");
		else
			SendProber("MEUNABLE TO CREATE THE PRBTSTMAP RECORD IN ORACLE DB","MC",Tnone, parent,"Oracle Error 1 (prbtstmap) ...");
		CString Message;
		Message="CreateLocalPrbSession : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		
		if(ptrApp->LanguageToUse=="FR")
			Message+="\nIMPOSSIBLE DE CREER LA TABLE PRBTSTMAP DANS ORACLE\n\nARRET DU PROBE";
		else
			Message+="\nMEUNABLE TO CREATE THE PRBTSTMAP RECORD IN ORACLE DB\n\nPROBE ABORTED";
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return FALSE;
	}

	ProbeSession.AddNew();
	ProbeSession.m_FELOTID=ptrApp->ProbeInfo.Lot;
	ProbeSession.m_PRODID=ptrApp->ProbeInfo.Produit+ptrApp->ProbeInfo.Revision;
	ProbeSession.m_PRODCOD=ptrApp->ProbeInfo.Code;
	
	ProbeSession.m_PRBTYPE=ptrApp->ProbeInfo.ProbeOracle;
	ProbeSession.m_NOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
	ProbeSession.m_NOWSPRB.Format("%s",ptrApp->ProbeInfo.NoWSPRB);
	ProbeSession.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
	ProbeSession.m_TABNUMBER=ptrApp->ProbeInfo.TabNumber;

	ProbeSession.m_SENDTOMASTER_YN="N";

	ProbeSession.m_DATEPRB=t;
	ProbeSession.m_STATIONNAM=ptrApp->HardWareID.StationID;
	ProbeSession.m_PROBERNAM=ptrApp->HardWareID.ProberID;
	ProbeSession.m_NBRWAFSTART.Format("%d",ptrApp->ProbeInfo.NbWaferInLot);
	
	ProbeSession.m_INPROGRESS_YN="Y";

	ProbeSession.m_NOSETUP=ptrApp->ProbeInfo.NoSetup;

	//remove .zip from the testprogram name
	ProbeSession.m_PROGNAM=ptrApp->ProbeInfo.Program.Left(ptrApp->ProbeInfo.Program.GetLength()-4);
	ProbeSession.m_TESTERNAM=ptrApp->HardWareID.TesterID;
	
	ProbeSession.m_COMMENTAIRE=ptrApp->ProbeInfo.ChuckTemperature;
	ProbeSession.m_COMMENTAIRE+=" " ;
	if(!ptrApp->ACME_Transfer && (ptrApp->ProbeInfo.CodeSite=='R'||ptrApp->ProbeInfo.CodeSite=='E'))
		ProbeSession.m_COMMENTAIRE+="#ENGI# ";

	ProbeSession.m_COMMENTAIRE+=ptrApp->CommentString ;
	
	ProbeSession.m_FIRSTDIEOFFSET.Format("%d",FIRSTDIEOFFSET);


	if(ptrApp->ProbeInfo.NbrTester > 1)
		ProbeSession.m_SLAVETESTERNAME=ptrApp->HardWareID.SlaveTesterID;

	ProbeSession.m_PRBCARDNAM=ptrApp->CapConf.Name;
	ProbeSession.m_PRBCARDNO.Format("%d",ptrApp->CapConf.Num);
	ProbeSession.m_NBRSITES.Format("%d",ptrApp->CapConf.NbDUT);


	ProbeSession.m_LDBDNAM=ptrApp->ProbeInfo.LDBDName;
	if(ptrApp->ProbeInfo.LDBDNo!=-1)
		ProbeSession.m_LDBDNO.Format("%d",ptrApp->ProbeInfo.LDBDNo);
	if(ptrApp->ProbeInfo.NbrTester > 1 && ptrApp->ProbeInfo.SlaveLDBDNo!=-1)
		ProbeSession.m_SLAVELDBDNO.Format("%d",ptrApp->ProbeInfo.SlaveLDBDNo);


	ProbeSession.m_CABLENAM=ptrApp->ProbeInfo.CableName;

	if(ptrApp->ProbeInfo.CableNo!=-1)
		ProbeSession.m_CABLENO.Format("%d",ptrApp->ProbeInfo.CableNo);
	
	ProbeSession.m_OCRENAB_YN=(ptrApp->OCR_State?"Y":"N");
	ProbeSession.m_PMIENAB_YN=(ptrApp->PMI_State?"Y":"N");
	ProbeSession.m_ENGIMOD_YN=(ptrApp->ProbeInfo.ModeEngi?"Y":"N");

	ProbeSession.m_OPERATOR=ptrApp->ProbeInfo.Operator;
	
	ProbeSession.m_TSPVERS=TSPVER;
	
	ProbeSession.m_TPGVERS="1.0";
	ProbeSession.m_LIMIDDFRST="0";
	ProbeSession.m_LIMIDDSTDY="0";


	//store Work stream parameter
	ProbeSession.m_TSTPROGPARAM=ptrApp->ProbeInfo.TstProgParam;

	try
	{
		if( !ProbeSession.Update( ) )
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE CREER LA TABLE PRBTSTMAP","MC",Tnone, parent,"Erreur Oracle 2 (prbtstmap) ...");
			else
				SendProber("MEUNABLE TO CREATE PRBTSTMAP RECORD","MC",Tnone, parent,"Oracle Error 2 (prbtstmap) ...");
			ProbeSession.Close();
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		if(ptrApp->LanguageToUse=="FR")
			SendProber("MEIMPOSSIBLE DE CREER LA TABLE PRBTSTMAP","MC",Tnone, parent,"Erreur Oracle 3 (prbtstmap) ...");
		else
			SendProber("MEUNABLE TO CREATE PRBTSTMAP RECORD","MC",Tnone, parent,"Oracle Error 3 (prbtstmap) ...");
		ProbeSession.Close();
		CString Message;
		Message="CreateLocalPrbSession : Update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		if(ptrApp->LanguageToUse=="FR")
			Message+="\nIMPOSSIBLE DE CREER LA TABLE PRBTSTMAP DANS ORACLE\n\nARRET DU PROBE";
		else
			Message+="\nUNABLE TO CREATE PRBTSTMAP RECORD IN ORACLE DB\n\nPROBE ABORTED";
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return FALSE;
	}


	ProbeSession.Close();
	return TRUE;
}

BOOL CreateLocalMapCod(HWND parent )
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//start the transaction (to be able to use ROLLBACK in case of error)
	try
	{
		if ( !ptrApp->PrimaryDBAcces.BeginTrans( ) )
			return FALSE;
		
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="StoreMapCod : BeginTrans\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}

	CMapCod MapCodTable(&(ptrApp->PrimaryDBAcces));
	MapCodTable.m_strSort="";
	try
	{
		if( !MapCodTable.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		if(ptrApp->LanguageToUse=="FR")
			SendProber("MEIMPOSSIBLE DE CREER LA TABLE MAPCOD","MC",Tnone, parent,"Erreur Oracle 4 (prbtstmap) ...");
		else
			SendProber("MEUNABLE TO CREATE THE MAPCOD RECORD IN ORACLE DB","MC",Tnone, parent,"Oracle Error 4 (prbtstmap) ...");
		CString Message;
		Message="CreateLocalMapCod : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		ptrApp->StoreOracleError(Message);
		
		if(ptrApp->LanguageToUse=="FR")
			Message+="\nIMPOSSIBLE DE CREER LA TABLE MAPCOD DANS ORACLE\n\nARRET DU PROBE";
		else
			Message+="\nMEUNABLE TO CREATE THE MAPCOD RECORD IN ORACLE DB\n\nPROBE ABORTED";
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return FALSE;
	}

	
	for(int Loop=0;Loop<MAX_MAPCOD;Loop++)
	{
		if(ptrApp->MapCodDefinition[Loop][1].GetLength()==0)
			continue;
	
		MapCodTable.AddNew();
		MapCodTable.m_NOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
		MapCodTable.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
		MapCodTable.m_SENDTOMASTER_YN="N";


		MapCodTable.m_IND=ptrApp->MapCodDefinition[Loop][0];
		MapCodTable.m_TEXT=ptrApp->MapCodDefinition[Loop][1];
		MapCodTable.m_UNIT=ptrApp->MapCodDefinition[Loop][2];
		MapCodTable.m_NBRGRP="0";



		try
		{
			if( !MapCodTable.Update( ) )
			{
				ptrApp->PrimaryDBAcces.Rollback( );
				if(ptrApp->LanguageToUse=="FR")
					SendProber("MEIMPOSSIBLE DE CREER LA TABLE MAPCOD","MC",Tnone, parent,"Erreur Oracle 5 (mapcode) ...");
				else
					SendProber("MEUNABLE TO CREATE MAPCOD RECORD","MC",Tnone, parent,"Oracle Error 5 (mapcode) ...");
				MapCodTable.Close();
				return FALSE;
			}
		}
		catch( CDBException *e)
		{
			ptrApp->PrimaryDBAcces.Rollback( );
			CString msg;
			msg.Format("Oracle Error 6 (loop=%d) (MAPCODE) ... ", Loop);
			if(ptrApp->LanguageToUse=="FR")
//				SendProber("MEIMPOSSIBLE DE CREER LA TABLE MAPCOD","MC",Tnone, parent,"Erreur Oracle 6 (prbtstmap) ...");
				SendProber("MEIMPOSSIBLE DE CREER LA TABLE MAPCOD","MC",Tnone, parent,msg);
			else
//				SendProber("MEUNABLE TO CREATE MAPCOD RECORD","MC",Tnone, parent,"Oracle Error 6 (prbtstmap) ... ");
				SendProber("MEUNABLE TO CREATE MAPCOD RECORD","MC",Tnone, parent, msg);
			MapCodTable.Close();
			CString Message;
			Message="CreateLocalMapCod : Update\n";
			Message+=e->m_strStateNativeOrigin;
			Message+=e->m_strError;
			ptrApp->StoreOracleError(Message);
			if(ptrApp->LanguageToUse=="FR")
				Message+="\nIMPOSSIBLE DE CREER LA TABLE MAPCOD DANS ORACLE\n\nARRET DU PROBE";
			else
				Message+="\nUNABLE TO CREATE MAPCOD RECORD IN ORACLE DB\n\nPROBE ABORTED";
			AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
			return FALSE;
		}
		
	}

	try
	{
		if ( !ptrApp->PrimaryDBAcces.CommitTrans( ) )
		{
			ptrApp->PrimaryDBAcces.Rollback( );
			MapCodTable.Close();
			return FALSE;
		}

	}
	catch( CDBException *e)
	{
		ptrApp->PrimaryDBAcces.Rollback( );
		MapCodTable.Close();
		CString Message;
		Message="CreateLocalMapCod : Commit\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		return FALSE;
	}

	MapCodTable.Close();
	return TRUE;
}

/*
BOOL CreateRemoteFeLotWafMap(int wafer)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CTime t = CTime::GetCurrentTime();
	
	CFeLotWafMap RemoteNewWafMap(&(ptrApp->RemoteDBAcces));
	RemoteNewWafMap.m_strSort="";
	RemoteNewWafMap.m_strFilter="";

	try
	{
		if( !RemoteNewWafMap.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="CreateRemoteFeLotWafMap : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);


		return FALSE;
	}

	
	RemoteNewWafMap.AddNew();
	RemoteNewWafMap.m_NOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
	RemoteNewWafMap.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
	RemoteNewWafMap.m_WAFID.Format("%d",wafer);
	RemoteNewWafMap.m_DATEDONE=t;
	RemoteNewWafMap.m_PRBRESVALID_YN="Y";
	RemoteNewWafMap.m_SCRIBEID="";
	RemoteNewWafMap.m_SENDTOMASTER_YN="Y";
	
	double  duration;
	finish_waf = clock();
	duration = (double)(finish_waf - start_waf) / CLOCKS_PER_SEC;
	RemoteNewWafMap.m_TSTTIME.Format("%d",(__int32)duration);
	
	try
	{
		if(!RemoteNewWafMap.Update())
		{
			RemoteNewWafMap.Close();
			return FALSE;
		}

	}
	catch( CDBException *e)
	{
		RemoteNewWafMap.Close();
		CString Message;
		Message="CreateRemoteFeLotWafMap : Update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}
	RemoteNewWafMap.Close();
	return TRUE;
}
*/


/*

BOOL CreateLocalFeLotWafMap(int wafer)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CTime t = GetOracleDate();


	CFeLotWafMap NewWafMap(&(ptrApp->PrimaryDBAcces));
	NewWafMap.m_strSort="";
	NewWafMap.m_strFilter="";

	try
	{
		if( !NewWafMap.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="CreateLocalFeLotWafMap : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);


		return FALSE;
	}

	NewWafMap.AddNew();
	NewWafMap.m_NOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
	NewWafMap.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
	NewWafMap.m_WAFID.Format("%d",wafer);
	NewWafMap.m_DATEDONE=t;
	NewWafMap.m_PRBRESVALID_YN="Y";
	NewWafMap.m_SCRIBEID="";

	if(ptrApp->ACME_Transfer)
		NewWafMap.m_SENDTOMASTER_YN="N";
	else
		NewWafMap.m_SENDTOMASTER_YN="Y";

		
    double  duration;
    finish_waf = clock();
    duration = (double)(finish_waf - start_waf) / CLOCKS_PER_SEC;
	NewWafMap.m_TSTTIME.Format("%d",(__int32)duration);

	try
	{
		if(!NewWafMap.Update())
		{
			NewWafMap.Close();
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		NewWafMap.Close();
		CString Message;
		Message="CreateLocalFeLotWafMap : update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}

	
	NewWafMap.Close();
	return TRUE;
	
}
*/

/*BOOL CreateRemoteDiesMap(int wafer)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CDiesMap RemoteMapping(&(ptrApp->RemoteDBAcces));
	RemoteMapping.m_strSort="";
	
	try
	{
		if ( !ptrApp->RemoteDBAcces.BeginTrans( ) )
			return FALSE;

		if( !RemoteMapping.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="CreateRemoteDiesMap : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}

	WAFERMAP OneDie;
	int NbDie=0;
	

	int NbDieToStore;
	NbDieToStore=WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize();
	double ProgressPos;

	if(WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize()>0)
	{
		do
		{
			OneDie = WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetAt(NbDie);
			RemoteMapping.AddNew();
			RemoteMapping.m_NOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
			RemoteMapping.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
			RemoteMapping.m_WAFID.Format("%d",wafer);
			RemoteMapping.m_SENDTOMASTER_YN="Y";
			RemoteMapping.m_YPOS.Format("%d",OneDie.Y);
			RemoteMapping.m_XPOS.Format("%d",OneDie.X);
			RemoteMapping.m_BIN.Format("%d",OneDie.Bin);
			RemoteMapping.m_SITENBR.Format("%d",OneDie.Dut);
			RemoteMapping.m_PARAM=OneDie.Param;
			RemoteMapping.m_IDDFRST=OneDie.IddFirst;
			RemoteMapping.m_IDDSTDY=OneDie.iddStandby;
		
			try
			{
				if(!RemoteMapping.Update())
				{
					RemoteMapping.Close();
					return FALSE;
				}
			}
			catch( CDBException *e)
			{
				ptrApp->RemoteDBAcces.Rollback( );
				RemoteMapping.Close();
				CString Message;
				Message="CreateRemoteDiesMap : Update\n";
				Message+=e->m_strStateNativeOrigin;
				Message+=e->m_strError;
				//store error in a file on the machine
				ptrApp->StoreOracleError(Message);

				return FALSE;
			}


			//Sleep(200);
			NbDie++;

			ProgressPos=NbDie*75.0/NbDieToStore;
			//I consider this step as 75% of all the transfer (For progressbar purpose) 
			((CTransfetBar*)ptrApp->TransfertBar)->m_progress.SetPos((int)(ProgressPos));


		}while(NbDie<WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize());
	}
	

	try
	{
		if ( !ptrApp->RemoteDBAcces.CommitTrans( ) )
		{
			ptrApp->RemoteDBAcces.Rollback( );
			RemoteMapping.Close();
			return FALSE;
		}

	}
	catch( CDBException *e)
	{
		ptrApp->RemoteDBAcces.Rollback( );
		RemoteMapping.Close();
		CString Message;
		Message="CreateRemoteDiesMap : Commit\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}

	RemoteMapping.Close();


	return TRUE;
}
*/
BOOL StoreWaferMap(int wafer)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	//start the transaction (to be able to use ROLLBACK in case of error)
	try
	{
		if ( !ptrApp->PrimaryDBAcces.BeginTrans( ) )
			return FALSE;
		
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="StoreWaferMap : BeginTrans\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}




	//---------------------------------------
	// store the results in the table DIESMAP
	CDiesMap Mapping(&(ptrApp->PrimaryDBAcces));
	Mapping.m_strSort="";
	Mapping.m_strFilter="NOPRB = 1";

	try
	{
	
		if( !Mapping.Open( ) )
		{
			ptrApp->PrimaryDBAcces.Rollback( );
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="StoreWaferMap : Open a new diesmap table\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		ptrApp->PrimaryDBAcces.Rollback( );
		return FALSE;
	}

	WAFERMAP OneDie;
	int NbTestedDie;
	NbTestedDie=WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize();
	
	int NbDieToStore;
	NbDieToStore=WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetSize();

	double ProgressPos;

	
	if(NbDieToStore>0)
	{
		do
		{
			OneDie = WaferMap[ptrApp->ProbeInfo.IndexWaferToSave%2].GetAt(NbDieToStore-1);
			Mapping.AddNew();
			Mapping.m_NOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
			Mapping.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
			Mapping.m_WAFID.Format("%d",wafer);
		
			Mapping.m_SENDTOMASTER_YN="N";

			Mapping.m_YPOS.Format("%d",OneDie.Y);
			Mapping.m_XPOS.Format("%d",OneDie.X);

			Mapping.m_BIN.Format("%d",OneDie.Bin);
			Mapping.m_SITENBR.Format("%d",OneDie.Dut);
			Mapping.m_PARAM=OneDie.Param;
			Mapping.m_IDDFRST=OneDie.IddFirst;
			Mapping.m_IDDSTDY=OneDie.iddStandby;

			try
			{
				if(!Mapping.Update())
				{
					Mapping.Close();
					ptrApp->PrimaryDBAcces.Rollback( );
					return FALSE;
				}
			}
			catch( CDBException *e)
			{
				
				
				CString Message;
				Message="CreateLocalDiesMap : Update\n";
				Message+=e->m_strStateNativeOrigin;
				Message+=e->m_strError;

				//------------------------------------------------------
				// TSP 3.1
				//to solve multiple results for the same die
				// save the dice in the table from the last to the  first
				// and store the last result of the die in Oracle
				if(e->m_strError.Find("unique constraint (ATPG.")==-1 && e->m_strError.Find("DIESMAP) violated")==-1)
				{
					//store error in a file on the machine
					ptrApp->StoreOracleError(Message);
					Mapping.Close();
					ptrApp->PrimaryDBAcces.Rollback( );
					return FALSE;
				}
				//------------------------------------------------------

		}

			NbDieToStore--;
			//I consider this step as 100% of all the transfer (For progressbar purpose) 
			ProgressPos=(NbTestedDie-NbDieToStore)*100.0 / NbTestedDie;
			((CTransfetBar*)ptrApp->TransfertBar)->m_progress.SetPos((int)(ProgressPos));

        
		}while(NbDieToStore>0);
	}


	
	
	//---------------------------------------------
	// create the wafer in the table felotwafMap
	CTime t = CTime::GetCurrentTime();

	CFeLotWafMap NewWafMap(&(ptrApp->PrimaryDBAcces));
	NewWafMap.m_strSort="";
	NewWafMap.m_strFilter="";

	try
	{
		if( !NewWafMap.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="StoreWaferMap : open the table felotwafmap \n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);


		return FALSE;
	}

	NewWafMap.AddNew();
	NewWafMap.m_NOPRB.Format("%I64d",ptrApp->ProbeInfo.NoPrb);
	NewWafMap.m_CODSITE=ptrApp->ProbeInfo.CodeSite;
	NewWafMap.m_WAFID.Format("%d",wafer);
	NewWafMap.m_DATEDONE=t;
	NewWafMap.m_PRBRESVALID_YN="Y";
	NewWafMap.m_SCRIBEID="";
	NewWafMap.m_SENDTOMASTER_YN='N';
	if(ptrApp->ACME_Transfer)
		NewWafMap.m_SENDTOACME_YN="N";
	else
		NewWafMap.m_SENDTOACME_YN="Y";
		
	NewWafMap.m_TSTTIME.Format("%d",(__int32)WaferDuration);

	float Overtravel;
	Overtravel=(float)(atof(ptrApp->ProbeInfo.EndWafOvertravel)/10.0);
	if(Overtravel>0 && Overtravel < 20.0)
		NewWafMap.m_OVERTRAVEL.Format("%5.3f",Overtravel);
	else
		NewWafMap.m_OVERTRAVEL="";


	//if the separator is unknown ==> ovetravel can not be stored
	if(ptrApp->ProbeInfo.DecimalSeparator.IsEmpty())
	{
		NewWafMap.m_OVERTRAVEL.Empty();
	}
	else
	{
		NewWafMap.m_OVERTRAVEL.Replace(".",ptrApp->ProbeInfo.DecimalSeparator);
		NewWafMap.m_OVERTRAVEL.Replace(",",ptrApp->ProbeInfo.DecimalSeparator);
	}



	try
	{
		if(!NewWafMap.Update())
		{
			NewWafMap.Close();
			ptrApp->PrimaryDBAcces.Rollback( );
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		NewWafMap.Close();
		CString Message;
		Message="StoreWaferMap : Update the table felotwafmap \n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		ptrApp->PrimaryDBAcces.Rollback( );
		return FALSE;
	}

	
	NewWafMap.Close();
	
	
	
	try
	{
		if ( !ptrApp->PrimaryDBAcces.CommitTrans( ) )
		{
			ptrApp->PrimaryDBAcces.Rollback( );
			Mapping.Close();
			return FALSE;
		}

	}
	catch( CDBException *e)
	{
		ptrApp->PrimaryDBAcces.Rollback( );
		Mapping.Close();
		CString Message;
		Message="CreateLocalDiesMap : Commit\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		return FALSE;
	}

	
	Mapping.Close();
	return TRUE;  
}


/*
BOOL UpdateRemoteTable()
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CPrbTstMap RemoteProbeSession(&(ptrApp->RemoteDBAcces));
	RemoteProbeSession.m_strSort="";
	CString Filter;

	Filter.Format("	FELOTID = '%s' \
				AND PRODID = '%s%s' \
				AND CODSITE = '%s' \
				AND PRODCOD = '%s' \
				AND PRBTYPE = '%s' \
				AND NOPRB = '%d' \
				 ",
				ptrApp->ProbeInfo.Lot,
				ptrApp->ProbeInfo.Produit,
				ptrApp->ProbeInfo.Revision,
				ptrApp->ProbeInfo.CodeSite,
				ptrApp->ProbeInfo.Code,
				ptrApp->ProbeInfo.ProbeOracle,
				ptrApp->ProbeInfo.NoPrb
				);
	
	RemoteProbeSession.m_strFilter=Filter;

	
	try
	{
		if( !RemoteProbeSession.Open( ) )
			return FALSE;
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Remote Probe session : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}
	
	if(RemoteProbeSession.GetRecordCount()==0)
	{
		RemoteProbeSession.Close();
		return FALSE;
	}

	RemoteProbeSession.Edit();
	RemoteProbeSession.m_INPROGRESS_YN="N";
		
	double  SessionDuration;
	finish_session = clock();
	SessionDuration = (double)(finish_session - start_session) / CLOCKS_PER_SEC;
	RemoteProbeSession.m_TSTTIME.Format("%d",(__int32)SessionDuration);




	try
	{
		if( !RemoteProbeSession.Update( ) )
		{
			RemoteProbeSession.Close();
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		RemoteProbeSession.Close();
		CString Message;
		Message="Remote Probe session : Update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return FALSE;
	}
	
	
	RemoteProbeSession.Close();
	return TRUE;
}
*/

CString GetEGVersion(HWND parent)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	CString EGVersion;
	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces2handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB2handler())
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE LIRE LA VERSION DE EG COMANDER DANS ORACLE","MC",Tnone, parent,"Lecture EG version impossible");
			else
				SendProber("MEUNABLE TO READ EG COMANDER VERSION IN ORACLE","MC",Tnone, parent,"Unable to read EG version");
			return "UNKNOWN";
		}
	
	}

	CProber ProberTable(&(ptrApp->PrimaryDBAcces2handler));
	ProberTable.m_strSort="";
	CString Filter;

	Filter.Format("	PROBERNAM = '%s' AND CODSITE = '%s'",
				ptrApp->HardWareID.ProberID,
				ptrApp->ProbeInfo.CodeSite
				);
	
	ProberTable.m_strFilter=Filter;

	
	try
	{
		if( !ProberTable.Open( ) )
		{
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return "UNKNOWN";
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Prober table : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		return "UNKNOWN";
	}

	EGVersion=ProberTable.m_EG_VERSION;
	
	if(ProberTable.GetRecordCount()==0)
	{
		ProberTable.Close();
		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return "UNKNOWN";
	}


	ProberTable.Close();
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces2handler.Close();

	return EGVersion;

}


BOOL ReadRecipeStatus(HWND parent,CString EGVersion,CString CleaningMethod,CString PadSet)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces2handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB2handler())
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE LIRE LA VERSION DE EG COMANDER DANS ORACLE","MC",Tnone, parent,"Lecture EG version impossible");
			else
				SendProber("MEUNABLE TO READ EG COMANDER VERSION IN ORACLE","MC",Tnone, parent,"Unable to read EG version");
			return -1;
		}
	
	}

	CSetupPrb SetupPrb(&(ptrApp->PrimaryDBAcces2handler));
	SetupPrb.m_strSort="";
	CString Filter;

	Filter.Format("CODSITE = '%s' AND NOSETUP = '%s' AND EG_VERSION = '%s' AND CLEANINGMETHOD = '%s' AND PADSET = '%s' ",
				ptrApp->ProbeInfo.CodeSite,
				ptrApp->ProbeInfo.NoSetup,
				EGVersion,
				CleaningMethod,
				PadSet
				);
	
	SetupPrb.m_strFilter=Filter;

	
	try
	{
		if( !SetupPrb.Open( ) )
		{
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Setup table : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return -1;
	}

	if(SetupPrb.GetRecordCount()==0)
	{
		SetupPrb.Close();
		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return FALSE;
	}

	//Read the NORECIPE to use
	CString Recipe_YN = SetupPrb.m_RECIPE_YN;
	SetupPrb.Close();
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces2handler.Close();

	if(Recipe_YN=='Y')
		return TRUE;


	return FALSE;

}


int OptimizedNoRecipe(HWND parent)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces2handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB2handler())
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE LIRE LA VERSION DE EG COMANDER DANS ORACLE","MC",Tnone, parent,"Lecture EG version impossible");
			else
				SendProber("MEUNABLE TO READ EG COMANDER VERSION IN ORACLE","MC",Tnone, parent,"Unable to read EG version");
			return -1;
		}
	
	}

	CSetupRecipe SetupRecipe(&(ptrApp->PrimaryDBAcces2handler));
	SetupRecipe.m_strSort="";
	CString Filter;

	Filter.Format("CODSITE = '%s' AND NOSETUP = '%s' AND PRBCARDCONF = '%s' AND RANK = '0' ", //because RANK 0 is the optimized recipe for production
				ptrApp->ProbeInfo.CodeSite,
				ptrApp->ProbeInfo.NoSetup,
				ptrApp->CapConf.Config
				);
	
	SetupRecipe.m_strFilter=Filter;

	
	try
	{
		if( !SetupRecipe.Open( ) )
		{
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return -1;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="SetupRecipe table : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return -1;
	}

	if(SetupRecipe.GetRecordCount()==0)
	{
		SetupRecipe.Close();
		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return -1;
	}

	//Read the NORECIPE to use
	int NoRecipe = SetupRecipe.m_NORECIPE;

	SetupRecipe.Close();
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces2handler.Close();
	return NoRecipe;

}



BOOL InitTchDwnList(HWND parent,int NoRecipe,CArray<CPoint,CPoint>* RecipeList)
{
	RecipeList->RemoveAll();
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces2handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB2handler())
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE LIRE LA RECETTE DE PROBE","MC",Tnone, parent,"Lecture Recette de probe impossible");
			else
				SendProber("MEUNABLE TO READ THE PROBE RECIPE LIST IN ORACLE","MC",Tnone, parent,"Unable to read Probe Recipe List");
			return FALSE;
		}
	
	}

	CRecipe Recipe(&(ptrApp->PrimaryDBAcces2handler));
	if(ptrApp->CapConf.CAPWidth>=ptrApp->CapConf.CAPHeight)
		Recipe.m_strSort="YPOS ASC, XPOS ASC";
	else
		Recipe.m_strSort="XPOS ASC, YPOS ASC";

	CString Filter;

	Filter.Format("CODSITE = '%s' AND NORECIPE = '%d' ",ptrApp->ProbeInfo.CodeSite,NoRecipe);
	Recipe.m_strFilter=Filter;
	
	try
	{
		if( !Recipe.Open( ) )
		{
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Recipe table : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return FALSE;
	}

	RecipeList->RemoveAll();

	if(Recipe.GetRecordCount()==0)
	{
		Recipe.Close();
		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return FALSE;
	}

	//Read the X & Y coord to use
	CPoint TmpCoord;

	int Xpos=Recipe.m_XPOS;
	int Ypos=Recipe.m_YPOS;
	int OldXpos=Xpos;
	int OldYpos=Ypos;
	BOOL DirectWay=TRUE;

	CArray<CPoint,CPoint> TmpList;
	
	while(!Recipe.IsEOF() )
	{
		TmpCoord.x=Recipe.m_XPOS;
		TmpCoord.y=Recipe.m_YPOS;

		if(		ptrApp->CapConf.CAPWidth>=ptrApp->CapConf.CAPHeight && ((Ypos== OldYpos && DirectWay)|| (Ypos!= OldYpos && DirectWay==FALSE))
			||	ptrApp->CapConf.CAPWidth< ptrApp->CapConf.CAPHeight && ((Xpos== OldXpos && DirectWay)|| (Xpos!= OldXpos && DirectWay==FALSE)))
		{
			DirectWay=TRUE;
			if(TmpList.GetSize()!=0)
			{
				for(int i=0;i<TmpList.GetSize();i++)
				{
					RecipeList->Add(TmpList.GetAt(TmpList.GetSize()-1-i));
				}
				TmpList.RemoveAll();
			}
			RecipeList->Add(TmpCoord);
		}
		else
		{
			DirectWay=FALSE;
			TmpList.Add(TmpCoord);
		}

		OldXpos=Xpos;
		OldYpos=Ypos;
		
		Recipe.MoveNext();
		Xpos=Recipe.m_XPOS;
		Ypos=Recipe.m_YPOS;
	}
	Recipe.Close();

	if(TmpList.GetSize()!=0)
	{
		for(int i=0;i<TmpList.GetSize();i++)
		{
			RecipeList->Add(TmpList.GetAt(TmpList.GetSize()-1-i));
		}
		TmpList.RemoveAll();
	}


//	for(int i=0;i<RecipeList->GetSize();i++)
//		TRACE("X= %d  Y= %d\n",RecipeList->GetAt(i).x,RecipeList->GetAt(i).y);

	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces2handler.Close();
	return TRUE;

}

BOOL InitProbeRecipe(HWND parent,CArray<CPoint,CPoint>* RecipeList)
{

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 ProberStatus=&ptrApp->ProberStatus;

	if(RecipeList->GetSize()!=0)
	{
		int retry;
		do
		{
			retry=IDCANCEL;
			SendProber("$LRLD\"OPTPROBING\"","MC",T30s,parent,"Load \"OPTPROBING\" recipe ...");
			if(*ReceivePrb=="MF")
			{
				if(ptrApp->LanguageToUse=="FR")
					retry=AfxMessageBox( "Impossible de charger la recette de probe optimise : OPTPROBING !!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
				else
					retry=AfxMessageBox( "Unable to load the optimized probe recipe : OPTPROBING !!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );

			}
		}while(retry==IDRETRY);

		if(*ReceivePrb=="MF")
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Le probe va continuer avec la recette de probe standard : OPTPROBING",MB_OK);
			else
				AfxMessageBox("The Probe will continue with the standard recipe : OPTPROBING",MB_OK);
			return FALSE;
		}


		//Reset PROBEOPT list in the prober's setup 
		do
		{
			retry=IDCANCEL;
			SendProber("$LSCL\"PROBEOPT\"","MC",T30s,parent,"Reset \"PROBEOPT\" List ...");
			if(*ReceivePrb=="MF")
			{
				if(ptrApp->LanguageToUse=="FR")
					retry=AfxMessageBox( "IMPOSSIBLE DE PURGER \"PROBEOPT\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
				else
					retry=AfxMessageBox( "UNABLE TO FLUSH THE \"PROBEOPT\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );

			}
		}while(retry==IDRETRY);
		if(*ReceivePrb=="MF")
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Impossible de prober sans purger la liste \"GoodDie\"\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("No way to probe if \"PROBEOPT\" list is not empty\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
			*ProberStatus=READY; 
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
			return FALSE;
		}	
		
		
		int loop=0;
		CString XYList="";
		CString TmpCoord;
		CString Cmd="$LSAD\"PROBEOPT\"";
		int Count=0;
		do
		{
			TmpCoord.Format("X%dY%d",RecipeList->GetAt(loop).x,RecipeList->GetAt(loop).y);
			XYList+=TmpCoord;
			loop++;
			Count++;

			if(loop%10==0)//send list to prober
			{
				Count=0;
				Cmd+=XYList;
				SendProber(Cmd,"MC",T30s,parent,"Init PROBEOPT List" );
				if(*ReceivePrb=="MF")
				{
					SendProber("METRANSFERT ERROR on List PROBEOPT","MC",T30s,parent,"ERROR during Init PROBEOPT List");
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox( "Erreur d'initialisation de la liste :  \"PROBEOPT\" !!!",MB_OK);
					else
						AfxMessageBox( "Error during transfert of list \"PROBEOPT\" !!!",MB_OK);
					return FALSE;
				}
				XYList="";
				Cmd="$LSAD\"PROBEOPT\"";
			}
		}while(loop<RecipeList->GetSize());

		if(Count!=0)//send list to prober (the last elements <10)
		{
			CString Cmd;
			Cmd="$LSAD\"PROBEOPT\"";
			Cmd+=XYList;
			SendProber(Cmd,"MC",T30s,parent,"Init PROBEOPT List");
			
			if(*ReceivePrb=="MF")
			{
				SendProber("METRANSFERT ERROR on List PROBEOPT","MC",T30s,parent,"ERROR during Init PROBEOPT List");
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox( "Erreur d'initialisation de la liste :  \"PROBEOPT\" !!!",MB_OK);
				else
					AfxMessageBox( "Error during transfert of list \"PROBEOPT\" !!!",MB_OK);
				return FALSE;
			}
		}

		return TRUE;
	}
	else
		return FALSE;

}


BOOL ReadSkipList(HWND parent,CArray<CPoint,CPoint>* SkipList)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	SkipList->RemoveAll();
	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces2handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB2handler())
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE LIRE LA LISTE DE SKIP DANS ORACLE","MC",Tnone, parent,"Lecture Skip List impossible");
			else
				SendProber("MEUNABLE TO READ THE SKIP LIST IN ORACLE","MC",Tnone, parent,"Unable to read Skip List");
			return FALSE;
		}
	
	}

	CSetupSkippedDiceLst SetupSkippedDiceLst(&(ptrApp->PrimaryDBAcces2handler));
	SetupSkippedDiceLst.m_strSort="";
	CString Filter;

	Filter.Format("CODSITE = '%s' AND NOSETUP = '%s' ", 
				ptrApp->ProbeInfo.CodeSite,
				ptrApp->ProbeInfo.NoSetup
				);
	
	SetupSkippedDiceLst.m_strFilter=Filter;

	
	try
	{
		if( !SetupSkippedDiceLst.Open( ) )
		{
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="SetupSkippedDiceList table : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return FALSE;
	}

	CPoint TmpCoord;
	while(!SetupSkippedDiceLst.IsEOF() )
	{
		TmpCoord.x=atoi(SetupSkippedDiceLst.m_XPOS);
		TmpCoord.y=atoi(SetupSkippedDiceLst.m_YPOS);

		SkipList->Add(TmpCoord);
		SetupSkippedDiceLst.MoveNext();
	}

	SetupSkippedDiceLst.Close();
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces2handler.Close();
	return TRUE;

}

BOOL InitSkipList(HWND parent,CArray<CPoint,CPoint>* SkipList)
{

	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* ReceivePrb=&ptrApp->DataFromPrb;
	int*	 ProberStatus=&ptrApp->ProberStatus;

	if(SkipList->GetSize()!=0)
	{
		int retry;
		//Reset PROBEOPT list in the prober's setup 
		do
		{
			retry=IDCANCEL;
			SendProber("$LSCL\"SKIP\"","MC",T30s,parent,"Reset \"SKIP\" List ...");
			if(*ReceivePrb=="MF")
			{
				if(ptrApp->LanguageToUse=="FR")
					retry=AfxMessageBox( "IMPOSSIBLE DE PURGER \"SKIP\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );
				else
					retry=AfxMessageBox( "UNABLE TO FLUSH THE \"SKIP\" LIST!!!",MB_RETRYCANCEL|MB_ICONEXCLAMATION, 0 );

			}
		}while(retry==IDRETRY);
		if(*ReceivePrb=="MF")
		{
			if(ptrApp->LanguageToUse=="FR")
				AfxMessageBox("Impossible de prober sans purger la liste \"SKIP\"\n\nARRET DU PROBE",MB_OK|MB_ICONSTOP);
			else
				AfxMessageBox("No way to probe if \"SKIP\" list is not flushed\n\nPROBE ABORTED",MB_OK|MB_ICONSTOP);
			*ProberStatus=READY; 
			((CProbe*)parent)->m_Prober_Config.ShowWindow( SW_SHOW);
			((CProbe*)parent)->m_StartButton.ShowWindow( SW_SHOW);
			return FALSE;
		}	
		
		
		int loop=0;
		CString XYList="";
		CString TmpCoord;
		CString Cmd="$LSAD\"SKIP\"";
		int Count=0;
		do
		{
			TmpCoord.Format("X%dY%d",SkipList->GetAt(loop).x,SkipList->GetAt(loop).y);
			XYList+=TmpCoord;
			loop++;
			Count++;

			if(loop%10==0)//send list to prober
			{
				Count=0;
				Cmd+=XYList;
				SendProber(Cmd,"MC",T30s,parent,"Init SKIP List" );
				if(*ReceivePrb=="MF")
				{
					SendProber("METRANSFERT ERROR on List SKIP","MC",T30s,parent,"ERROR during Init SKIP List");
					if(ptrApp->LanguageToUse=="FR")
						AfxMessageBox( "Erreur d'initialisation de la liste :  \"SKIP\" !!!",MB_OK);
					else
						AfxMessageBox( "Error during transfert of list \"SKIP\" !!!",MB_OK);
					return FALSE;
				}
				XYList="";
				Cmd="$LSAD\"SKIP\"";
			}
		}while(loop<SkipList->GetSize());

		if(Count!=0)//send list to prober (the last elements <10)
		{
			CString Cmd;
			Cmd="$LSAD\"SKIP\"";
			Cmd+=XYList;
			SendProber(Cmd,"MC",T30s,parent,"Init SKIP List in progress ...");
			
			if(*ReceivePrb=="MF")
			{
				SendProber("METRANSFERT ERROR on List SKIP","MC",T30s,parent,"ERROR during Init SKIP List");
				if(ptrApp->LanguageToUse=="FR")
					AfxMessageBox( "Erreur d'initialisation de la liste :  \"SKIP\" !!!",MB_OK);
				else
					AfxMessageBox( "Error during transfert of list \"SKIP\" !!!",MB_OK);
				return FALSE;
			}
		}

		return TRUE;
	}
	else
		return FALSE;

}

BOOL UpdateLocalTable(HWND parent, BOOL EndSession )
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces3handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB3handler())
		{
//			if(ptrApp->LanguageToUse=="FR")
//				SendProber("MEIMPOSSIBLE DE METTRE A JOUR LA SESSION DANS ORACLE","MC",Tnone, parent,"Mise a jour de la session impossible");
//			else
//				SendProber("MEUNABLE TO UPDATE TEST SESSION STATUS IN ORACLE","MC",Tnone, parent,"Update Test session error");
			return FALSE;
		}
	
	}

	CPrbTstMap ProbeSession(&(ptrApp->PrimaryDBAcces3handler));
	ProbeSession.m_strSort="";
	CString Filter;

	Filter.Format("FELOTID = '%s' AND PRODID = '%s%s' AND CODSITE = '%s' AND PRODCOD = '%s' AND PRBTYPE = '%s' AND NOPRB = '%I64d'",
				ptrApp->ProbeInfo.Lot,
				ptrApp->ProbeInfo.Produit,
				ptrApp->ProbeInfo.Revision,
				ptrApp->ProbeInfo.CodeSite,
				ptrApp->ProbeInfo.Code,
				ptrApp->ProbeInfo.ProbeOracle,
				ptrApp->ProbeInfo.NoPrb
				);
	
	ProbeSession.m_strFilter=Filter;

	
	try
	{
		if( !ProbeSession.Open( ) )
		{
			ptrApp->PrimaryDBAcces3handler.Close();
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="Local Probe session : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		ptrApp->PrimaryDBAcces3handler.Close();
		return FALSE;
	}
	
	
	if(ProbeSession.GetRecordCount()==0)
	{
		ProbeSession.Close();
		ptrApp->PrimaryDBAcces3handler.Close();
		return FALSE;
	}


	ProbeSession.Edit();
	if(EndSession)
		ProbeSession.m_INPROGRESS_YN="N";
	
	double  SessionDuration;
	finish_session = clock();
	SessionDuration = (double)(finish_session - start_session) / CLOCKS_PER_SEC;
	ProbeSession.m_TSTTIME.Format("%d",(__int32)SessionDuration);

	try
	{
		if( !ProbeSession.Update( ) )
		{
			ProbeSession.Close();
			ptrApp->PrimaryDBAcces3handler.Close();
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		ProbeSession.Close();
		CString Message;
		Message="Local Probe session : Update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		ptrApp->PrimaryDBAcces3handler.Close();

		return FALSE;
	}

	ProbeSession.Close();
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces3handler.Close();

	return TRUE;

}


BOOL UpdateProbeParam(HWND parent)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	//-------------------------------
	//OPEN PRIMARY DATABASE IF CLOSED
	if(!ptrApp->PrimaryDBAcces2handler.IsOpen())
	{
		if(!GlobalOpenPrimaryDB2handler())
		{
			if(ptrApp->LanguageToUse=="FR")
				SendProber("MEIMPOSSIBLE DE METTRE A JOUR ProbeParam ORACLE","MC",Tnone, parent,"Mise a jour ProbeParam impossible");
			else
				SendProber("MEUNABLE TO UPDATE ProbeParam IN ORACLE","MC",Tnone, parent,"Update ProbeParam error");
			return FALSE;
		}
	
	}

	CPrbTstMap ProbeSession(&(ptrApp->PrimaryDBAcces2handler));
	ProbeSession.m_strSort="";
	CString Filter;

	Filter.Format("	FELOTID = '%s' AND PRODID = '%s%s' AND CODSITE = '%s' AND PRODCOD = '%s' AND PRBTYPE = '%s' AND NOPRB = '%I64d'",
				ptrApp->ProbeInfo.Lot,
				ptrApp->ProbeInfo.Produit,
				ptrApp->ProbeInfo.Revision,
				ptrApp->ProbeInfo.CodeSite,
				ptrApp->ProbeInfo.Code,
				ptrApp->ProbeInfo.ProbeOracle,
				ptrApp->ProbeInfo.NoPrb
				);
	
	ProbeSession.m_strFilter=Filter;

	
	try
	{
		if( !ProbeSession.Open( ) )
		{
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		CString Message;
		Message="PrbTstMap for ProbeParam : Open\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return FALSE;
	}
	
	
	if(ProbeSession.GetRecordCount()==0)
	{
		ProbeSession.Close();
		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return FALSE;
	}


	ProbeSession.Edit();
	ProbeSession.m_PRBPARAM=ptrApp->ProbeInfo.ProbeParam;
	
	try
	{
		if( !ProbeSession.Update( ) )
		{
			ProbeSession.Close();
			ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
			return FALSE;
		}
	}
	catch( CDBException *e)
	{
		ProbeSession.Close();
		CString Message;
		Message="PrbTstMap for ProbeParam : Update\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);

		ptrApp->PrimaryDBAcces2handler.Close(); //added to solve access issue
		return FALSE;
	}

	ProbeSession.Close();
	//to return the DB acces in the same state that the one before this function
	ptrApp->PrimaryDBAcces2handler.Close();

	return TRUE;

}











BOOL UpdateFileStationState(HWND parent,CString StationState)
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

    //update status File in the station directory
  	CStdioFile StatusFile;
    
    char Path[255];


	strcpy(Path,((CProbe*)parent)->StationPath);
	strcat(Path,"\\Status.cnf");


	if(StationState==FIN)
	{
		CFile::Remove(Path);
		return TRUE;
	}



	if( !StatusFile.Open( Path, CFile::modeCreate | CFile::modeWrite | CFile::typeText|CFile::shareDenyWrite ) ) 
	{
	//	AfxMessageBox("Impossible de creer \"Status.cnf\" sur le server",MB_OK|MB_ICONSTOP);
		return FALSE;
	}

	StatusFile.WriteString(StationState);


    StatusFile.Close();
	return TRUE;

}

CTime GetOracleDate()
{
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//--------------------
	//check Primary DB Acces
	if(!GlobalOpenPrimaryDB())
	{

		CString Message;
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("Acces Impossible a la base ORACLE : %s \
						\n\nIMPOSSIBLE DE DEMARRER LE PROBE !!",ptrApp->PrimaryDBName);
		else
			Message.Format("Unable to access ORACLE DB : %s \
						\n\nNO WAY TO START THE PROBE !!",ptrApp->PrimaryDBName);

		
		//AfxMessageBox(Message,MB_OK|MB_ICONSTOP);
		return CTime::GetCurrentTime();
		
	}

	
	CDualForString DualForString(&(ptrApp->PrimaryDBAcces));
	DualForString.m_strSort="";
	CString SQLCmd;

	//init with local time value
	DualForString.m_DUMMY= CTime::GetCurrentTime();
	SQLCmd.Format("SELECT SYSDATE  from \"SYS\".\"DUAL\" ");
	try
	{
		DualForString.Open(2,SQLCmd) ;
	}
	catch( CDBException *e)
	{
		ptrApp->PrimaryDBAcces.Close();

		CString Message;
		Message="ORACLE : Ask for Date & Hour\n";
		Message+=e->m_strStateNativeOrigin;
		Message+=e->m_strError;
		//store error in a file on the machine
		ptrApp->StoreOracleError(Message);
		if(ptrApp->LanguageToUse=="FR")
			Message+="\nIMPOSSIBLE D'OBTENIR LA DATE D'ORACLE\nUTILISATION DE L'HORLOGE DU PC";
		else
			Message+="\nUNABLE TO USE ORACLE DATE \nUSE THE LOCAL PC DATE";
		//AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return CTime::GetCurrentTime();
	}

	CTime t;
	t=DualForString.m_DUMMY;
	DualForString.Close();

	CString Mess;
	Mess = t.Format( "%A, %B %d, %Y  %H:%M" );
//	AfxMessageBox(Mess,MB_OK);


	return t;


}

BOOL ChuckTypeManagement(HWND parent)
{
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString* ReceivePrb=&ptrApp->DataFromPrb;

	//chuck management
	int ChuckType = 0;
	int HotChuck  = 0;
	
	//Get Chuck Type
	SendProber("?A3","AM",T30s, parent,"Get Chuck Type ...");
	if(ReceivePrb->Find("AM1")!=-1) //Hot Chuck
	{
		HotChuck = 1;
		ChuckType=1;
	}
    else if(ReceivePrb->Find("AM2")!=-1) //EG-9.xx
	{
		ChuckType= 2;
	}
    else if(ReceivePrb->Find("AM3")!=-1) //EG-Ambient
	{
		ChuckType= 3;
	}
    else if(ReceivePrb->Find("AM5")!=-1) //Temptronic
	{
		ChuckType= 5;
	}
	else 
	{
		CString Message;
		if(ptrApp->LanguageToUse=="FR")
			Message.Format("\nLe TYPE DE CHUCK : %s  N'EST PAS GERE PAR LE TSP\nARRET DU PROBE",*ReceivePrb);
		else
			Message.Format("\nCHUCK TYPE : %s  IS NOT MANAGED BY THE TSP \nPROBE ABORTED",*ReceivePrb);
		AfxMessageBox(Message,MB_OK|MB_ICONSTOP );
		return FALSE;
	}


	//initialize OCR state and hot or ambient chuck
	CString Cmd;
	if(ptrApp->OCR_State==TRUE	)
	{
		Cmd.Format("SOA0B0C0D%dE0F0G%dH0I0J0",1,HotChuck);
		SendProber(Cmd,"MC",T30s,parent,"Validation OCR ...");
	}
	else
	{
		Cmd.Format("SOA0B0C0D%dE0F0G%dH0I0J0",0,HotChuck);
		SendProber(Cmd,"MC",T30s,parent,"Suppression OCR ...");
	}
	if(ChuckType==2)
		SendProber("CE","MC",T30s,parent,"Clear Error ...");


	//Set chuck type (EG-Ambient, EG-Hot, Temptronic...)
	Cmd.Format("SM54R%d",ChuckType);
	SendProber(Cmd,"MC",T30s, parent,"Set Chuck Type ...");



	//Apply Selected chuck temperature
	if(ptrApp->ProbeInfo.ModeEngi==TRUE && ptrApp->ProbeInfo.ChuckTemperature.Find("ROOM_TEMP")==-1)
	{
		int temperature = atoi(ptrApp->ProbeInfo.ChuckTemperature);
		if((ChuckType==1 &&  temperature > 25) || ChuckType == 5)
		{
			Cmd.Format("SM33H%s",ptrApp->ProbeInfo.ChuckTemperature);
			SendProber(Cmd,"MC",T30s, parent,"Set Chuck Temperature ...");
		}
		else
		{
			CString Message;
			if(ptrApp->LanguageToUse=="FR")
				Message.Format("Impossible de prober a %s �C avec ce prober\nLe probe se fera a temperature ambiante !!!!!",ptrApp->ProbeInfo.ChuckTemperature);
			else
				Message.Format("Unable to probe at %s �C with this prober\nROOM Temp will be used !!!!!",ptrApp->ProbeInfo.ChuckTemperature);
			AfxMessageBox(Message,MB_OK | MB_ICONEXCLAMATION );

			ptrApp->ProbeInfo.ChuckTemperature="ROOM_TEMP";
		}

	}
	return TRUE;
}