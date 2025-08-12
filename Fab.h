#if !defined(AFX_FAB_H__4C42A86E_3203_4606_9E32_C8196E96D337__INCLUDED_)
#define AFX_FAB_H__4C42A86E_3203_4606_9E32_C8196E96D337__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Fab.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFab recordset

class CFab : public CRecordset
{
public:
	CFab(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CFab)

// Field/Param Data
	//{{AFX_FIELD(CFab, CRecordset)
	CString	m_NOFAB;
	CString	m_WAFSIZE;
	CString	m_REMARK;
	CString	m_FABNAM;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFab)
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

#endif // !defined(AFX_FAB_H__4C42A86E_3203_4606_9E32_C8196E96D337__INCLUDED_)
