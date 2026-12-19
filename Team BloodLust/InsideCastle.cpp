#include "stdafx.h"
#include "InsideRaven.h"
#include "InsideCastle.h"


CInsideCastle::CInsideCastle()
{
}


CInsideCastle::~CInsideCastle()
{
	Release();
}

void CInsideCastle::Init()
{
	CSoundMgr::GetInstance()->PlayBGM(L"InCastle_War.mp3");

	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/InSideCastle_Test.bmp", L"InSideCastle_Test");

	CObj* pSellect = AbstractFactory<CInsideRaven>::CreateObj();
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_INSIDECASTLE);
}

void CInsideCastle::Update()
{
}

void CInsideCastle::LateUpdate()
{
}

void CInsideCastle::Render(HDC hdc)
{

}

void CInsideCastle::Release()
{
	CSoundMgr::GetInstance()->StopSound(CSoundMgr::GetInstance()->BGM);
}
