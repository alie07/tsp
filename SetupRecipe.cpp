// SetupRecipe.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "SetupRecipe.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSetupRecipe

IMPLEMENT_DYNAMIC(CSetupRecipe, CRecordset)

CSetupRecipe::CSetupRecipe(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CSetupRecipe)
	m_CODSITE = _T("");
	m_NOSETUP = _T("");
	m_NORECIPE = 0;
	m_PRODUCTION_YN = _T("");
	m_RANK = _T("");
	m_NOMRECIPE = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_PRBCARDCONF = _T("");
	m_nFields = 8;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CSetupRecipe::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CSetupRecipe::GetDefaultSQL()
{
	return _T("[ATPG].[SETUPRECIPE]");
}

void CSetupRecipe::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CSetupRecipe)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[NOSETUP]"), m_NOSETUP);
	RFX_Int(pFX, _T("[NORECIPE]"), m_NORECIPE);
	RFX_Text(pFX, _T("[PRODUCTION_YN]"), m_PRODUCTION_YN);
	RFX_Text(pFX, _T("[RANK]"), m_RANK);
	RFX_Text(pFX, _T("[NOMRECIPE]"), m_NOMRECIPE);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
//	RFX_Text(pFX, _T("[PRBCARDCONF]"), m_PRBCARDCONF);
	RFX_Text(pFX, _T("[PRBCARDCONF]"), m_PRBCARDCONF,1024,SQL_LONGVARCHAR);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CSetupRecipe diagnostics

#ifdef _DEBUG
void CSetupRecipe::AssertValid() const
{
	CRecordset::AssertValid();
}

void CSetupRecipe::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
