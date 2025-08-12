#if !defined(AFX_DIESMAP_H__55928072_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
#define AFX_DIESMAP_H__55928072_AABE_11D4_A15A_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DiesMap.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CDiesMap recordset

class CDiesMap : public CRecordset
{
public:
	CDiesMap(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CDiesMap)

// Field/Param Data
	//{{AFX_FIELD(CDiesMap, CRecordset)
	CString	m_NOPRB;
	CString	m_CODSITE;
	CString	m_WAFID;
	CString	m_SENDTOMASTER_YN;
	CString	m_SITENBR;
	CString	m_XPOS;
	CString	m_YPOS;
	CString	m_BIN;
	CString	m_IDDFRST;
	CString	m_IDDSTDY;
	CString	m_PARAM;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDiesMap)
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

#endif // !defined(AFX_DIESMAP_H__55928072_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
