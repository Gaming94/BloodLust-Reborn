#pragma once
class CObj
{
public:
	CObj();
	~CObj();
public:
	const INFO& GetInfo() const												{ return m_tInfo; }
	const POINT& GetMousePos() const										{ return m_tCursorPos; }
	const RECT& GetRect() const												{ return m_tRect; }
public:
	void SetMousePos(float x, float y)										{ m_tCursorPos.x = x, m_tCursorPos.y = y; }
	void SetImgPos(float _Left, float _Top, float _Right, float _Bottom)	{ m_tRect.left = _Left, m_tRect.top = _Top, m_tRect.right = _Right, m_tRect.bottom = _Bottom; }
	void SetDead()															{ m_bIsDead = true; }
	void SetPos(float x, float y)											{ m_tInfo.FX = x, m_tInfo.FY = y; }
	void SetTarget(CObj* Target)											{ pTarget = Target; }
	//void SetRect(float _Left, float _Top, float _Right)
	void SetNowMonster(int _Monster)										{ NowMonster -= _Monster; }
	void SetStance(int _Stance)												{ m_CastleMasterStance = _Stance; }
public:
	void SetArmoryHP(int _Damage)											{ m_ArmoryHP -= _Damage; }
	void SetTreeCampHP(int _Damage)											{ m_TreeCampHP -= _Damage; }
	void SetOutWallHP(int _Damage)											{ m_OutWallHP -= _Damage; }
	void SetBarrokHP(int _Damage)											{ m_BarrokHP -= _Damage; }
	void SetCastleHP(int _Damage)											{ m_CastleHP -= _Damage; }
	void SetInfoView(bool _InfoView)										{ InfoView = _InfoView; }
public:
	int GetCastleHP()														{ return m_CastleHP; }
public:
	const RECT& GetArmoryInfo() const										{ return m_Armory; }
	const RECT& GetTreeCampInfo() const										{ return m_TreeCamp; }
	const RECT& GetOutWallInfo() const										{ return m_OutWall; }
	const RECT& GetBarrokInfo() const										{ return m_Barrok; }
	const RECT& GetCastleInfo() const										{ return m_Castle; }
public:
	int GetAlponsoPositionX()												{ return m_tInfo.FX; }
	int GetAlponsoPositionY()												{ return m_tInfo.FY; }
	void SetAlponsoPositionX(int _AlponsoFX)								{ m_tInfo.FX = _AlponsoFX; }
	void SetAlponsoPositionY(int _AlponsoFY)								{ m_tInfo.FY = _AlponsoFY; }

	int GetCastleMasterPositionX()											{ return m_tInfo.FX; }
	int GetCastleMasterPositionY()											{ return m_tInfo.FY; }
	void SetCastleMasterPositionX(int _CastleMasterFX)						{ m_tInfo.FX += _CastleMasterFX; }
	void SetCastleMasterPositionY(int _CastleMasterFY)						{ m_tInfo.FY += _CastleMasterFY; }
public:
	void SetCheckArmory(bool _alive)										
	{
		m_CheckDestroyArmory = _alive; 
	}
	void SetCheckTreeCamp(bool _alive)										{ m_CheckDestroyTreecamp = _alive; }
public:
	bool GetCheckArmory()													{ return m_CheckDestroyArmory; }
	bool GetCheckTreeCamp()													{ return m_CheckDestroyTreecamp; }
	bool GetCheckOutWall()													{ return m_CheckDestroyOutWall; }
	bool GetCheckBarrok()													{ return m_CheckDestroyBarrok; }
	bool GetCheckCastle()													{ return m_CheckDestroyCastle; }
	bool GetInfoView()														{ return InfoView; }
public:
	virtual void Init() = 0;
	virtual void LateInit();
	virtual int Update() = 0;
	virtual void LateUpdate() = 0;
	virtual void Render(HDC hdc) = 0;
	virtual void Release() = 0;
public:
	void UpdateRect();
	void UpdateInfo();
	void MoveFrame();
	void MoveSkillFrame();
public:
	AlponsoID::STANCE GetAlponso_CurStance()										{ return m_eAlponso_CurStance; }
	AlponsoID::STANCE GetAlponso_PreStance()										{ return m_eAlponso_PreStance; }
	void SetAlponso_CurStance(AlponsoID::STANCE _Stance)							{ m_eAlponso_CurStance = _Stance; }
	void SetAlponso_PreStance(AlponsoID::STANCE _Stance)							{ m_eAlponso_PreStance = _Stance; }

	int GetAlponsoHp()																{ return m_AlponsoHP; }
	bool SetAlponsoHp(int _Damage)													{ m_AlponsoHP -= _Damage; }
public:
	CastleMasterID::STANCE GetCastleMaster_CurStance()								{ return m_eCastleMaster_CurStance; }
	CastleMasterID::STANCE GetCastleMaster_PreStance()								{ return m_eCastleMaster_PreStance; }
	void SetCastleMaster_CurStance(CastleMasterID::STANCE _Stance)					{ m_eCastleMaster_CurStance = _Stance; }
	void SetCastleMaster_PreStance(CastleMasterID::STANCE _Stance)					{ m_eCastleMaster_PreStance = _Stance; }

	int GetCastleMasterHp()															{ return m_CastleMasterHP; }
	void SetCastleMasterHp(int _Damage)												{ m_CastleMasterHP -= _Damage; }
public:
	bool GetSkillOn()																{ return m_SkillOn; }
	void SetSkillOn(bool _On)														{ m_SkillOn = _On; }
public:
	AlponsoID::STANCE		m_eAlponso_CurStance;	// 현재 상태
	AlponsoID::STANCE		m_eAlponso_PreStance;	// 이전 상태	
	CastleMasterID::STANCE	m_eCastleMaster_CurStance;
	CastleMasterID::STANCE	m_eCastleMaster_PreStance;
protected:
	CObj*	pTarget;
	INFO	m_tInfo;
	RECT	m_tRect;
	POINT	m_tCursorPos;
	FRAME	m_tFrame;
	FRAME	m_tSkillFrame;

	//내성전
	int m_CastleMasterHP;
	int m_AlponsoHP;


	//공성전
	RECT	m_Armory;
	RECT	m_TreeCamp;
	RECT	m_OutWall;
	RECT	m_Barrok;
	RECT	m_Castle;
	RECT	m_Inventory;
	
	bool	m_bIsDead;

	int		NowMonster;

	int		m_ArmoryHP;
	int		m_TreeCampHP;
	int		m_OutWallHP;
	int		m_BarrokHP;
	int		m_CastleHP;

	bool	m_CheckDestroyArmory;
	bool	m_CheckDestroyTreecamp;
	bool	m_CheckDestroyOutWall;
	bool	m_CheckDestroyBarrok;
	bool	m_CheckDestroyCastle;

	bool	InfoView;


	bool	m_SkillOn;
	int		m_CastleMasterStance;
};

