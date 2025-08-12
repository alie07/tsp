// HardwareInfo.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "HardwareInfo.h"
#include "CreateNewCAP.h"
#include "PrbCard.h"
#include "PasswordLimites.h"




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHardwareInfo dialog


CHardwareInfo::CHardwareInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CHardwareInfo::IDD, pParent)
{
	EnableAutomation();

	//{{AFX_DATA_INIT(CHardwareInfo)
	//}}AFX_DATA_INIT
}


void CHardwareInfo::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CDialog::OnFinalRelease();
}

void CHardwareInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHardwareInfo)
	DDX_Control(pDX, IDC_SPIN_LDBD, m_SPIN_LDBD);
	DDX_Control(pDX, IDC_SPIN_CAP, m_SPIN_CAP);
	DDX_Control(pDX, IDC_EDIT_LDBD_TYPE, m_LDBD_TYPE);
	DDX_Control(pDX, IDC_EDIT_LDBD_NUM, m_LDBD_NUM);
	DDX_Control(pDX, IDC_EDIT_CAP_TYPE, m_CAP_TYPE);
	DDX_Control(pDX, IDC_EDIT_CAP_NUM, m_CAP_NUM);
	DDX_Control(pDX, IDC_EDIT_CAP_CHECKSUM, m_CHKSUM);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHardwareInfo, CDialog)
	//{{AFX_MSG_MAP(CHardwareInfo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CHardwareInfo, CDialog)
	//{{AFX_DISPATCH_MAP(CHardwareInfo)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_IHardwareInfo to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {C1DAC55D-FE34-11D3-ADA6-0050DA414D46}
static const IID IID_IHardwareInfo =
{ 0xc1dac55d, 0xfe34, 0x11d3, { 0xad, 0xa6, 0x0, 0x50, 0xda, 0x41, 0x4d, 0x46 } };

BEGIN_INTERFACE_MAP(CHardwareInfo, CDialog)
	INTERFACE_PART(CHardwareInfo, IID_IHardwareInfo, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHardwareInfo message handlers

void CHardwareInfo::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

void CHardwareInfo::OnOK() 
{
	// TODO: Add extra validation here
/*   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	//restore names for multi try CAP definition purpose
	ptrApp->ProbeInfo.CAP=ptrApp->CapConf.Name;
	ptrApp->ProbeInfo.CAP+="-";
	ptrApp->ProbeInfo.CAP+=ptrApp->CapConf.CodeWS;
	ptrApp->ProbeInfo.CAP+="-";

	ptrApp->ProbeInfo.LDBD=SaveLDBDName;



    CString temp;
    CString NumCap;
    CString NumLdbd;
    CString s_CheckSum;
    int n_CheckSum;

    //get CAP number
    m_CAP_NUM.GetWindowText(temp);
    //format Numcap with 2 digits
    if(temp.GetLength()==1)
        NumCap="0";
    else
        NumCap="";
    
	NumCap+=temp;
	ptrApp->CapConf.Num=atoi(temp);


    //get LDBD number
    m_LDBD_NUM.GetWindowText(temp);
    //format NumLdbd with 2 digits
    if(temp.GetLength()==1)
        NumLdbd="0";
    else
        NumLdbd="";
    NumLdbd+=temp;


    m_CHKSUM.GetWindowText(s_CheckSum);
    sscanf(s_CheckSum,"%x",&n_CheckSum);
    

    //update the struct probe info
    ptrApp->ProbeInfo.CAP+=NumCap;
    ptrApp->ProbeInfo.LDBD+=NumLdbd;


	CPrbCard CAP(&(ptrApp->PrimaryDBAcces));
	
	CAP.m_strSort="";
	CString Filter;	
	Filter.Format("PRBCARDNAM = '%s' AND PRBCARDNO = '%d' AND CODSITE = '%s' \
					AND TESTERFAMILY = '%s' AND NBRSITES = '%d' " ,
								ptrApp->CapConf.Name,
								ptrApp->CapConf.Num,
								ptrApp->ProbeInfo.CodeSite,
								ptrApp->TesterFamily,
								ptrApp->CapConf.NbDUT);
	
	CAP.m_strFilter=Filter;

	if(!CAP.Open() )
	{
		AfxMessageBox( "Impossible d'ouvrir ORACLE ...",MB_OK|MB_ICONSTOP);
		return ;
	}
	if(CAP.GetRecordCount()!=0)
	{
		ptrApp->CapConf.CurrTchCnt=atoi(CAP.m_CURRCOUNTTOUCH);
		ptrApp->CapConf.CleanCAPValue= atoi(CAP.m_CLEANUPFREQ);
		ptrApp->CapConf.Overtravel=atoi(CAP.m_OVERTRAVEL);
		ptrApp->CapConf.MaxTchCnt=atoi(CAP.m_MAXCOUNTTOUCH);
//		ptrApp->CapConf.Orientation=CAP.m_FLATPOS;
//		ptrApp->CapConf.StoredConfig=CAP.m_PRBCARDCONF;
		CAP.Close();

		if(!CheckVerify(n_CheckSum))
			return;

	}
	else
	{
		CAP.Close();
		CString Message;
		Message.Format("La carte  \"%s\"n'existe pas dans Oracle\n\nVous devez la creer !!",
							ptrApp->ProbeInfo.CAP);
		if(AfxMessageBox(Message,MB_OKCANCEL)==IDCANCEL)
			return;


		ptrApp->PwdLevelRequest=SUSTAININGPWD;
		CPasswordLimites dlgPassword;
		if(dlgPassword.DoModal()!=IDOK)
			return;
	

		CCreateNewCAP dlgCAP;
		if(dlgCAP.DoModal()==IDCANCEL )
			return;
		

	}
*/
	CDialog::OnOK();
}

BOOL CHardwareInfo::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
/*  	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	
	m_SPIN_CAP.SetRange(1,99);
    m_SPIN_LDBD.SetRange(1,99);
    m_SPIN_CAP.SetPos(1);
    m_SPIN_LDBD.SetPos(1);

    m_CHKSUM.LimitText( 2 );

	SaveLDBDName = ptrApp->ProbeInfo.LDBD;

	ptrApp->CapConf.Overtravel=0;
	ptrApp->CapConf.CleanCAPValue=0;
	ptrApp->CapConf.MaxTchCnt=0;

   	CFont my_font;
    // Construct it, then initialize
    my_font.CreateFont( -24,// nHeight
						0,//int nWidth,
						0,//int nEscapement
						180,//int nOrientation
						FW_HEAVY,//int nWeight
						0,//BYTE bItalic
						0,//BYTE bUnderline
						0,//BYTE cStrikeOut
						DEFAULT_CHARSET,//BYTE nCharSet
						OUT_CHARACTER_PRECIS,//BYTE nOutPrecision
						CLIP_DEFAULT_PRECIS,//BYTE nClipPrecision
						DRAFT_QUALITY,//BYTE nQuality
						FF_ROMAN,//BYTE nPitchAndFamily
						NULL,//LPCTSTR lpszFacename
						);

     
	ptrApp->ProbeInfo.CAP=ptrApp->CapConf.Name;
	ptrApp->ProbeInfo.CAP+="-";
	ptrApp->ProbeInfo.CAP+=ptrApp->CapConf.CodeWS;
	ptrApp->ProbeInfo.CAP+="-";



    m_CAP_TYPE.SetWindowText(ptrApp->ProbeInfo.CAP);
    m_CAP_TYPE.SetFont( &my_font, TRUE );

    m_LDBD_TYPE.SetWindowText(ptrApp->ProbeInfo.LDBD);
    m_LDBD_TYPE.SetFont( &my_font, TRUE );
*/	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

int CHardwareInfo::CheckVerify(int chksum)
{

   	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

/*	long Calcul_chk_sum;// pour calculer le check sum
    int digit[9];// pour stocker le numero du produit et de la CAP et calculer le chk sum
    


    //ex format name = 55882-D-05
    //digit 0->4    = nom produit
    //digit 5->6    = num cap
    //type        = nb DUT   (S,D,Q,O,Z,T)
   

	char ch_digit[7];

	sscanf(ptrApp->CapConf.Name,"%c %c %c %c %c",&ch_digit[0],&ch_digit[1],&ch_digit[2],&ch_digit[3],&ch_digit[4]);

	

	digit[0]=(int)ch_digit[0]-48;
	digit[1]=(int)ch_digit[1]-48;
	digit[2]=(int)ch_digit[2]-48;
	digit[3]=(int)ch_digit[3]-48;
	digit[4]=(int)ch_digit[4]-48;


	digit[5]=(int)ptrApp->CapConf.Num/10;
	digit[6]=ptrApp->CapConf.Num%10;

	
	//**************************************************************
	//calcul du check sum (formule high tech !!!)copyright ATMEL ES2
	//**************************************************************
	Calcul_chk_sum=1;
    int i;

	for(i=0;i<=6;i++)
		 if(digit[i]!=0)
	Calcul_chk_sum+=Calcul_chk_sum*digit[i];
		 else Calcul_chk_sum*=(i+17)*19;
	//isole 2 digits
	Calcul_chk_sum>>=4;
	Calcul_chk_sum+=7*digit[5]+23*digit[6];
	Calcul_chk_sum &=0x000000FF;

	//ajoute un talon au checksum en fonction du type de CAP
	// "S", "D", "Q","O", ...

	if(ptrApp->CapConf.CodeWS=='S') Calcul_chk_sum +=0x0b;
	else if(ptrApp->CapConf.CodeWS=='D') Calcul_chk_sum +=0x0d;
	else if(ptrApp->CapConf.CodeWS=='Q') Calcul_chk_sum +=0x0e;
	else if(ptrApp->CapConf.CodeWS=='O') Calcul_chk_sum +=0x0f;
    else if(ptrApp->CapConf.CodeWS=='Z') Calcul_chk_sum +=0x1f;
    else if(ptrApp->CapConf.CodeWS=='T') Calcul_chk_sum +=0x2f;


	// masquage si checksum > FF
	Calcul_chk_sum &=0x000000FF;

	//printf("\ncheck_calcule : %d\n",chk_sum);

	if (chksum != Calcul_chk_sum||ptrApp->CapConf.CreateFlag==TRUE)
    {
        CString Message;
        if(ptrApp->CapConf.CreateFlag==TRUE)
		{
			ptrApp->CapConf.ChkSum=Calcul_chk_sum;
			Message.Format("INSCRIVEZ LE CHECKSUM SUR LA CARTE A POINTES\nCS = %x",Calcul_chk_sum);
			AfxMessageBox(Message,MB_OK);
			return 1;
		}
		else
		{
			Message.Format("Erreur CheckSum !!!\n Calcul = %x",Calcul_chk_sum);
			AfxMessageBox(Message,MB_OK);
			return 0;
		}
    }
	else*/ return 1;
}


