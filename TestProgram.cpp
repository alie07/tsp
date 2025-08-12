// TestProgram.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "TestProgram.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTestProgram

IMPLEMENT_DYNAMIC(CTestProgram, CRecordset)

CTestProgram::CTestProgram(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CTestProgram)
	m_PRBTYPE = _T("");
	m_PRODCOD = _T("");
	m_PRODID = _T("");
	m_PROGNAM = _T("");
	m_NBRTESTER = _T("");
	m_PRBOPTDISKNO = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_TESTERFAMILY = _T("");
	m_NBRCTRL = _T("");
	m_NBRSITES = _T("");
	m_TESTERTYPNAM = _T("");
	m_CABLENAM = _T("");
	m_PRGROOTDIR = _T("");
	m_nFields = 14;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CTestProgram::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CTestProgram::GetDefaultSQL()
{
	return _T("[ATPG].[TSTPROGRAM]");
}

void CTestProgram::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CTestProgram)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Date(pFX, _T("[DATEREL]"), m_DATEREL);
	RFX_Text(pFX, _T("[PRBTYPE]"), m_PRBTYPE);
	RFX_Text(pFX, _T("[PRODCOD]"), m_PRODCOD);
	RFX_Text(pFX, _T("[PRODID]"), m_PRODID);
	RFX_Text(pFX, _T("[PROGNAM]"), m_PROGNAM);
	RFX_Text(pFX, _T("[NBRTESTER]"), m_NBRTESTER);
	RFX_Text(pFX, _T("[PRBOPTDISKNO]"), m_PRBOPTDISKNO);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[TESTERFAMILY]"), m_TESTERFAMILY);
	RFX_Text(pFX, _T("[NBRCTRL]"), m_NBRCTRL);
	RFX_Text(pFX, _T("[NBRSITES]"), m_NBRSITES);
	RFX_Text(pFX, _T("[TESTERTYPNAM]"), m_TESTERTYPNAM);
	RFX_Text(pFX, _T("[CABLENAM]"), m_CABLENAM);
	RFX_Text(pFX, _T("[PRGROOTDIR]"), m_PRGROOTDIR);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CTestProgram diagnostics

#ifdef _DEBUG
void CTestProgram::AssertValid() const
{
	CRecordset::AssertValid();
}

void CTestProgram::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
