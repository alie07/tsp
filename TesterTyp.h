#if !defined(AFX_TESTERTYP_H__F666D631_FBC1_11D4_A166_0050DADEE373__INCLUDED_)
#define AFX_TESTERTYP_H__F666D631_FBC1_11D4_A166_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TesterTyp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTesterTyp recordset

class CTesterTyp : public CRecordset
{
public:
	CTesterTyp(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CTesterTyp)

// Field/Param Data
	//{{AFX_FIELD(CTesterTyp, CRecordset)
	CString	m_TESTERTYPNAM;
	CString	m_TESTERFAMILY;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTesterTyp)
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

#endif // !defined(AFX_TESTERTYP_H__F666D631_FBC1_11D4_A166_0050DADEE373__INCLUDED_)
