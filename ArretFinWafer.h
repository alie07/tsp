// ArretFinWafer.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CArretFinWafer dialog

class CArretFinWafer : public CDialog
{
// Construction
public:
	CArretFinWafer(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CArretFinWafer)
	enum { IDD = IDD_ARRET_FIN_WAFER };
	CEdit	m_message;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CArretFinWafer)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CArretFinWafer)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
