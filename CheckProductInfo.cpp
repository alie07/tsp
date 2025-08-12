// CheckProductInfo.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "CheckProductInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCheckProductInfo dialog


CCheckProductInfo::CCheckProductInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CCheckProductInfo::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCheckProductInfo)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CCheckProductInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCheckProductInfo)
	DDX_Control(pDX, IDC_EDIT_REVISION, m_Revision);
	DDX_Control(pDX, IDC_EDIT_PRODUIT, m_Produit);
	DDX_Control(pDX, IDC_EDIT_PROBE, m_Probe);
	DDX_Control(pDX, IDC_EDIT_LOT, m_Lot);
	DDX_Control(pDX, IDC_EDIT_CODE, m_Code);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCheckProductInfo, CDialog)
	//{{AFX_MSG_MAP(CCheckProductInfo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCheckProductInfo message handlers

BOOL CCheckProductInfo::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_Revision.SetWindowText(ptrApp->ProbeInfo.Revision);	
	m_Produit.SetWindowText(ptrApp->ProbeInfo.Produit);	
	m_Probe.SetWindowText(ptrApp->ProbeInfo.ProbeOracle);	
	m_Lot.SetWindowText(ptrApp->ProbeInfo.Lot);		
	m_Code.SetWindowText(ptrApp->ProbeInfo.Code);		

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
