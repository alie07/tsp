// tsp.h : main header file for the TSP application
//

#ifndef __AFXWIN_H__
    #error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols
#include <afxtempl.h>
#include "define.h"		
#include <afxdb.h>
#include "TransfetBar.h"		// main symbols
#include "WaitMav.h"
#include "BinningView.h"


/////////////////////////////////////////////////////////////////////////////
// CTspApp:
// See tsp.cpp for the implementation of this class
//

class CTspApp : public CWinApp
{
public:
	BOOL ReadRootPrgmDir();
	int CheckStationConfig();
	BOOL InitTesterFamily();
	BOOL ResetPrbTstMapInProgress(CString TesterTypNam);
	BOOL InitPrbCardInfo();
	void StoreOracleError(CString Message);
	BOOL OpenPrimaryDB(CString PrimaryDBName);
	void CommunicationError(int nError);
	CString NexTestRelease();
	bool RetrieveCtrlAddress(CStringArray *Ip_Site);
	void ReadDecimalSeparator();
	CTspApp();



//----------------------------------------------------------------------------------
// This structure INFOPROBE contain all information about 
// the probe in progress. It is initialize with : - informations given by operator
//                                                - the "Setup file" for this product
PROBEINFO ProbeInfo;
//-----------------------------------------------------------------------------------
// This structure HARDWAREID contain all information about StationID,ProberID,TesterID 
HARDWAREID HardWareID;

CAPCONFIG CapConf;
CString LanguageToUse;
DWORD id;//for threadstartlot

PROCESS_INFORMATION pi;//for UI (nextest)application

CString TesterName;
CString TesterTypNam;
CString TesterFamily;
int SitePerControler;

HWND Parent;

//probe session WS


BOOL Argument;
int EngiModeAllowed;

//Prober Config
int PwdLevelRequest;
PWD PassWord;
BOOL OCR_State;
BOOL PMI_State;
BOOL Setup_State;
BOOL CheckCapState;
BOOL ManuelAbort;
BOOL ACME_Transfer;


CString DataToPrb;
CString DataFromPrb;
CString ExpectedResult;
int TspStatus;
int	ProberStatus;
int ImmediateSTOP;

HANDLE	hpipe;
HANDLE	hvt_pipe_open	;
HANDLE	hvt_start		;
HANDLE	hvt_complete	;
HANDLE	hvt_data_ready	;

//used for suspend the thread during pause
HANDLE HandleThreadProbe;

//for oracle
HANDLE HandleThreadOracle;
BOOL ThreadStoreOracleRunning;
BOOL ThreadStoreOracleError;

char DataToTst[4096];
char DataFromTst[4096];


int Nb_Site;
int DutPerSiteMax;
int NbBoard;

//mapcod
char FlagMapCod[20];
CString MapCodDefinition[MAX_MAPCOD][3];


//binning view
CBinningView* m_pModeless;
CListCtrl BinArray[MAX_NB_DUT];
CRichEditCtrl YieldArray[MAX_NB_DUT];
CRichEditCtrl PassArray[MAX_NB_DUT];
CStatic CadreArray[MAX_NB_DUT];


//--------------------
//Oracle Acces
CDatabase PrimaryDBAcces;
CDatabase PrimaryDBAcces2handler;
CDatabase PrimaryDBAcces3handler;
CDatabase PrimaryDBAcces4handler;
CDatabase PrimaryDBAcces5handler;

CString PrimaryDBName;

CTransfetBar *TransfertBar;
CWaitMav *WaitMavConnexion;
//---------------------


//for setup prober management
BOOL DownLoadFlag;



CString MessageArretFinWafer;
CString CommentString;
unsigned __int32 TstPrgmTimeOut;
BOOL TimeOutFromPrgm;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTspApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CTspApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
