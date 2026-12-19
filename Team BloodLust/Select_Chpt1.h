#pragma once
#include "Obj.h"
class CWorldMap;
class CSelect_Chpt1 :
	public CObj
{
public:
	CSelect_Chpt1();
	virtual ~CSelect_Chpt1();
public:
	void SetFrame(TCHAR* pFrame) { m_pFrameKey = pFrame; }
	void Set_Clear(bool _Clear) { m_Clear = _Clear; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	TCHAR*		m_pFrameKey;
	int			m_iDrawID;
	bool		m_Clear;
};

