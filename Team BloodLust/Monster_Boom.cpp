#include "stdafx.h"
#include "Monster_Boom.h"


CMonster_Boom::CMonster_Boom()
{
	dwFrameTime = GetTickCount();
}


CMonster_Boom::~CMonster_Boom()
{
	Release();
}

void CMonster_Boom::Init()
{
	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 24;
	m_tFrame.iFrameScene = 0;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 10;
}

void CMonster_Boom::LateInit()
{
}

int CMonster_Boom::Update()
{
	if (dwFrameTime + 15 < GetTickCount())
	{
		m_tFrame.iFrameStart++;
		dwFrameTime = GetTickCount();
	}
	
	if (m_tFrame.iFrameStart >= 24)
	{
		return DEAD_EVENT;
	}


	return 0;
}

void CMonster_Boom::LateUpdate()
{
	
}

void CMonster_Boom::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));

	GdiTransparentBlt(hdc, m_tRect.left, m_tRect.top, 64, 100,
		hMemDC, m_tFrame.iFrameStart * 120, 0,
		120, 200, RGB(255, 0, 255));
}

void CMonster_Boom::Release()
{
}