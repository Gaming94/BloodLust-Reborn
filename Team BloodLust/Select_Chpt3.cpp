#include "stdafx.h"
#include "Select_Chpt3.h"


CSelect_Chpt3::CSelect_Chpt3()
	:m_iDrawID(0)
{
}


CSelect_Chpt3::~CSelect_Chpt3()
{
	Release();
}

void CSelect_Chpt3::Init()
{
	m_tRect.left = LONG(960);
	m_tRect.top = LONG(340);
	m_tRect.right = LONG(1045);
	m_tRect.bottom = LONG(425);
}

int CSelect_Chpt3::Update()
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

void CSelect_Chpt3::LateUpdate()
{
}

void CSelect_Chpt3::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	if (m_iDrawID == 1)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));
		BitBlt(hdc, 0, 0, WINCX * m_iDrawID, WINCY, hMemDC, m_tInfo.FCX * m_iDrawID, 0, SRCCOPY);
	}
}

void CSelect_Chpt3::Release()
{
}
