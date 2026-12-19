#include "stdafx.h"
#include "Logo.h"


CLogo::CLogo()
{
}


CLogo::~CLogo()
{
	Release();
}

void CLogo::Init()
{
	CSoundMgr::GetInstance()->PlayBGM(L"Main.mp3");
	//로고
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Logpo/RLogo.bmp", L"Logo");
}

void CLogo::Update()
{
	if (CKeyMgr::GetInstance()->KeyUp(VK_RETURN))
	{
		CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_SELECT);
		return;
	}
}

void CLogo::LateUpdate()
{

}

void CLogo::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	// 잔상 제거용 출력
	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Logo"));
	BitBlt(hdc, WINCX / 2 - 170, WINCY / 2 - 170, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
}

void CLogo::Release()
{
}
