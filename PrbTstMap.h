#if !defined(AFX_PRBTSTMAP_H__55928071_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
#define AFX_PRBTSTMAP_H__55928071_AABE_11D4_A15A_0050DADEE373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrbTstMap.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CPrbTstMap recordset

class CPrbTstMap : public CRecordset
{
public:
	CPrbTstMap(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CPrbTstMap)

// Field/Param Data
	//{{AFX_FIELD(CPrbTstMap, CRecordset)
	CString	m_FELOTID;
	CString	m_PRODID;
	CString	m_PRODCOD;
	CString	m_PRBTYPE;
	CString	m_NOPRB;
	CString	m_CODSITE;
	CString	m_SENDTOMASTER_YN;
	CTime	m_DATESEND;
	CTime	m_DATEPRB;
	CTime	m_DATEINSP;
	CString	m_INPROGRESS_YN;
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
	CString	m_TSTTIME;
	CString	m_LIMIDDFRST;
	CString	m_LIMIDDSTDY;
	CString	m_NBRWAFSTART;
	CString	m_NOWSPRB;
	CString	m_SLAVETESTERNAME;
	CString	m_OCRENAB_YN;
	CString	m_PMIENAB_YN;
	CString	m_CABLENAM;
	CString	m_CABLENO;
	CString	m_LDBDNO;
	CString	m_NBRSITES;
	CString	m_SLAVELDBDNO;
	CString	m_STATIONNAM;
	CString	m_COMMENTAIRE;
	CString m_TABNUMBER;
	CString m_FIRSTDIEOFFSET;
	CString m_PRBPARAM;
	CString m_TSTPROGPARAM;
	CString m_ENGIMOD_YN;

	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrbTstMap)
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

#endif // !defined(AFX_PRBTSTMAP_H__55928071_AABE_11D4_A15A_0050DADEE373__INCLUDED_)
