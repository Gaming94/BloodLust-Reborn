#pragma once
#include "Obj.h"
class CCatepaultL :
	public CObj
{
public:
	CCatepaultL();
	virtual ~CCatepaultL();
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	DWORD			dwMoveTime;

	int				m_MoveLimit;
	int				m_Position;
};

