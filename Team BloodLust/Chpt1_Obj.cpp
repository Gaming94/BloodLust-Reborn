#include "stdafx.h"
#include "Chpt1_Obj.h"


CChpt1_Obj::CChpt1_Obj()
	:m_iDrawID(0)
{
}


CChpt1_Obj::~CChpt1_Obj()
{
	Release();
}

void CChpt1_Obj::Init()
{
	m_tRoco.left = LONG(450);
	m_tRoco.right = LONG(640);
	m_tRoco.top = LONG(365);
	m_tRoco.bottom = LONG(457);

	m_tRaven.left = LONG(1035);
	m_tRaven.top = LONG(340);
	m_tRaven.right = LONG(1170);
	m_tRaven.bottom = LONG(455);
}

int CChpt1_Obj::Update()
{
	return 0;
}

void CChpt1_Obj::LateUpdate()
{
	POINT pt = {};
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	if (PtInRect(&m_tRoco, pt))
	{
		m_iDrawID = 1;
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1_ROCO);
			return;
		}
	}
	else
	{
		m_iDrawID = 0;
	}

	if (PtInRect(&m_tRaven, pt))
	{
		m_iDrawID = 1;
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1_RAVEN);
			return;
		}
	}
	else
	{
		m_iDrawID = 0;
	}
}

void CChpt1_Obj::Render(HDC hdc)
{

}

void CChpt1_Obj::Release()
{
}
