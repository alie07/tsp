#if !defined(AFX_TESTPROGRAM_H__A3630913_AB79_11D4_A15B_0050DADEE373__INCLUDED_)
#define AFX_TESTPROGRAM_H__A3630913_AB79_11D4_A15B_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TestProgram.h : header file
//
#include <afxdb.h>
/////////////////////////////////////////////////////////////////////////////
// CTestProgram recordset

class CTestProgram : public CRecordset
{
public:
	CTestProgram(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CTestProgram)

// Field/Param Data
	//{{AFX_FIELD(CTestProgram, CRecordset)
	CTime	m_DATEREL;
	CString	m_PRBTYPE;
	CString	m_PRODCOD;
	CString	m_PRODID;
	CString	m_PROGNAM;
	CString	m_NBRTESTER;
	CString	m_PRBOPTDISKNO;
	CString	m_SENDTOMASTER_YN;
	CString	m_TESTERFAMILY;
	CString	m_NBRCTRL;
	CString	m_NBRSITES;
	CString	m_TESTERTYPNAM;
	CString	m_CABLENAM;
	CString	m_PRGROOTDIR;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTestProgram)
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

#endif // !defined(AFX_TESTPROGRAM_H__A3630913_AB79_11D4_A15B_0050DADEE373__INCLUDED_)
