// ProbConfig.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "ProbConfig.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProbConfig

IMPLEMENT_DYNAMIC(CProbConfig, CRecordset)

CProbConfig::CProbConfig(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CProbConfig)
	m_PRODID = _T("");
	m_PRODCOD = _T("");
	m_PRBTYPE = _T("");
	m_CODSITE = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_PRBCARDNAM = _T("");
	m_LDBDNAM = _T("");
	m_NBRDIEWAF = _T("");
	m_CONSOPENPERSITE = _T("");
	m_CONSOPENGLOBAL = _T("");
	m_CONSFAILPERSITE = _T("");
	m_CONSFAILGLOBAL = _T("");
	m_DIFFMAXPERSITE = _T("");
	m_NBRFAILALARM = _T("");
	m_AVGLOTMIN = _T("");
	m_MAXOPEN = _T("");
	m_MAXSHORT = _T("");
	m_MAXLEAK = _T("");
	m_MAXRETENTION = _T("");
	m_ALARMBIN1NO = _T("");
	m_ALARMBIN2NO = _T("");
	m_ALARMBIN3NO = _T("");
	m_ALARMBIN1MAX = _T("");
	m_ALARMBIN2MAX = _T("");
	m_ALARMBIN3MAX = _T("");
	m_VISINSPTODO_YN = _T("");
	m_LIMTHREEWAF = _T("");
	m_NOFAB = _T("");
	m_NOPRBCONFIG = _T("");
	m_nFields = 29;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CProbConfig::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CProbConfig::GetDefaultSQL()
{
	return _T("[ATPG].[PRBCONFIG]");
}

void CProbConfig::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CProbConfig)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[PRODID]"), m_PRODID);
	RFX_Text(pFX, _T("[PRODCOD]"), m_PRODCOD);
	RFX_Text(pFX, _T("[PRBTYPE]"), m_PRBTYPE);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[PRBCARDNAM]"), m_PRBCARDNAM);
	RFX_Text(pFX, _T("[LDBDNAM]"), m_LDBDNAM);
	RFX_Text(pFX, _T("[NBRDIEWAF]"), m_NBRDIEWAF);
	RFX_Text(pFX, _T("[CONSOPENPERSITE]"), m_CONSOPENPERSITE);
	RFX_Text(pFX, _T("[CONSOPENGLOBAL]"), m_CONSOPENGLOBAL);
	RFX_Text(pFX, _T("[CONSFAILPERSITE]"), m_CONSFAILPERSITE);
	RFX_Text(pFX, _T("[CONSFAILGLOBAL]"), m_CONSFAILGLOBAL);
	RFX_Text(pFX, _T("[DIFFMAXPERSITE]"), m_DIFFMAXPERSITE);
	RFX_Text(pFX, _T("[NBRFAILALARM]"), m_NBRFAILALARM);
	RFX_Text(pFX, _T("[AVGLOTMIN]"), m_AVGLOTMIN);
	RFX_Text(pFX, _T("[MAXOPEN]"), m_MAXOPEN);
	RFX_Text(pFX, _T("[MAXSHORT]"), m_MAXSHORT);
	RFX_Text(pFX, _T("[MAXLEAK]"), m_MAXLEAK);
	RFX_Text(pFX, _T("[MAXRETENTION]"), m_MAXRETENTION);
	RFX_Text(pFX, _T("[ALARMBIN1NO]"), m_ALARMBIN1NO);
	RFX_Text(pFX, _T("[ALARMBIN2NO]"), m_ALARMBIN2NO);
	RFX_Text(pFX, _T("[ALARMBIN3NO]"), m_ALARMBIN3NO);
	RFX_Text(pFX, _T("[ALARMBIN1MAX]"), m_ALARMBIN1MAX);
	RFX_Text(pFX, _T("[ALARMBIN2MAX]"), m_ALARMBIN2MAX);
	RFX_Text(pFX, _T("[ALARMBIN3MAX]"), m_ALARMBIN3MAX);
	RFX_Text(pFX, _T("[VISINSPTODO_YN]"), m_VISINSPTODO_YN);
	RFX_Text(pFX, _T("[LIMTHREEWAF]"), m_LIMTHREEWAF);
	RFX_Text(pFX, _T("[NOFAB]"), m_NOFAB);
	RFX_Text(pFX, _T("[NOPRBCONFIG]"), m_NOPRBCONFIG);
	
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CProbConfig diagnostics

#ifdef _DEBUG
void CProbConfig::AssertValid() const
{
	CRecordset::AssertValid();
}

void CProbConfig::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
