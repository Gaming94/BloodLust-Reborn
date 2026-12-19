#include "stdafx.h"
#include "Knights.h"


CKnights::CKnights()
	:m_KnightsMaxCnt(100), RandMove(0)
{
}


CKnights::~CKnights()
{
	Release();
}

void CKnights::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assassin.bmp", L"Assassin");
}

void CKnights::LateInit()
{
	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 6;
	m_tFrame.iFrameScene = 1;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 100;

	m_eCurStance = DOWN;
	m_ePreStance = m_eCurStance;
	
	m_tInfo.FX = 750;
	m_tInfo.FY = 365;
	m_tInfo.FCX = 36;
	m_tInfo.FCY = 42;

	RandMove = rand() % 2;
	//RandMove = 0;
	//RandMove = 1;
}

int CKnights::Update()
{

	if (m_tInfo.FY <= 425)
	{
		m_tInfo.FY++;
	}
	else
	{
		switch (RandMove)
		{
		case 0:
			if (m_tInfo.FX >= 690 && m_tInfo.FY <= 475)
			{
				m_tInfo.FX-=2;
				m_tInfo.FY++;
				
			}
			if (m_tInfo.FY >=457 && m_tInfo.FY <= 520)
			{
				m_eCurStance = RIGHT_DOWN;
				m_tInfo.FX++;
				m_tInfo.FY++;
			}
			if (m_tInfo.FY >= 521 && m_tInfo.FY <= 765)
			{
				m_eCurStance = DOWN;
				m_tInfo.FX--;
				m_tInfo.FY += 2;
			}

			break;
		case 1:
			m_eCurStance = RIGHT_DOWN;
			if (m_tInfo.FX <= 894)
			{
				m_tInfo.FX++;
			}
			if (m_tInfo.FX >= 895)
			{
				m_tInfo.FX++;
				m_tInfo.FY++;
			}
			//system("cls");
			//cout << m_tInfo.FX << endl;
			break;
		}
	}
	if (m_bIsDead)
	{
		//피터져 죽는 모션
		CEffectMgr::GetInstance()->SetPosition(m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
		CEffectMgr::GetInstance()->Effect_Change(CEffectMgr::EFFECT_KNIGTS_DEATH);

		return DEAD_EVENT;
	}



	return 0;
}

void CKnights::LateUpdate()
{
	CObj::MoveFrame();
	SceneChange();
}

void CKnights::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	CObj::UpdateRect();
	
	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Assassin"));

	GdiTransparentBlt(hdc, m_tRect.left, m_tRect.top, (int)m_tInfo.FCX, (int)m_tInfo.FCY,
		hMemDC, m_tFrame.iFrameStart * (int)m_tInfo.FCX, m_tFrame.iFrameScene * (int)m_tInfo.FCY,
		(int)m_tInfo.FCX, (int)m_tInfo.FCY, RGB(98, 124, 76));

	if (CKeyMgr::GetInstance()->KeyPressing(VK_RETURN))
	{
		Rectangle(hdc, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	}

}

void CKnights::Release()
{
}

void CKnights::SceneChange()
{
	if (m_ePreStance != m_eCurStance)
	{
		switch (m_eCurStance)
		{
		case DOWN:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 6;
			m_tFrame.iFrameScene = 1;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 100;
			break;

		case RIGHT_DOWN:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 6;
			m_tFrame.iFrameScene = 0;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 100;
			break;
		}
		m_ePreStance = m_eCurStance;
	}
}

