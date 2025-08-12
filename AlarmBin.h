#if !defined(AFX_ALARMBIN_H__98766A2C_5CA9_4210_9CF7_0F1365FC6109__INCLUDED_)
#define AFX_ALARMBIN_H__98766A2C_5CA9_4210_9CF7_0F1365FC6109__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AlarmBin.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAlarmBin recordset

class CAlarmBin : public CRecordset
{
public:
	CAlarmBin(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CAlarmBin)

// Field/Param Data
	//{{AFX_FIELD(CAlarmBin, CRecordset)
	CString	m_NOPRBCONFIG;
	CString	m_CODSITE;
	CString	m_BINALARM;
	CString	m_MAXFAIL;
	CString	m_ALARMTYPE;
	CString	m_CONSECUTIF_YN;
	CString	m_ALARMMESS;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAlarmBin)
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

#endif // !defined(AFX_ALARMBIN_H__98766A2C_5CA9_4210_9CF7_0F1365FC6109__INCLUDED_)
