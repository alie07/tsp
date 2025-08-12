#if !defined(AFX_SETUPRECIPE_H__C23BAD78_6DAD_47FF_830A_F3D1012A1A4C__INCLUDED_)
#define AFX_SETUPRECIPE_H__C23BAD78_6DAD_47FF_830A_F3D1012A1A4C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SetupRecipe.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSetupRecipe recordset

class CSetupRecipe : public CRecordset
{
public:
	CSetupRecipe(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CSetupRecipe)

// Field/Param Data
	//{{AFX_FIELD(CSetupRecipe, CRecordset)
	CString	m_CODSITE;
	CString	m_NOSETUP;
	int	m_NORECIPE;
	CString	m_PRODUCTION_YN;
	CString	m_RANK;
	CString	m_NOMRECIPE;
	CString	m_SENDTOMASTER_YN;
	CString	m_PRBCARDCONF;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSetupRecipe)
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

#endif // !defined(AFX_SETUPRECIPE_H__C23BAD78_6DAD_47FF_830A_F3D1012A1A4C__INCLUDED_)
