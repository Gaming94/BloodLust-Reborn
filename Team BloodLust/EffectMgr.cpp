#include "stdafx.h"
#include "Effect.h"
#include "Monster_Death.h"
#include "Knights_Death.h"
#include "EffectMgr.h"

CEffectMgr*	CEffectMgr::m_pInstance = nullptr;

CEffectMgr::CEffectMgr()
	:m_pEffect(nullptr), m_eCurEffect(EFFECT_END), m_ePreEffect(EFFECT_END)
{
}


CEffectMgr::~CEffectMgr()
{
	Release();
}

void CEffectMgr::Init()
{

}

int CEffectMgr::Update()
{
	if (m_pEffect == nullptr)
	{
		return 1;
	}
	m_pEffect->Update();
	return 0;
}

void CEffectMgr::LateUpdate()
{
	if (m_pEffect == nullptr)
	{
		return;
	}
	m_pEffect->LateUpdate();
}

void CEffectMgr::Render(HDC hdc)
{
	if (m_pEffect == nullptr)
	{
		return;
	}
	m_pEffect->Render(hdc);
}

void CEffectMgr::Release()
{
	if (m_pEffect == nullptr)
	{
		return;
	}
	SafeDelete(m_pEffect);
}

void CEffectMgr::Effect_Change(EFFECTID eID)
{
	m_eCurEffect = eID;


		SafeDelete(m_pEffect);

		switch (m_eCurEffect)
		{
		case CEffectMgr::EFFECT_NULL:
			//m_pEffect = new CMonster_Death;
			break;

		case CEffectMgr::EFFECT_MONSTER_DEATH:
			m_pEffect = new CMonster_Death;
			break;

		case CEffectMgr::EFFECT_KNIGTS_DEATH:
			m_pEffect = new CKnights_Death;
			break;
		}
		if (m_pEffect == nullptr)
		{
			return;
		}
		m_pEffect->Init();
		m_ePreEffect = m_eCurEffect;
}

