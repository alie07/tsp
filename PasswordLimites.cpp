// PasswordLimites.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "PasswordLimites.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPasswordLimites dialog


CPasswordLimites::CPasswordLimites(CWnd* pParent /*=NULL*/)
	: CDialog(CPasswordLimites::IDD, pParent)
{

	
	//{{AFX_DATA_INIT(CPasswordLimites)
	//}}AFX_DATA_INIT
}


void CPasswordLimites::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPasswordLimites)
	DDX_Control(pDX, IDC_EDIT_PASSWORD, m_Password);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPasswordLimites, CDialog)
	//{{AFX_MSG_MAP(CPasswordLimites)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPasswordLimites message handlers

void CPasswordLimites::OnOK() 
{
	// TODO: Add extra validation here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	CString Passwd;
	m_Password.GetWindowText(Passwd);

	int AccesLevel=10;
	if(Passwd==ptrApp->PassWord.PwdLevel1)
		AccesLevel=1;
	else if(Passwd==ptrApp->PassWord.PwdLevel2)
		AccesLevel=2;
	else if(Passwd==ptrApp->PassWord.PwdLevel3)
		AccesLevel=3;
	else if(Passwd==ptrApp->PassWord.PwdLevel4)
		AccesLevel=4;

	if(AccesLevel==10)
	{
		AfxMessageBox("Password incorrect !!!");
		m_Password.SetWindowText("");
		m_Password.SetFocus();
		return;
	}

	if(AccesLevel>ptrApp->PwdLevelRequest)
	{
		if(ptrApp->LanguageToUse=="FR")
			AfxMessageBox("Droits Insuffisants pour cet acces !!!");
		else 
			AfxMessageBox("You are not allowed to acces with this password!!!");

		m_Password.SetWindowText("");
		m_Password.SetFocus();
		return;
	}

	CDialog::OnOK();
}

BOOL CPasswordLimites::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


