#include "stdafx.h"
#include "Ravenstern.h"
#include "Castle.h"


CCastle::CCastle()
{
}


CCastle::~CCastle()
{
	Release();
}

void CCastle::Init()
{
	CSoundMgr::GetInstance()->PlayBGM(L"Castle_War.mp3");
	//±âº»¼º
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Castle_War_Begin.bmp", L"Castle_War_Begin");

	//´ëÀå°£ÆÄ±«
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Armory_Down.bmp", L"Armory_Down");
	//ÀûÀç¼ÒÆÄ±«
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/TreeCamp_Down.bmp", L"TreeCamp_Down");
	//¿Ü¼ºÆÄ±«
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/OutWall_Down.bmp", L"OutWall_Down");
	//¹è·°ÆÄ±«
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Barrock_Down.bmp", L"Barrock_Down");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Barrock_Down1.bmp", L"Barrock_Down1");

	CObj* pSellect = AbstractFactory<CRavenstern>::CreateObj();
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_CASTLE);
	//dynamic_cast<CRavenstern*>(pSellect)->SetUIFrame(L"Raven_Armory");
}

void CCastle::Update()
{
	
}

void CCastle::LateUpdate()
{
	//CObjMgr::GetInstance()->LateUpdate();
}

void CCastle::Render(HDC hdc)
{
}

void CCastle::Release()
{
	CObjMgr::GetInstance()->Release();
	CSoundMgr::GetInstance()->StopSound(CSoundMgr::GetInstance()->BGM);
}
