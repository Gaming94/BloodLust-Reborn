#include "stdafx.h"
#include "CAtepaultL.h"


CCatepaultL::CCatepaultL()
	:m_MoveLimit(0), m_Position(0)
{
	dwMoveTime = GetTickCount();
}


CCatepaultL::~CCatepaultL()
{
	Release();
}

void CCatepaultL::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Catepault/CatePault_Lu2.bmp", L"CatePault_LU");
}

void CCatepaultL::LateInit()
{
	m_Position = rand() % 3;

	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 1;
	m_tFrame.iFrameScene = 0;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 2000;	// 0.2초 간격으로 애니메이션 재생.

	m_tInfo.FCX = 106;
	m_tInfo.FCY = 86;


	switch (m_Position)
	{
	case 0:
		m_tInfo.FX = 175;
		m_tInfo.FY = 100;
		break;
	case 1:
		m_tInfo.FX = 205;
		m_tInfo.FY = 300;
		break;
	case 2:
		m_tInfo.FX = 175;
		m_tInfo.FY = 200;
		break;
	}
}

int CCatepaultL::Update()
{


	if (m_Position == 0)
	{
		if (dwMoveTime + 20 < GetTickCount() && m_MoveLimit <= 70)
		{
			m_tInfo.FX++;
			m_tInfo.FY++;
			m_MoveLimit++;
			dwMoveTime = GetTickCount();
		}
	}

	if (m_Position == 1)
	{
		if (dwMoveTime + 20 < GetTickCount() && m_MoveLimit <= 100)
		{
			m_tInfo.FX++;
			m_tInfo.FY++;
			m_MoveLimit++;
			dwMoveTime = GetTickCount();
		}
	}

	if (m_Position == 2)
	{
		if (dwMoveTime + 20 < GetTickCount() && m_MoveLimit <= 120)
		{
			m_tInfo.FX++;
			m_tInfo.FY++;
			m_MoveLimit++;
			dwMoveTime = GetTickCount();
		}
	}

	return 0;
}

void CCatepaultL::LateUpdate()
{
	CObj::MoveFrame();
}

void CCatepaultL::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	CObj::UpdateRect();

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"CatePault_LU"));
	GdiTransparentBlt(hdc, m_tRect.left, m_tRect.top, (int)m_tInfo.FCX, (int)m_tInfo.FCY,
		hMemDC, m_tFrame.iFrameStart * (int)m_tInfo.FCX, m_tFrame.iFrameScene * (int)m_tInfo.FCY,
		(int)m_tInfo.FCX, (int)m_tInfo.FCY, RGB(98, 124, 76));
}

void CCatepaultL::Release()
{
}
