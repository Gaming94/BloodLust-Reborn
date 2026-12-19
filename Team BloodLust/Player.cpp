#include "stdafx.h"
#include "Monster_Boom.h"
#include "Ravenstern.h"
#include "Player.h"


CPlayer::CPlayer()
	:m_Player(nullptr), Lords_Order(false), m_iFrame(0), DestroyArmory(0), DestroyTreeCamp(0)
{
}


CPlayer::~CPlayer()
{
	Release();
}

void CPlayer::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/SmallSuccubus.bmp", L"Succubus");
	//CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assassin.bmp", L"Assassin");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/BOOM/Fire_Explosion.bmp", L"BOOM");

	
	if (m_Player == nullptr)
	{
		m_Player = new SPlayerInfo;
	}

	m_Player->Succubus = 200;
	m_Player->Incubus = 200;
	m_Player->DepPeople = 50;
}

void CPlayer::LateInit()
{
	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 10;
	m_tFrame.iFrameScene = 1;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 100;	// 0.2초 간격으로 애니메이션 재생.

	m_eCurStance = LD;
	m_ePreStance = m_eCurStance;


	int RandX = rand() % 2;
	int RandY = rand() % 953 + 50;
	
	m_tInfo.FCX = 70;
	m_tInfo.FCY = 73;
	
	if (RandX == 0)
	{
		m_tInfo.FX = WINCX - 100;
	}
	else
	{
		m_tInfo.FX = 100;
	}


	m_tInfo.FY = RandY;
}

int CPlayer::Update()
{
	CObj::LateInit();
	
	if (m_bIsDead)
	{
		CEffectMgr::GetInstance()->SetPosition(m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
		CEffectMgr::GetInstance()->Effect_Change(CEffectMgr::EFFECT_MONSTER_DEATH);			

		return DEAD_EVENT;
	}


	//좌상 출현
	if (m_tInfo.FX < 315 && m_tInfo.FY < 640)
	{
		m_tInfo.FX--;
		m_tInfo.FY += 2;
		m_eCurStance = LD;
	}
	//우상 출현
	if (m_tInfo.FX > 1266 && m_tInfo.FY < 650)
	{
		m_tInfo.FX++;
		m_tInfo.FY += 2;
		m_eCurStance = RD;
	}

	if (m_tInfo.FX <= WINCX / 2)
	{
		if (DestroyArmory == false)
		{
			m_eCurStance = LD;
			//아머리 부수기 전
			if (m_tInfo.FX >= 600)
			{
				m_tInfo.FX -= 2;
			}
			if (m_tInfo.FX <= 600)
			{
				m_tInfo.FX += 2;
			}
			if (m_tInfo.FY >= 840)
			{
				m_tInfo.FY--;
			}
			if (m_tInfo.FY <= 880)
			{
				m_tInfo.FY++;
			}
			
		}

		if (m_tInfo.FX == 600)
		{
			DestroyArmory = true;
		}
		if (m_tInfo.FX == 601)
		{
			DestroyArmory = true;
		}


		//아머리 부쉈음
		if (DestroyArmory == true)
		{
			m_eCurStance = UPPER;
			if (m_tInfo.FX <= 680)
			{
				m_tInfo.FX++;
			}
			m_tInfo.FY-=2;
			if (m_tInfo.FY >= 595)
			{
				m_tInfo.FY--;
				m_tInfo.FX++;
			}
		}


	}

	if (m_tInfo.FX >= WINCX / 2)
	{
		if (DestroyTreeCamp == false)
		{
			m_eCurStance = RD;
			//목재소 부수기 전
			if (m_tInfo.FX >= 1050)
			{
				m_tInfo.FX -= 2;
			}
			if (m_tInfo.FX <= 1050)
			{
				m_tInfo.FX += 2;
			}
			if (m_tInfo.FY >= 840)
			{
				m_tInfo.FY--;
			}
			if (m_tInfo.FY <= 880)
			{
				m_tInfo.FY++;
			}
		}

		//목재소 부셨음
		if (m_tInfo.FX == 1052)
		{
			DestroyTreeCamp = true;
		}
		if (m_tInfo.FX == 1051)
		{
			DestroyTreeCamp = true;
		}


		if (DestroyTreeCamp == true)
		{
			if (m_tInfo.FY > 750)
			{
				m_tInfo.FY--;
				if (m_tInfo.FX <= 1088)
				{
					m_tInfo.FX++;
				}
			}
			if (m_tInfo.FY <= 750)
			{
				m_tInfo.FX--;
				m_tInfo.FY--;
			}
			if (m_tInfo.FY <= 680)
			{
				m_tInfo.FX++;
				m_tInfo.FY--;
			}
			if (m_tInfo.FY <= 615)
			{
				m_tInfo.FX-=2;
				m_tInfo.FY--;
			}
		}
	}

	//		break;
	//	case RAVEN_TREECAMP:
	//		if (m_tInfo.FX >= 960)
	//		{
	//			m_tInfo.FX-=2;
	//		}
	//		if (m_tInfo.FX <= 980)
	//		{
	//			m_tInfo.FX+=2;
	//		}
	//		if (m_tInfo.FY > 840)
	//		{
	//			m_tInfo.FY--;
	//		}
	//		if (m_tInfo.FY < 860)
	//		{
	//			m_tInfo.FY++;
	//		}
	//		break;
	//	case RAVEN_CASTLE:
	//		if (m_tInfo.FX > WINCX / 2)
	//		{
	//			m_tInfo.FX -= 2;
	//		}
	//		if (m_tInfo.FX < WINCX / 2)
	//		{
	//			m_tInfo.FX += 2;
	//		}
	//		if (m_tInfo.FY < WINCY / 2)
	//		{
	//			m_tInfo.FY++;
	//		}
	//		if (m_tInfo.FY > WINCY / 2)
	//		{
	//			m_tInfo.FY--;
	//		}
	//		break;
	//}
	
	return 0;
}

void CPlayer::LateUpdate()
{
	CObj::MoveFrame();
	SceneChange();
}

void CPlayer::Render(HDC hdc)
{

	HDC hMemDC = nullptr;
	CObj::UpdateRect();

	if (m_tInfo.FX > WINCX - 150 || m_tInfo.FX < 130 || m_tInfo.FY < 50 || m_tInfo.FY > 1003)
	{

	}
	else
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Succubus"));
		GdiTransparentBlt(hdc, m_tRect.left, m_tRect.top, (int)m_tInfo.FCX, (int)m_tInfo.FCY,
			hMemDC, m_tFrame.iFrameStart * (int)m_tInfo.FCX, m_tFrame.iFrameScene * (int)m_tInfo.FCY,
			(int)m_tInfo.FCX, (int)m_tInfo.FCY, RGB(98, 124, 76));
	}

	if (CKeyMgr::GetInstance()->KeyPressing(VK_RETURN))
	{
		Rectangle(hdc, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	}
}

void CPlayer::Release()
{
}

void CPlayer::SceneChange()
{
	if (m_ePreStance != m_eCurStance)
	{
		switch (m_eCurStance)
		{
		case RD:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 8;
			m_tFrame.iFrameScene = 0;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 100;	// 0.2초 간격으로 애니메이션 재생.
			break;

		case LD:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 8;
			m_tFrame.iFrameScene = 1;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 100;	// 0.2초 간격으로 애니메이션 재생.
			break;

		case UPPER:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 8;
			m_tFrame.iFrameScene = 4;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 100;
			break;
		}
		m_ePreStance = m_eCurStance;
	}
}
