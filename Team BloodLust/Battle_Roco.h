#pragma once
#include "Obj.h"
class CBattle_Roco :
	public CObj
{
public:
	CBattle_Roco();
	virtual ~CBattle_Roco();
public:
	//void SetFrame(TCHAR* _pFrame) { m_pFrame = _pFrame; }
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	TCHAR*	m_pFrame;
	int		m_iDrawID;
};

