#pragma once
#include "Obj.h"
class CInsideRaven :
	public CObj
{
public:
	CInsideRaven();
	virtual ~CInsideRaven();
public:
	bool SetDragonSwitch(bool _i) { Switch_Dragon = _i; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	CObj* pSellect;
	DWORD dwSkillTime;
private:
	int RandX;
	int RandY;
	bool Switch_Dragon;
	bool Skill_On;
};

