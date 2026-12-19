#pragma once
#include "Effect.h"
class CMonster_Death :
	public CEffect
{
public:
	CMonster_Death();
	virtual ~CMonster_Death();
public:
	// CEffect을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit();
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	RECT m_tRect;
	INFO m_tInfo;
};

