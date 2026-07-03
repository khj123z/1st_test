#pragma once
#include "resource.h"


#define	WM_CLICKED_BTN_PREV				WM_USER + 1
#define	WM_CLICKED_BTN_NEXT				WM_USER + 2
#define	WM_CLICKED_BTN_OK				WM_USER + 3
#define	WM_CLICKED_BTN_CANCEL			WM_USER + 4
#define	WM_REQUEST_MAX_COUNT			WM_USER + 5
#define	WM_RESPONSE_MAX_COUNT			WM_USER + 6
#define	WM_REQUEST_CUR_INDEX			WM_USER + 7
#define	WM_RESPONSE_CUR_INDEX			WM_USER + 8
#define	WM_REQUEST_GET_IMAGE_DATA		WM_USER + 9		
#define	WM_RESPONSE_CUR_IMAGE_DATA		WM_USER + 10
#define	WM_SET_DLG_HANDLE				WM_USER + 11

// CDlgResImageViewer 대화 상자입니다.

class CDlgResImageViewer : public CDialog
{
	DECLARE_DYNAMIC(CDlgResImageViewer)

public:
	CDlgResImageViewer(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlgResImageViewer();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_IMAGE_VIEWER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public : 
	void	SetViewWndHandle(HWND	hView);
	void	UpdateStatusString();

public : 
	CString	m_strImageIndexPerTotalCount;
	DWORD	m_dwTotCount;
	DWORD	m_dwCurrentIndex;

	HWND	m_hViewWnd;

	Image*	m_pImage;
	
	virtual BOOL OnInitDialog();
protected:
	virtual void OnCancel();
	virtual void OnOK();

	afx_msg void	OnBnClickedPrevious( );
	afx_msg void	OnBnClickedNext( );
	afx_msg LRESULT OnResponseMaxCount( WPARAM wParam, LPARAM lParam );
	afx_msg LRESULT OnResponseCurIndex( WPARAM wParam, LPARAM lParam );
	afx_msg LRESULT OnResponseCurImageDat( WPARAM wParam, LPARAM lParam );	
public:
	afx_msg void OnPaint();
};
