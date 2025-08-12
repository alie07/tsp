// Dual.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Dual.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDual

IMPLEMENT_DYNAMIC(CDual, CRecordset)

CDual::CDual(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CDual)
	m_C = 0.0;
	m_nFields = 1;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CDual::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CDual::GetDefaultSQL()
{
	return _T("[SYS].[DUAL]");
}

void CDual::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CDual)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Double(pFX, _T("[C]"), m_C);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CDual diagnostics

#ifdef _DEBUG
void CDual::AssertValid() const
{
	CRecordset::AssertValid();
}

void CDual::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
