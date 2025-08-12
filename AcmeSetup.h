#if !defined(AFX_ACMESETUP_H__C6E14273_7488_4B3E_A923_377396619168__INCLUDED_)
#define AFX_ACMESETUP_H__C6E14273_7488_4B3E_A923_377396619168__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AcmeSetup.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAcmeSetup dialog

class CAcmeSetup : public CDialog
{
// Construction
public:
	CAcmeSetup(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAcmeSetup)
	enum { IDD = IDD_ACME_TRANSFER };
	CButton	m_AcmeSetup;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAcmeSetup)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAcmeSetup)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ACMESETUP_H__C6E14273_7488_4B3E_A923_377396619168__INCLUDED_)
