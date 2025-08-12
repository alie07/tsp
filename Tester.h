#if !defined(AFX_TESTER_H__C88DD310_C5D8_11D4_B562_0050DACA453E__INCLUDED_)
#define AFX_TESTER_H__C88DD310_C5D8_11D4_B562_0050DACA453E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tester.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CTester recordset

class CTester : public CRecordset
{
public:
	CTester(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CTester)

// Field/Param Data
	//{{AFX_FIELD(CTester, CRecordset)
	CString	m_TESTERNAM;
	CString	m_TESTERTYPNAM;
	CString	m_CODSITE;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTester)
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

#endif // !defined(AFX_TESTER_H__C88DD310_C5D8_11D4_B562_0050DACA453E__INCLUDED_)
