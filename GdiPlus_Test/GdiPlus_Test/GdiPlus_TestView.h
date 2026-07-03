// GdiPlus_TestView.h : CGdiPlus_TestView 클래스의 인터페이스
//


#pragma once


class CGdiPlus_TestView : public CView
{
protected: // serialization에서만 만들어집니다.
	CGdiPlus_TestView();
	DECLARE_DYNCREATE(CGdiPlus_TestView)

// 특성입니다.
public:
	CGdiPlus_TestDoc* GetDocument() const;

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 구현입니다.
public:
	virtual ~CGdiPlus_TestView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()

public : 
	afx_msg void OnMyFileOpen();

	afx_msg LRESULT OnRequestOkBtnClicked(WPARAM, LPARAM);
	afx_msg LRESULT OnRequestCancelBtnClicked(WPARAM, LPARAM);
	afx_msg LRESULT OnRequestPrevBtnClicked(WPARAM, LPARAM);
	afx_msg LRESULT OnRequestNextBtnClicked(WPARAM, LPARAM);
	afx_msg LRESULT OnRequestMaxCount(WPARAM, LPARAM);
	afx_msg LRESULT OnRequestCurIndex(WPARAM, LPARAM);
	afx_msg LRESULT OnRequestGetImageData(WPARAM, LPARAM);	
	afx_msg LRESULT	OnSettingViewerDlgHwnd(WPARAM wParam, LPARAM lParam );

public :

	HWND	m_hViewerDlg;
};

#ifndef _DEBUG  // GdiPlus_TestView.cpp의 디버그 버전
inline CGdiPlus_TestDoc* CGdiPlus_TestView::GetDocument() const
   { return reinterpret_cast<CGdiPlus_TestDoc*>(m_pDocument); }
#endif

