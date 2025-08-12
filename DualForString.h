#if !defined(AFX_DUALFORSTRING_H__8CE88218_43CE_4A39_8B1E_0E4147349D19__INCLUDED_)
#define AFX_DUALFORSTRING_H__8CE88218_43CE_4A39_8B1E_0E4147349D19__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DualForString.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDualForString recordset

class CDualForString : public CRecordset
{
public:
	CDualForString(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CDualForString)

// Field/Param Data
	//{{AFX_FIELD(CDualForString, CRecordset)
	CTime	m_DUMMY;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDualForString)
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

#endif // !defined(AFX_DUALFORSTRING_H__8CE88218_43CE_4A39_8B1E_0E4147349D19__INCLUDED_)
