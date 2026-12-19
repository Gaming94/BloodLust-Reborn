#include "stdafx.h"
#include "Obj.h"


CObj::CObj()
	:NowMonster(0), m_CheckDestroyArmory(false), m_CheckDestroyTreecamp(false), m_CheckDestroyOutWall(false), m_CheckDestroyBarrok(false), m_CheckDestroyCastle(false),m_bIsDead(0),
	InfoView(false), m_CastleMasterStance(0), m_SkillOn(false)
{
	ZeroMemory(&m_tInfo, sizeof(INFO));
	ZeroMemory(&m_tRect, sizeof(RECT));
	ZeroMemory(&m_tCursorPos, sizeof(POINT));
}


CObj::~CObj()
{
}

void CObj::LateInit()
{
}

void CObj::UpdateRect()
{
	m_tRect.left = LONG(m_tInfo.FX - m_tInfo.FCX * 0.5f);
	m_tRect.top = LONG(m_tInfo.FY - m_tInfo.FCY * 0.5f);
	m_tRect.right = LONG(m_tInfo.FX + m_tInfo.FCX * 0.5f);
	m_tRect.bottom = LONG(m_tInfo.FY + m_tInfo.FCY * 0.5f);
}

void CObj::UpdateInfo()
{
	m_tInfo.FX = LONG((m_tRect.right - m_tRect.left) * 0.5f);
	m_tInfo.FY = LONG((m_tRect.bottom - m_tRect.top) * 0.5f);
}

void CObj::MoveFrame()
{
	if (m_tFrame.dwFrameTime + m_tFrame.dwFrameSpd < GetTickCount())
	{
		m_tFrame.iFrameStart++;
		m_tFrame.dwFrameTime = GetTickCount();
	}

	if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
		m_tFrame.iFrameStart = 0;
}

void CObj::MoveSkillFrame()
{
	if (m_tSkillFrame.dwFrameTime + m_tSkillFrame.dwFrameSpd < GetTickCount())
	{
		m_tSkillFrame.iFrameStart++;
		m_tSkillFrame.dwFrameTime = GetTickCount();
	}

	if (m_tSkillFrame.iFrameStart > m_tSkillFrame.iFrameEnd)
		m_tSkillFrame.iFrameStart = 0;
}