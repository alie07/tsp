// MapCod.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "MapCod.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMapCod

IMPLEMENT_DYNAMIC(CMapCod, CRecordset)

CMapCod::CMapCod(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CMapCod)
	m_NOPRB = _T("");
	m_CODSITE = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_IND = _T("");
	m_TEXT = _T("");
	m_UNIT = _T("");
	m_NBRGRP = _T("");
	m_nFields = 7;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CMapCod::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CMapCod::GetDefaultSQL()
{
	return _T("[ATPG].[MAPCODE]");
}

void CMapCod::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CMapCod)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOPRB]"), m_NOPRB);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[IND]"), m_IND);
	RFX_Text(pFX, _T("[TEXT]"), m_TEXT);
	RFX_Text(pFX, _T("[UNIT]"), m_UNIT);
	RFX_Text(pFX, _T("[NBRGRP]"), m_NBRGRP);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CMapCod diagnostics

#ifdef _DEBUG
void CMapCod::AssertValid() const
{
	CRecordset::AssertValid();
}

void CMapCod::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
