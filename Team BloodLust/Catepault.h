#pragma once
#include "Obj.h"
class CCatepault :
	public CObj
{
public:
	CCatepault();
	virtual ~CCatepault();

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

	int m_RandX = 0;
	int m_RandY = 0;
};

