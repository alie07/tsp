#if !defined(AFX_WSINFOPROBE_H__BBC48551_16F0_11D5_ADD2_0050DA414D46__INCLUDED_)
#define AFX_WSINFOPROBE_H__BBC48551_16F0_11D5_ADD2_0050DA414D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WSInfoProbe.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWSInfoProbe dialog

class CWSInfoProbe : public CDialog
{
// Construction
public:
	CWSInfoProbe(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWSInfoProbe)
	enum { IDD = IDD_WSPRB };
	CButton	m_check_1mois;
	CEdit	m_FiltreLot;
	CComboBox	m_FiltrePrb;
	CComboBox	m_lot;
	CButton	m_check_tous;
	CButton	m_check_semaine;
	CButton	m_check_jour;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWSInfoProbe)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWSInfoProbe)
	afx_msg void OnDropdownComboLot();
	virtual BOOL OnInitDialog();
	afx_msg void OnCheckJour();
	afx_msg void OnCheckSemaine();
	afx_msg void OnCheckTous();
	afx_msg void OnButtonEngi();
	virtual void OnOK();
	afx_msg void OnCheck1mois();
	afx_msg void OnDropdownComboFiltreProbe();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WSINFOPROBE_H__BBC48551_16F0_11D5_ADD2_0050DA414D46__INCLUDED_)
