// PrbMarkInsp.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "PrbMarkInsp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrbMarkInsp

IMPLEMENT_DYNAMIC(CPrbMarkInsp, CRecordset)

CPrbMarkInsp::CPrbMarkInsp(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CPrbMarkInsp)
	m_NOSETUP = _T("");
	m_CODSITE = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_XPMIIND = _T("");
	m_YPMIIND = _T("");
	m_nFields = 5;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CPrbMarkInsp::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CPrbMarkInsp::GetDefaultSQL()
{
	return _T("[ATPG].[PRBMARKINSP]");
}

void CPrbMarkInsp::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CPrbMarkInsp)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOSETUP]"), m_NOSETUP);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[XPMIIND]"), m_XPMIIND);
	RFX_Text(pFX, _T("[YPMIIND]"), m_YPMIIND);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CPrbMarkInsp diagnostics

#ifdef _DEBUG
void CPrbMarkInsp::AssertValid() const
{
	CRecordset::AssertValid();
}

void CPrbMarkInsp::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
