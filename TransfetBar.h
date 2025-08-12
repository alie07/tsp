#if !defined(AFX_TRANSFETBAR_H__00570751_CA07_11D4_A15E_0050DADEE373__INCLUDED_)
#define AFX_TRANSFETBAR_H__00570751_CA07_11D4_A15E_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TransfetBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTransfetBar dialog

class CTransfetBar : public CDialog
{
// Construction
public:
	CTransfetBar(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTransfetBar)
	enum { IDD = IDD_PROGRESSBAR };
	CProgressCtrl	m_progress;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTransfetBar)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTransfetBar)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRANSFETBAR_H__00570751_CA07_11D4_A15E_0050DADEE373__INCLUDED_)
