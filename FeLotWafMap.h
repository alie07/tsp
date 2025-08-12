#if !defined(AFX_FELOTWAFMAP_H__55928073_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
#define AFX_FELOTWAFMAP_H__55928073_AABE_11D4_A15A_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FeLotWafMap.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CFeLotWafMap recordset

class CFeLotWafMap : public CRecordset
{
public:
	CFeLotWafMap(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CFeLotWafMap)

// Field/Param Data
	//{{AFX_FIELD(CFeLotWafMap, CRecordset)
	CString	m_NOPRB;
	CString	m_CODSITE;
	CString	m_WAFID;
	CString	m_SENDTOMASTER_YN;
	CString	m_SCRIBEID;
	CString	m_PRBRESVALID_YN;
	CString	m_TSTTIME;
	CTime	m_DATEDONE;
	CString	m_SENDTOACME_YN;
	CString m_OVERTRAVEL;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFeLotWafMap)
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

#endif // !defined(AFX_FELOTWAFMAP_H__55928073_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
