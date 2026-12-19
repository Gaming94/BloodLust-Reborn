#include "stdafx.h"
#include "Catepault.h"


CCatepault::CCatepault()
	:m_MoveLimit(0), m_Position(0)
{
	dwMoveTime = GetTickCount();
}


CCatepault::~CCatepault()
{
	Release();
}

void CCatepault::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Catepault/CatePault_RU2.bmp", L"CatePault_RU");
}

void CCatepault::LateInit()
{
	m_Position = rand() % 3;

	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 1;
	m_tFrame.iFrameScene = 0;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 1000;

	m_tInfo.FCX = 106;
	m_tInfo.FCY = 86;


	switch (m_Position)
	{
		case 0:
			m_tInfo.FX = 1375;
			m_tInfo.FY = 100;
			break;
		case 1:
			m_tInfo.FX = 1275;
			m_tInfo.FY = 300;
			break;
		case 2:
			m_tInfo.FX = 1275;
			m_tInfo.FY = 150;
			break;
	}
}

int CCatepault::Update()
{
	//if (m_bIsDead)
	//{
	//	
	//}
	
	if (dwMoveTime + 20 < GetTickCount() && m_MoveLimit <=70)
	{
		m_tInfo.FX--;
		m_tInfo.FY++;
		m_MoveLimit++;
		dwMoveTime = GetTickCount();
	}

	m_RandX = rand() % 10;
	m_RandY = rand() % 10;

	return 0;
}

void CCatepault::LateUpdate()
{
	MoveFrame();
}

void CCatepault::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	CObj::UpdateRect();

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"CatePault_RU"));
	GdiTransparentBlt(hdc, m_tRect.left, m_tRect.top, (int)m_tInfo.FCX, (int)m_tInfo.FCY,
		hMemDC, m_tFrame.iFrameStart * (int)m_tInfo.FCX, m_tFrame.iFrameScene * (int)m_tInfo.FCY,
		(int)m_tInfo.FCX, (int)m_tInfo.FCY, RGB(98, 124, 76));
}

void CCatepault::Release()
{
}
