#if !defined(AFX_SETUPPRB_H__A0CEBDA1_B663_11D5_8547_0050DA414D46__INCLUDED_)
#define AFX_SETUPPRB_H__A0CEBDA1_B663_11D5_8547_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SetupPrb.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CSetupPrb recordset

class CSetupPrb : public CRecordset
{
public:
	CSetupPrb(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CSetupPrb)

// Field/Param Data
	//{{AFX_FIELD(CSetupPrb, CRecordset)
	CString	m_ALIGIMG;
	CString	m_CHKSUMALIG;
	CString	m_CHKSUMIDI;
	CString	m_CHKSUMOCR;
	CString	m_CHKSUMPMI;
	CString	m_CHKSUMSETUP;
	CString	m_CODSITE;
	CTime	m_DATESETUP;
	CString	m_FLATPOS;
	CString	m_INKDOTINSPIMG;
	CString	m_NOFAB;
	CString	m_NOSETUP;
	CString	m_OCRIMG;
	CString	m_PMIIMG;
	CString	m_PROBERSETUPNAM;
	CString	m_SENDTOMASTER_YN;
	CString	m_SETUPIMG;
	CString	m_XCENTER;
	CString	m_XFIRST;
	CString	m_XSTEP;
	CString	m_YCENTER;
	CString	m_YFIRST;
	CString	m_YSTEP;
	CString	m_EG_VERSION;
	CString	m_RECIPE_YN;
	CString	m_PADSET;
	CString	m_CLEANINGMETHOD;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSetupPrb)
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

#endif // !defined(AFX_SETUPPRB_H__A0CEBDA1_B663_11D5_8547_0050DA414D46__INCLUDED_)
