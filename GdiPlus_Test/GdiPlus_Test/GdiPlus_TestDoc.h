// GdiPlus_TestDoc.h : CGdiPlus_TestDoc 클래스의 인터페이스
//


#pragma once

typedef struct tagIMAGE_RES_HEADER
{
	LONG	nDate;
	LONG	nPreVer;
	LONG	nCurVer;
	UINT	nDataCnt;
}IMAGE_RES_HEADER;

typedef struct tagIMAGE_RES_RECORD
{
	DWORD	nOffset		;
	DWORD	nDataLen	;
	DWORD	btBitCount	: 8	;
	DWORD   biWidth		: 11;
	DWORD	biHeight	: 11;
	DWORD	btCompress	: 2	;		// 비압축 :IMAGE_UNCOMPRESSED_VALUE,  압축: IMAGE_COMPRESSED_VALUE
	DWORD	biPlanes    : 8	;
	DWORD	btWidth		: 11;
	DWORD	btHeight	: 11;
	DWORD	btReserved	: 2	;
}IMAGE_RES_RECORD, IMAGE_COMMON_INFO;

typedef struct _tagIMAGE_RES_RECORD_DATA
{
	IMAGE_RES_RECORD  stRecord;
	BYTE *	pData;
}IMAGE_RES_RECORD_DATA;


class CGdiPlus_TestDoc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	CGdiPlus_TestDoc();
	DECLARE_DYNCREATE(CGdiPlus_TestDoc)

// 특성입니다.
public:

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// 구현입니다.
public:
	virtual ~CGdiPlus_TestDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()

private : 
	void	ReleaseImageData		();
	void	ReleaseImageCommonInfo	();

public : 

	BOOL	ReadImageCommonInfo		();
	DWORD	GetImageResDataCount	();	
	
	Image*	GetImageData			();

	DWORD	GetCurrentImageIndex	();

	void	NextImageIndex			();
	void	PrevImageIndex			();
	void	Release					();

public : 
	HANDLE	m_hFile;

	DWORD					m_dwImageIndex;

	IMAGE_COMMON_INFO*		m_pImageCommInfo;
	Image*					m_pImage;
	DWORD					m_dwMaxCount;

	ULONG_PTR				m_gdiPlusToken;
	GdiplusStartupInput		m_gdiPlusStartUpInput;
};


