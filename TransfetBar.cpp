// TransfetBar.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "TransfetBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTransfetBar dialog


CTransfetBar::CTransfetBar(CWnd* pParent /*=NULL*/)
	: CDialog(CTransfetBar::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTransfetBar)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CTransfetBar::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTransfetBar)
	DDX_Control(pDX, IDC_PROGRESS1, m_progress);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTransfetBar, CDialog)
	//{{AFX_MSG_MAP(CTransfetBar)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTransfetBar message handlers

BOOL CTransfetBar::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::DestroyWindow();
}

BOOL CTransfetBar::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CStatic* Text	=(CStatic*)((CTransfetBar*)this)->GetDlgItem(IDC_STATIC_TEXT);

	// TODO: Add extra initialization here
	if(ptrApp->LanguageToUse=="FR")
	{
		this->SetWindowText("TRANSFERT EN COURS ...");
		Text->SetWindowText("Ecriture des resultats dans ORACLE");
	}
	else
	{
		Text->SetWindowText("Write test results in ORACLE");
		this->SetWindowText("TRANSFER IN PROGRESS ...");	
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
