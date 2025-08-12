#if !defined(AFX_PROBER_H__C2934387_8211_4A54_BA73_76ABFA7FF4C5__INCLUDED_)
#define AFX_PROBER_H__C2934387_8211_4A54_BA73_76ABFA7FF4C5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Prober.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CProber recordset

class CProber : public CRecordset
{
public:
	CProber(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CProber)

// Field/Param Data
	//{{AFX_FIELD(CProber, CRecordset)
	CString	m_CODSITE;
	CString	m_PROBERNAM;
	CString	m_EG_VERSION;
	CString	m_PROBERTYP;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProber)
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

#endif // !defined(AFX_PROBER_H__C2934387_8211_4A54_BA73_76ABFA7FF4C5__INCLUDED_)
