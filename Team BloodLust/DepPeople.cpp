#include "stdafx.h"
#include "DepPeople.h"


CDepPeople::CDepPeople()
	:x(0)
{
}


CDepPeople::~CDepPeople()
{
	Release();
}

void CDepPeople::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/DepPeople.bmp", L"DepPeople");
}

void CDepPeople::LateInit()
{
	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 6;
	m_tFrame.iFrameScene = 0;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 500;

	m_tInfo.FCX = 69;
	m_tInfo.FCY = 80;
}

int CDepPeople::Update()
{
	//위치 기반플레이어꺼 가져온다
	if (m_bIsDead)
	{
		CEffectMgr::GetInstance()->SetPosition(m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
		CEffectMgr::GetInstance()->Effect_Change(CEffectMgr::EFFECT_KNIGTS_DEATH);

		return DEAD_EVENT;
	}

	if (m_tInfo.FX <= 680)
	{
		m_tInfo.FX++;
	}
	//m_tInfo.FY -= 2;
	if (m_tInfo.FY >= 595)
	{
		m_tInfo.FY--;
		//m_tInfo.FX++;
	}

	return 0;
}

void CDepPeople::LateUpdate()
{
}

void CDepPeople::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	CObj::UpdateRect();

	if (x <= 5)
	{
		x++;
		if (x == 5)
		{
			x = 0;
		}
	}

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"DepPeople"));

	GdiTransparentBlt(hdc, m_tRect.left, m_tRect.top, (int)m_tInfo.FCX, (int)m_tInfo.FCY,
		hMemDC, x * (int)m_tInfo.FCX, m_tFrame.iFrameScene * (int)m_tInfo.FCY,
		(int)m_tInfo.FCX, (int)m_tInfo.FCY, RGB(98, 124, 76));

	if (CKeyMgr::GetInstance()->KeyPressing(VK_RETURN))
	{
		Rectangle(hdc, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	}

}

void CDepPeople::Release()
{
}
