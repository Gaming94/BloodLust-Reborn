#include "stdafx.h"
#include "ScrollMgr.h"

float CScrollMgr::m_fScrollX = 0.f;
float CScrollMgr::m_fScrollY = 0.f;

CScrollMgr::CScrollMgr()
{
}


CScrollMgr::~CScrollMgr()
{
}

void CScrollMgr::ScrollLock()
{
	if (m_fScrollX > 0.f)
		m_fScrollX = 0.f;
	if (m_fScrollY > 0.f)
		m_fScrollY = 0.f;

	if (WINCX - 64 * 30 > m_fScrollX)
		m_fScrollX = WINCX - 64 * 30;
	if (WINCY - 64 * 20 > m_fScrollY)
		m_fScrollY = WINCY - 64 * 20;
}
