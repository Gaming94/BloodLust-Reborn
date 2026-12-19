#include "stdafx.h"
#include "Select_Destroy.h"


CSelect_Destroy::CSelect_Destroy()
{
}


CSelect_Destroy::~CSelect_Destroy()
{
	Release();
}

void CSelect_Destroy::Init()
{
	m_tRect.left = LONG(1000);
	m_tRect.right = LONG(1350);
	m_tRect.top = LONG(250);
	m_tRect.bottom = LONG(800);
}

void CSelect_Destroy::LateInit()
{

}

int CSelect_Destroy::Update()
{
	CObj::LateInit();

	return 0;
}

void CSelect_Destroy::LateUpdate()
{
	POINT pt = {};
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	if (PtInRect(&m_tRect, pt))
	{
		//ShowCursor(false);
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
		//ShowCursor(true);
		m_iDrawID = 0;
		m_YorNo = false;
	}
}

void CSelect_Destroy::Render(HDC hdc)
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

void CSelect_Destroy::Release()
{
}
