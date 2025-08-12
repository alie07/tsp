// Product_Data.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "Product_Data.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProduct_Data

IMPLEMENT_DYNAMIC(CProduct_Data, CRecordset)

CProduct_Data::CProduct_Data(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CProduct_Data)
	m_PRODID = _T("");
	m_PRODCOD = _T("");
	m_DATA1 = _T("");
	m_DATA2 = _T("");
	m_nFields = 4;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CProduct_Data::GetDefaultConnect()
{
	return _T("ODBC;DSN=psmprod");
}

CString CProduct_Data::GetDefaultSQL()
{
//	return _T("[APEX_030200].[APEX_APPLICATION_ITEMS],[ATPG].[PRODUCT_DATA]");
	return _T("[ATPG].[PRODUCT_DATA]");
}

void CProduct_Data::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CProduct_Data)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[PRODID]"), m_PRODID);
	RFX_Text(pFX, _T("[PRODCOD]"), m_PRODCOD);
	RFX_Text(pFX, _T("[DATA1]"), m_DATA1);
	RFX_Text(pFX, _T("[DATA2]"), m_DATA2);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CProduct_Data diagnostics

#ifdef _DEBUG
void CProduct_Data::AssertValid() const
{
	CRecordset::AssertValid();
}

void CProduct_Data::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
