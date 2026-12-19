#include "stdafx.h"
#include "SelectCharacter.h"
#include "Select_Fallen.h"
#include "Select_Plague.h"
#include "Select_Destroy.h"


CSelectCharacter::CSelectCharacter()
{
}


CSelectCharacter::~CSelectCharacter()
{
	Release();
}

void CSelectCharacter::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Select_Character/BackGround(선택_타락의군주).bmp", L"SellectFallen");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Select_Character/BackGround(선택_역병의군주).bmp", L"SellectPlague");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Select_Character/BackGround(선택_파멸의군주).bmp", L"SellectDestroy");

	CBMPMgr::GetInstance()->InsertImg(L"../Image/Select_Character/Select_LordFallen.bmp", L"Sellect_LordFallen");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Select_Character/Select_LordPlague.bmp", L"Sellect_LordPlague");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Select_Character/Select_LordDestroy.bmp", L"Sellect_LordDestroy");

	CObj* pSellect = AbstractFactory<CSelect_Fallen>::CreateObj();
	dynamic_cast<CSelect_Fallen*>(pSellect)->SetFrame(L"SellectFallen");
	dynamic_cast<CSelect_Fallen*>(pSellect)->SetDownFrame(L"Sellect_LordFallen");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

	pSellect = AbstractFactory<CSelect_Plague>::CreateObj();
	dynamic_cast<CSelect_Plague*>(pSellect)->SetFrame(L"SellectPlague");
	dynamic_cast<CSelect_Plague*>(pSellect)->SetDownFrame(L"Sellect_LordPlague");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);

	pSellect = AbstractFactory<CSelect_Destroy>::CreateObj();
	dynamic_cast<CSelect_Destroy*>(pSellect)->SetFrame(L"SellectDestroy");
	dynamic_cast<CSelect_Destroy*>(pSellect)->SetDownFrame(L"Sellect_LordDestroy");
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_UI);
}

void CSelectCharacter::Update()
{
	CObjMgr::GetInstance()->Update();
}

void CSelectCharacter::LateUpdate()
{
	CObjMgr::GetInstance()->LateUpdate();
}

void CSelectCharacter::Render(HDC hdc)
{
	CSceneMgr::GetInstance()->GameStart(hdc);
	CObjMgr::GetInstance()->Render(hdc);
}

void CSelectCharacter::Release()
{
	CObjMgr::GetInstance()->Release();
	CSoundMgr::GetInstance()->StopSound(CSoundMgr::GetInstance()->BGM);
}
