#pragma once
#include "Scene.h"
class CChpt1 :
	public CScene
{
public:
	CChpt1();
	virtual ~CChpt1();
public:
	enum TownID{CHPT1_BEGIN, CHPT1_DESTROY_ROCO, CHPT1_DESTROY_LIBA, CHPT1_DESTROY_VERO, CHPT1_DESTROY_SEA, CHPT1_DESTROY_TREE, CHPT1_DESTROY_TEMPLE, CHPT1_DESTROY_RAVEN, CHPT1_DESTROY_RAID, CHPT1_DESTROY_END};
public:
	void GetDestroy_Town(int _Cnt) { Destroy_Town += _Cnt; }
public:
	// CScene을(를) 통해 상속됨
	virtual void Init() override;
	virtual void Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	int Destroy_Town;
};