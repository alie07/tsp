// LimitesProbe.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "LimitesProbe.h"
#include "PasswordLimites.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLimitesProbe dialog


CLimitesProbe::CLimitesProbe(CWnd* pParent /*=NULL*/)
	: CDialog(CLimitesProbe::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLimitesProbe)
	//}}AFX_DATA_INIT
}


void CLimitesProbe::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLimitesProbe)
	DDX_Control(pDX, IDC_STATIC_binZ, m_text_binZ);
	DDX_Control(pDX, IDC_STATIC_binY, m_text_binY);
	DDX_Control(pDX, IDC_STATIC_binX, m_text_binX);
	DDX_Control(pDX, IDC_MODIF_FAILPERSITE, m_failpersite);
	DDX_Control(pDX, IDC_MODIF_FAILALLSITE, m_failallsite);
	DDX_Control(pDX, IDC_SPINYIELD, m_spinyield);
	DDX_Control(pDX, IDC_SPINSHORT, m_spinshort);
	DDX_Control(pDX, IDC_SPINRET, m_spinret);
	DDX_Control(pDX, IDC_SPINOPENPERSITE, m_spinopenpersite);
	DDX_Control(pDX, IDC_SPINOPENALLSITE, m_spinopenallsite);
	DDX_Control(pDX, IDC_SPINOPEN, m_spinopen);
	DDX_Control(pDX, IDC_SPINLEAK, m_spinleak);
	DDX_Control(pDX, IDC_SPINFAILPERSITE, m_spinfailpersite);
	DDX_Control(pDX, IDC_SPINFAILALLSITE, m_spinfailallsite);
	DDX_Control(pDX, IDC_SPINDIFF, m_spindiff);
	DDX_Control(pDX, IDC_SPINBINZ, m_spinbinz);
	DDX_Control(pDX, IDC_SPINBINY, m_spinbiny);
	DDX_Control(pDX, IDC_SPINBINX, m_spinbinx);
	DDX_Control(pDX, IDC_MODIF_SHORT, m_short);
	DDX_Control(pDX, IDC_MODIF_YIELD, m_yield);
	DDX_Control(pDX, IDC_MODIF_RET, m_ret);
	DDX_Control(pDX, IDC_MODIF_OPENPERSITE, m_openpersite);
	DDX_Control(pDX, IDC_MODIF_OPEN, m_open);
	DDX_Control(pDX, IDC_MODIF_OPENALLSITE, m_openallsite);
	DDX_Control(pDX, IDC_MODIF_LEAK, m_leak);
	DDX_Control(pDX, IDC_MODIF_DIFF, m_diff);
	DDX_Control(pDX, IDC_MODIF_BINZ, m_binZ);
	DDX_Control(pDX, IDC_MODIF_BINY, m_binY);
	DDX_Control(pDX, IDC_MODIF_BINX, m_binX);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLimitesProbe, CDialog)
	//{{AFX_MSG_MAP(CLimitesProbe)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLimitesProbe message handlers

BOOL CLimitesProbe::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	m_spinyield.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinshort.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinret.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinopenpersite.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinopenallsite.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinopen.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinleak.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinfailpersite.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinfailallsite.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spindiff.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinbinz.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinbiny.SetRange( 0, ptrApp->ProbeInfo.Potential );
	m_spinbinx.SetRange( 0, ptrApp->ProbeInfo.Potential );



	
	CString Text;
	if(ptrApp->ProbeInfo.FollowBin[0][0]!=0)
	{
		Text.Format("Bin %d",ptrApp->ProbeInfo.FollowBin[0][0]);
		m_text_binX.SetWindowText(Text);
		Text.Format("%d",ptrApp->ProbeInfo.FollowBin[0][1]);
		m_binX.SetWindowText(Text);
	}
	else
		m_binX.ShowWindow(SW_HIDE);


	if(ptrApp->ProbeInfo.FollowBin[1][0]!=0)
	{
		Text.Format("Bin %d",ptrApp->ProbeInfo.FollowBin[1][0]);
		m_text_binY.SetWindowText(Text);
		Text.Format("%d",ptrApp->ProbeInfo.FollowBin[1][1]);
		m_binY.SetWindowText(Text);
	}
	else
		m_binY.ShowWindow(SW_HIDE);

	
	if(ptrApp->ProbeInfo.FollowBin[2][0]!=0)
	{
		Text.Format("Bin %d",ptrApp->ProbeInfo.FollowBin[2][0]);
		m_text_binZ.SetWindowText(Text);
		Text.Format("%d",ptrApp->ProbeInfo.FollowBin[2][1]);
		m_binZ.SetWindowText(Text);
	}
	else
		m_binZ.ShowWindow(SW_HIDE);



    CString LimitValue;


    LimitValue.Format("%d",ptrApp->ProbeInfo.YieldMini);
    m_yield.SetWindowText(LimitValue);

    LimitValue.Format("%d",ptrApp->ProbeInfo.RetentionMax);
    m_ret.SetWindowText(LimitValue);

    LimitValue.Format("%d",ptrApp->ProbeInfo.OpenMax);
    m_open.SetWindowText(LimitValue);
   
	LimitValue.Format("%d",ptrApp->ProbeInfo.ShortMax);
    m_short.SetWindowText(LimitValue);
  
	LimitValue.Format("%d",ptrApp->ProbeInfo.LeakageMax);
    m_leak.SetWindowText(LimitValue);

    LimitValue.Format("%d",ptrApp->ProbeInfo.MaxOpenPerSite);
    m_openpersite.SetWindowText(LimitValue);
    
    LimitValue.Format("%d",ptrApp->ProbeInfo.MaxFailPerSite);
    m_failpersite.SetWindowText(LimitValue);
    
    LimitValue.Format("%d",ptrApp->ProbeInfo.MaxDiffPerSite);
    m_diff.SetWindowText(LimitValue);

    LimitValue.Format("%d",ptrApp->ProbeInfo.MaxOpenGlobal);
    m_openallsite.SetWindowText(LimitValue);

	LimitValue.Format("%d",ptrApp->ProbeInfo.MaxFailGlobal);
    m_failallsite.SetWindowText(LimitValue);



	//init window text according language
	CStatic* TextCtrlEnCours	=(CStatic*)((CLimitesProbe*)this)->GetDlgItem(IDC_STATIC_CONTROLE_EN_COURS);
	CStatic* TextOpenPerSite	=(CStatic*)((CLimitesProbe*)this)->GetDlgItem(IDC_STATIC_OPEN_PER_SITE);
	CStatic* TextOpenAllSite	=(CStatic*)((CLimitesProbe*)this)->GetDlgItem(IDC_STATIC_OPEN_ALL_SITE);
	CStatic* TextFailPerSite	=(CStatic*)((CLimitesProbe*)this)->GetDlgItem(IDC_STATIC_FAIL_ALL_SITE);
	CStatic* TextFailAllSite	=(CStatic*)((CLimitesProbe*)this)->GetDlgItem(IDC_STATIC_FAIL_ALL_SITE);
	CStatic* TextCtrlEnFin		=(CStatic*)((CLimitesProbe*)this)->GetDlgItem(IDC_STATIC_CONTROLE_EN_FIN);


	if(ptrApp->LanguageToUse=="FR")
	{
		this->SetWindowText("MODIFICATION DES LIMITES DE PROBE");

		TextCtrlEnCours->SetWindowText("Controles en cours de probe");
		TextOpenPerSite->SetWindowText("Open consecutifs par site :");
		TextOpenAllSite->SetWindowText("Open sur tous les sites :");
		TextFailPerSite->SetWindowText("Fail consecutifs par site :");
		TextFailAllSite->SetWindowText("Fail sur tous les sites :");
		TextCtrlEnFin->SetWindowText("Controles en Fin de probe");	
	}
	else
	{
		this->SetWindowText("PROBE LIMITS MODIFICATION");

		TextCtrlEnCours->SetWindowText("Checks during probe");
		TextOpenPerSite->SetWindowText("Consecutive Opens per site :");
		TextOpenAllSite->SetWindowText("Consecutive Opens All sites :");
		TextFailPerSite->SetWindowText("Consecutive Fails per site :");
		TextFailAllSite->SetWindowText("Consecutive Fails All sites :");
		TextCtrlEnFin->SetWindowText("Checks after each wafer");	
	}


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLimitesProbe::OnOK() 
{
	// TODO: Add extra validation here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CPasswordLimites dlgPassword;

	ptrApp->PwdLevelRequest=SUPERVISORPWD;
	if(dlgPassword.DoModal()!=IDOK)
		return;



	//LIMITS MODIFICATION
	CString Text;
	m_binX.GetWindowText(Text);
	ptrApp->ProbeInfo.FollowBin[0][1]=atoi(Text);

	m_binY.GetWindowText(Text);
	ptrApp->ProbeInfo.FollowBin[1][1]=atoi(Text);

	m_binZ.GetWindowText(Text);
	ptrApp->ProbeInfo.FollowBin[2][1]=atoi(Text);



    CString LimitValue;
	
	m_yield.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.YieldMini=atoi(LimitValue);
    
	
	
    m_ret.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.RetentionMax=atoi(LimitValue);

    m_open.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.OpenMax=atoi(LimitValue);

    m_short.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.ShortMax=atoi(LimitValue);

    m_leak.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.LeakageMax=atoi(LimitValue);

    m_openpersite.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.MaxOpenPerSite=atoi(LimitValue);

    m_failpersite.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.MaxFailPerSite=atoi(LimitValue);

    m_diff.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.MaxDiffPerSite=atoi(LimitValue);

    m_openallsite.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.MaxOpenGlobal=atoi(LimitValue);

    m_failallsite.GetWindowText(LimitValue);
	ptrApp->ProbeInfo.MaxFailGlobal=atoi(LimitValue);


	

	CDialog::OnOK();
}
