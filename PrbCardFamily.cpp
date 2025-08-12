// PrbCardFamily.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "PrbCardFamily.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrbCardFamily

IMPLEMENT_DYNAMIC(CPrbCardFamily, CRecordset)

CPrbCardFamily::CPrbCardFamily(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CPrbCardFamily)
	m_PRBCARDNAM = _T("");
	m_FLATPOS = _T("");
	m_NBRSITES = _T("");
	m_TESTERFAMILY = _T("");
	m_TESTERTYPNAM = _T("");
	m_PRBCARDCONF = _T("");
	m_SCRAMBNAM = _T("");
	m_PRBCARDID = _T("");
	m_PADSETTOUSE = _T("");
	m_CLEANINGMETHOD = _T("");
	m_nFields = 10;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CPrbCardFamily::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CPrbCardFamily::GetDefaultSQL()
{
	return _T("[ATPG].[PRBCARDFAMILY]");
}

void CPrbCardFamily::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CPrbCardFamily)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[PRBCARDNAM]"), m_PRBCARDNAM);
	RFX_Text(pFX, _T("[FLATPOS]"), m_FLATPOS);
	RFX_Text(pFX, _T("[NBRSITES]"), m_NBRSITES);
	RFX_Text(pFX, _T("[TESTERFAMILY]"), m_TESTERFAMILY);
	RFX_Text(pFX, _T("[TESTERTYPNAM]"), m_TESTERTYPNAM);
	RFX_Text(pFX, _T("[PRBCARDCONF]"), m_PRBCARDCONF,1024,SQL_LONGVARCHAR);
	RFX_Text(pFX, _T("[SCRAMBNAM]"), m_SCRAMBNAM);
	RFX_Text(pFX, _T("[PRBCARDID]"), m_PRBCARDID);
	RFX_Text(pFX, _T("[PADSETTOUSE]"), m_PADSETTOUSE);
	RFX_Text(pFX, _T("[CLEANINGMETHOD]"), m_CLEANINGMETHOD);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CPrbCardFamily diagnostics

#ifdef _DEBUG
void CPrbCardFamily::AssertValid() const
{
	CRecordset::AssertValid();
}

void CPrbCardFamily::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
