#include "stdafx.h"
#include "Knights_Boom.h"


CKnights_Boom::CKnights_Boom()
{
	dwFrameTime = GetTickCount();
}


CKnights_Boom::~CKnights_Boom()
{
	Release();
}

void CKnights_Boom::Init()
{
	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 6;
	m_tFrame.iFrameScene = 0;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 50;
}

void CKnights_Boom::LateInit()
{

}

int CKnights_Boom::Update()
{
	if (dwFrameTime + 15 < GetTickCount())
	{
		m_tFrame.iFrameStart++;
		if (m_tFrame.iFrameStart >= 6 && m_tFrame.iFrameScene != 1)
		{
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameScene++;
		}
		dwFrameTime = GetTickCount();
	}

	if (m_tFrame.iFrameStart >= 6 && m_tFrame.iFrameScene ==1)
	{
		return DEAD_EVENT;
	}
	return 0;
}

void CKnights_Boom::LateUpdate()
{
}

void CKnights_Boom::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));

	GdiTransparentBlt(hdc, m_tRect.left - 125, m_tRect.top, 214, 100,
		hMemDC, m_tFrame.iFrameStart * 214, m_tFrame.iFrameScene * 133,
		214, 133, RGB(98, 124, 76));
}

void CKnights_Boom::Release()
{
}
