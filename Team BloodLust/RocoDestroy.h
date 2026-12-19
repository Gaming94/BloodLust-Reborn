#pragma once
#include "Scene.h"
class CRocoDestroy :
	public CScene
{
public:
	CRocoDestroy();
	virtual ~CRocoDestroy();
public:
	enum TownID { DESTROY_EXPLAIN, DESTROY_ROCO, MANAGE_MENU, ROCO_INFO1, ROCO_INFO2, BUILD_SELECT, BUILD_EXPLAIN, BUILD_DEMONGATE, BUILD_DEADFACTORY  };
public:
	// CScene을(를) 통해 상속됨
	virtual void Init() override;
	virtual void Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	RECT m_tRoco;
	RECT m_tTownInfo;
	RECT m_tBuildInfo;
	RECT m_tCancle;
	RECT m_tNext;

	RECT m_tRaven;

	bool m_Join;
	bool m_Info;
	bool m_Explain;

	int InsNum;
	int NextTown;
};

