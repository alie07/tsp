#if !defined(AFX_WSWAF_H__13F91F31_16E7_11D5_ADD2_0050DA414D46__INCLUDED_)
#define AFX_WSWAF_H__13F91F31_16E7_11D5_ADD2_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WsWaf.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWsWaf recordset

class CWsWaf : public CRecordset
{
public:
	CWsWaf(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CWsWaf)

// Field/Param Data
	//{{AFX_FIELD(CWsWaf, CRecordset)
	CString	m_NOWSPRB;
	CString	m_WAFID;
	CString	m_PRBSESSSTART_YN;
	CString	m_WAFSEL_YN;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWsWaf)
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

#endif // !defined(AFX_WSWAF_H__13F91F31_16E7_11D5_ADD2_0050DA414D46__INCLUDED_)
