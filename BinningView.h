#if !defined(AFX_BINNINGVIEW_H__0D789981_A526_11D6_8598_0050DA414D46__INCLUDED_)
#define AFX_BINNINGVIEW_H__0D789981_A526_11D6_8598_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BinningView.h : header file
//
#include <afxcmn.h>


/////////////////////////////////////////////////////////////////////////////
// CBinningView dialog

class CBinningView : public CDialog
{
// Construction
public:
	CBinningView(CWnd* pParent = NULL);   // standard constructor
// Dialog Data
	//{{AFX_DATA(CBinningView)
	enum { IDD = IDD_DIALOG_BINNING };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBinningView)
	public:
	virtual BOOL Create();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CWnd* m_pParent;
	int m_nID;
	// Generated message map functions
	//{{AFX_MSG(CBinningView)
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BINNINGVIEW_H__0D789981_A526_11D6_8598_0050DA414D46__INCLUDED_)
