#if !defined(AFX_PRBCARD_H__E1FB3722_AF92_11D4_A15C_0050DADEE373__INCLUDED_)
#define AFX_PRBCARD_H__E1FB3722_AF92_11D4_A15C_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrbCard.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CPrbCard recordset

class CPrbCard : public CRecordset
{
public:
	CPrbCard(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CPrbCard)

// Field/Param Data
	//{{AFX_FIELD(CPrbCard, CRecordset)
	CString	m_CHKSUM;
	CString	m_CLEANUPFREQ;
	CString	m_CURRCOUNTTOUCH;
	CTime	m_DATECREATION;
	CString	m_MAXCOUNTTOUCH;
	CString	m_OVERTRAVEL;
	CString	m_PRBCARDID;
	CString	m_PRBCARDNO;
	CString	m_PRBCARDSUPPLIER;
	CString	m_PRBCARDTYP;
	CString	m_SENDTOIMS_YN;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrbCard)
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

#endif // !defined(AFX_PRBCARD_H__E1FB3722_AF92_11D4_A15C_0050DADEE373__INCLUDED_)
