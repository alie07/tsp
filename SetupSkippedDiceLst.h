#if !defined(AFX_SETUPSKIPPEDDICELST_H__B3561257_8D44_4622_A0DA_1ACCF7E3F5C9__INCLUDED_)
#define AFX_SETUPSKIPPEDDICELST_H__B3561257_8D44_4622_A0DA_1ACCF7E3F5C9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SetupSkippedDiceLst.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSetupSkippedDiceLst recordset

class CSetupSkippedDiceLst : public CRecordset
{
public:
	CSetupSkippedDiceLst(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CSetupSkippedDiceLst)

// Field/Param Data
	//{{AFX_FIELD(CSetupSkippedDiceLst, CRecordset)
	CString	m_NOSETUP;
	CString	m_CODSITE;
	CString	m_XPOS;
	CString	m_YPOS;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSetupSkippedDiceLst)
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

#endif // !defined(AFX_SETUPSKIPPEDDICELST_H__B3561257_8D44_4622_A0DA_1ACCF7E3F5C9__INCLUDED_)
