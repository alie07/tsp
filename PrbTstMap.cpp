// PrbTstMap.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "PrbTstMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrbTstMap

IMPLEMENT_DYNAMIC(CPrbTstMap, CRecordset)

CPrbTstMap::CPrbTstMap(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CPrbTstMap)
	m_FELOTID = _T("");
	m_PRODID = _T("");
	m_PRODCOD = _T("");
	m_PRBTYPE = _T("");
	m_NOPRB = _T("");
	m_CODSITE = _T("");
	m_SENDTOMASTER_YN = _T("");
	m_INPROGRESS_YN = _T("");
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
	m_TSTTIME = _T("");
	m_LIMIDDFRST = _T("");
	m_LIMIDDSTDY = _T("");
	m_NBRWAFSTART = _T("");
	m_NOWSPRB = _T("");
	m_SLAVETESTERNAME = _T("");
	m_OCRENAB_YN = _T("");
	m_PMIENAB_YN = _T("");
	m_CABLENAM = _T("");
	m_CABLENO = _T("");
	m_LDBDNO = _T("");
	m_NBRSITES = _T("");
	m_SLAVELDBDNO = _T("");
	m_STATIONNAM = _T("");
	m_COMMENTAIRE = _T("");
	m_TABNUMBER = _T("");
	m_FIRSTDIEOFFSET = _T("");
	m_PRBPARAM = _T("");
	m_TSTPROGPARAM = _T("");
	m_ENGIMOD_YN = _T("");
	m_nFields = 41;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CPrbTstMap::GetDefaultConnect()
{
	return _T("ODBC;DSN=smart");
}

CString CPrbTstMap::GetDefaultSQL()
{
	return _T("[ATPG].[PRBTSTMAP]");
}

void CPrbTstMap::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CPrbTstMap)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[FELOTID]"), m_FELOTID);
	RFX_Text(pFX, _T("[PRODID]"), m_PRODID);
	RFX_Text(pFX, _T("[PRODCOD]"), m_PRODCOD);
	RFX_Text(pFX, _T("[PRBTYPE]"), m_PRBTYPE);
	RFX_Text(pFX, _T("[NOPRB]"), m_NOPRB);
	RFX_Text(pFX, _T("[CODSITE]"), m_CODSITE);
	RFX_Text(pFX, _T("[SENDTOMASTER_YN]"), m_SENDTOMASTER_YN);
	RFX_Date(pFX, _T("[DATESEND]"), m_DATESEND);
	RFX_Date(pFX, _T("[DATEPRB]"), m_DATEPRB);
	RFX_Date(pFX, _T("[DATEINSP]"), m_DATEINSP);
	RFX_Text(pFX, _T("[INPROGRESS_YN]"), m_INPROGRESS_YN);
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
	RFX_Text(pFX, _T("[TSTTIME]"), m_TSTTIME);
	RFX_Text(pFX, _T("[LIMIDDFRST]"), m_LIMIDDFRST);
	RFX_Text(pFX, _T("[LIMIDDSTDY]"), m_LIMIDDSTDY);
	RFX_Text(pFX, _T("[NBRWAFSTART]"), m_NBRWAFSTART);
	RFX_Text(pFX, _T("[NOWSPRB]"), m_NOWSPRB);
	RFX_Text(pFX, _T("[SLAVETESTERNAME]"), m_SLAVETESTERNAME);
	RFX_Text(pFX, _T("[OCRENAB_YN]"), m_OCRENAB_YN);
	RFX_Text(pFX, _T("[PMIENAB_YN]"), m_PMIENAB_YN);
	RFX_Text(pFX, _T("[CABLENAM]"), m_CABLENAM);
	RFX_Text(pFX, _T("[CABLENO]"), m_CABLENO);
	RFX_Text(pFX, _T("[LDBDNO]"), m_LDBDNO);
	RFX_Text(pFX, _T("[NBRSITES]"), m_NBRSITES);
	RFX_Text(pFX, _T("[SLAVELDBDNO]"), m_SLAVELDBDNO);
	RFX_Text(pFX, _T("[STATIONNAM]"), m_STATIONNAM);
	RFX_Text(pFX, _T("[COMMENTAIRE]"), m_COMMENTAIRE);
	RFX_Text(pFX, _T("[TABNUMBER]"), m_TABNUMBER);
	RFX_Text(pFX, _T("[FIRSTDIEOFFSET]"), m_FIRSTDIEOFFSET);
	RFX_Text(pFX, _T("[PRBPARAM]"), m_PRBPARAM);
	RFX_Text(pFX, _T("[TSTPROGPARAM]"), m_TSTPROGPARAM);
	RFX_Text(pFX, _T("[ENGIMOD_YN]"), m_ENGIMOD_YN);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CPrbTstMap diagnostics

#ifdef _DEBUG
void CPrbTstMap::AssertValid() const
{
	CRecordset::AssertValid();
}

void CPrbTstMap::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
