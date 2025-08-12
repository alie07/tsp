#if !defined(AFX_CHECKPRODUCTINFO_H__6D79FCE3_192A_11D5_ADD2_0050DA414D46__INCLUDED_)
#define AFX_CHECKPRODUCTINFO_H__6D79FCE3_192A_11D5_ADD2_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CheckProductInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCheckProductInfo dialog

class CCheckProductInfo : public CDialog
{
// Construction
public:
	CCheckProductInfo(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCheckProductInfo)
	enum { IDD = IDD_CHECK_PRODUCT_INFO };
	CEdit	m_Revision;
	CEdit	m_Produit;
	CEdit	m_Probe;
	CEdit	m_Lot;
	CEdit	m_Code;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCheckProductInfo)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCheckProductInfo)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHECKPRODUCTINFO_H__6D79FCE3_192A_11D5_ADD2_0050DA414D46__INCLUDED_)
