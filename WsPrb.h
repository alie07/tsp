#if !defined(AFX_WSPRB_H__13F91F30_16E7_11D5_ADD2_0050DA414D46__INCLUDED_)
#define AFX_WSPRB_H__13F91F30_16E7_11D5_ADD2_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WsPrb.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWsPrb recordset

class CWsPrb : public CRecordset
{
public:
	CWsPrb(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CWsPrb)

// Field/Param Data
	//{{AFX_FIELD(CWsPrb, CRecordset)
	CString	m_NOWSPRB;
	CString	m_ALARMBIN1MAX;
	CString	m_ALARMBIN1NO;
	CString	m_ALARMBIN2MAX;
	CString	m_ALARMBIN2NO;
	CString	m_ALARMBIN3MAX;
	CString	m_ALARMBIN3NO;
	CString	m_CONSFAILGLOBAL;
	CString	m_CONSFAILPERSITE;
	CString	m_CONSOPENGLOBAL;
	CString	m_CONSOPENPERSITE;
	CString	m_DIFFMAXPERSITE;
	CString	m_ENGIMOD_YN;
	CString	m_FELOTID;
	CString	m_FLAGWS_YN;
	CString	m_FULLPROGNAM;
	CString	m_LDBDNAM;
	CString	m_LDBDNO;
	CString	m_MAXLEAK;
	CString	m_MAXOPEN;
	CString	m_MAXRETENTION;
	CString	m_MAXSHORT;
	CString	m_NBRCTRL;
	CString	m_NBRDIEWAF;
	CString	m_NBRSITES;
	CString	m_NBRTESTER;
	CString	m_NBRWAFSYNTH;
	CString	m_NOFAB;
	CString	m_NOSETUP;
	CString	m_OPERATOR;
	CString	m_PRBCARDNAM;
	CString	m_PRBCARDNO;
	CString	m_PRBTYPE;
	CString	m_PRODCOD;
	CString	m_PRODID;
	CTime	m_WSDATE;
	CString	m_WSLOTID;
	CString	m_YLDMIN;
	CString	m_CABLENAM;
	CString	m_CABLENO;
	CString	m_SLAVELDBDNO;
	CString m_TABNUMBER;
	CString m_TSTPROGPARAM;
	CString m_PMIMETHOD;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWsPrb)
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

#endif // !defined(AFX_WSPRB_H__13F91F30_16E7_11D5_ADD2_0050DA414D46__INCLUDED_)
