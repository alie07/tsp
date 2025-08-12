// BinningView.cpp : implementation file
//

#include "stdafx.h"
#include "tsp.h"
#include "BinningView.h"
#include "Probe.h"
#include <afxcmn.h>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBinningView dialog


CBinningView::CBinningView(CWnd* pParent /*=NULL*/)
	: CDialog(CBinningView::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBinningView)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	ASSERT(pParent != NULL);

	m_pParent = pParent;
	m_nID = CBinningView::IDD;
}


void CBinningView::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBinningView)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP

}


BEGIN_MESSAGE_MAP(CBinningView, CDialog)
	//{{AFX_MSG_MAP(CBinningView)
	ON_WM_CLOSE()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBinningView message handlers

BOOL CBinningView::Create() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::Create(m_nID, m_pParent);
}

void CBinningView::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	ptrApp->m_pModeless=NULL;	
	CDialog::OnClose();
}



BOOL CBinningView::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here
	CTspApp* ptrApp;
	ptrApp=(CTspApp*)AfxGetApp( ); 

	CPoint Origine;
   
	int nItem=1160;	
	
	static CRect PosWin;
	if(ptrApp->BinArray[0].GetSafeHwnd()==NULL)
	{

		if( ((CProbe*)m_pParent)->OffsetSiteCap.GetSize()>64)
		{
			CSize Size(37,14);
			CFont my_font;
			CFont my_font2;
			CFont my_font3;
			// Construct it, then initialize
			my_font.CreateFont( -11/* nHeight*/,
								0/*int nWidth*/,
								0/*int nEscapement*/,
								180/*int nOrientation*/,
								FW_BOLD/*int nWeight*/,
								0/*BYTE bItalic*/,
								0/*BYTE bUnderline*/,
								0/*BYTE cStrikeOut*/,
								DEFAULT_CHARSET/*BYTE nCharSet*/,
								OUT_CHARACTER_PRECIS/*BYTE nOutPrecision*/,
								CLIP_DEFAULT_PRECIS/*BYTE nClipPrecision*/,
								PROOF_QUALITY   /*BYTE nQuality*/,
								FF_ROMAN/*BYTE nPitchAndFamily*/,
								NULL/*LPCTSTR lpszFacename*/ );
			my_font2.CreateFont( -10/* nHeight*/,
								0/*int nWidth*/,
								0/*int nEscapement*/,
								180/*int nOrientation*/,
								FW_NORMAL/*int nWeight*/,
								0/*BYTE bItalic*/,
								0/*BYTE bUnderline*/,
								0/*BYTE cStrikeOut*/,
								DEFAULT_CHARSET/*BYTE nCharSet*/,
								OUT_CHARACTER_PRECIS/*BYTE nOutPrecision*/,
								CLIP_DEFAULT_PRECIS/*BYTE nClipPrecision*/,
								PROOF_QUALITY   /*BYTE nQuality*/,
								FF_ROMAN/*BYTE nPitchAndFamily*/,
								NULL/*LPCTSTR lpszFacename*/ );
			my_font3.CreateFont( -9/* nHeight*/,
								0/*int nWidth*/,
								0/*int nEscapement*/,
								180/*int nOrientation*/,
								FW_NORMAL/*int nWeight*/,
								0/*BYTE bItalic*/,
								0/*BYTE bUnderline*/,
								0/*BYTE cStrikeOut*/,
								DEFAULT_CHARSET/*BYTE nCharSet*/,
								OUT_CHARACTER_PRECIS/*BYTE nOutPrecision*/,
								CLIP_DEFAULT_PRECIS/*BYTE nClipPrecision*/,
								PROOF_QUALITY   /*BYTE nQuality*/,
								FF_ROMAN/*BYTE nPitchAndFamily*/,
								NULL/*LPCTSTR lpszFacename*/ );

			for (int i=0;i<((CProbe*)m_pParent)->OffsetSiteCap.GetSize();i++)
			{
				Origine.x=(Size.cx+15)*(((CProbe*)m_pParent)->OffsetSiteCap.GetAt(i).x)+15;
				Origine.y=(int)(4.35*Size.cy*(((CProbe*)m_pParent)->OffsetSiteCap.GetAt(i).y)+17);
				CRect Pos(Origine,Size);
				CRect Cadre;
				Cadre=Pos;
				Cadre.bottom+=(int)(2.40*(Size.cy));
				Cadre.right+=5;
				Cadre.top-=12;
				Cadre.left-=5;
				CString Tmp;
				Tmp.Format("%d",i);
				ptrApp->CadreArray[i].Create(Tmp,WS_CHILD | WS_VISIBLE |WS_BORDER | SS_CENTER     
					 , Cadre, this, nItem++);
				ptrApp->CadreArray[i].SetFont( &my_font3, TRUE);	
		
				ptrApp->BinArray[i].Create(LVS_REPORT | WS_CHILD | WS_VISIBLE | WS_TABSTOP 
					| LVS_NOLABELWRAP |LVS_NOSCROLL   |LVS_NOSORTHEADER   |LVS_NOCOLUMNHEADER   |LVS_LIST|
					  WS_BORDER, Pos, this, nItem++);
			
				Pos.OffsetRect(0,15);
				ptrApp->YieldArray[i].Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP |ES_LEFT   |
					 ES_AUTOHSCROLL , Pos, this, nItem++);
				ptrApp->YieldArray[i].SetFont( &my_font2, TRUE);	
				Pos.OffsetRect(0,16);
				ptrApp->PassArray[i].Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP |ES_CENTER   |
					 ES_AUTOHSCROLL , Pos, this, nItem++);
				ptrApp->PassArray[i].SetFont( &my_font2, TRUE);	
				PosWin=Pos;
     
				//init struct for binning view
				ptrApp->BinArray[i].InsertItem( 0,"");
				ptrApp->BinArray[i].SetFont( &my_font, TRUE);
			}
			my_font3.Detach();
			my_font3.DeleteObject( );
			my_font2.Detach();
			my_font2.DeleteObject( );
			my_font.Detach();
			my_font.DeleteObject( );
		}
		else
		{
			CSize Size(42,20);
   			CFont my_font;
			CFont my_font2;
			// Construct it, then initialize
			my_font.CreateFont( -14/* nHeight*/,
								0/*int nWidth*/,
								0/*int nEscapement*/,
								180/*int nOrientation*/,
								FW_BOLD/*int nWeight*/,
								0/*BYTE bItalic*/,
								0/*BYTE bUnderline*/,
								0/*BYTE cStrikeOut*/,
								DEFAULT_CHARSET/*BYTE nCharSet*/,
								OUT_CHARACTER_PRECIS/*BYTE nOutPrecision*/,
								CLIP_DEFAULT_PRECIS/*BYTE nClipPrecision*/,
								DRAFT_QUALITY/*BYTE nQuality*/,
								FF_ROMAN/*BYTE nPitchAndFamily*/,
								NULL/*LPCTSTR lpszFacename*/ );
			my_font2.CreateFont( -11/* nHeight*/,
								0/*int nWidth*/,
								0/*int nEscapement*/,
								180/*int nOrientation*/,
								FW_NORMAL/*int nWeight*/,
								0/*BYTE bItalic*/,
								0/*BYTE bUnderline*/,
								0/*BYTE cStrikeOut*/,
								DEFAULT_CHARSET/*BYTE nCharSet*/,
								OUT_CHARACTER_PRECIS/*BYTE nOutPrecision*/,
								CLIP_DEFAULT_PRECIS/*BYTE nClipPrecision*/,
								DRAFT_QUALITY/*BYTE nQuality*/,
								FF_ROMAN/*BYTE nPitchAndFamily*/,
								NULL/*LPCTSTR lpszFacename*/ );

			for (int i=0;i<((CProbe*)m_pParent)->OffsetSiteCap.GetSize();i++)
			{
				Origine.x=(Size.cx+15)*(((CProbe*)m_pParent)->OffsetSiteCap.GetAt(i).x)+10;
				Origine.y=(int)(4.3*Size.cy*(((CProbe*)m_pParent)->OffsetSiteCap.GetAt(i).y)+30);
				CRect Pos(Origine,Size);
				CRect Cadre;
				Cadre=Pos;
				Cadre.bottom+=(int)(2.2*(Size.cy));
				Cadre.right+=5;
				Cadre.top-=20;
				Cadre.left-=5;
				CString Tmp;
				Tmp.Format("%d",i);
				ptrApp->CadreArray[i].Create(Tmp,WS_CHILD | WS_VISIBLE |WS_BORDER | SS_CENTER     
					 , Cadre, this, nItem++);
				
				ptrApp->BinArray[i].Create(LVS_REPORT | WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_NOLABELWRAP |LVS_NOSCROLL   |LVS_NOSORTHEADER   |LVS_NOCOLUMNHEADER   |LVS_LIST|
					  WS_BORDER, Pos, this, nItem++);
			
				Pos.OffsetRect(0,21);
				ptrApp->YieldArray[i].Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP |ES_LEFT   |
					 ES_AUTOHSCROLL , Pos, this, nItem++);
				ptrApp->YieldArray[i].SetFont( &my_font2, TRUE);	
				Pos.OffsetRect(0,21);
				ptrApp->PassArray[i].Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP |ES_CENTER   |
					 ES_AUTOHSCROLL , Pos, this, nItem++);
				ptrApp->PassArray[i].SetFont( &my_font2, TRUE);	
				PosWin=Pos;
 
				//init struct for binning view
				ptrApp->BinArray[i].InsertItem( 0,"");
				ptrApp->BinArray[i].SetFont( &my_font, TRUE);
			}
			my_font2.Detach();
			my_font2.DeleteObject( );
			my_font.Detach();
			my_font.DeleteObject( );

		}
	}
	else
	{
		for (int i=0;i<((CProbe*)m_pParent)->OffsetSiteCap.GetSize();i++)
		{	
			ptrApp->BinArray[i].SetParent(this); 
			ptrApp->BinArray[i].UpdateWindow( );
			ptrApp->YieldArray[i].SetParent(this); 
			ptrApp->PassArray[i].SetParent(this);
			ptrApp->CadreArray[i].SetParent(this); 
		}

	}

	this->SetWindowPos( m_pParent, 10, 5, PosWin.right+30, PosWin.bottom+40, SWP_DRAWFRAME    );


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CBinningView::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	
}

void CBinningView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnLButtonDown(nFlags, point);
}


void CBinningView::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	this->UpdateWindow();
	// Do not call CDialog::OnPaint() for painting messages
}
