// AlarmBin.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "AlarmBin.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAlarmBin

IMPLEMENT_DYNAMIC(CAlarmBin, CRecordset)

CAlarmBin::CAlarmBin(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CAlarmBin)
	m_NOPRBCONFIG = _T("");
	m_CODSITE = _T("");
	m_BINALARM = _T("");
	m_MAXFAIL = _T("");
	m_ALARMTYPE = _T("");
	m_CONSECUTIF_YN = _T("");
	m_ALARMMESS = _T("");
	m_nFields = 7;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CAlarmBin::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CAlarmBin::GetDefaultSQL()
{
	return _T("[ATPG].[ALARMBIN]");
}

void CAlarmBin::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CAlarmBin)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOPRBCONFIG]"), m_NOPRBCONFIG);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[BINALARM]"), m_BINALARM);
	RFX_Text(pFX, _T("[MAXFAIL]"), m_MAXFAIL);
	RFX_Text(pFX, _T("[ALARMTYPE]"), m_ALARMTYPE);
	RFX_Text(pFX, _T("[CONSECUTIF_YN]"), m_CONSECUTIF_YN);
	RFX_Text(pFX, _T("[ALARMMESS]"), m_ALARMMESS);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CAlarmBin diagnostics

#ifdef _DEBUG
void CAlarmBin::AssertValid() const
{
	CRecordset::AssertValid();
}

void CAlarmBin::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
