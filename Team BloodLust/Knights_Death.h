#pragma once
#include "Effect.h"
class CKnights_Death :
	public CEffect
{
public:
	CKnights_Death();
	virtual ~CKnights_Death();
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

