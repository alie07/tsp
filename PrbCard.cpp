// PrbCard.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "PrbCard.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrbCard

IMPLEMENT_DYNAMIC(CPrbCard, CRecordset)

CPrbCard::CPrbCard(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CPrbCard)
	m_CHKSUM = _T("");
	m_CLEANUPFREQ = _T("");
	m_CURRCOUNTTOUCH = _T("");
	m_MAXCOUNTTOUCH = _T("");
	m_OVERTRAVEL = _T("");
	m_PRBCARDID = _T("");
	m_PRBCARDNO = _T("");
	m_PRBCARDSUPPLIER = _T("");
	m_PRBCARDTYP = _T("");
	m_SENDTOIMS_YN = _T("");
	m_nFields = 11;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CPrbCard::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CPrbCard::GetDefaultSQL()
{
	return _T("[ATPG].[PRBCARD]");
}

void CPrbCard::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CPrbCard)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[CHKSUM]"), m_CHKSUM);
	RFX_Text(pFX, _T("[CLEANUPFREQ]"), m_CLEANUPFREQ);
	RFX_Text(pFX, _T("[CURRCOUNTTOUCH]"), m_CURRCOUNTTOUCH);
	RFX_Date(pFX, _T("[DATECREATION]"), m_DATECREATION);
	RFX_Text(pFX, _T("[MAXCOUNTTOUCH]"), m_MAXCOUNTTOUCH);
	RFX_Text(pFX, _T("[OVERTRAVEL]"), m_OVERTRAVEL);
	RFX_Text(pFX, _T("[PRBCARDID]"), m_PRBCARDID);
	RFX_Text(pFX, _T("[PRBCARDNO]"), m_PRBCARDNO);
	RFX_Text(pFX, _T("[PRBCARDSUPPLIER]"), m_PRBCARDSUPPLIER);
	RFX_Text(pFX, _T("[PRBCARDTYP]"), m_PRBCARDTYP);
	RFX_Text(pFX, _T("[SENDTOIMS_YN]"), m_SENDTOIMS_YN);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CPrbCard diagnostics

#ifdef _DEBUG
void CPrbCard::AssertValid() const
{
	CRecordset::AssertValid();
}

void CPrbCard::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
