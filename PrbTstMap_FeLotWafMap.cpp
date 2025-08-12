// PrbTstMap_FeLotWafMap.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "PrbTstMap_FeLotWafMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrbTstMap_FeLotWafMap

IMPLEMENT_DYNAMIC(CPrbTstMap_FeLotWafMap, CRecordset)

CPrbTstMap_FeLotWafMap::CPrbTstMap_FeLotWafMap(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CPrbTstMap_FeLotWafMap)
	m_FELOTWAFMAP_NOPRB = _T("");
	m_FELOTWAFMAP_CODSITE = _T("");
	m_WAFID = _T("");
	m_FELOTWAFMAP_SENDTOMASTER_YN = _T("");
	m_SCRIBEID = _T("");
	m_PRBRESVALID_YN = _T("");
	m_FELOTWAFMAP_TSTTIME = _T("");
	m_FELOTID = _T("");
	m_PRODID = _T("");
	m_PRODCOD = _T("");
	m_SPLITPRB = _T("");
	m_PRBTYPE = _T("");
	m_PRBTSTMAP_NOPRB = _T("");
	m_PRBTSTMAP_CODSITE = _T("");
	m_PRBTSTMAP_SENDTOMASTER_YN = _T("");
	m_INPROGRESS_YN = _T("");
	m_NOSTATION = _T("");
	m_PROBERNAM = _T("");
	m_NOSETUP = _T("");
	m_PROGNAM = _T("");
	m_TESTERNAM = _T("");
	m_PRBCARDNAM = _T("");
	m_PRBCARDNO = _T("");
	m_LDBDNAM = _T("");
	m_TSPVERS = _T("");
	m_TPGVERS = _T("");
	m_OPERATOR = _T("");
	m_PRBTSTMAP_TSTTIME = _T("");
	m_LIMIDDFRST = _T("");
	m_LIMIDDSTDY = _T("");
	m_NBRWAFSTART = _T("");
	m_nFields = 35;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CPrbTstMap_FeLotWafMap::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CPrbTstMap_FeLotWafMap::GetDefaultSQL()
{
	return _T("[ATPG].[FELOTWAFMAP],[ATPG].[PRBTSTMAP]");
}

void CPrbTstMap_FeLotWafMap::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CPrbTstMap_FeLotWafMap)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[ATPG].[FELOTWAFMAP].[NOPRB]"), m_FELOTWAFMAP_NOPRB);
	RFX_Text(pFX, _T("[ATPG].[FELOTWAFMAP].[CODSITE]"), m_FELOTWAFMAP_CODSITE);
	RFX_Text(pFX, _T("[WAFID]"), m_WAFID);
	RFX_Text(pFX, _T("[ATPG].[FELOTWAFMAP].[SENDTOMASTER_YN]"), m_FELOTWAFMAP_SENDTOMASTER_YN);
	RFX_Text(pFX, _T("[SCRIBEID]"), m_SCRIBEID);
	RFX_Text(pFX, _T("[PRBRESVALID_YN]"), m_PRBRESVALID_YN);
	RFX_Text(pFX, _T("[ATPG].[FELOTWAFMAP].[TSTTIME]"), m_FELOTWAFMAP_TSTTIME);
	RFX_Text(pFX, _T("[FELOTID]"), m_FELOTID);
	RFX_Text(pFX, _T("[PRODID]"), m_PRODID);
	RFX_Text(pFX, _T("[PRODCOD]"), m_PRODCOD);
	RFX_Text(pFX, _T("[SPLITPRB]"), m_SPLITPRB);
	RFX_Text(pFX, _T("[PRBTYPE]"), m_PRBTYPE);
	RFX_Text(pFX, _T("[ATPG].[PRBTSTMAP].[NOPRB]"), m_PRBTSTMAP_NOPRB);
	RFX_Text(pFX, _T("[ATPG].[PRBTSTMAP].[CODSITE]"), m_PRBTSTMAP_CODSITE);
	RFX_Text(pFX, _T("[ATPG].[PRBTSTMAP].[SENDTOMASTER_YN]"), m_PRBTSTMAP_SENDTOMASTER_YN);
	RFX_Date(pFX, _T("[DATESEND]"), m_DATESEND);
	RFX_Date(pFX, _T("[DATEPRB]"), m_DATEPRB);
	RFX_Date(pFX, _T("[DATEINSP]"), m_DATEINSP);
	RFX_Text(pFX, _T("[INPROGRESS_YN]"), m_INPROGRESS_YN);
	RFX_Text(pFX, _T("[NOSTATION]"), m_NOSTATION);
	RFX_Text(pFX, _T("[PROBERNAM]"), m_PROBERNAM);
	RFX_Text(pFX, _T("[NOSETUP]"), m_NOSETUP);
	RFX_Text(pFX, _T("[PROGNAM]"), m_PROGNAM);
	RFX_Text(pFX, _T("[TESTERNAM]"), m_TESTERNAM);
	RFX_Text(pFX, _T("[PRBCARDNAM]"), m_PRBCARDNAM);
	RFX_Text(pFX, _T("[PRBCARDNO]"), m_PRBCARDNO);
	RFX_Text(pFX, _T("[LDBDNAM]"), m_LDBDNAM);
	RFX_Text(pFX, _T("[TSPVERS]"), m_TSPVERS);
	RFX_Text(pFX, _T("[TPGVERS]"), m_TPGVERS);
	RFX_Text(pFX, _T("[OPERATOR]"), m_OPERATOR);
	RFX_Text(pFX, _T("[ATPG].[PRBTSTMAP].[TSTTIME]"), m_PRBTSTMAP_TSTTIME);
	RFX_Text(pFX, _T("[LIMIDDFRST]"), m_LIMIDDFRST);
	RFX_Text(pFX, _T("[LIMIDDSTDY]"), m_LIMIDDSTDY);
	RFX_Date(pFX, _T("[DATEDONE]"), m_DATEDONE);
	RFX_Text(pFX, _T("[NBRWAFSTART]"), m_NBRWAFSTART);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CPrbTstMap_FeLotWafMap diagnostics

#ifdef _DEBUG
void CPrbTstMap_FeLotWafMap::AssertValid() const
{
	CRecordset::AssertValid();
}

void CPrbTstMap_FeLotWafMap::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
