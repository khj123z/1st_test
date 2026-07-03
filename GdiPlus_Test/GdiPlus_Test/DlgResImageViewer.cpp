// D:\Test_Cpp\GDI_Plus_Image\GdiPlus_Test\GdiPlus_Test\DlgResImageViewer.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "GdiPlus_Test.h"
#include "DlgResImageViewer.h"
#include "GdiPlus_Test.h"


// CDlgResImageViewer 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlgResImageViewer, CDialog)

CDlgResImageViewer::CDlgResImageViewer(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgResImageViewer::IDD, pParent)
{
	m_dwTotCount = 0;
	m_dwCurrentIndex = 0;	
}

CDlgResImageViewer::~CDlgResImageViewer()
{
}

void CDlgResImageViewer::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Text( pDX, IDC_STC_IMAGE_INDEX_PER_TOTALCOUNT, m_strImageIndexPerTotalCount );
}


BEGIN_MESSAGE_MAP(CDlgResImageViewer, CDialog)
	ON_COMMAND( IDC_BTN_PREV, &CDlgResImageViewer::OnBnClickedPrevious )
	ON_COMMAND( IDC_BTN_NEXT, &CDlgResImageViewer::OnBnClickedNext )
	ON_MESSAGE( WM_RESPONSE_MAX_COUNT, &CDlgResImageViewer::OnResponseMaxCount )
	ON_MESSAGE( WM_RESPONSE_CUR_INDEX, &CDlgResImageViewer::OnResponseCurIndex )
	ON_MESSAGE( WM_RESPONSE_CUR_IMAGE_DATA, &CDlgResImageViewer::OnResponseCurImageDat )

	ON_WM_PAINT()
END_MESSAGE_MAP()


// CDlgResImageViewer 메시지 처리기입니다.

BOOL CDlgResImageViewer::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.	
	((CGdiPlus_TestApp*)::AfxGetApp())->GetActiveView();
	m_hViewWnd = ((CGdiPlus_TestApp*)::AfxGetApp())->m_hViewWnd;

	::SendMessage( m_hViewWnd, WM_SET_DLG_HANDLE, (WPARAM)m_hWnd, 0 );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlgResImageViewer::SetViewWndHandle(HWND	hView)
{
	m_hViewWnd	=	hView;
}

void CDlgResImageViewer::OnCancel()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	::SendMessage( m_hViewWnd, WM_CLICKED_BTN_CANCEL, 0, 0 );

	CDialog::OnCancel();
}

void CDlgResImageViewer::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	::SendMessage( m_hViewWnd, WM_CLICKED_BTN_OK, 0, 0 );

	CDialog::OnOK();
}

void CDlgResImageViewer::OnBnClickedPrevious( )
{
	RECT	rtRect = { 113, 2, 326, 215 };	

	::SendMessage( m_hViewWnd, WM_CLICKED_BTN_PREV, 0, 0 );	
	InvalidateRect( &rtRect, TRUE );
}

void CDlgResImageViewer::OnBnClickedNext( )
{
	RECT	rtRect = { 113, 2, 326, 215 };	

	::SendMessage( m_hViewWnd, WM_CLICKED_BTN_NEXT, 0, 0 );
	InvalidateRect( &rtRect, TRUE );
}

void CDlgResImageViewer::UpdateStatusString()
{
	m_strImageIndexPerTotalCount.Format( _T("%d / %d"), m_dwCurrentIndex + 1, m_dwTotCount );

	UpdateData( FALSE );
}

LRESULT CDlgResImageViewer::OnResponseMaxCount( WPARAM wParam, LPARAM lParam )
{
	//m_dwTotCount = (DWORD)wParam;
	//UpdateStatusString();
	return 0;
}

LRESULT CDlgResImageViewer::OnResponseCurIndex( WPARAM wParam, LPARAM lParam )
{
	m_dwCurrentIndex = (DWORD)wParam;
	m_dwTotCount	= (DWORD)lParam;	
	UpdateStatusString();
	return 0;
}

LRESULT CDlgResImageViewer::OnResponseCurImageDat( WPARAM wParam, LPARAM lParam )
{
	m_pImage = (Image*)wParam;
	return 0;
}

void CDlgResImageViewer::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	HDC		hMemDc;
	
	HBITMAP	hBitmap, hOldBitmap;	
	
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.

	::SendMessage( m_hViewWnd, WM_REQUEST_CUR_INDEX, 0, 0 );
	::SendMessage( m_hViewWnd , WM_REQUEST_GET_IMAGE_DATA, 0 , 0 );	

	hMemDc = ::CreateCompatibleDC( dc.GetSafeHdc() );

	hBitmap = ::CreateCompatibleBitmap( dc.GetSafeHdc(), 213, 213 );

	hOldBitmap = (HBITMAP)::SelectObject( hMemDc, hBitmap );
	
	RECT	rtRect;

	rtRect.top = 2;
	rtRect.left = 113;
	rtRect.right = rtRect.left + 213;
	rtRect.bottom = rtRect.top + 213;

	Rect	rt( 0, 0, 213, 213 );		

	Graphics	gMemDc( hMemDc );
	
	if( m_pImage != NULL )
	{
		gMemDc.DrawImage( m_pImage, rt );	

		BitBlt( dc.GetSafeHdc(), 113, 2, 213, 213, hMemDc, 0, 0, SRCCOPY );
	}

	//UINT	nWidth = m_pImage->GetWidth();
	//UINT	nHeight= m_pImage->GetHeight();
	//
	//CString	strMsg;

	//strMsg.Format( _T("Width : %d, Height : %d"), nWidth, nHeight );
	//
	//::MessageBox( NULL, strMsg, _T("Info!"), MB_OK | MB_ICONINFORMATION );

	UpdateStatusString();	

	::SelectObject( hMemDc, hOldBitmap );

	::DeleteObject( hBitmap );
}
