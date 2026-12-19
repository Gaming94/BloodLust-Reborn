#include "stdafx.h"
#include "Chpt1.h"
#include "Battle_Roco.h"
#include "Roco.h"


CRoco::CRoco()
	:InsNum(0), Button1(false), Button2(false), Button3(false), BackSwitch(false)
{
}


CRoco::~CRoco()
{
	Release();
}

void CRoco::Init()
{
	m_tTownInfo.left = LONG(320);
	m_tTownInfo.right = LONG(620);
	m_tTownInfo.top = LONG(830);
	m_tTownInfo.bottom = LONG(905);

	m_tLordInfo.left = LONG(635);
	m_tLordInfo.right = LONG(935);
	m_tLordInfo.top = LONG(830);
	m_tLordInfo.bottom = LONG(905);

	m_tBattleReady.left = LONG(950);
	m_tBattleReady.right = LONG(1245);
	m_tBattleReady.top = LONG(835);
	m_tBattleReady.bottom = LONG(905);

	m_tNext.left = LONG(970);
	m_tNext.right = LONG(1125);
	m_tNext.top = LONG(880);
	m_tNext.bottom = LONG(930);

	//메인메뉴
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Town_Menu_Roco.bmp", L"Menu_Roco");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Town_Ready_Battle_Roco.bmp", L"Ready_Roco");
	

	//타락화전투 씬
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Battle_Fallen/Attack_Fallen0.bmp", L"Attack_Fallen0");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Battle_Fallen/Attack_Fallen1.bmp", L"Attack_Fallen1");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Battle_Fallen/Attack_Fallen2.bmp", L"Attack_Fallen2");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Battle_Fallen/Attack_Fallen3.bmp", L"Attack_Fallen3");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Battle_Fallen/Attack_Fallen4.bmp", L"Attack_Fallen4");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Battle_Fallen/Attack_Fallen5.bmp", L"Attack_Fallen5");
}

void CRoco::Update()
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	//마을정보
	if (PtInRect(&m_tTownInfo, pt))
	{
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			//총공격
			if (Button3 == true)
			{

			}
			InsNum = ROCO_INFO;
			Button1 = true;
		}
	}

	//군주정보
	if (PtInRect(&m_tLordInfo, pt))
	{
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			//주민 타락화
			if (Button3 == true)
			{
				InsNum = ROCO_FALLEN1;
				BackSwitch = true;	
			}
			else 
			{
				InsNum = ROCO_INFO;
			}
			Button2 = true;
		}
	}

	//전투준비
	if (BackSwitch == false)
	{
		if (PtInRect(&m_tBattleReady, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = ROCO_BATTLE;
				Button3 = true;
				//전투준비 -> 돌아가기 스위치 활성화
			}
		}

	}

	if (InsNum == ROCO_FALLEN1)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = ROCO_FALLEN2;
			}
		}
	}
	if (InsNum == ROCO_FALLEN2)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = ROCO_FALLEN3;
			}
		}
	}
	if (InsNum == ROCO_FALLEN3)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = ROCO_FALLEN4;
			}
		}
	}
	if (InsNum == ROCO_FALLEN4)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = ROCO_FALLEN5;
			}
		}
	}
	if (InsNum == ROCO_FALLEN5)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = ROCO_FALLEN6;
			}
		}
	}
	if (InsNum == ROCO_FALLEN6)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1_ROCO_DESTROY);
			}
		}
	}

	if (CKeyMgr::GetInstance()->KeyDown(VK_RETURN))
	{
		CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1);
		return;
	}
}

void CRoco::LateUpdate()
{
}

void CRoco::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	switch (InsNum)
	{
		case ROCO_INFO:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Menu_Roco"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_LORD:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Menu_Roco"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_BATTLE:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Ready_Roco"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_FALLEN1:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Attack_Fallen0"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_FALLEN2:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Attack_Fallen1"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_FALLEN3:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Attack_Fallen2"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_FALLEN4:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Attack_Fallen3"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_FALLEN5:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Attack_Fallen4"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case ROCO_FALLEN6:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Attack_Fallen5"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		//case 3:
		//	break;
	}
}

void CRoco::Release()
{
	CObjMgr::GetInstance()->Release();
}
