#include "stdafx.h"
#include "WorldMap.h"
#include "Select_Chpt1.h"


CSelect_Chpt1::CSelect_Chpt1()
	:m_iDrawID(0), m_Clear(0)
{
}


CSelect_Chpt1::~CSelect_Chpt1()
{
	Release();
}

void CSelect_Chpt1::Init()
{
	m_tRect.left = LONG(500);
	m_tRect.top = LONG(670);
	m_tRect.right = LONG(600);
	m_tRect.bottom = LONG(755);
}

void CSelect_Chpt1::LateInit()
{
}

int CSelect_Chpt1::Update()
{
	return 0;
}

void CSelect_Chpt1::LateUpdate()
{
	POINT pt = {};
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	if (PtInRect(&m_tRect, pt))
	{
		m_iDrawID = 1;
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1);
			return;
		}
	}
	else
	{
		m_iDrawID = 0;
	}
}

void CSelect_Chpt1::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	if (m_iDrawID == 1 && m_Clear == false)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));
		BitBlt(hdc, 0, 0, WINCX * m_iDrawID, WINCY, hMemDC, m_tInfo.FCX * m_iDrawID, 0, SRCCOPY);
	}
	else if (m_iDrawID == 1 && m_Clear == true)
	{
		//파괴된 이미지
	}
}

void CSelect_Chpt1::Release()
{
}
