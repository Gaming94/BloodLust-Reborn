#pragma once
#include "Scene.h"
class CCastle :
	public CScene
{
public:
	CCastle();
	virtual ~CCastle();
public:
	// CScene을(를) 통해 상속됨
	virtual void Init() override;
	virtual void Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
};

