#include "stdafx.h"
#include "Main.h"
#include "Mouse.h"


CMain::CMain()
{
}


CMain::~CMain()
{
	Release();
}

void CMain::Init()
{
	CSoundMgr::GetInstance()->Init();
	m_hdc = GetDC(g_hWnd);
	srand((unsigned)time(nullptr));

	CBMPMgr::GetInstance()->InsertImg(L"../Image/BackGround/BackGround(포토샵 크기조절).bmp", L"BackBuffer");

	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_01Liba.bmp", L"Chpt1_Liba");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_02Beroy.bmp", L"Chpt1_Beroy");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_03Sea.bmp", L"Chpt1_Sea");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_04Tree.bmp", L"Chpt1_Tree");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_05Temple.bmp", L"Chpt1_Temple");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Chpt1_Map/Destroy_06Raven.bmp", L"Chpt1_Raven");

	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble1.bmp", L"Assemble1");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble3.bmp", L"Assemble2");

	//CObj* pObj = AbstractFactory<CMouse>::CreateObj();
	//CObjMgr::GetInstance()->AddObject(pObj, ObjID::OBJ_MOUSE);

	CSceneMgr::GetInstance()->Init();
	CEffectMgr::GetInstance()->Init();
	//CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_LOGO);
	//CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1);
	//CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1_RAVEN);
	CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1_INSIDE_RAVEN);
	CEffectMgr::GetInstance()->Effect_Change(CEffectMgr::EFFECT_NULL);	
}

void CMain::Update()
{
	CObjMgr::GetInstance()->Update();
	CSceneMgr::GetInstance()->Update();
	CEffectMgr::GetInstance()->Update();
}

void CMain::LateUpdate()
{
	CSceneMgr::GetInstance()->LateUpdate();
	CObjMgr::GetInstance()->LateUpdate();
	CEffectMgr::GetInstance()->LateUpdate();
	CKeyMgr::GetInstance()->UpdateKey();
	CSoundMgr::GetInstance()->UpdateSound();
}

void CMain::Render()
{
	//게임 시작부분 렌더링

	HDC hBackBuffer = nullptr;
	HDC hEffectBuffer = nullptr;
	NULL_CHECK(hBackBuffer = CBMPMgr::GetInstance()->FindImg(L"BackBuffer"));

	CSceneMgr::GetInstance()->Render(hBackBuffer);
	CEffectMgr::GetInstance()->Render(hBackBuffer);
	CObjMgr::GetInstance()->Render(hBackBuffer);

	BitBlt(m_hdc, 0, 0, WINCX, WINCY, hBackBuffer, 0, 0, SRCCOPY);
}

void CMain::Release()
{
	ReleaseDC(g_hWnd, m_hdc);
	CSceneMgr::GetInstance()->DestroyInstance();
	CEffectMgr::GetInstance()->DestroyInstance();
	CObjMgr::GetInstance()->DestroyInstance();
	CKeyMgr::GetInstance()->DestroyInstance();
	CBMPMgr::GetInstance()->DestroyInstance();
	CSoundMgr::GetInstance()->DestroyInstance();
}