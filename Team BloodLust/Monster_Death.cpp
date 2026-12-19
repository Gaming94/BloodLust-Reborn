#include "stdafx.h"
#include "Monster_Boom.h"
#include "Monster_Death.h"


CMonster_Death::CMonster_Death()
{
	m_tRect.left = 0;
	m_tRect.right = 0;
	m_tRect.top = 0;
	m_tRect.bottom = 0;

	m_tInfo.FCX = 0;
	m_tInfo.FCY = 0;
}


CMonster_Death::~CMonster_Death()
{
	Release();
}

void CMonster_Death::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/BOOM/Fire_Explosion.bmp", L"BOOM");

	m_tRect.left = CEffectMgr::GetInstance()->GetPosition_Left();
	m_tRect.top = CEffectMgr::GetInstance()->GetPosition_Top();
	m_tRect.right = CEffectMgr::GetInstance()->GetPosition_Right();
	m_tRect.bottom = CEffectMgr::GetInstance()->GetPosition_Bottom();

	CObj* pObj = new CMonster_Boom;

	pObj->Init();
	dynamic_cast<CMonster_Boom*>(pObj)->SetFrame(L"BOOM");
	pObj->SetImgPos(m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	CObjMgr::GetInstance()->AddObject(pObj, ObjID::OBJ_EFFECT);
}

void CMonster_Death::LateInit()
{
}

int CMonster_Death::Update()
{
	return 0;
}

void CMonster_Death::LateUpdate()
{
}

void CMonster_Death::Render(HDC hdc)
{
}

void CMonster_Death::Release()
{
}
