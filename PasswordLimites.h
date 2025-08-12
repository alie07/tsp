// PasswordLimites.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPasswordLimites dialog

class CPasswordLimites : public CDialog
{
// Construction
public:
	CPasswordLimites(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPasswordLimites)
	enum { IDD = IDD_DIALOGPASSWORDLIMITES };
	CEdit	m_Password;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPasswordLimites)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPasswordLimites)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
