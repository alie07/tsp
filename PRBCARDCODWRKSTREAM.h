#if !defined(AFX_PRBCARDCODWRKSTREAM_H__E1FB3721_AF92_11D4_A15C_0050DADEE373__INCLUDED_)
#define AFX_PRBCARDCODWRKSTREAM_H__E1FB3721_AF92_11D4_A15C_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PRBCARDCODWRKSTREAM.h : header file
// 
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CPRBCARDCODWRKSTREAM recordset

class CPRBCARDCODWRKSTREAM : public CRecordset
{
public:
	CPRBCARDCODWRKSTREAM(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CPRBCARDCODWRKSTREAM)

// Field/Param Data
	//{{AFX_FIELD(CPRBCARDCODWRKSTREAM, CRecordset)
	CString	m_NBRSITES;
	CString	m_CODWRKSTREAM;
	CString	m_TESTERFAMILY;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPRBCARDCODWRKSTREAM)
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

#endif // !defined(AFX_PRBCARDCODWRKSTREAM_H__E1FB3721_AF92_11D4_A15C_0050DADEE373__INCLUDED_)
