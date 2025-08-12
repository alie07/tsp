// CreateNewCAP.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCreateNewCAP dialog

class CCreateNewCAP : public CDialog
{
// Construction
public:
	CCreateNewCAP(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCreateNewCAP)
	enum { IDD = IDD_CREATE_PRBCAP };
	CComboBox	m_Orientation;
	CEdit	m_NomCAP;
	CEdit	m_InitTchCnt;
	CComboBox	m_TypeCAP;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCreateNewCAP)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCreateNewCAP)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
