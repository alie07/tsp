// Recipe.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Recipe.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRecipe

IMPLEMENT_DYNAMIC(CRecipe, CRecordset)

CRecipe::CRecipe(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CRecipe)
	m_CODSITE = _T("");
	m_NORECIPE = 0;
	m_XPOS = 0;
	m_YPOS = 0;
	m_nFields = 4;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CRecipe::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CRecipe::GetDefaultSQL()
{
	return _T("[ATPG].[RECIPE]");
}

void CRecipe::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CRecipe)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Int(pFX, _T("[NORECIPE]"), m_NORECIPE);
	RFX_Int(pFX, _T("[XPOS]"), m_XPOS);
	RFX_Int(pFX, _T("[YPOS]"), m_YPOS);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CRecipe diagnostics

#ifdef _DEBUG
void CRecipe::AssertValid() const
{
	CRecordset::AssertValid();
}

void CRecipe::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
