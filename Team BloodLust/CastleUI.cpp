#include "stdafx.h"
#include "RavensternUI.h"
#include "CastleUI.h"


CastleUI::CastleUI()
{
}


CastleUI::~CastleUI()
{
	Release();
}

void CastleUI::Init()
{
	//건물정보


	//CObj* pSellect = AbstractFactory<CRavensternUI>::CreateObj();
	//CObjMgr::GetInstance()->AddObject(pSellect, ObjID::OBJ_CASTLEUI);
}

void CastleUI::Update()
{
}

void CastleUI::LateUpdate()
{
}

void CastleUI::Render(HDC hdc)
{
}

void CastleUI::Release()
{
}
