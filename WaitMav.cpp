// WaitMav.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "WaitMav.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWaitMav dialog


CWaitMav::CWaitMav(CWnd* pParent /*=NULL*/)
	: CDialog(CWaitMav::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWaitMav)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pParent = pParent;
}


void CWaitMav::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWaitMav)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWaitMav, CDialog)
	//{{AFX_MSG_MAP(CWaitMav)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWaitMav message handlers

BOOL CWaitMav::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( );


	// TODO: Add extra initialization here
	if(ptrApp->LanguageToUse=="FR")
		this->SetWindowText("CONNECTION MAVERICK EN COURS ...");
	else
		this->SetWindowText("MAVERICK CONNECTION IN PROGRESS ...");

	CRect rc;
	this->GetWindowRect(&rc);

	this->SetWindowPos(	m_pParent, rc.left, rc.top, rc.Width()-1, rc.Height()-1, SWP_DRAWFRAME    );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
