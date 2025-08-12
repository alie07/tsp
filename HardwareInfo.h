// HardwareInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHardwareInfo dialog

class CHardwareInfo : public CDialog
{
// Construction
public:
	
	
//	void InitTchCAPCounter(CString NameCAP,CString NumberCAP);
	int CheckVerify(int chksum);
	CHardwareInfo(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CHardwareInfo)
	enum { IDD = IDD_HARDWARE_INFO };
	CSpinButtonCtrl	m_SPIN_LDBD;
	CSpinButtonCtrl	m_SPIN_CAP;
	CEdit	m_LDBD_TYPE;
	CEdit	m_LDBD_NUM;
	CEdit	m_CAP_TYPE;
	CEdit	m_CAP_NUM;
	CEdit	m_CHKSUM;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHardwareInfo)
	public:
	virtual void OnFinalRelease();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CString SaveLDBDName;
	// Generated message map functions
	//{{AFX_MSG(CHardwareInfo)
	virtual void OnCancel();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(CHardwareInfo)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};
