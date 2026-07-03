// GdiPlus_Test.h : GdiPlus_Test 응용 프로그램에 대한 주 헤더 파일
//
#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"       // 주 기호입니다.


// CGdiPlus_TestApp:
// 이 클래스의 구현에 대해서는 GdiPlus_Test.cpp을 참조하십시오.
//

class CGdiPlus_TestApp : public CWinApp
{
public:
	CGdiPlus_TestApp();


// 재정의입니다.
public:
	virtual BOOL InitInstance();

	void	GetActiveView();

// 구현입니다.
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()

public : 
	HWND	m_hViewWnd;
};

extern CGdiPlus_TestApp theApp;