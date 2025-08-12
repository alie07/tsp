#if !defined(AFX_PROBCARDDEFINFO_H__6E73C511_B0ED_11D4_A15D_0050DADEE373__INCLUDED_)
#define AFX_PROBCARDDEFINFO_H__6E73C511_B0ED_11D4_A15D_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ProbCardDefInfo.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CProbCardDefInfo recordset

class CProbCardDefInfo : public CRecordset
{
public:
	CProbCardDefInfo(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CProbCardDefInfo)

// Field/Param Data
	//{{AFX_FIELD(CProbCardDefInfo, CRecordset)
	CString	m_PRBCARDTYP;
	CString	m_OVERTRAVEL;
	CString	m_MAXCOUNTTOUCH;
	CString	m_CLEANUPFREQ;
	CString	m_SENDTOMASTER_YN;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProbCardDefInfo)
	public:
	virtual CString GetDefaultConnect();    // Default connection string
	virtual CString GetDefaultSQL();    // Default SQL for Recordset
	virtual void DoFieldExchange(CFieldExchange* pFX);  // RFX support
	//}}AFX_VIRTUAL

// Implementation
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROBCARDDEFINFO_H__6E73C511_B0ED_11D4_A15D_0050DADEE373__INCLUDED_)
