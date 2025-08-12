// SetupPrb.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "SetupPrb.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSetupPrb

IMPLEMENT_DYNAMIC(CSetupPrb, CRecordset)

CSetupPrb::CSetupPrb(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CSetupPrb)
	m_ALIGIMG = _T("");
	m_CHKSUMALIG = _T("");
	m_CHKSUMIDI = _T("");
	m_CHKSUMOCR = _T("");
	m_CHKSUMPMI = _T("");
	m_CHKSUMSETUP = _T("");
	m_CODSITE = _T("");
	m_FLATPOS = _T("");
	m_INKDOTINSPIMG = _T("");
	m_NOFAB = _T("");
	m_NOSETUP = _T("");
	m_OCRIMG = _T("");
	m_PMIIMG = _T("");
	m_PROBERSETUPNAM = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_SETUPIMG = _T("");
	m_XCENTER = _T("");
	m_XFIRST = _T("");
	m_XSTEP = _T("");
	m_YCENTER = _T("");
	m_YFIRST = _T("");
	m_YSTEP = _T("");
	m_EG_VERSION = _T("");
	m_PADSET = _T("");
	m_RECIPE_YN = _T("");
	m_CLEANINGMETHOD = _T("");
	m_nFields = 27;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CSetupPrb::GetDefaultConnect()
{
	return _T("ODBC;DSN=oraatlas");
}

CString CSetupPrb::GetDefaultSQL()
{
	return _T("[ATPG].[SETUPPRB]");
}

void CSetupPrb::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CSetupPrb)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[ALIGIMG]"), m_ALIGIMG,500000,SQL_LONGVARCHAR);
	RFX_Text(pFX, _T("[CHKSUMALIG]"), m_CHKSUMALIG);
	RFX_Text(pFX, _T("[CHKSUMIDI]"), m_CHKSUMIDI);
	RFX_Text(pFX, _T("[CHKSUMOCR]"), m_CHKSUMOCR);
	RFX_Text(pFX, _T("[CHKSUMPMI]"), m_CHKSUMPMI);
	RFX_Text(pFX, _T("[CHKSUMSETUP]"), m_CHKSUMSETUP);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Date(pFX, _T("[DATESETUP]"), m_DATESETUP);
	RFX_Text(pFX, _T("[FLATPOS]"), m_FLATPOS);
	RFX_Text(pFX, _T("[INKDOTINSPIMG]"), m_INKDOTINSPIMG,500000,SQL_LONGVARCHAR);
	RFX_Text(pFX, _T("[NOFAB]"), m_NOFAB);
	RFX_Text(pFX, _T("[NOSETUP]"), m_NOSETUP);
	RFX_Text(pFX, _T("[OCRIMG]"), m_OCRIMG,500000,SQL_LONGVARCHAR);
	RFX_Text(pFX, _T("[PMIIMG]"), m_PMIIMG,500000,SQL_LONGVARCHAR);
	RFX_Text(pFX, _T("[PROBERSETUPNAM]"), m_PROBERSETUPNAM);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[SETUPIMG]"), m_SETUPIMG,500000,SQL_LONGVARCHAR);
	RFX_Text(pFX, _T("[XCENTER]"), m_XCENTER);
	RFX_Text(pFX, _T("[XFIRST]"), m_XFIRST);
	RFX_Text(pFX, _T("[XSTEP]"), m_XSTEP);
	RFX_Text(pFX, _T("[YCENTER]"), m_YCENTER);
	RFX_Text(pFX, _T("[YFIRST]"), m_YFIRST);
	RFX_Text(pFX, _T("[YSTEP]"), m_YSTEP);
	RFX_Text(pFX, _T("[EG_VERSION]"), m_EG_VERSION);
	RFX_Text(pFX, _T("[RECIPE_YN]"), m_RECIPE_YN);
	RFX_Text(pFX, _T("[PADSET]"), m_PADSET);
	RFX_Text(pFX, _T("[CLEANINGMETHOD]"), m_CLEANINGMETHOD);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CSetupPrb diagnostics

#ifdef _DEBUG
void CSetupPrb::AssertValid() const
{
	CRecordset::AssertValid();
}

void CSetupPrb::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
