#include "stdafx.h"
#include "Select_Plague.h"


CSelect_Plague::CSelect_Plague()
	:m_YorNo(false)
{
}


CSelect_Plague::~CSelect_Plague()
{
	Release();
}

void CSelect_Plague::Init()
{
	m_tRect.left = LONG(600);
	m_tRect.right = LONG(975);
	m_tRect.top = LONG(250);
	m_tRect.bottom = LONG(800);
}

void CSelect_Plague::LateInit()
{
}

int CSelect_Plague::Update()
{
	CObj::LateInit();

	return 0;
}

void CSelect_Plague::LateUpdate()
{
	POINT pt = {};
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	if (PtInRect(&m_tRect, pt))
	{
		m_iDrawID = 1;
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			m_YorNo = true;
		}
		if (CKeyMgr::GetInstance()->KeyDown('Y'))
		{
			CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_TUTORIAL);
		}
		if (CKeyMgr::GetInstance()->KeyDown('N'))
		{
			m_YorNo = false;
		}
	}
	else
	{
		m_iDrawID = 0;
		m_YorNo = false;
	}

}

void CSelect_Plague::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	if (m_iDrawID == 1)
	{
		if (m_YorNo == true)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_DownFrameKey));
			BitBlt(hdc, 0, 0, WINCX * m_iDrawID, WINCY, hMemDC, m_tInfo.FCX * m_iDrawID, 0, SRCCOPY);
		}
		else
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_FrameKey));
			BitBlt(hdc, 0, 0, WINCX * m_iDrawID, WINCY, hMemDC, m_tInfo.FCX * m_iDrawID, 0, SRCCOPY);
		}
	}
}

void CSelect_Plague::Release()
{
}
