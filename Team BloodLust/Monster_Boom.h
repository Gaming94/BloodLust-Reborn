#pragma once
#include "Obj.h"
class CMonster_Boom :
	public CObj
{
public:
	CMonster_Boom();
	virtual ~CMonster_Boom();
public:
	void SetFrame(TCHAR* _pFrame) { m_pFrameKey = _pFrame; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	DWORD dwFrameTime;

	TCHAR*	m_pFrameKey;
	int		m_iDrawID;
};

