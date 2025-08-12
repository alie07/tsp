// SetupSkippedDiceLst.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "SetupSkippedDiceLst.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSetupSkippedDiceLst

IMPLEMENT_DYNAMIC(CSetupSkippedDiceLst, CRecordset)

CSetupSkippedDiceLst::CSetupSkippedDiceLst(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CSetupSkippedDiceLst)
	m_NOSETUP = _T("");
	m_CODSITE = _T("");
	m_XPOS = _T("");
	m_YPOS = _T("");
	m_nFields = 4;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CSetupSkippedDiceLst::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CSetupSkippedDiceLst::GetDefaultSQL()
{
	return _T("[ATPG].[SETUPSKIPPEDDICELST]");
}

void CSetupSkippedDiceLst::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CSetupSkippedDiceLst)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOSETUP]"), m_NOSETUP);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[XPOS]"), m_XPOS);
	RFX_Text(pFX, _T("[YPOS]"), m_YPOS);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CSetupSkippedDiceLst diagnostics

#ifdef _DEBUG
void CSetupSkippedDiceLst::AssertValid() const
{
	CRecordset::AssertValid();
}

void CSetupSkippedDiceLst::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
