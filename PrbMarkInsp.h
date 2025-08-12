#if !defined(AFX_PRBMARKINSP_H__D3926E20_B71C_11D5_8549_0050DA414D46__INCLUDED_)
#define AFX_PRBMARKINSP_H__D3926E20_B71C_11D5_8549_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrbMarkInsp.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CPrbMarkInsp recordset

class CPrbMarkInsp : public CRecordset
{
public:
	CPrbMarkInsp(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CPrbMarkInsp)

// Field/Param Data
	//{{AFX_FIELD(CPrbMarkInsp, CRecordset)
	CString	m_NOSETUP;
	CString	m_CODSITE;
	CString	m_SENDTOMASTER_YN;
	CString	m_XPMIIND;
	CString	m_YPMIIND;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrbMarkInsp)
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

#endif // !defined(AFX_PRBMARKINSP_H__D3926E20_B71C_11D5_8549_0050DA414D46__INCLUDED_)
