#if !defined(AFX_PWD_H__EF9F0BF1_19E8_11D5_ADD2_0050DA414D46__INCLUDED_)
#define AFX_PWD_H__EF9F0BF1_19E8_11D5_ADD2_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Pwd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPwd recordset

class CPwd : public CRecordset
{
public:
	CPwd(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CPwd)

// Field/Param Data
	//{{AFX_FIELD(CPwd, CRecordset)
	CString	m_ENGIPWD;
	CString	m_PRODSUSPWD;
	CString	m_SUPERVISORPWD;
	CString	m_DBAPWD;
	CString	m_CURRCODSITE;
	CString	m_LANG;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPwd)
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

#endif // !defined(AFX_PWD_H__EF9F0BF1_19E8_11D5_ADD2_0050DA414D46__INCLUDED_)
