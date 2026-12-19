#pragma once
#include "Obj.h"
class CDepPeople;
class CKnights;
class CPlayer;
class CRavensternUI;
class CCatepault;
class CCatepaultL;
class CRavenstern :
	public CObj
{
public:
	CRavenstern();
	virtual ~CRavenstern();
public:
	void SetMonsterCnt(int _MonsterCnt) { m_MonsterCnt = _MonsterCnt; }
public:
	bool RGetCheckArmory() 
	{
		return m_CheckDestroyArmory;
	}
public:
	void SetUIFrame(TCHAR* _pFrame) { m_pFrame = _pFrame; }
public:
	enum BID {RAVEN_ARMORY = 1, RAVEN_TREE,  RAVEN_OUTWALL, RAVEN_BARROK, RAVEN_CASTLE, RAVEN_INVENTORY, ASSEMBLE_CASTLEMASTER, RAVEN_END};
	enum ID { DESTROY_NULL, DESTROY_ARMORY, DESTROY_TREECAMP, DESTROY_OUTWALL, DESTROY_BARROK, DESTROY_CASTLE };
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual int	Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	void Assemble_CastleMaster(HDC hdc);
private:
	TCHAR*			m_pFrame;
	CObj*			pSellect;

	CKnights*		m_Knights;
	CPlayer*		m_Player;
	CDepPeople*		m_DepPeople;

	CRavensternUI*	m_RavenUI;
	CCatepault*		m_Catepault;
	CCatepaultL*	m_CatepaultL;

	RECT			m_AttackFormation;
	RECT			m_Cancle;
	RECT			m_Inventory;

	RECT			m_ArmoryHPBAR;
	RECT			m_TreeCampHPBAR;
	RECT			m_OutWallHPBAR;
	RECT			m_BarrokHPBAR;
	RECT			m_CastleHPBAR;

	DWORD	dwOldTime;
	DWORD	dwSpawnTime;
	DWORD	dwVoiceTime;

	int		m_ArmoryMaxHp;
	int		m_TreeCampMaxHP;
	int		m_OutWallMaxHP;
	int		m_BarrokMaxHP;
	int		m_CastleMaxHP;

	int		m_ibrfore1HP;
	int		m_ibrfore2HP;
	int		m_BuildingNum;
	int		m_MonsterCnt;
	int		m_KnightsCnt;
	int		m_DepPeopleCnt;
	int		m_CatepaultCnt;
	int		m_CatepaultLCnt;
	int		m_iFrame;

	int		m_SwiftX;
	int		m_SwiftY;

	bool	Knights_Spawn;
	bool	Monster_Spawn;
	bool	Catepault_Spawn;
	bool	CatepaultL_Spawn;
	bool	Assemble_CastleMasterEvent;

	bool	ScreenShake;
	int		ShakeCnt;
	int		Count = 0;

	bool	ArmoryShake;
	bool	TreeCampShake;
	bool	OutWallShake;
	bool	BarrokShake;

	bool	InfoView;
	bool	m_GeneralAssemble1;
	bool	m_GeneralAssemble2;
	bool	m_GeneralAssemble3;

	bool	Hpbar_View;

	bool	m_DestroySpawn;
	bool	m_Stop;

	bool m_ArmoryDestroySound = false;
	bool m_TreeCampDestroySound = false;
	bool m_OutWallDestroySound = false;
	bool m_BarrokDestroySound = false;

};

