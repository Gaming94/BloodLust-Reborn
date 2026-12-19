#pragma once
class CEffect;
class CEffectMgr
{
public:
	CEffectMgr();
	~CEffectMgr();
public:
	void SetPosition(int _Left, int _Top, int _Right, int _Bottom) { m_tRect.left = _Left, m_tRect.top = _Top, m_tRect.right = _Right, m_tRect.bottom = _Bottom; }
	void SetBiggest(int _FCX, int _FCY) { m_tInfo.FCX = _FCX, m_tInfo.FCY = _FCY; }
public:
	int GetPosition_Left() { return m_tRect.left; }
	int GetPosition_Right() { return m_tRect.right; }
	int GetPosition_Top() { return m_tRect.top; }
	int GetPosition_Bottom() { return m_tRect.bottom; }

	int GetSize_FCX() { return m_tInfo.FCX; }
	int GetSize_FCY() { return m_tInfo.FCY; }
public:
	enum EFFECTID 
	{
		EFFECT_NULL,
		EFFECT_MONSTER_DEATH,
		EFFECT_KNIGTS_DEATH,
		EFFECT_BULLET_BOOM,
		EFFECT_END
	};
public:
	void Init();
	int  Update();
	void LateUpdate();
	void Render(HDC hdc);
	void Release();
public:
	void Effect_Change(EFFECTID eID);
public:
	static CEffectMgr* GetInstance()
	{
		if (m_pInstance == nullptr)
		{
			m_pInstance = new CEffectMgr;
		}
		return m_pInstance;
	}
	void DestroyInstance()
	{
		if (m_pInstance != nullptr)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}
private:
	static CEffectMgr*	m_pInstance;

	CEffect*				m_pEffect;
	EFFECTID				m_eCurEffect;
	EFFECTID				m_ePreEffect;

	INFO				m_tInfo;
	RECT				m_tRect;
};

