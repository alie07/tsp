// ProbCardDefInfo.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "ProbCardDefInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProbCardDefInfo

IMPLEMENT_DYNAMIC(CProbCardDefInfo, CRecordset)

CProbCardDefInfo::CProbCardDefInfo(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CProbCardDefInfo)
	m_PRBCARDTYP = _T("");
	m_OVERTRAVEL = _T("");
	m_MAXCOUNTTOUCH = _T("");
	m_CLEANUPFREQ = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_nFields = 5;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CProbCardDefInfo::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CProbCardDefInfo::GetDefaultSQL()
{
	return _T("[ATPG].[PRBCARDDEFINFO]");
}

void CProbCardDefInfo::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CProbCardDefInfo)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[PRBCARDTYP]"), m_PRBCARDTYP);
	RFX_Text(pFX, _T("[OVERTRAVEL]"), m_OVERTRAVEL);
	RFX_Text(pFX, _T("[MAXCOUNTTOUCH]"), m_MAXCOUNTTOUCH);
	RFX_Text(pFX, _T("[CLEANUPFREQ]"), m_CLEANUPFREQ);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CProbCardDefInfo diagnostics

#ifdef _DEBUG
void CProbCardDefInfo::AssertValid() const
{
	CRecordset::AssertValid();
}

void CProbCardDefInfo::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
