// DualForString.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "DualForString.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDualForString

IMPLEMENT_DYNAMIC(CDualForString, CRecordset)

CDualForString::CDualForString(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CDualForString)
	m_nFields = 1;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CDualForString::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CDualForString::GetDefaultSQL()
{
	return _T("[SYS].[DUAL]");
}

void CDualForString::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CDualForString)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Date(pFX, _T("[DUMMY]"), m_DUMMY);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CDualForString diagnostics

#ifdef _DEBUG
void CDualForString::AssertValid() const
{
	CRecordset::AssertValid();
}

void CDualForString::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
