// ProberConfig.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CProberConfig dialog

class CProberConfig : public CDialog
{
// Construction
public:
	CProberConfig(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CProberConfig)
	enum { IDD = IDD_PROBER_CONFIG };
	CComboBox	m_ChuckTmpList;
	CComboBox	m_ProbeRecipeList;
	CButton	m_ManuallySelectProbeRecipe;
	CButton	m_Check_Acme;
	CSpinButtonCtrl	m_SpinTimeOut;
	CEdit	m_TstPrgmTimeOut;
	CEdit	m_CommentString;
	CButton	m_CheckTchCap;
	CButton	m_Check_Setup;
	CButton	m_Check_PMI;
	CButton	m_Check_OCR;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProberConfig)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CProberConfig)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnCheckManualProbeRecipe();
	afx_msg void OnDropdownComboProbeRecipe();
	afx_msg void OnCheckSetupReseau();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
