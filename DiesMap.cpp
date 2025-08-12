// DiesMap.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "DiesMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDiesMap

IMPLEMENT_DYNAMIC(CDiesMap, CRecordset)

CDiesMap::CDiesMap(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CDiesMap)
	m_NOPRB = _T("");
	m_CODSITE = _T("");
	m_WAFID = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_SITENBR = _T("");
	m_XPOS = _T("");
	m_YPOS = _T("");
	m_BIN = _T("");
	m_IDDFRST = _T("");
	m_IDDSTDY = _T("");
	m_PARAM = _T("");
	m_nFields = 11;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CDiesMap::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CDiesMap::GetDefaultSQL()
{
	return _T("[ATPG].[DIESMAP]");
}

void CDiesMap::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CDiesMap)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOPRB]"), m_NOPRB);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[WAFID]"), m_WAFID);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[SITENBR]"), m_SITENBR);
	RFX_Text(pFX, _T("[XPOS]"), m_XPOS);
	RFX_Text(pFX, _T("[YPOS]"), m_YPOS);
	RFX_Text(pFX, _T("[BIN]"), m_BIN);
	RFX_Text(pFX, _T("[IDDFRST]"), m_IDDFRST);
	RFX_Text(pFX, _T("[IDDSTDY]"), m_IDDSTDY);
	RFX_Text(pFX, _T("[PARAM]"), m_PARAM,1024,SQL_LONGVARCHAR);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CDiesMap diagnostics

#ifdef _DEBUG
void CDiesMap::AssertValid() const
{
	CRecordset::AssertValid();
}

void CDiesMap::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
