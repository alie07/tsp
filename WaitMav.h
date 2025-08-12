#if !defined(AFX_WAITMAV_H__20BAC030_726A_11D5_9E14_00B0D086D3F2__INCLUDED_)
#define AFX_WAITMAV_H__20BAC030_726A_11D5_9E14_00B0D086D3F2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WaitMav.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWaitMav dialog

class CWaitMav : public CDialog
{
// Construction
public:
	CWaitMav(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWaitMav)
	enum { IDD = IDD_WAIT_MAV };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWaitMav)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CWnd* m_pParent;

	// Generated message map functions
	//{{AFX_MSG(CWaitMav)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WAITMAV_H__20BAC030_726A_11D5_9E14_00B0D086D3F2__INCLUDED_)
