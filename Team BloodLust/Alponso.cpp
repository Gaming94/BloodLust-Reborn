#include "stdafx.h"
#include "Alponso.h"


CAlponso::CAlponso()
	:m_iFrame(0), m_pFrameKey(L""), m_MagicCircle(0), m_Character_IDLE(0), m_DragonBreath(0), m_Waterfloat(0), m_RectAnaconda(0), m_AnacondaY(0)
{
	dwOldTime = GetTickCount();
}


CAlponso::~CAlponso()
{
	Release();
}

void CAlponso::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/BitMap/Alponso_LeftDown2.bmp", L"Alponso_LD");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/BitMap/Alponso_RightDown2.bmp", L"Alponso_RD");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/BitMap/Alponso_LeftUp2.bmp", L"Alponso_LU");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/BitMap/Alponso_RightUp2.bmp", L"Alponso_RU");

	//스킬
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/MagicCircle2.bmp", L"MagicCircle");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/Skill_Dragon/DragonBreath.bmp", L"SkillDragon");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/Skill_Waterfloat/Waterfloat.bmp", L"SkillWater");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/Skill_Anaconda/Rect_Anaconda.bmp", L"SkillAnaconda");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/Skill_Anaconda/UpGate.bmp", L"UpGate");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Alponso/Skill_Anaconda/DownGate.bmp", L"DownGate");

	m_AlponsoHP = 500;

	m_pFrameKey = L"Alponso_RU";	
	m_eAlponso_CurStance = AlponsoID::IDLE;
	m_eAlponso_PreStance = m_eAlponso_CurStance;

	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 8;
	m_tFrame.iFrameScene = 0;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 200;	// 0.2초 간격으로 애니메이션 재생.

	m_tInfo.FCX = 33;
	m_tInfo.FCY = 57;

	m_tInfo.FX = 700;
	m_tInfo.FY = 655;
	
	m_fSpeed = 4;
	
}

void CAlponso::LateInit()
{

}

int CAlponso::Update()
{
	CObj::LateInit();
	
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	if (m_Character_IDLE == false)
	{
		m_eAlponso_CurStance = AlponsoID::IDLE;
	}
	
	
	//유성우 스킬
	if (CKeyMgr::GetInstance()->KeyPressing('1'))
	{
		//불값을 줘서 마우스 사라지게 하고 마법진이 나타난다
		m_MagicCircle = true;
	}
	if (m_MagicCircle == true)
	{
		ShowCursor(false);
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			m_MagicCircle = false;
			m_Character_IDLE = true;
			m_eAlponso_CurStance = AlponsoID::SKILL;
		}
	}
	if (m_MagicCircle == false)
	{
		ShowCursor(true);
	}

	//드래곤 브레스
	if (CKeyMgr::GetInstance()->KeyPressing('2'))
	{
		m_DragonBreath = true;
	}
	if (m_DragonBreath == true)
	{
		m_eAlponso_CurStance = AlponsoID::SKILL;
		m_eAlponso_CurStance = AlponsoID::SUMMON_DRAGON;
		
	}

	//물폭탄
	if (CKeyMgr::GetInstance()->KeyPressing('3'))
	{
		m_Waterfloat = true;
	}
	if (m_Waterfloat == true)
	{
		m_eAlponso_CurStance = AlponsoID::SKILL;
		m_eAlponso_CurStance = AlponsoID::WATER_FLOAT;
	}

	//아나콘다
	if (CKeyMgr::GetInstance()->KeyPressing('4'))
	{
		m_eAlponso_CurStance = AlponsoID::SKILL;
		m_RectAnaconda = true;
	}
	if (m_RectAnaconda == true)
	{
		m_eAlponso_CurStance = AlponsoID::RECT_ANACONDA;
	}

	//일반 공격
	if (CKeyMgr::GetInstance()->KeyPressing('A'))
	{
		m_Character_IDLE = true;
		m_eAlponso_CurStance = AlponsoID::ATTACK;
	}
	if (CKeyMgr::GetInstance()->KeyPressing('S'))
	{
		m_Character_IDLE = true;
		m_eAlponso_CurStance = AlponsoID::UPPER;
	}


	if (CKeyMgr::GetInstance()->KeyPressing(VK_UP))
	{
		m_tInfo.FY -= m_fSpeed;
		m_pFrameKey = L"Alponso_RU";
		m_eAlponso_CurStance = AlponsoID::WALK;
	}
	else if (CKeyMgr::GetInstance()->KeyPressing(VK_DOWN))
	{
		m_tInfo.FY += m_fSpeed;
		m_pFrameKey = L"Alponso_LD";
		m_eAlponso_CurStance = AlponsoID::WALK;
	}

	if (CKeyMgr::GetInstance()->KeyPressing(VK_RIGHT))
	{
		m_tInfo.FX += m_fSpeed;
		m_pFrameKey = L"Alponso_RD";
		m_eAlponso_CurStance = AlponsoID::WALK;
		if (CKeyMgr::GetInstance()->KeyPressing(VK_UP))
		{
			m_pFrameKey = L"Alponso_RU";
		}
	}

	else if(CKeyMgr::GetInstance()->KeyPressing(VK_LEFT))
	{
		m_tInfo.FX-= m_fSpeed;
		m_pFrameKey = L"Alponso_LD";
		m_eAlponso_CurStance = AlponsoID::WALK;
		if (CKeyMgr::GetInstance()->KeyPressing(VK_UP))
		{
			m_pFrameKey = L"Alponso_LU";
		}
	}

	if (m_tFrame.iFrameStart == m_tFrame.iFrameEnd)
	{
		m_Character_IDLE = false;
	}
	//IsOffSet();
	
	return 0;
}

void CAlponso::LateUpdate()
{
	CKeyMgr::GetInstance()->UpdateKey();
	CObj::MoveFrame();
	CObj::MoveSkillFrame();
	SceneChange();
}

void CAlponso::Render(HDC hdc)
{
	CObj::UpdateRect();

	HDC hMemDC = nullptr;
	int iScrollX = (int)CScrollMgr::GetScrollX();

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));

	GdiTransparentBlt(hdc, m_tRect.left + iScrollX, m_tRect.top, (int)m_tInfo.FCX * 2, (int)m_tInfo.FCY * 2,
		hMemDC, m_tFrame.iFrameStart * (int)m_tInfo.FCX, m_tFrame.iFrameScene * (int)m_tInfo.FCY,
		(int)m_tInfo.FCX, (int)m_tInfo.FCY, RGB(98, 124, 76));

	if (m_MagicCircle == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"MagicCircle"));
		GdiTransparentBlt(hdc, pt.x - 600 * 0.25, pt.y - 600 * 0.25, 600 * 0.5, 600 * 0.5,
			hMemDC, m_tSkillFrame.iFrameStart * 600, m_tSkillFrame.iFrameScene * 600,
			600, 600, RGB(98, 124, 76));
	}

	if (m_DragonBreath == true)
	{
		if (m_tSkillFrame.iFrameStart == m_tSkillFrame.iFrameEnd)
		{
			m_tSkillFrame.iFrameScene = 1;
			m_tSkillFrame.iFrameStart = 0;
		}
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"SkillDragon"));
		GdiTransparentBlt(hdc, 0, 0, 1270 + 300, 704,
			hMemDC, m_tSkillFrame.iFrameStart * 1269, m_tSkillFrame.iFrameScene * 704,
			1269, 704, RGB(0, 0, 0));

		if (m_tSkillFrame.iFrameScene == 1 && m_tSkillFrame.iFrameStart >= 9)
		{
			m_DragonBreath = false;
			m_eAlponso_CurStance = AlponsoID::IDLE;
			m_tSkillFrame.iFrameStart = 0;
			m_tSkillFrame.iFrameScene = 0;
		}
	}

	if (m_Waterfloat == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"SkillWater"));
		GdiTransparentBlt(hdc, m_tInfo.FX, m_tInfo.FY - 100, 36, 55,
			hMemDC, m_tSkillFrame.iFrameStart * 36, 0,
			36, 55, RGB(98, 124, 76));
		if (m_tSkillFrame.iFrameScene == 0 && m_tSkillFrame.iFrameStart >= 9)
		{
			m_Waterfloat = false;
			m_eAlponso_CurStance = AlponsoID::IDLE;
			m_tSkillFrame.iFrameStart = 0;
			m_tSkillFrame.iFrameScene = 0;
		}
	}

	if (m_RectAnaconda == true)
	{
		if (m_AnacondaY <= 50)
		{
			m_AnacondaY++;
		}
		if (m_AnacondaY <= 400 && m_AnacondaY >= 49)
		{
			m_AnacondaY+=10;
		}

		if (m_tSkillFrame.iFrameScene == 2 && m_tSkillFrame.iFrameStart >= 8)
		{
			m_AnacondaY -= 20;
		}
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"UpGate"));
		GdiTransparentBlt(hdc, 655, 200 - m_AnacondaY, 875, 300,
			hMemDC, 0, 0,
			279, 127, RGB(0, 0, 0));
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"DownGate"));
		GdiTransparentBlt(hdc, 655, 500 + m_AnacondaY, 875, 100,
			hMemDC, 0, 0,
			279, 32, RGB(0, 0, 0));

		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"SkillAnaconda"));
		GdiTransparentBlt(hdc, 800, 500 - m_AnacondaY, 590, m_AnacondaY + m_AnacondaY,
			hMemDC, m_tSkillFrame.iFrameStart * 590, m_tSkillFrame.iFrameScene * 800,
			590, 800, RGB(98, 124, 76));
		if (m_tSkillFrame.iFrameStart == m_tSkillFrame.iFrameEnd && m_tSkillFrame.iFrameScene != 4)
		{
			m_tSkillFrame.iFrameScene++;
			m_tSkillFrame.iFrameStart = 0;
		}
		if (m_tSkillFrame.iFrameScene == 2 && m_tSkillFrame.iFrameStart >= 15)
		{
			m_RectAnaconda = false;
			m_tSkillFrame.iFrameStart = 0;
			m_tSkillFrame.iFrameScene = 0;
			m_AnacondaY = 0;
		}
	}
	if (CKeyMgr::GetInstance()->KeyPressing(VK_RETURN))
	{
		CObj::UpdateRect();
		Rectangle(hdc, m_tRect.left, m_tRect.top, m_tRect.right + m_tRect.right - m_tRect.left, m_tRect.bottom + m_tRect.bottom - m_tRect.top);
	}
}

void CAlponso::Release()
{
}

void CAlponso::IsOffSet()
{
	int iOffSet = WINCX / 2;	// 화면좌표
	int iScrollX = (int)CScrollMgr::GetScrollX();

	// 현재 좌표 비교는 화면 vs 화면으로..
	if (iOffSet + 600 < m_tInfo.FX + iScrollX)
		CScrollMgr::SetScrollX(-m_fSpeed);

	if (iOffSet - 600 > m_tInfo.FX + iScrollX)
		CScrollMgr::SetScrollX(m_fSpeed);
}

void CAlponso::SceneChange()
{
	if (m_eAlponso_PreStance != m_eAlponso_CurStance)
	{
		switch (m_eAlponso_CurStance)
		{
		case AlponsoID::IDLE:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 8;
			m_tFrame.iFrameScene = 0;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;
		case AlponsoID::WALK:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 5;
			m_tFrame.iFrameScene = 1;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;
		case AlponsoID::SKILL:
			m_tSkillFrame.iFrameStart = 0;
			m_tSkillFrame.iFrameEnd = 4;
			m_tSkillFrame.iFrameScene = 4;
			m_tSkillFrame.dwFrameTime = GetTickCount();
			m_tSkillFrame.dwFrameSpd = 200;
			break;
		case AlponsoID::ATTACK:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 4;
			m_tFrame.iFrameScene = 3;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;

		case AlponsoID::UPPER:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.iFrameScene = 2;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;

		case AlponsoID::SUMMON_DRAGON:
			m_tSkillFrame.iFrameStart = 0;
			m_tSkillFrame.iFrameEnd = 10;
			m_tSkillFrame.iFrameScene = 0;
			m_tSkillFrame.dwFrameTime = GetTickCount();
			m_tSkillFrame.dwFrameSpd = 110;
			break;

		case AlponsoID::WATER_FLOAT:
			m_tSkillFrame.iFrameStart = 0;
			m_tSkillFrame.iFrameEnd = 10;
			m_tSkillFrame.iFrameScene = 0;
			m_tSkillFrame.dwFrameTime = GetTickCount();
			m_tSkillFrame.dwFrameSpd = 100;
			break;

		case AlponsoID::RECT_ANACONDA:
			//m_tFrame.iFrameStart = 0;
			//m_tFrame.iFrameEnd = 4;
			//m_tFrame.iFrameScene = 4;
			//m_tFrame.dwFrameTime = GetTickCount();
			//m_tFrame.dwFrameSpd = 200;

			m_tSkillFrame.iFrameStart = 0;
			m_tSkillFrame.iFrameEnd = 16;
			m_tSkillFrame.iFrameScene = 0;
			m_tSkillFrame.dwFrameTime = GetTickCount();
			m_tSkillFrame.dwFrameSpd = 70;
			break;
		}
		m_eAlponso_PreStance = m_eAlponso_CurStance;
	}
}
