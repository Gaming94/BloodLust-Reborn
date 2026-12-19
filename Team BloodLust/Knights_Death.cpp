#include "stdafx.h"
#include "Knights_Boom.h"
#include "Knights_Death.h"


CKnights_Death::CKnights_Death()
{
	m_tRect.left = 0;
	m_tRect.right = 0;
	m_tRect.top = 0;
	m_tRect.bottom = 0;

	m_tInfo.FCX = 0;
	m_tInfo.FCY = 0;
}


CKnights_Death::~CKnights_Death()
{
	Release();
}

void CKnights_Death::Init()
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/BOOM/Knight_Death.bmp", L"Knight_Death");

	m_tRect.left = CEffectMgr::GetInstance()->GetPosition_Left();
	m_tRect.top = CEffectMgr::GetInstance()->GetPosition_Top();
	m_tRect.right = CEffectMgr::GetInstance()->GetPosition_Right();
	m_tRect.bottom = CEffectMgr::GetInstance()->GetPosition_Bottom();

	CObj* pObj = new CKnights_Boom;

	pObj->Init();
	dynamic_cast<CKnights_Boom*>(pObj)->SetFrame(L"Knight_Death");
	pObj->SetImgPos(m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	CObjMgr::GetInstance()->AddObject(pObj, ObjID::OBJ_EFFECT);
}

void CKnights_Death::LateInit()
{
}

int CKnights_Death::Update()
{
	return 0;
}

void CKnights_Death::LateUpdate()
{
}

void CKnights_Death::Render(HDC hdc)
{
}

void CKnights_Death::Release()
{
}
