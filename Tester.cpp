// Tester.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Tester.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTester

IMPLEMENT_DYNAMIC(CTester, CRecordset)

CTester::CTester(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CTester)
	m_TESTERNAM = _T("");
	m_TESTERTYPNAM = _T("");
	m_CODSITE = _T("");
	m_nFields = 3;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CTester::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CTester::GetDefaultSQL()
{
	return _T("[ATPG].[TESTER]");
}

void CTester::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CTester)
	pFX->SetFieldType(CFieldExchange::outputColumn);									
	RFX_Text(pFX, _T("[TESTERNAM]"), m_TESTERNAM);										
	RFX_Text(pFX, _T("[TESTERTYPNAM]"), m_TESTERTYPNAM);												
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);												
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CTester diagnostics

#ifdef _DEBUG
void CTester::AssertValid() const
{
	CRecordset::AssertValid();
}

void CTester::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
