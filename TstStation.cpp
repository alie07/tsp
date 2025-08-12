// TstStation.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "TstStation.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTstStation

IMPLEMENT_DYNAMIC(CTstStation, CRecordset)

CTstStation::CTstStation(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CTstStation)
	m_STATIONNAM = _T("");
	m_TESTERNAM = _T("");
	m_CODSITE = _T("");
	m_SLAVETESTERNAM = _T("");
	m_PROBERNAM = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_CURNOPRB = _T("");
	m_CURSTATUS = _T("");
	m_RANKALLOC = _T("");
	m_nFields = 9;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CTstStation::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CTstStation::GetDefaultSQL()
{
	return _T("[ATPG].[TSTSTATION]");
}

void CTstStation::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CTstStation)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[STATIONNAM]"), m_STATIONNAM);
	RFX_Text(pFX, _T("[TESTERNAM]"), m_TESTERNAM);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[SLAVETESTERNAM]"), m_SLAVETESTERNAM);
	RFX_Text(pFX, _T("[PROBERNAM]"), m_PROBERNAM);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[CURNOPRB]"), m_CURNOPRB);
	RFX_Text(pFX, _T("[CURSTATUS]"), m_CURSTATUS);
	RFX_Text(pFX, _T("[RANKALLOC]"), m_RANKALLOC);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CTstStation diagnostics

#ifdef _DEBUG
void CTstStation::AssertValid() const
{
	CRecordset::AssertValid();
}

void CTstStation::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
