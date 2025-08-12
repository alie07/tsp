#if !defined(AFX_TSTSTATION_H__951555B1_5B43_11D5_8532_0050DA414D46__INCLUDED_)
#define AFX_TSTSTATION_H__951555B1_5B43_11D5_8532_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TstStation.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTstStation recordset

class CTstStation : public CRecordset
{
public:
	CTstStation(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CTstStation)

// Field/Param Data
	//{{AFX_FIELD(CTstStation, CRecordset)
	CString	m_STATIONNAM;
	CString	m_TESTERNAM;
	CString	m_CODSITE;
	CString	m_SLAVETESTERNAM;
	CString	m_PROBERNAM;
	CString	m_SENDTOMASTER_YN;
	CString	m_CURNOPRB;
	CString	m_CURSTATUS;
	CString	m_RANKALLOC;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTstStation)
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

#endif // !defined(AFX_TSTSTATION_H__951555B1_5B43_11D5_8532_0050DA414D46__INCLUDED_)
