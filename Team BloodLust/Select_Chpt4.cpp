#include "stdafx.h"
#include "Select_Chpt4.h"


CSelect_Chpt4::CSelect_Chpt4()
	:m_iDrawID(0)
{
}


CSelect_Chpt4::~CSelect_Chpt4()
{
	Release();
}

void CSelect_Chpt4::Init()
{
	m_tRect.left = LONG(995);
	m_tRect.top = LONG(720);
	m_tRect.right = LONG(1075);
	m_tRect.bottom = LONG(805);
}

int CSelect_Chpt4::Update()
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

void CSelect_Chpt4::LateUpdate()
{
}

void CSelect_Chpt4::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	if (m_iDrawID == 1)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));
		BitBlt(hdc, 0, 0, WINCX * m_iDrawID, WINCY, hMemDC, m_tInfo.FCX * m_iDrawID, 0, SRCCOPY);
	}
}

void CSelect_Chpt4::Release()
{
}
