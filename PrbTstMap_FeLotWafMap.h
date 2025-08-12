#if !defined(AFX_PRBTSTMAP_FELOTWAFMAP_H__55928074_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
#define AFX_PRBTSTMAP_FELOTWAFMAP_H__55928074_AABE_11D4_A15A_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrbTstMap_FeLotWafMap.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CPrbTstMap_FeLotWafMap recordset

class CPrbTstMap_FeLotWafMap : public CRecordset
{
public:
	CPrbTstMap_FeLotWafMap(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CPrbTstMap_FeLotWafMap)

// Field/Param Data
	//{{AFX_FIELD(CPrbTstMap_FeLotWafMap, CRecordset)
	CString	m_FELOTWAFMAP_NOPRB;
	CString	m_FELOTWAFMAP_CODSITE;
	CString	m_WAFID;
	CString	m_FELOTWAFMAP_SENDTOMASTER_YN;
	CString	m_SCRIBEID;
	CString	m_PRBRESVALID_YN;
	CString	m_FELOTWAFMAP_TSTTIME;
	CString	m_FELOTID;
	CString	m_PRODID;
	CString	m_PRODCOD;
	CString	m_SPLITPRB;
	CString	m_PRBTYPE;
	CString	m_PRBTSTMAP_NOPRB;
	CString	m_PRBTSTMAP_CODSITE;
	CString	m_PRBTSTMAP_SENDTOMASTER_YN;
	CTime	m_DATESEND;
	CTime	m_DATEPRB;
	CTime	m_DATEINSP;
	CString	m_INPROGRESS_YN;
	CString	m_NOSTATION;
	CString	m_PROBERNAM;
	CString	m_NOSETUP;
	CString	m_PROGNAM;
	CString	m_TESTERNAM;
	CString	m_PRBCARDNAM;
	CString	m_PRBCARDNO;
	CString	m_LDBDNAM;
	CString	m_TSPVERS;
	CString	m_TPGVERS;
	CString	m_OPERATOR;
	CString	m_PRBTSTMAP_TSTTIME;
	CString	m_LIMIDDFRST;
	CString	m_LIMIDDSTDY;
	CTime	m_DATEDONE;
	CString	m_NBRWAFSTART;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrbTstMap_FeLotWafMap)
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

#endif // !defined(AFX_PRBTSTMAP_FELOTWAFMAP_H__55928074_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
