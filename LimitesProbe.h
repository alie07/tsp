// LimitesProbe.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLimitesProbe dialog

class CLimitesProbe : public CDialog
{
// Construction
public:
	CLimitesProbe(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CLimitesProbe)
	enum { IDD = IDD_LIMITES_MODIFICATION };
	CStatic	m_text_binZ;
	CStatic	m_text_binY;
	CStatic	m_text_binX;
	CEdit	m_failpersite;
	CEdit	m_failallsite;
	CSpinButtonCtrl	m_spinyield;
	CSpinButtonCtrl	m_spinshort;
	CSpinButtonCtrl	m_spinret;
	CSpinButtonCtrl	m_spinopenpersite;
	CSpinButtonCtrl	m_spinopenallsite;
	CSpinButtonCtrl	m_spinopen;
	CSpinButtonCtrl	m_spinleak;
	CSpinButtonCtrl	m_spinfailpersite;
	CSpinButtonCtrl	m_spinfailallsite;
	CSpinButtonCtrl	m_spindiff;
	CSpinButtonCtrl	m_spinbinz;
	CSpinButtonCtrl	m_spinbiny;
	CSpinButtonCtrl	m_spinbinx;
	CEdit	m_short;
	CEdit	m_yield;
	CEdit	m_ret;
	CEdit	m_openpersite;
	CEdit	m_open;
	CEdit	m_openallsite;
	CEdit	m_leak;
	CEdit	m_diff;
	CEdit	m_binZ;
	CEdit	m_binY;
	CEdit	m_binX;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLimitesProbe)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLimitesProbe)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
