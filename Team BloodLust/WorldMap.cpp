#include "stdafx.h"
#include "Select_Chpt1.h"
#include "Select_Chpt2.h"
#include "Select_Chpt3.h"
#include "Select_Chpt4.h"
#include "Select_Chpt5.h"
#include "WorldMap.h"


CWorldMap::CWorldMap()
	:Chpt1_Clear(0), Chpt2_Clear(0), Chpt3_Clear(0), Chpt4_Clear(0), Chpt5_Clear(0)
{
}


CWorldMap::~CWorldMap()
{
	Release();
}

void CWorldMap::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/WorldMap/WorldMapBasic.bmp", L"WorldMap_Basic");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/WorldMap/WorldMapChpt1.bmp", L"WorldMap_Chpt1");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/WorldMap/WorldMapChpt2.bmp", L"WorldMap_Chpt2");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/WorldMap/WorldMapChpt3.bmp", L"WorldMap_Chpt3");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/WorldMap/WorldMapChpt4.bmp", L"WorldMap_Chpt4");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/WorldMap/WorldMapChpt5.bmp", L"WorldMap_Chpt5");

	CObj* pSellect = AbstractFactory<CSelect_Chpt1>::CreateObj();
	dynamic_cast<CSelect_Chpt1*>(pSellect)->SetFrame(L"WorldMap_Chpt1");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

	pSellect = AbstractFactory<CSelect_Chpt2>::CreateObj();
	dynamic_cast<CSelect_Chpt2*>(pSellect)->SetFrame(L"WorldMap_Chpt2");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

	pSellect = AbstractFactory<CSelect_Chpt3>::CreateObj();
	dynamic_cast<CSelect_Chpt3*>(pSellect)->SetFrame(L"WorldMap_Chpt3");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

	pSellect = AbstractFactory<CSelect_Chpt4>::CreateObj();
	dynamic_cast<CSelect_Chpt4*>(pSellect)->SetFrame(L"WorldMap_Chpt4");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

	pSellect = AbstractFactory<CSelect_Chpt5>::CreateObj();
	dynamic_cast<CSelect_Chpt5*>(pSellect)->SetFrame(L"WorldMap_Chpt5");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);
}

void CWorldMap::Update()
{
	CObjMgr::GetInstance()->Update();
}

void CWorldMap::LateUpdate()
{
	CObjMgr::GetInstance()->LateUpdate();
}

void CWorldMap::Render(HDC hdc)
{
	HDC hMemDC = nullptr;
	
	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"WorldMap_Basic"));
	BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);

	CObjMgr::GetInstance()->Render(hdc);

}

void CWorldMap::Release()
{
	CObjMgr::GetInstance()->Release();
	
}
