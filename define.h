//define.h

//release TSP Monitoring -> moved to Modifications_list.txt

#define TSPVER              "4.90"

#define FIRSTDIEOFFSET      20

#define NO_OK				0
#define OK					2

#define	MAX_NB_DUT			128
#define	NB_BIN				256

#define MAX_NB_WAFER		25

#define TEST_TIMEOUT			300000 //ms
#define PIPE_TIMEOUT			10000
#define PRGM_LOADING_TIMEOUT	240000


#define TEL_PRECIO	1
#define EG_4090		2
#define OPUS		3


//use to check the limit on the wafer in progress
#define OPEN				10
#define SHORT				11
#define LEAK				7
#define GOOD				1
#define RETENTION           32
#define NOT_TESTED			0

//password management
#define DBAPWD				1
#define SUSTAININGPWD		2
#define ENGIPWD				3
#define SUPERVISORPWD		4


//GPIB
#define Tnone					0  
#define T60s					60000 
#define T120s					120000
#define T180s					180000
#define T240s					240000




#define TSPWaitAnswer			0
#define PROBERAnswerOK			1
#define PROBERAnswerMF			2
#define PROBERNoAnswer			3



//for timer purpose
#define WAITSRQ					0
#define ENDOFPROBE				1



//define for communication error
#define SYNCHRO_FLAG_ERROR		1
#define CREATE_PIPE_ERROR		2
#define START_TEST_PRGM_ERROR	3
#define TIMEOUT_OPEN_PIPE_ERROR	4
#define CONNECT_PIPE_ERROR		5
#define COMMUNICATION_ERROR		6


//define for server access
#define SERVER_NAME			getenv( "SERVER_NAME" )
#define STATION_ACCES		"\\TestFloor\\Station\\"
#define PRGM_ACCES			"\\TestFloor\\Program\\"
#define PRGM_ACCES_STATION	"\\TestFloor\\Station\\CurrentPrgm\\"
#define PROBER_ACCES		"\\TestFloor\\Prober\\"
#define DATA_MAP			"\\TestFloor\\Station\\Orafail\\"

#define LOCALMAP_PATH		"D:\\Tsp"	//!!Changed to D: because J800 doesn't have E: drive...
#define LOCALMAP_DRIVE		"D:\\"		//!!Changed to D: because J800 doesn't have E: drive...
#define LOCALMAP_DIR		"Tsp"

//define for prober state
#define READY			1
#define INIT			2
#define PROBE			3
#define PAUSE			4
#define CONTINUE		5
#define ARRET			6
#define ALARME			7
#define ERROR_PROBER	8
#define TIMEOUT			9
#define FINWAFER		10
#define SETUP			11
#define FIN				12
#define ALARMEIDI		13
#define REWORK			14
#define LOAD			15
#define STARTWAFER		16
#define ABORTLOT		17


#define COMMAND_WITHOUT_MC_MF	"BA CT ET FC PR TC ID"

#define MAX_PMI_COORD	10

typedef struct
{
    int Bin;
    int Limit;
	CString Comment;
	int Type;
	BOOL Consecutif;
}ALARM;


typedef struct
{
	char NoWSPRB[20];
	int NoPrbConfig;
	CString RootPrgmDir;
    CString Produit;
    CString Revision;
    CString Lot;
	CString TabNumber;
	CString ProbeOracle;
    CString Code;
	CString CodeFlash;
	CString CodeRom;
	CString CodeEE;
    CString Program;
	int NbrTester;
	int NbrCtrl;
    CString CAP;

	CString DecimalSeparator;
    CString LDBDName;
	int		LDBDNo;
	int		SlaveLDBDNo;

	CString CableName;
	int		CableNo;

    CString Operator;
    CString Fab;
    CString FabName;
	
    CString X_Step;
    CString Y_Step;
    CString SetupProber;
	CString CodeSite;
	CString NoSetup;
	int		SetupRecipeSelected;
	CString NameSetupRecipeSelected;
	__int64 NoPrb;
    int Potential;
    int Waferlist[MAX_NB_WAFER+1];
    BOOL PMIFlagPerWafer[MAX_NB_WAFER];

	int IndexWaferInProgress;
	int IndexWaferToSave;
    int RetentionMax;
    int MaxOpenPerSite;
    int MaxOpenGlobal;
    int MaxFailPerSite;
    int MaxFailGlobal;
    int MaxDiffPerSite;
    int OpenMax;
    int LeakageMax;
    int ShortMax;
    int YieldMini;
    int FollowBin[5][2];
    int NbDUT;
    int Tested;
    int NbWaferLowYield;
	BOOL SmartCardFlag;
	BOOL ModeEngi;
	int NbWaferInLot;
	CString ProbeParam;
	CString TstProgParam;

	int PMIFreq;
	int NbPMICoord;
	CPoint PMICoord[MAX_PMI_COORD];
	BOOL PMIEnable;

	CArray<ALARM ,ALARM> Alarm;

	CString ChuckTemperature;
	BOOL ProbeInstFormAllowed;
	CString EndWafOvertravel;

	BOOL EndOfWaferRequested;
	CString ProberName;
	CString ProberType;


	CString DutMask; //for TEL
	CString StationName;

	//For authentication
	CString Data1;
	CString Data2;
	CString Data3;
	BOOL UseAuthentication;

	// For Tel prober. It will be used to send 'U' cmd for wafer Unload
	BOOL FirstWaf;

}PROBEINFO;


typedef struct
{
    CString ProberID;
    CString StationID;
    CString TesterID;
	CString SlaveTesterID;
}HARDWAREID;

typedef struct
{
	CString PwdLevel1;
	CString PwdLevel2;
	CString PwdLevel3;
	CString PwdLevel4;
}PWD;


typedef struct
{
    int Retention;
    int OpenPerSite[MAX_NB_DUT];
    int OpenGlobal;
    int FailPerSite[MAX_NB_DUT];
    int FailGlobal;
    int GoodPerSite[MAX_NB_DUT];
    int SpecificBin[5][2];
    int Open;
    int Leakage;
    int Short;
	int nb_Good[MAX_NB_DUT];
	int nb_Fail[MAX_NB_DUT];

}CHECK_RESULT;



#define NONE        0
#define GENERIC     1
#define SPECIFIC    2
#define CURRENT     3



typedef struct
{
	CString Name;
	int Num;
	int NbDUT;
	int CurrTchCnt;
	int MaxTchCnt;
	int Overtravel;
	int CleanCAPValue;
	CString CodeWS;
	CString Orientation;
	CString Config;
	CString StoredConfig;
	BOOL CreateFlag;
	int ChkSum;
	CString PrbCardFamilyFilter;
	CString PrbCardID;
	int DUTPos[MAX_NB_DUT][2];
	CString CleaningMethod;
	CString PadSetToUse;
	CString PrcCardConfig;
	int CAPWidth;
	int CAPHeight;

}CAPCONFIG;

typedef struct
{
	int Y;
	int X;
	int Bin;
	int Dut;
	CString IddFirst;
	CString iddStandby;
	CString Param;
}WAFERMAP;

//MAPCOD
#define MAX_MAPCOD	62