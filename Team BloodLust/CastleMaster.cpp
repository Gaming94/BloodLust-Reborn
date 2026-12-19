#include "stdafx.h"
#include "CastleMaster.h"


CCastleMaster::CCastleMaster()
	:m_pFrameKey(L""), m_Explain(false)
{
	dwOldTime = GetTickCount();
}


CCastleMaster::~CCastleMaster()
{
	Release();
}

void CCastleMaster::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/CastleMaster/CastleMaster_LeftDown.bmp", L"CastleMaster_LD");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/CastleMaster/CastleMaster_RightDown.bmp", L"CastleMaster_RD");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/CastleMaster/CastleMaster_RightUp.bmp", L"CastleMaster_RU");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/CastleMaster/CastleMaster_LeftUp.bmp", L"CastleMaster_LU");

	m_CastleMasterHP = 500;

	m_pFrameKey = L"CastleMaster_LD";
	m_eCastleMaster_CurStance = CastleMasterID::IDLE;
	m_eCastleMaster_PreStance = m_eCastleMaster_CurStance;

	m_tFrame.iFrameStart = 0;
	m_tFrame.iFrameEnd = 5;
	m_tFrame.iFrameScene = 0;
	m_tFrame.dwFrameTime = GetTickCount();
	m_tFrame.dwFrameSpd = 200;	// 0.2초 간격으로 애니메이션 재생.

	m_tInfo.FCX = 41;
	m_tInfo.FCY = 59;

	m_tInfo.FX = 1050;
	m_tInfo.FY = 320;

	m_fSpeed = 2;
}

void CCastleMaster::LateInit()
{
}

int CCastleMaster::Update()
{
	//system("cls");
	//cout << m_tInfo.FX << endl;

	if (m_CastleMasterHP <= 0)
	{
		//씬전환하고 죽는다

		//쥬금..ㅠㅠ
		return DEAD_EVENT;
	}

	CObj::LateInit();

	if (m_Explain == true)
	{
		m_eCastleMaster_CurStance = CastleMasterID::IDLE;
	}



	if (m_tInfo.FX < pTarget->GetInfo().FX && fabs(m_tInfo.FX - pTarget->GetInfo().FX) > 43)
	{
		m_tInfo.FX += m_fSpeed;
		m_pFrameKey = L"CastleMaster_RD";
	}
	else if (m_tInfo.FX >= pTarget->GetInfo().FX && fabs(m_tInfo.FX - pTarget->GetInfo().FX) > 43)
	{
		m_tInfo.FX -= m_fSpeed;
		m_pFrameKey = L"CastleMaster_LD";
	}
	if (m_tInfo.FY <= pTarget->GetInfo().FY && fabs(m_tInfo.FY - pTarget->GetInfo().FY) > 57)
	{
		m_tInfo.FY += m_fSpeed;
		
	}
	else if (m_tInfo.FY >= pTarget->GetInfo().FY&& fabs(m_tInfo.FY - pTarget->GetInfo().FY) > 57)
	{
		m_tInfo.FY -= m_fSpeed;
		m_pFrameKey = L"CastleMaster_RU";
	}

	return 0;
}

void CCastleMaster::LateUpdate()
{
	CKeyMgr::GetInstance()->UpdateKey();
	CObj::MoveFrame();
	SceneChange();
}

void CCastleMaster::Render(HDC hdc)
{
	CObj::UpdateRect();

	HDC hMemDC = nullptr;
	int iScrollX = (int)CScrollMgr::GetScrollX();

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(m_pFrameKey));

	GdiTransparentBlt(hdc, m_tRect.left + iScrollX, m_tRect.top, (int)m_tInfo.FCX * 2, (int)m_tInfo.FCY * 2,
		hMemDC, m_tFrame.iFrameStart * (int)m_tInfo.FCX, m_tFrame.iFrameScene * (int)m_tInfo.FCY,
		(int)m_tInfo.FCX, (int)m_tInfo.FCY, RGB(101, 141, 209));

	if (CKeyMgr::GetInstance()->KeyPressing(VK_RETURN))
	{
		CObj::UpdateRect();
		Rectangle(hdc, m_tRect.left, m_tRect.top, m_tRect.right + m_tRect.right - m_tRect.left, m_tRect.bottom + m_tRect.bottom - m_tRect.top);
	}
}

void CCastleMaster::Release()
{
}

void CCastleMaster::IsOffSet()
{
	int iOffSet = WINCX / 2;	// 화면좌표
	int iScrollX = (int)CScrollMgr::GetScrollX();

	// 현재 좌표 비교는 화면 vs 화면으로..
	if (iOffSet + 200 < m_tInfo.FX + iScrollX)
		CScrollMgr::SetScrollX(-m_fSpeed);

	if (iOffSet - 200 > m_tInfo.FX + iScrollX)
		CScrollMgr::SetScrollX(m_fSpeed);
}

void CCastleMaster::SceneChange()
{
	if (m_eCastleMaster_PreStance != m_eCastleMaster_CurStance)
	{
		switch (m_eCastleMaster_CurStance)
		{
		case CastleMasterID::IDLE:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 5;
			m_tFrame.iFrameScene = 0;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;	// 0.2초 간격으로 애니메이션 재생.
			break;
		case CastleMasterID::WALK:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 5;
			m_tFrame.iFrameScene = 1;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;
		case CastleMasterID::SKILL:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 13;
			m_tFrame.iFrameScene = 2;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;
		case CastleMasterID::ATTACK:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.iFrameScene = 4;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;

		case CastleMasterID::STANDDOWN:
			m_tFrame.iFrameStart = 0;
			m_tFrame.iFrameEnd = 1;
			m_tFrame.iFrameScene = 3;
			m_tFrame.dwFrameTime = GetTickCount();
			m_tFrame.dwFrameSpd = 200;
			break;
		}
		m_eCastleMaster_PreStance = m_eCastleMaster_CurStance;
	}
}
