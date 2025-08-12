// Fab.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Fab.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFab

IMPLEMENT_DYNAMIC(CFab, CRecordset)

CFab::CFab(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CFab)
	m_NOFAB = _T("");
	m_WAFSIZE = _T("");
	m_REMARK = _T("");
	m_FABNAM = _T("");
	m_nFields = 4;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CFab::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprbMS");
}

CString CFab::GetDefaultSQL()
{
	return _T("[ATPG].[FAB]");
}

void CFab::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CFab)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOFAB]"), m_NOFAB);
	RFX_Text(pFX, _T("[WAFSIZE]"), m_WAFSIZE);
	RFX_Text(pFX, _T("[REMARK]"), m_REMARK);
	RFX_Text(pFX, _T("[FABNAM]"), m_FABNAM);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CFab diagnostics

#ifdef _DEBUG
void CFab::AssertValid() const
{
	CRecordset::AssertValid();
}

void CFab::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
