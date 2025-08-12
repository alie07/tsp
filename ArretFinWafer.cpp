// ArretFinWafer.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "ArretFinWafer.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CArretFinWafer dialog


CArretFinWafer::CArretFinWafer(CWnd* pParent /*=NULL*/)
	: CDialog(CArretFinWafer::IDD, pParent)
{
	//{{AFX_DATA_INIT(CArretFinWafer)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CArretFinWafer::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CArretFinWafer)
	DDX_Control(pDX, IDC_MESSAGE, m_message);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CArretFinWafer, CDialog)
	//{{AFX_MSG_MAP(CArretFinWafer)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CArretFinWafer message handlers

void CArretFinWafer::OnOK() 
{
	// TODO: Add extra validation here
 	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CString message;

   	m_message.GetWindowText(message);
	if(ptrApp->LanguageToUse=="FR")
		message+="\nVoulez vous arreter le probe du lot ?\n";
    else
		message+="\nDO YOU WANT TO STOP THE PROBE FOR THIS LOT ?\n";

   
    ptrApp->MessageArretFinWafer=message;	
	CDialog::OnOK();
}

BOOL CArretFinWafer::OnInitDialog() 
{
	CDialog::OnInitDialog();
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 
	
	// TODO: Add extra initialization here
	CStatic* TextTitle			=(CStatic*)((CArretFinWafer*)this)->GetDlgItem(IDC_STATIC_TITRE);

	if(ptrApp->LanguageToUse=="FR")
	{
		this->SetWindowText("ARRET DU PROBE EN FIN DE WAFER");
		TextTitle->SetWindowText("Entrer le message a afficher a la fin du wafer");
	}
	else
	{
		this->SetWindowText("STOP THE PROBE AT THE END OF THE CURRENT WAFER");
		TextTitle->SetWindowText("Enter the message to display at the end of the wafer");
	}


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
