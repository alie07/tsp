#if !defined(AFX_DUAL_H__A3630912_AB79_11D4_A15B_0050DADEE373__INCLUDED_)
#define AFX_DUAL_H__A3630912_AB79_11D4_A15B_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dual.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDual recordset

class CDual : public CRecordset
{
public:
	CDual(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CDual)

// Field/Param Data
	//{{AFX_FIELD(CDual, CRecordset)
	double	m_C;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDual)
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

#endif // !defined(AFX_DUAL_H__A3630912_AB79_11D4_A15B_0050DADEE373__INCLUDED_)
