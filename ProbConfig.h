#if !defined(AFX_PROBCONFIG_H__55928077_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
#define AFX_PROBCONFIG_H__55928077_AABE_11D4_A15A_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ProbConfig.h : header file
//
#include <afxdb.h>
/////////////////////////////////////////////////////////////////////////////
// CProbConfig recordset

class CProbConfig : public CRecordset
{
public:
	CProbConfig(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CProbConfig)

// Field/Param Data
	//{{AFX_FIELD(CProbConfig, CRecordset)
	CString	m_PRODID;
	CString	m_PRODCOD;
	CString	m_PRBTYPE;
	CString	m_CODSITE;
	CString	m_SENDTOMASTER_YN;
	CString	m_PRBCARDNAM;
	CString	m_LDBDNAM;
	CString	m_NBRDIEWAF;
	CString	m_CONSOPENPERSITE;
	CString	m_CONSOPENGLOBAL;
	CString	m_CONSFAILPERSITE;
	CString	m_CONSFAILGLOBAL;
	CString	m_DIFFMAXPERSITE;
	CString	m_NBRFAILALARM;
	CString	m_AVGLOTMIN;
	CString	m_MAXOPEN;
	CString	m_MAXSHORT;
	CString	m_MAXLEAK;
	CString	m_MAXRETENTION;
	CString	m_ALARMBIN1NO;
	CString	m_ALARMBIN2NO;
	CString	m_ALARMBIN3NO;
	CString	m_ALARMBIN1MAX;
	CString	m_ALARMBIN2MAX;
	CString	m_ALARMBIN3MAX;
	CString	m_VISINSPTODO_YN;
	CString	m_LIMTHREEWAF;
	CString	m_NOFAB;
	CString m_NOPRBCONFIG;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProbConfig)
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

#endif // !defined(AFX_PROBCONFIG_H__55928077_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
