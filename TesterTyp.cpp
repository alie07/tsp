// TesterTyp.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "TesterTyp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTesterTyp

IMPLEMENT_DYNAMIC(CTesterTyp, CRecordset)

CTesterTyp::CTesterTyp(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CTesterTyp)
	m_TESTERTYPNAM = _T("");
	m_TESTERFAMILY = _T("");
	m_nFields = 2;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CTesterTyp::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CTesterTyp::GetDefaultSQL()
{
	return _T("[ATPG].[TESTERTYP]");
}

void CTesterTyp::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CTesterTyp)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[TESTERTYPNAM]"), m_TESTERTYPNAM);
	RFX_Text(pFX, _T("[TESTERFAMILY]"), m_TESTERFAMILY);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CTesterTyp diagnostics

#ifdef _DEBUG
void CTesterTyp::AssertValid() const
{
	CRecordset::AssertValid();
}

void CTesterTyp::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
