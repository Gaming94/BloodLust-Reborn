#pragma once
#include "Obj.h"
class CSelect_Chpt3 :
	public CObj
{
public:
	CSelect_Chpt3();
	virtual ~CSelect_Chpt3();
public:
	void SetFrame(TCHAR* pFrame) { m_pFrameKey = pFrame; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	TCHAR*	m_pFrameKey;
	int		m_iDrawID;
};

