#include "stdafx.h"
#include "RocoDestroy.h"


CRocoDestroy::CRocoDestroy()
	:InsNum(0), m_Join(false), m_Info(false), NextTown(0), m_Explain(0)
{
}


CRocoDestroy::~CRocoDestroy()
{
	Release();
}

void CRocoDestroy::Init()
{
	m_tRoco.left = LONG(450);
	m_tRoco.right = LONG(605);
	m_tRoco.top = LONG(375);
	m_tRoco.bottom = LONG(470);

	m_tTownInfo.left = LONG(320);
	m_tTownInfo.right = LONG(620);
	m_tTownInfo.top = LONG(830);
	m_tTownInfo.bottom = LONG(905);

	m_tBuildInfo.left = LONG(635);
	m_tBuildInfo.right = LONG(935);
	m_tBuildInfo.top = LONG(830);
	m_tBuildInfo.bottom = LONG(905);

	m_tCancle.left = LONG(950);
	m_tCancle.right = LONG(1245);
	m_tCancle.top = LONG(835);
	m_tCancle.bottom = LONG(905);

	m_tNext.left = LONG(970);
	m_tNext.right = LONG(1125);
	m_tNext.top = LONG(880);
	m_tNext.bottom = LONG(930);

	m_tRaven.left = LONG(1035);
	m_tRaven.top = LONG(340);
	m_tRaven.right = LONG(1170);
	m_tRaven.bottom = LONG(455);

	//관리 설명
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Explain Manage.bmp", L"Explain");
	//챕터 이미지
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_00Roco.bmp", L"Destroy_00Roco");
	//메인메뉴
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Manage_Roco/Manage_Build.bmp", L"Manage_Build");
	//마을정보
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Manage_Roco/ManageInfo_Roco1.bmp", L"ManageInfo_Roco1");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Manage_Roco/ManageInfo_Roco2.bmp", L"ManageInfo_Roco2");
	//건물짓기
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Manage_Roco/Manage_Build_Select.bmp", L"Manage_Build_Select");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Manage_Roco/Manage_Build_Explain.bmp", L"Manage_Build_Explain");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Manage_Roco/Manage_Build_DemonGate.bmp", L"Manage_Build_DemonGate");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Scene/Manage_Roco/Manage_Build_DeadFactory.bmp", L"Manage_Build_DeadFactory");


}

void CRocoDestroy::Update()
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);
	if (m_Explain == false)
	{
		InsNum = DESTROY_EXPLAIN;
		if (CKeyMgr::GetInstance()->KeyDown(VK_RBUTTON))
		{
			InsNum = DESTROY_ROCO;
			m_Explain = true;
		}
	}


	if(CKeyMgr::GetInstance()->KeyDown(VK_SPACE))
	{
		NextTown++;
	}
	
	if (NextTown == 5)
	{
		if (PtInRect(&m_tRaven, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1_RAVEN);
				return;
			}
		}
	}

	if (m_Join == false)
	{
		if (PtInRect(&m_tRoco, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = MANAGE_MENU;
				m_Join = true;
			}
		}
	}

	if (InsNum == MANAGE_MENU)
	{
		if (PtInRect(&m_tCancle, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = DESTROY_ROCO;
			}
		}
	}

	//마을정보
	if (m_Info == false)
	{
		if (PtInRect(&m_tTownInfo, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = ROCO_INFO1;
			}
		}
		if (InsNum == ROCO_INFO1)
		{
			if (PtInRect(&m_tNext, pt))
			{
				if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
				{
					InsNum = ROCO_INFO2;
				}
			}
		}
		if (InsNum == ROCO_INFO2)
		{
			if (PtInRect(&m_tNext, pt))
			{
				if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
				{
					InsNum = MANAGE_MENU;
				}
			}
		}
	}

	//건물짓기
	if (InsNum == MANAGE_MENU)
	{
		if (PtInRect(&m_tBuildInfo, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = BUILD_EXPLAIN;
				m_Info = true;
			}
		}
	}

	if (InsNum == BUILD_SELECT)
	{
		if (PtInRect(&m_tCancle, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = MANAGE_MENU;
			}
		}
	}

	if (InsNum == BUILD_EXPLAIN)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = BUILD_SELECT;
			}
		}
	}
	if (InsNum == BUILD_SELECT)
	{
		if (PtInRect(&m_tTownInfo, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = BUILD_DEMONGATE;
			}
		}
	}
	if (InsNum == BUILD_SELECT)
	{
		if (PtInRect(&m_tBuildInfo, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = BUILD_DEADFACTORY;
			}
		}
	}
	if (InsNum == BUILD_DEMONGATE)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = BUILD_SELECT;
			}
		}
	}
	if (InsNum == BUILD_DEADFACTORY)
	{
		if (PtInRect(&m_tNext, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				InsNum = BUILD_SELECT;
			}
		}
	}


}

void CRocoDestroy::LateUpdate()
{
}

void CRocoDestroy::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	switch (InsNum)
	{
	case DESTROY_EXPLAIN:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Explain"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case DESTROY_ROCO:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Destroy_00Roco"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case MANAGE_MENU:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Manage_Build"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case ROCO_INFO1:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"ManageInfo_Roco1"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case ROCO_INFO2:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"ManageInfo_Roco2"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case BUILD_SELECT:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Manage_Build_Select"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case BUILD_EXPLAIN:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Manage_Build_Explain"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case BUILD_DEMONGATE:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Manage_Build_DemonGate"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case BUILD_DEADFACTORY:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Manage_Build_DeadFactory"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	}

	switch (NextTown)
	{
	case 1:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Liba"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case 2:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Beroy"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case 3:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Sea"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case 4:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Tree"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case 5:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Temple"));
		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	//case 6:
	//	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Temple"));
	//	BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
	//	break;
	}
}

void CRocoDestroy::Release()
{
	CSoundMgr::GetInstance()->StopSound(CSoundMgr::GetInstance()->BGM);
}