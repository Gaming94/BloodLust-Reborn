#pragma once
#include "Obj.h"
class CPlayer :
	public CObj
{
public:
	CPlayer();
	virtual ~CPlayer();
public:
	enum STANCE { LD, RD, UPPER, SKILL, DEAD };
public:
	enum AttackID{RAVEN_CASTLE, RAVEN_ARMORY, RAVEN_TREECAMP, RAVEN_END};
	enum MonsterID{M_Succubus, M_Incubus, M_Deppeople};
public:
	void Set_Order(int _Order) { Lords_Order = _Order; }
public:
	//void SetCheckArmory(bool _Alive) { m_CheckDestroyArmory = _Alive; }
	//bool SetCheckTreeCamp(bool _Alive) {m_CheckDestroyTreecamp = _Alive; }
public:
	int All_MonsterCnt() { return SuccubusCnt() + IncubusCnt() + DepPeopleCnt(); }
	int SuccubusCnt() { return m_Player->Succubus; }
	int IncubusCnt() { return m_Player->Incubus; }
	int DepPeopleCnt() { return m_Player->DepPeople; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit();
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	void SceneChange();
private:
	CObj* pSellect;
	SPlayerInfo* m_Player;

	TCHAR*		m_pFrameKey;
	STANCE		m_eCurStance;
	STANCE		m_ePreStance;

	bool DestroyArmory;
	bool DestroyTreeCamp;
	bool DestroyOutWall;
	bool DestroyBarrok;

	int Lords_Order;
	int m_iFrame;
};

