// Probe.h : header file
//
#include "PasswordLimites.h"

/////////////////////////////////////////////////////////////////////////////
// CProbe dialog
//{{AFX_INCLUDES()
//#include "cwgpib.h"
//}}AFX_INCLUDES

class CProbe : public CDialog
{
// Construction
public:
	void ShowBinning(CProbe* parent);
	void CheckEndWafer();
	void ResetWaferInfo(BOOL AllInfo);
	void UpdateWaferInfo(int DUT[MAX_NB_DUT]);
	void UpdateBinningView(int DUT[MAX_NB_DUT]  );
	BOOL init_GPIB(HWND parent);
	void ExecuteCmd(CString Cmd,CString ExpectedResult,__int32 MaxDuration,int ProberType=EG_4090);
	CProbe(CWnd* pParent = NULL);   // standard constructor


//	CCWGPIB* GPIB_PROBER;

	CArray <CPoint,CPoint> OffsetSiteCap;
//	char pCurrentMapp[255] ;
	//!!27022019:LBs:Replaced pCurrentMapp into 2 variables local & remote
	char pCurrentMappLocal[255] ;
	char pCurrentMappRemote[255] ;
	CStdioFile CurrentMapp;
    char StationPath[255];
    


	CHECK_RESULT ResultWafInProgress;
	unsigned __int16 AllBin[NB_BIN];

    
 	int MyGPIBCallBack(int local_ud, int local_ibsta, int local_iberr, long local_ibcntl, void *RefData);
	int m_ud;
  


// Dialog Data
	//{{AFX_DATA(CProbe)
	enum { IDD = IDD_PROBE };
	CButton	m_BP_ProbeInstruction;
	CEdit	m_TabNumber;
	CButton	m_TesterEngiMode;
	CButton	m_Rework_Button;
	CButton	m_ShowBinning;
	CEdit	m_Cable;
	CListCtrl	m_bin_DUT16;
	CListCtrl	m_bin_DUT15;
	CListCtrl	m_bin_DUT14;
	CListCtrl	m_bin_DUT13;
	CListCtrl	m_bin_DUT12;
	CListCtrl	m_bin_DUT11;
	CListCtrl	m_bin_DUT10;
	CListCtrl	m_bin_DUT09;
	CButton	m_ArretProbe;
	CEdit	m_PassDut16;
	CEdit	m_PassDut15;
	CEdit	m_PassDut14;
	CEdit	m_PassDut13;
	CEdit	m_PassDut12;
	CEdit	m_PassDut11;
	CEdit	m_PassDut10;
	CEdit	m_PassDut09;
	CEdit	m_yield_dut_16;
	CEdit	m_yield_dut_15;
	CEdit	m_yield_dut_14;
	CEdit	m_yield_dut_13;
	CEdit	m_yield_dut_12;
	CEdit	m_yield_dut_11;
	CEdit	m_yield_dut_10;
	CEdit	m_yield_dut_09;
	CButton	m_Prober_Config;
	CEdit	m_TestWaferDuration;
	CEdit	m_TestLotDuration;
	CEdit	m_TestDieDuration;
	CEdit	m_EndExpected;
	CEdit	m_PassDut07;
	CEdit	m_PassDut08;
	CEdit	m_PassDut06;
	CEdit	m_PassDut05;
	CEdit	m_PassDut04;
	CEdit	m_PassDut03;
	CEdit	m_PassDut02;
	CEdit	m_PassDut01;
	CEdit	m_yield_dut_08;
	CEdit	m_yield_dut_07;
	CEdit	m_yield_dut_06;
	CEdit	m_yield_dut_05;
	CEdit	m_yield_dut_04;
	CEdit	m_yield_dut_03;
	CEdit	m_yield_dut_02;
	CEdit	m_yield_dut_01;
	CEdit	m_ShortMax;
	CEdit	m_LeakageMax;
	CEdit	m_OpenMax;
	CButton	m_StartButton;
	CListCtrl	m_debug_Window;
	CListCtrl	m_bin_DUT08;
	CListCtrl	m_bin_DUT07;
	CListCtrl	m_bin_DUT06;
	CListCtrl	m_bin_DUT05;
	CListCtrl	m_bin_DUT04;
	CListCtrl	m_bin_DUT03;
	CListCtrl	m_bin_DUT02;
	CButton	m_cadre_binning;
	CListCtrl	m_bin_DUT01;
	CEdit	m_activite;
	CEdit	m_Lot;
	CEdit	m_Potentiel;
	CListCtrl	m_wafer_liste;
	CEdit	m_yield_mini;
	CButton	m_Caption_bin_y;
	CButton	m_Caption_bin_z;
	CButton	m_Caption_bin_x;
	CEdit	m_bin_z;
	CEdit	m_bin_y;
	CEdit	m_bin_x;
	CEdit	m_Orientation;
	CEdit	m_Retention;
	CEdit	m_Open_Per_Site;
	CEdit	m_Max_Fail_Per_Site;
	CEdit	m_Diff;
	CButton	m_Check_Debug;
	CButton	m_Check_Arret_Fin_Wafer;
	CEdit	m_ProgramName;
	CEdit	m_Produit;
	CEdit	m_Revision;
	CEdit	m_PROBE;
	CEdit	m_LDBD;
	CEdit	m_Fab;
	CEdit	m_Code;
	CEdit	m_CAP;
//	CCWGPIB	m_GPIB_PROBER;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProbe)
	public:
	virtual void OnFinalRelease();
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CProbe)
//	afx_msg void OnOnGPIBNotifyCwgpibProber(short mask);
	afx_msg void OnButtonStartProbe();
	afx_msg void OnTimer(UINT nIDEvent);
	virtual BOOL OnInitDialog();
	afx_msg void OnContinuer();
	afx_msg void OnArretProbe();
	virtual void OnOK();
	afx_msg void OnCheckDebug();
	afx_msg void OnCheckArretFinWafer();
	afx_msg void OnModification();
	afx_msg void OnProberConfig();
	virtual void OnCancel();
	afx_msg void OnButtonShowBinning();
	afx_msg void OnButtonRework();
	afx_msg void OnCheckTesterEngi();
	afx_msg void OnButtonProbeInstruction();
//	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(CProbe)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()

};
