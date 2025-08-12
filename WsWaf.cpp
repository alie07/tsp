// WsWaf.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "WsWaf.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWsWaf

IMPLEMENT_DYNAMIC(CWsWaf, CRecordset)

CWsWaf::CWsWaf(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CWsWaf)
	m_NOWSPRB = _T("");
	m_WAFID = _T("");
	m_PRBSESSSTART_YN = _T("");
	m_WAFSEL_YN = _T("");
	m_nFields = 4;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CWsWaf::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CWsWaf::GetDefaultSQL()
{
	return _T("[ATPG].[WSWAF]");
}

void CWsWaf::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CWsWaf)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOWSPRB]"), m_NOWSPRB);
	RFX_Text(pFX, _T("[WAFID]"), m_WAFID);
	RFX_Text(pFX, _T("[PRBSESSSTART_YN]"), m_PRBSESSSTART_YN);
	RFX_Text(pFX, _T("[WAFSEL_YN]"), m_WAFSEL_YN);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CWsWaf diagnostics

#ifdef _DEBUG
void CWsWaf::AssertValid() const
{
	CRecordset::AssertValid();
}

void CWsWaf::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
