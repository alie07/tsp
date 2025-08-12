// AcmeSetup.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "AcmeSetup.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAcmeSetup dialog


CAcmeSetup::CAcmeSetup(CWnd* pParent /*=NULL*/)
	: CDialog(CAcmeSetup::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAcmeSetup)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CAcmeSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAcmeSetup)
	DDX_Control(pDX, IDC_CHECK1, m_AcmeSetup);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAcmeSetup, CDialog)
	//{{AFX_MSG_MAP(CAcmeSetup)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAcmeSetup message handlers


void CAcmeSetup::OnOK() 
{
	// TODO: Add extra validation here
    CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	ptrApp->ACME_Transfer=	(BOOL)m_AcmeSetup.GetCheck();
	
	CDialog::OnOK();
}

BOOL CAcmeSetup::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_AcmeSetup.SetCheck(1);	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
