// WsPrb.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "WsPrb.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWsPrb

IMPLEMENT_DYNAMIC(CWsPrb, CRecordset)

CWsPrb::CWsPrb(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CWsPrb)
	m_NOWSPRB = _T("");
	m_ALARMBIN1MAX = _T("");
	m_ALARMBIN1NO = _T("");
	m_ALARMBIN2MAX = _T("");
	m_ALARMBIN2NO = _T("");
	m_ALARMBIN3MAX = _T("");
	m_ALARMBIN3NO = _T("");
	m_CONSFAILGLOBAL = _T("");
	m_CONSFAILPERSITE = _T("");
	m_CONSOPENGLOBAL = _T("");
	m_CONSOPENPERSITE = _T("");
	m_DIFFMAXPERSITE = _T("");
	m_ENGIMOD_YN = _T("");
	m_FELOTID = _T("");
	m_FLAGWS_YN = _T("");
	m_FULLPROGNAM = _T("");
	m_LDBDNAM = _T("");
	m_LDBDNO = _T("");
	m_MAXLEAK = _T("");
	m_MAXOPEN = _T("");
	m_MAXRETENTION = _T("");
	m_MAXSHORT = _T("");
	m_NBRCTRL = _T("");
	m_NBRDIEWAF = _T("");
	m_NBRSITES = _T("");
	m_NBRTESTER = _T("");
	m_NBRWAFSYNTH = _T("");
	m_NOFAB = _T("");
	m_NOSETUP = _T("");
	m_OPERATOR = _T("");
	m_PRBCARDNAM = _T("");
	m_PRBCARDNO = _T("");
	m_PRBTYPE = _T("");
	m_PRODCOD = _T("");
	m_PRODID = _T("");
	m_WSLOTID = _T("");
	m_YLDMIN = _T("");
	m_CABLENAM = _T("");
	m_CABLENO = _T("");
	m_SLAVELDBDNO = _T("");
	m_TABNUMBER = _T("");
	m_TSTPROGPARAM = _T("");
	m_PMIMETHOD = _T("");
	m_nFields = 44;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}


CString CWsPrb::GetDefaultConnect()
{
	return _T("ODBC;DSN=orasvprb");
}

CString CWsPrb::GetDefaultSQL()
{
	return _T("[ATPG].[WSPRB]");
}

void CWsPrb::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CWsPrb)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Text(pFX, _T("[NOWSPRB]"), m_NOWSPRB);
	RFX_Text(pFX, _T("[ALARMBIN1MAX]"), m_ALARMBIN1MAX);
	RFX_Text(pFX, _T("[ALARMBIN1NO]"), m_ALARMBIN1NO);
	RFX_Text(pFX, _T("[ALARMBIN2MAX]"), m_ALARMBIN2MAX);
	RFX_Text(pFX, _T("[ALARMBIN2NO]"), m_ALARMBIN2NO);
	RFX_Text(pFX, _T("[ALARMBIN3MAX]"), m_ALARMBIN3MAX);
	RFX_Text(pFX, _T("[ALARMBIN3NO]"), m_ALARMBIN3NO);
	RFX_Text(pFX, _T("[CONSFAILGLOBAL]"), m_CONSFAILGLOBAL);
	RFX_Text(pFX, _T("[CONSFAILPERSITE]"), m_CONSFAILPERSITE);
	RFX_Text(pFX, _T("[CONSOPENGLOBAL]"), m_CONSOPENGLOBAL);
	RFX_Text(pFX, _T("[CONSOPENPERSITE]"), m_CONSOPENPERSITE);
	RFX_Text(pFX, _T("[DIFFMAXPERSITE]"), m_DIFFMAXPERSITE);
	RFX_Text(pFX, _T("[ENGIMOD_YN]"), m_ENGIMOD_YN);
	RFX_Text(pFX, _T("[FELOTID]"), m_FELOTID);
	RFX_Text(pFX, _T("[FLAGWS_YN]"), m_FLAGWS_YN);
	RFX_Text(pFX, _T("[FULLPROGNAM]"), m_FULLPROGNAM);
	RFX_Text(pFX, _T("[LDBDNAM]"), m_LDBDNAM);
	RFX_Text(pFX, _T("[LDBDNO]"), m_LDBDNO);
	RFX_Text(pFX, _T("[MAXLEAK]"), m_MAXLEAK);
	RFX_Text(pFX, _T("[MAXOPEN]"), m_MAXOPEN);
	RFX_Text(pFX, _T("[MAXRETENTION]"), m_MAXRETENTION);
	RFX_Text(pFX, _T("[MAXSHORT]"), m_MAXSHORT);
	RFX_Text(pFX, _T("[NBRCTRL]"), m_NBRCTRL);
	RFX_Text(pFX, _T("[NBRDIEWAF]"), m_NBRDIEWAF);
	RFX_Text(pFX, _T("[NBRSITES]"), m_NBRSITES);
	RFX_Text(pFX, _T("[NBRTESTER]"), m_NBRTESTER);
	RFX_Text(pFX, _T("[NBRWAFSYNTH]"), m_NBRWAFSYNTH);
	RFX_Text(pFX, _T("[NOFAB]"), m_NOFAB);
	RFX_Text(pFX, _T("[NOSETUP]"), m_NOSETUP);
	RFX_Text(pFX, _T("[OPERATOR]"), m_OPERATOR);
	RFX_Text(pFX, _T("[PRBCARDNAM]"), m_PRBCARDNAM);
	RFX_Text(pFX, _T("[PRBCARDNO]"), m_PRBCARDNO);
	RFX_Text(pFX, _T("[PRBTYPE]"), m_PRBTYPE);
	RFX_Text(pFX, _T("[PRODCOD]"), m_PRODCOD);
	RFX_Text(pFX, _T("[PRODID]"), m_PRODID);
	RFX_Date(pFX, _T("[WSDATE]"), m_WSDATE);
	RFX_Text(pFX, _T("[WSLOTID]"), m_WSLOTID);
	RFX_Text(pFX, _T("[YLDMIN]"), m_YLDMIN);
	RFX_Text(pFX, _T("[CABLENAM]"), m_CABLENAM);
	RFX_Text(pFX, _T("[CABLENO]"), m_CABLENO);
	RFX_Text(pFX, _T("[SLAVELDBDNO]"), m_SLAVELDBDNO);
	RFX_Text(pFX, _T("[TABNUMBER]"), m_TABNUMBER);
	RFX_Text(pFX, _T("[TSTPROGPARAM]"), m_TSTPROGPARAM);
	RFX_Text(pFX, _T("[PMIMETHOD]"), m_PMIMETHOD);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CWsPrb diagnostics

#ifdef _DEBUG
void CWsPrb::AssertValid() const
{
	CRecordset::AssertValid();
}

void CWsPrb::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
