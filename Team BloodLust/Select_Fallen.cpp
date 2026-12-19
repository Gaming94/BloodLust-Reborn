#include "stdafx.h"
#include "Select_Fallen.h"


CSelect_Fallen::CSelect_Fallen()
	: m_FrameKey(L""), m_iDrawID(0), m_YorNo(false), m_Select(false), m_Card(false)
{
}


CSelect_Fallen::~CSelect_Fallen()
{
	Release();
}

void CSelect_Fallen::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/Lord_Fallen.bmp", L"SellectComplete");

	m_tRect.left = LONG(190);
	m_tRect.right = LONG(570);
	m_tRect.top = LONG(250);
	m_tRect.bottom = LONG(800);
}

void CSelect_Fallen::LateInit()
{
}

int CSelect_Fallen::Update()
{
	CObj::LateInit();



	return 0;
}

void CSelect_Fallen::LateUpdate()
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
			m_Card = true;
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
	DropCard();

}

void CSelect_Fallen::Render(HDC hdc)
{
	HDC hMemDC = nullptr;



	if (m_iDrawID == 1 && m_Select == false)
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
	if(m_Card == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"SellectComplete"));
		BitBlt(hdc, WINCX / 2 - 162, WINCY / 2 - 240, 324, 481, hMemDC, 0, 0, SRCCOPY);
	}
}

void CSelect_Fallen::Release()
{
}

void CSelect_Fallen::DropCard()
{
	if (CKeyMgr::GetInstance()->KeyDown(VK_SPACE))
	{
		m_Select = true;
	}

	if (m_Select == true)
	CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_TUTORIAL);
	return;
}
