#pragma once
#include "Scene.h"
class CRoco :
	public CScene
{
public:
	CRoco();
	virtual ~CRoco();
public:
	enum TownID{ROCO_INFO, ROCO_LORD, ROCO_BATTLE, ROCO_FALLEN1, ROCO_FALLEN2, ROCO_FALLEN3, ROCO_FALLEN4, ROCO_FALLEN5, ROCO_FALLEN6};
public:
	// CScene을(를) 통해 상속됨
	virtual void Init() override;
	virtual void Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	RECT m_tTownInfo;
	RECT m_tLordInfo;
	RECT m_tBattleReady;
	RECT m_tNext;
	
	//RECT m_TotalWar;
	//RECT m_Infested;
	//RECT m_Cancel;

	bool Button1;
	bool Button2;
	bool Button3;
	bool BackSwitch;

	int InsNum;
};

