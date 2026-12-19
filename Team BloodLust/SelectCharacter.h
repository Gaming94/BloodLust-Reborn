#pragma once
#include "Scene.h"
class CSelectCharacter :
	public CScene
{
public:
	CSelectCharacter();
	virtual ~CSelectCharacter();

	// CScene을(를) 통해 상속됨
	virtual void Init() override;
	virtual void Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
};

