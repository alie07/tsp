// FeLotWafMap.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "FeLotWafMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFeLotWafMap

IMPLEMENT_DYNAMIC(CFeLotWafMap, CRecordset)

CFeLotWafMap::CFeLotWafMap(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CFeLotWafMap)
	m_NOPRB = _T("");
	m_CODSITE = _T("");
	m_WAFID = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_SCRIBEID = _T("");
	m_PRBRESVALID_YN = _T("");
	m_TSTTIME = _T("");
	m_SENDTOACME_YN = _T("");
	m_OVERTRAVEL= _T("");
	m_nFields = 10;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CFeLotWafMap::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CFeLotWafMap::GetDefaultSQL()
{
	return _T("[ATPG].[FELOTWAFMAP]");
}

void CFeLotWafMap::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CFeLotWafMap)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOPRB]"), m_NOPRB);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[WAFID]"), m_WAFID);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[SCRIBEID]"), m_SCRIBEID);
	RFX_Text(pFX, _T("[PRBRESVALID_YN]"), m_PRBRESVALID_YN);
	RFX_Text(pFX, _T("[TSTTIME]"), m_TSTTIME);
	RFX_Date(pFX, _T("[DATEDONE]"), m_DATEDONE);
	RFX_Text(pFX, _T("[SENDTOACME_YN]"), m_SENDTOACME_YN);
	RFX_Text(pFX, _T("[OVERTRAVEL]"), m_OVERTRAVEL);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CFeLotWafMap diagnostics

#ifdef _DEBUG
void CFeLotWafMap::AssertValid() const
{
	CRecordset::AssertValid();
}

void CFeLotWafMap::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
