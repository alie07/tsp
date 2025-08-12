// Pwd.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Pwd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPwd

IMPLEMENT_DYNAMIC(CPwd, CRecordset)

CPwd::CPwd(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CPwd)
	m_ENGIPWD = _T("");
	m_PRODSUSPWD = _T("");
	m_SUPERVISORPWD = _T("");
	m_DBAPWD = _T("");
	m_CURRCODSITE = _T("");
	m_LANG = _T("");
	m_nFields = 6;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CPwd::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CPwd::GetDefaultSQL()
{
	return _T("[ATPG].[EXPORTPRB]");
}

void CPwd::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CPwd)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[ENGIPWD]"), m_ENGIPWD);
	RFX_Text(pFX, _T("[PRODSUSPWD]"), m_PRODSUSPWD);
	RFX_Text(pFX, _T("[SUPERVISORPWD]"), m_SUPERVISORPWD);
	RFX_Text(pFX, _T("[DBAPWD]"), m_DBAPWD);
	RFX_Text(pFX, _T("[CURRCODSITE]"), m_CURRCODSITE);
	RFX_Text(pFX, _T("[LANG]"), m_LANG);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CPwd diagnostics

#ifdef _DEBUG
void CPwd::AssertValid() const
{
	CRecordset::AssertValid();
}

void CPwd::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
