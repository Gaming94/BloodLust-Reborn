#include "stdafx.h"
#include "Select_Chpt2.h"


CSelect_Chpt2::CSelect_Chpt2()
	:m_iDrawID(0)
{
}


CSelect_Chpt2::~CSelect_Chpt2()
{
	Release();
}

void CSelect_Chpt2::Init()
{
	m_tRect.left = LONG(560);
	m_tRect.top = LONG(270);
	m_tRect.right = LONG(635);
	m_tRect.bottom = LONG(360);
}

int CSelect_Chpt2::Update()
{
	POINT pt = {};
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	if (PtInRect(&m_tRect, pt))
	{
		m_iDrawID = 1;
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
		}
		if (CKeyMgr::GetInstance()->KeyDown('Y'))
		{
		}
		if (CKeyMgr::GetInstance()->KeyDown('N'))
		{
		}
	}
	else
	{
		m_iDrawID = 0;
	}

	return 0;
}

void CSelect_Chpt2::LateUpdate()
{
}

void CSelect_Chpt2::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	if (m_iDrawID == 1)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));
		BitBlt(hdc, 0, 0, WINCX * m_iDrawID, WINCY, hMemDC, m_tInfo.FCX * m_iDrawID, 0, SRCCOPY);
	}
}

void CSelect_Chpt2::Release()
{
}
