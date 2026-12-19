#include "stdafx.h"
#include "Mouse.h"


CMouse::CMouse()
{
}


CMouse::~CMouse()
{
}

void CMouse::Init()
{
	m_tInfo = { 0, 0, 10.f, 10.f };
}

void CMouse::LateInit()
{
}

int CMouse::Update()
{
	CObj::LateInit();

	POINT pt = {};
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	m_tInfo.FX = static_cast<float>(pt.x);
	m_tInfo.FY = static_cast<float>(pt.y);

	m_tCursorPos.x = m_tInfo.FX;
	m_tCursorPos.y = m_tInfo.FY;

	return 0;
}

void CMouse::LateUpdate()
{
}

void CMouse::Render(HDC hdc)
{
	CObj::UpdateRect();
	Rectangle(hdc, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
}

void CMouse::Release()
{
}
