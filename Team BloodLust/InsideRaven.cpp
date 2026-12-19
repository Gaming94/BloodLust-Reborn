#include "stdafx.h"
#include "Alponso.h"
#include "CastleMaster.h"
#include "InsideRaven.h"


CInsideRaven::CInsideRaven()
	:Skill_On(false)
{
	dwSkillTime = GetTickCount();
}


CInsideRaven::~CInsideRaven()
{
	Release();
}

void CInsideRaven::Init()
{
	pSellect = AbstractFactory<CAlponso>::CreateObj();
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_ALPONSO);
	
	
	pSellect = AbstractFactory<CCastleMaster>::CreateObj();
	dynamic_cast<CCastleMaster*>(pSellect)->SetTarget(CObjMgr::GetInstance()->GetAlponso());
	CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_CASTLEMASTER);
}

int CInsideRaven::Update()
{

	
	if (CKeyMgr::GetInstance()->KeyDown('4'))
	{
		Skill_On = true;
	}

	if (Skill_On == true)
	{
		RandX = rand() % 5;
		RandY = rand() % 5;
	}


	if (dwSkillTime + 4000 < GetTickCount() && Skill_On == true)
	{
		Skill_On = false;
	}

	

	return 0;
}

void CInsideRaven::LateUpdate()
{
}

void CInsideRaven::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"InSideCastle_Test"));
	BitBlt(hdc, 0 + RandX, 0 + RandY, WINCX + RandX, WINCY + RandY, hMemDC, 100, 90, SRCCOPY);
}

void CInsideRaven::Release()
{
}
