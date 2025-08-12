#if !defined(AFX_MAPCOD_H__56B07371_5DA8_11D6_858E_0050DA414D46__INCLUDED_)
#define AFX_MAPCOD_H__56B07371_5DA8_11D6_858E_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MapCod.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CMapCod recordset

class CMapCod : public CRecordset
{
public:
	CMapCod(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CMapCod)

// Field/Param Data
	//{{AFX_FIELD(CMapCod, CRecordset)
	CString	m_NOPRB;
	CString	m_CODSITE;
	CString	m_SENDTOMASTER_YN;
	CString	m_IND;
	CString	m_TEXT;
	CString	m_UNIT;
	CString	m_NBRGRP;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMapCod)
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

#endif // !defined(AFX_MAPCOD_H__56B07371_5DA8_11D6_858E_0050DA414D46__INCLUDED_)
