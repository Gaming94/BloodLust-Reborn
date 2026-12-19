#pragma once
#include "Obj.h"
class CAlponso :
	public CObj
{
public:
	CAlponso();
	virtual ~CAlponso();
public:
	
public:
	bool GetDragonSwitch() { return m_DragonBreath; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	void IsOffSet();
	void SceneChange();
private:
	POINT pt = {};
	TCHAR*		m_pFrameKey;


	DWORD	dwOldTime;
	int		m_iFrame;
	int		m_fSpeed;

	int		m_AnacondaY;

	bool	m_Character_IDLE;

	bool	m_MagicCircle;
	bool	m_DragonBreath;
	bool	m_Waterfloat;
	bool	m_RectAnaconda;
};

