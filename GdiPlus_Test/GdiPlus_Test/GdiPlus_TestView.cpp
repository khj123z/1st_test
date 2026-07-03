// GdiPlus_TestView.cpp : CGdiPlus_TestView 클래스의 구현
//

#include "stdafx.h"
#include "GdiPlus_Test.h"

#include "GdiPlus_TestDoc.h"
#include "GdiPlus_TestView.h"

#include "DlgResImageViewer.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CGdiPlus_TestView

IMPLEMENT_DYNCREATE(CGdiPlus_TestView, CView)

BEGIN_MESSAGE_MAP(CGdiPlus_TestView, CView)
	ON_COMMAND( ID_FILE_OPEN, &CGdiPlus_TestView::OnMyFileOpen )
	// 표준 인쇄 명령입니다.
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_MESSAGE(WM_CLICKED_BTN_OK, &CGdiPlus_TestView::OnRequestOkBtnClicked )
	ON_MESSAGE(WM_CLICKED_BTN_CANCEL, &CGdiPlus_TestView::OnRequestCancelBtnClicked )
	ON_MESSAGE(WM_CLICKED_BTN_PREV,  &CGdiPlus_TestView::OnRequestPrevBtnClicked )
	ON_MESSAGE(WM_CLICKED_BTN_NEXT,  &CGdiPlus_TestView::OnRequestNextBtnClicked )
	ON_MESSAGE(WM_REQUEST_MAX_COUNT,  &CGdiPlus_TestView::OnRequestMaxCount )
	ON_MESSAGE(WM_REQUEST_CUR_INDEX,  &CGdiPlus_TestView::OnRequestCurIndex )
	ON_MESSAGE(WM_REQUEST_GET_IMAGE_DATA,  &CGdiPlus_TestView::OnRequestGetImageData )
	ON_MESSAGE(WM_SET_DLG_HANDLE, &CGdiPlus_TestView::OnSettingViewerDlgHwnd )

END_MESSAGE_MAP()

// CGdiPlus_TestView 생성/소멸

CGdiPlus_TestView::CGdiPlus_TestView()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	m_hViewerDlg = NULL;

}

CGdiPlus_TestView::~CGdiPlus_TestView()
{
}

BOOL CGdiPlus_TestView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	return CView::PreCreateWindow(cs);
}

// CGdiPlus_TestView 그리기

void CGdiPlus_TestView::OnDraw(CDC* /*pDC*/)
{
	CGdiPlus_TestDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 여기에 원시 데이터에 대한 그리기 코드를 추가합니다.
}


// CGdiPlus_TestView 인쇄

BOOL CGdiPlus_TestView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 기본적인 준비
	return DoPreparePrinting(pInfo);
}

void CGdiPlus_TestView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄하기 전에 추가 초기화 작업을 추가합니다.
}

void CGdiPlus_TestView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄 후 정리 작업을 추가합니다.
}


// CGdiPlus_TestView 진단

#ifdef _DEBUG
void CGdiPlus_TestView::AssertValid() const
{
	CView::AssertValid();
}

void CGdiPlus_TestView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CGdiPlus_TestDoc* CGdiPlus_TestView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CGdiPlus_TestDoc)));
	return (CGdiPlus_TestDoc*)m_pDocument;
}
#endif //_DEBUG


// CGdiPlus_TestView 메시지 처리기


void CGdiPlus_TestView::OnMyFileOpen()
{
	CGdiPlus_TestDoc*	pMyDocument	=	(CGdiPlus_TestDoc*)m_pDocument;	
	
	if( pMyDocument->m_hFile != INVALID_HANDLE_VALUE )
	{
		::CloseHandle( pMyDocument->m_hFile );		
	}

	CString	strFilePathname;
	CString	strFilter( _T("All Dat Files (*.dat) |*.dat| ") );

	CFileDialog	dlg( TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, strFilter, this );

	if( IDOK != dlg.DoModal() )
	{
		if( pMyDocument->m_hFile != INVALID_HANDLE_VALUE )
		{
			::CloseHandle( pMyDocument->m_hFile );		
		}
		return;
	}

	strFilePathname = dlg.GetPathName();

	pMyDocument->m_hFile	=	::CreateFile( strFilePathname, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );

	if( pMyDocument->m_hFile == INVALID_HANDLE_VALUE )
	{
		::MessageBox( NULL, _T("Cannot open File!"), _T("File Error!"), MB_OK | MB_ICONERROR );
		return;
	}
	
	if( !pMyDocument->ReadImageCommonInfo() )
	{
		::MessageBox( NULL, _T("Failed To Read Common INFO!"), _T("File Error!"), MB_OK | MB_ICONERROR );
		return;
	}

	CDlgResImageViewer	ViewerDlg;

	ViewerDlg.DoModal();	
}

LRESULT CGdiPlus_TestView::OnRequestOkBtnClicked(WPARAM wParam, LPARAM lParam)
{
	CGdiPlus_TestDoc*	pMyDocument	=	(CGdiPlus_TestDoc*)m_pDocument;	

	pMyDocument->Release();
	return 0;
}

LRESULT CGdiPlus_TestView::OnRequestCancelBtnClicked(WPARAM wParam, LPARAM lParam)
{
	CGdiPlus_TestDoc*	pMyDocument	=	(CGdiPlus_TestDoc*)m_pDocument;	

	pMyDocument->Release();
	return 0;
}

LRESULT CGdiPlus_TestView::OnRequestPrevBtnClicked(WPARAM wParam, LPARAM lParam)
{
	CGdiPlus_TestDoc*	pMyDocument	=	(CGdiPlus_TestDoc*)m_pDocument;	

	pMyDocument->PrevImageIndex();


	if( IsWindow( m_hViewerDlg ) )
		::SendMessage( m_hViewerDlg, WM_RESPONSE_CUR_INDEX, (WPARAM)pMyDocument->m_dwImageIndex, (LPARAM)pMyDocument->m_dwMaxCount );

	return 0;
}

LRESULT CGdiPlus_TestView::OnRequestNextBtnClicked(WPARAM wParam, LPARAM lParam)
{
	CGdiPlus_TestDoc*	pMyDocument	=	(CGdiPlus_TestDoc*)m_pDocument;	

	pMyDocument->NextImageIndex();

	if( IsWindow( m_hViewerDlg ) )
		::SendMessage( m_hViewerDlg, WM_RESPONSE_CUR_INDEX, (WPARAM)pMyDocument->m_dwImageIndex, (LPARAM)pMyDocument->m_dwMaxCount );

	return 0;
}
LRESULT CGdiPlus_TestView::OnRequestMaxCount(WPARAM wParam, LPARAM lParam)
{
	return 0;
}
LRESULT CGdiPlus_TestView::OnRequestCurIndex(WPARAM wParam, LPARAM lParam)
{
	CGdiPlus_TestDoc*	pMyDocument	=	(CGdiPlus_TestDoc*)m_pDocument;	

	if( IsWindow( m_hViewerDlg ) )
		::SendMessage( m_hViewerDlg, WM_RESPONSE_CUR_INDEX, (WPARAM)pMyDocument->m_dwImageIndex, (LPARAM)pMyDocument->m_dwMaxCount );
	return 0;
}
LRESULT CGdiPlus_TestView::OnRequestGetImageData(WPARAM wParam, LPARAM lParam)
{
	CGdiPlus_TestDoc*	pMyDocument	=	(CGdiPlus_TestDoc*)m_pDocument;	

	Image* pImage = pMyDocument->GetImageData();

	if( pImage == NULL )
		::SendMessage( m_hViewerDlg, WM_RESPONSE_CUR_IMAGE_DATA, (WPARAM)NULL, 0 );
	else 
		::SendMessage( m_hViewerDlg, WM_RESPONSE_CUR_IMAGE_DATA, (WPARAM)pImage, 0 );

	return 0;
}	

LRESULT	CGdiPlus_TestView::OnSettingViewerDlgHwnd(WPARAM wParam, LPARAM lParam )
{
	m_hViewerDlg = (HWND)wParam;
	return 0;
}