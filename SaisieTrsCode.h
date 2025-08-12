// SaisieTrsCode.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSaisieTrsCode dialog

class CSaisieTrsCode : public CDialog
{
// Construction
public:
	CSaisieTrsCode(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSaisieTrsCode)
	enum { IDD = IDD_SAISIE_TRSCODE };
	CComboBox	m_Code;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSaisieTrsCode)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSaisieTrsCode)
	afx_msg void OnDropdownComboCodeClient();
	virtual void OnCancel();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
