#include "stdafx.h"
#include "Chpt1_Obj.h"
#include "Chpt1.h"


CChpt1::CChpt1()
	:Destroy_Town(0)
{
}


CChpt1::~CChpt1()
{
	Release();
}

void CChpt1::Init()
{
	//±âÃÊÆ²
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Chpt1_Map.bmp", L"Chpt1_Map");
	//°¢ ¸¶À»º° ÆÄ±«¾À
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_00Roco.bmp", L"Chpt1_Roco");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_01Liba.bmp", L"Chpt1_Liba");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_02Beroy.bmp", L"Chpt1_Beroy");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_03Sea.bmp", L"Chpt1_Sea");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_04Tree.bmp", L"Chpt1_Tree");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_05Temple.bmp", L"Chpt1_Temple");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_06Raven.bmp", L"Chpt1_Raven");
}

void CChpt1::Update()
{
	CObjMgr::GetInstance()->Update();
	if(CKeyMgr::GetInstance()->KeyDown(VK_SPACE))
	{
		Destroy_Town++;
	}
}

void CChpt1::LateUpdate()
{
	CObjMgr::GetInstance()->LateUpdate();
}

void CChpt1::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	switch (Destroy_Town)
	{
		case TownID::CHPT1_BEGIN:
		{
			CObj* pSellect = AbstractFactory<CChpt1_Obj>::CreateObj();
			CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Map"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		}
			break;
		case TownID::CHPT1_DESTROY_ROCO:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Roco"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TownID::CHPT1_DESTROY_LIBA:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Liba"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TownID::CHPT1_DESTROY_VERO:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Beroy"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TownID::CHPT1_DESTROY_SEA:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Sea"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TownID::CHPT1_DESTROY_TREE:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Tree"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TownID::CHPT1_DESTROY_TEMPLE:
		{
			CObj* pSellect = AbstractFactory<CChpt1_Obj>::CreateObj();
			CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Temple"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		}
			break;
		case TownID::CHPT1_DESTROY_RAVEN:
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Chpt1_Raven"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		}
			break;
		case TownID::CHPT1_DESTROY_RAID:
			break;
		case TownID::CHPT1_DESTROY_END:
			CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_WORLDMAP);
			break;
	}
}

void CChpt1::Release()
{
	CObjMgr::GetInstance()->Release();
}
