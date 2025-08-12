#if !defined(AFX_PRBCARDFAMILY_H__2ED9FFB1_2753_11D5_ADD7_0050DA414D46__INCLUDED_)
#define AFX_PRBCARDFAMILY_H__2ED9FFB1_2753_11D5_ADD7_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrbCardFamily.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPrbCardFamily recordset

class CPrbCardFamily : public CRecordset
{
public:
	CPrbCardFamily(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CPrbCardFamily)

// Field/Param Data
	//{{AFX_FIELD(CPrbCardFamily, CRecordset)
	CString	m_PRBCARDNAM;
	CString	m_FLATPOS;
	CString	m_NBRSITES;
	CString	m_TESTERFAMILY;
	CString	m_TESTERTYPNAM;
	CString	m_PRBCARDCONF;
	CString	m_SCRAMBNAM;
	CString	m_PRBCARDID;
	CString	m_PADSETTOUSE;
	CString	m_CLEANINGMETHOD;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrbCardFamily)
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

#endif // !defined(AFX_PRBCARDFAMILY_H__2ED9FFB1_2753_11D5_ADD7_0050DA414D46__INCLUDED_)
