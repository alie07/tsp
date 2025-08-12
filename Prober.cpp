// Prober.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Prober.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProber

IMPLEMENT_DYNAMIC(CProber, CRecordset)

CProber::CProber(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CProber)
	m_CODSITE = _T("");
	m_PROBERNAM = _T("");
	m_EG_VERSION = _T("");
	m_PROBERTYP = _T("");
	m_nFields = 4;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CProber::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CProber::GetDefaultSQL()
{
	return _T("[ATPG].[PROBER]");
}

void CProber::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CProber)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[PROBERNAM]"), m_PROBERNAM);
	RFX_Text(pFX, _T("[EG_VERSION]"), m_EG_VERSION);
	RFX_Text(pFX, _T("[PROBERTYP]"), m_PROBERTYP);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CProber diagnostics

#ifdef _DEBUG
void CProber::AssertValid() const
{
	CRecordset::AssertValid();
}

void CProber::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
