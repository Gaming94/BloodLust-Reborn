#include "stdafx.h"
#include "Battle_Roco.h"


CBattle_Roco::CBattle_Roco()
{
}


CBattle_Roco::~CBattle_Roco()
{
}

void CBattle_Roco::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/역병의군주.bmp", L"Lord_Plague");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/역병 의사.bmp", L"PlagueDoctor");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/대 감염.bmp", L"PlagueInc");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/사신.bmp", L"The_Death");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/타락의군주.bmp", L"Lord_Fallen");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/파멸의군주.bmp", L"Lord_Destroyer");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/지옥으로.bmp", L"TotheHell");
}

int CBattle_Roco::Update()
{
	return 0;
}

void CBattle_Roco::LateUpdate()
{
}

void CBattle_Roco::Render(HDC hdc)
{
}

void CBattle_Roco::Release()
{
}
