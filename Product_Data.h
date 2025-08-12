#if !defined(AFX_PRODUCT_DATA_H__8F432C79_E49F_48DE_B13C_2BC25EE28EB5__INCLUDED_)
#define AFX_PRODUCT_DATA_H__8F432C79_E49F_48DE_B13C_2BC25EE28EB5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Product_Data.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CProduct_Data recordset

class CProduct_Data : public CRecordset
{
public:
	CProduct_Data(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CProduct_Data)

// Field/Param Data
	//{{AFX_FIELD(CProduct_Data, CRecordset)
	CString	m_PRODID;
	CString	m_PRODCOD;
	CString	m_DATA1;
	CString	m_DATA2;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProduct_Data)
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

#endif // !defined(AFX_PRODUCT_DATA_H__8F432C79_E49F_48DE_B13C_2BC25EE28EB5__INCLUDED_)
