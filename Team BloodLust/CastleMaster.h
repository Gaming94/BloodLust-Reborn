#pragma once
#include "Obj.h"
class CCastleMaster :
	public CObj
{
public:
	CCastleMaster();
	virtual ~CCastleMaster();
public:
	
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit()override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	void IsOffSet();
	void SceneChange();
private:
	TCHAR*		m_pFrameKey;

	//RECT		m_ViewPoint;
	//원과 반지름

	DWORD	dwOldTime;
	int		m_iFrame;
	int		m_fSpeed;
	int		m_tMove;

	bool	m_Explain;
};

