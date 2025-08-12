// PRBCARDCODWRKSTREAM.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "PRBCARDCODWRKSTREAM.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPRBCARDCODWRKSTREAM

IMPLEMENT_DYNAMIC(CPRBCARDCODWRKSTREAM, CRecordset)

CPRBCARDCODWRKSTREAM::CPRBCARDCODWRKSTREAM(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CPRBCARDCODWRKSTREAM)
	m_NBRSITES = _T("");
	m_CODWRKSTREAM = _T("");
	m_TESTERFAMILY = _T("");
	m_nFields = 3;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CPRBCARDCODWRKSTREAM::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CPRBCARDCODWRKSTREAM::GetDefaultSQL()
{
	return _T("[ATPG].[PRBCARDCODWRKSTREAM]");
}

void CPRBCARDCODWRKSTREAM::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CPRBCARDCODWRKSTREAM)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NBRSITES]"), m_NBRSITES);
	RFX_Text(pFX, _T("[CODWRKSTREAM]"), m_CODWRKSTREAM);
	RFX_Text(pFX, _T("[TESTERFAMILY]"), m_TESTERFAMILY);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CPRBCARDCODWRKSTREAM diagnostics

#ifdef _DEBUG
void CPRBCARDCODWRKSTREAM::AssertValid() const
{
	CRecordset::AssertValid();
}

void CPRBCARDCODWRKSTREAM::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
