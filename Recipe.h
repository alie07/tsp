#if !defined(AFX_RECIPE_H__0DD86466_0415_4791_A5CF_FE054085FA6E__INCLUDED_)
#define AFX_RECIPE_H__0DD86466_0415_4791_A5CF_FE054085FA6E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Recipe.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRecipe recordset

class CRecipe : public CRecordset
{
public:
	CRecipe(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CRecipe)

// Field/Param Data
	//{{AFX_FIELD(CRecipe, CRecordset)
	CString	m_CODSITE;
	int	m_NORECIPE;
	int	m_XPOS;
	int	m_YPOS;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRecipe)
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

#endif // !defined(AFX_RECIPE_H__0DD86466_0415_4791_A5CF_FE054085FA6E__INCLUDED_)
