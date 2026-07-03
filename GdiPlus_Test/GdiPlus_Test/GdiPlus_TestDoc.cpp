// GdiPlus_TestDoc.cpp : CGdiPlus_TestDoc 클래스의 구현
//

#include "stdafx.h"
#include "GdiPlus_Test.h"

#include "GdiPlus_TestDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CGdiPlus_TestDoc

IMPLEMENT_DYNCREATE(CGdiPlus_TestDoc, CDocument)

BEGIN_MESSAGE_MAP(CGdiPlus_TestDoc, CDocument)
END_MESSAGE_MAP()


// CGdiPlus_TestDoc 생성/소멸

CGdiPlus_TestDoc::CGdiPlus_TestDoc()
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.
	m_hFile = INVALID_HANDLE_VALUE;
	m_pImageCommInfo = NULL;
	m_dwMaxCount = 0;
	m_dwImageIndex = 0;
	m_pImage = NULL;

	GdiplusStartup( &m_gdiPlusToken, &m_gdiPlusStartUpInput, NULL );	
}

CGdiPlus_TestDoc::~CGdiPlus_TestDoc()
{
	ReleaseImageData();

	if( m_hFile != INVALID_HANDLE_VALUE )
	{
		CloseHandle( m_hFile );
	}

	GdiplusShutdown( m_gdiPlusToken );
}

BOOL CGdiPlus_TestDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 재초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// CGdiPlus_TestDoc serialization

void CGdiPlus_TestDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
	}
}


// CGdiPlus_TestDoc 진단

#ifdef _DEBUG
void CGdiPlus_TestDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CGdiPlus_TestDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CGdiPlus_TestDoc 명령

BOOL	CGdiPlus_TestDoc::ReadImageCommonInfo		()
{
	DWORD	dwRead;
	DWORD	dwSize;
	IMAGE_RES_HEADER	stFileHeader;

	if( m_hFile == INVALID_HANDLE_VALUE )
		return FALSE;
	
	dwSize = sizeof( stFileHeader );
	memset( &stFileHeader, 0x00, dwSize );

	if( !::ReadFile( m_hFile, &stFileHeader, dwSize, &dwRead, NULL ) || dwSize != dwRead )
	{
		::MessageBox( NULL, _T("Cannot Read File!"), _T("Error!"), MB_OK | MB_ICONERROR );
		return FALSE;
	}

	m_dwMaxCount	=	stFileHeader.nDataCnt;

	ReleaseImageCommonInfo();

	m_pImageCommInfo = new IMAGE_COMMON_INFO[ m_dwMaxCount ];

	if( m_pImageCommInfo == NULL )
	{
		::MessageBox( NULL, _T("Memory Error!"), _T("Error!"), MB_OK | MB_ICONERROR );
		return FALSE;
	}

	memset( m_pImageCommInfo, 0x00, sizeof( *m_pImageCommInfo ) * m_dwMaxCount );
	dwSize = sizeof( *m_pImageCommInfo ) * m_dwMaxCount;

	if( !::ReadFile( m_hFile, m_pImageCommInfo, dwSize, &dwRead, NULL ) || dwSize != dwRead )
	{
		::MessageBox( NULL, _T("Cannot Read File!"), _T("Error!"), MB_OK | MB_ICONERROR );
		return FALSE;
	}

	return TRUE;
}

DWORD	CGdiPlus_TestDoc::GetImageResDataCount	()
{
	return m_dwMaxCount;
}

void	CGdiPlus_TestDoc::ReleaseImageData()
{	
	if( m_pImage != NULL )
	{
		delete m_pImage;
		m_pImage = NULL;
	}
}

void	CGdiPlus_TestDoc::ReleaseImageCommonInfo	()
{
	if( m_pImageCommInfo != NULL )
	{
		delete [] m_pImageCommInfo;
		m_pImageCommInfo = NULL;
	}	
}

Image*	CGdiPlus_TestDoc::GetImageData			()
{
	DWORD dwOffset; 
	DWORD dwLength; 

	DWORD	dwRead;
	DWORD	dwIndex = m_dwImageIndex;
	DWORD	dwWritten;
	
	BOOL	bRet = FALSE;

	LPVOID	pData	=	NULL;
	//HGLOBAL	hGlobal	=	NULL;

	LPSTREAM	pStream	=	NULL;

	ReleaseImageData();

	if( m_hFile == INVALID_HANDLE_VALUE )
	{
		goto e;
	}	

	dwIndex = m_dwImageIndex;

	dwOffset = m_pImageCommInfo[ dwIndex ].nOffset;
	dwLength = m_pImageCommInfo[ dwIndex ].nDataLen;
	
	if( ::SetFilePointer( m_hFile, dwOffset, NULL, FILE_BEGIN ) == 0xFFFFFFFF )
	{
		::MessageBox( NULL, _T("FILEPOINTER ERROR!"), _T("Error!"), MB_OK | MB_ICONERROR );
		goto e;
	}

	//hGlobal = GlobalAlloc( GMEM_MOVEABLE | GMEM_ZEROINIT, dwLength );

	//if( hGlobal == NULL )
	//{
	//	::MessageBox( NULL, _T("Memory Allocation Error!"), _T("Error!"), MB_OK | MB_ICONERROR );
	//	goto e;
	//}

	//pData = ::GlobalLock( hGlobal );

	//if( pData == NULL )
	//{
	//	::MessageBox( NULL, _T("GlobalLock Error!"), _T("Error!"), MB_OK | MB_ICONERROR );
	//	goto e;
	//}

	pData = new BYTE[ dwLength ];
	
	memset( (BYTE*)pData, 0x00, sizeof( BYTE ) * dwLength );	

	if( !::ReadFile( m_hFile, (BYTE*)pData, dwLength, &dwRead, NULL ) || dwRead != dwLength )
	{
		::MessageBox( NULL, _T("Cannot Read File!"), _T("Error!"), MB_OK | MB_ICONERROR );
		goto e;
	}

	//GlobalUnlock( hGlobal );

	CreateStreamOnHGlobal( NULL, TRUE, &pStream );

	pStream->Write( pData, dwRead, &dwWritten );
	
	m_pImage = Image::FromStream( pStream );

	pStream->Release();

	//GlobalFree( hGlobal );

	//hGlobal = NULL;

	bRet = TRUE;
e : 

	if( !bRet )
	{
		ReleaseImageData();	
	}

	return 	m_pImage;
}

void	CGdiPlus_TestDoc::NextImageIndex			()
{
	if( m_dwImageIndex + 1 >= m_dwMaxCount )
		m_dwImageIndex = 0;
	else
		m_dwImageIndex++;
}

void	CGdiPlus_TestDoc::PrevImageIndex			()
{
	if( m_dwImageIndex == 0 )
	{
		m_dwImageIndex = m_dwMaxCount - 1;
	}
	else 
	{
		m_dwImageIndex--;
	}
}

DWORD	CGdiPlus_TestDoc::GetCurrentImageIndex	()
{
	return m_dwImageIndex;
}

void	CGdiPlus_TestDoc::Release()
{
	ReleaseImageData		();
	ReleaseImageCommonInfo	();
}
