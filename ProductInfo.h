// ProductInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CProductInfo dialog


class CProductInfo : public CDialog
{
// Construction
public:
	int CheckStationConfig();

    int UpdateProductInfo();

	CProductInfo(CWnd* pParent = NULL);   // standard constructor

   
// Dialog Data
	//{{AFX_DATA(CProductInfo)
	enum { IDD = IDD_PRODUCT_INFO };
	CButton	m_ButtonAddWaf;
	CButton	m_ModeEngi;
	CButton	m_8DUT;
	CButton	m_4DUT;
	CButton	m_32DUT;
	CButton	m_2DUT;
	CButton	m_1DUT;
	CButton	m_16DUT;
	CComboBox	m_Nom_Special_Prgm;
	CButton	m_Special_Prgm;
	CEdit	m_Client;
	CButton	m_Check_P3;
	CButton	m_Check_P2;
	CButton	m_Check_P1;
	CEdit	m_Operator;
	CComboBox	m_Revision;
	CComboBox	m_Produit;
	CEdit	m_Lot_Number;
	CEdit	m_nb_Wafers;
	CSpinButtonCtrl	m_spin_nb_wafers;
	CListBox	m_Selected_Wafer;
	CListBox	m_Choix_Wafer;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProductInfo)
	public:
	virtual void OnFinalRelease();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CProductInfo)
	afx_msg void OnDropdownComboPrgmSpecial();
	afx_msg void OnDropdownComboProduit();
	afx_msg void OnDropdownComboRevision();
    afx_msg void OnCheckProbe1();
	afx_msg void OnCheckProbe2();
	afx_msg void OnCheckProbe3();
	afx_msg void OnCheckPrgmSpecial();
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonTous();
	afx_msg void OnButtonAddWafer();
	afx_msg void OnButtonAucun();
	afx_msg void OnButtonRemoveWafer();
	virtual void OnOK();
	afx_msg void OnEditchangeComboProduit();
	afx_msg void OnEditchangeComboRevision();
	afx_msg void On16dut();
	afx_msg void On1dut();
	afx_msg void On2dut();
	afx_msg void On32dut();
	afx_msg void On4dut();
	afx_msg void On8dut();
	afx_msg void OnCheckEngi();
	afx_msg void OnModifInfo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(CProductInfo)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};
