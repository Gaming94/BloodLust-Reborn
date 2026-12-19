#include "stdafx.h"
#include "Scene.h"
#include "Obj.h"
#include "Logo.h"
#include "SelectCharacter.h"
#include "Tutorial.h"
#include "WorldMap.h"
#include "Chpt1.h"
#include "Roco.h"
#include "RocoDestroy.h"
#include "Castle.h"
#include "InsideCastle.h"
#include "SceneMgr.h"

CSceneMgr*	CSceneMgr::m_pInstance = nullptr;

CSceneMgr::CSceneMgr()
	: ScrollEnding(0), ScrollEnding1(0), TutorialStart(0), iframe(false), Select_Character(false), m_pScene(nullptr), m_eCurScene(SCENE_END), m_ePreScene(SCENE_END)
{
	dwBackScroll = GetTickCount();
}


CSceneMgr::~CSceneMgr()
{
	Release();
}

void CSceneMgr::Init()
{	
	//이미지 선언은 여기서 하겠습니다
	//배경이미지
	CBMPMgr::GetInstance()->InsertBackGroundBmp(L"../Image/ScrollView/Scroll1.bmp", L"BackGroundScroll1");
	CBMPMgr::GetInstance()->InsertBackGroundBmp(L"../Image/ScrollView/Scroll2.bmp", L"BackGroundScroll2");
	CBMPMgr::GetInstance()->InsertBackGroundBmp(L"../Image/ScrollView/Scroll3.bmp", L"BackGroundScroll3");
	CBMPMgr::GetInstance()->InsertBackGroundBmp(L"../Image/BackGround/BackGround(포토샵 캐릭입히기).bmp", L"BeforeBackGround");
	CBMPMgr::GetInstance()->InsertBackGroundBmp(L"../Image/BackGround/BackGround(포토샵 크기조절).bmp", L"AfterBackGround");
}

int CSceneMgr::Update()
{
	m_pScene->Update();
	return 0;
}

void CSceneMgr::LateUpdate()
{
	//m_pScene->LateUpdate();
}
void CSceneMgr::Render(HDC hdc)
{
	m_pScene->Render(hdc);
}
void CSceneMgr::Release()
{
	SafeDelete(m_pScene);
}

void CSceneMgr::SceneChange(SCENEID eID)
{
	m_eCurScene = eID;

	if (m_ePreScene != m_eCurScene)
	{
		SafeDelete(m_pScene);
		switch (m_eCurScene)
		{
		case CSceneMgr::SCENE_LOGO:
			m_pScene = new CLogo;
			break;

		case CSceneMgr::SCENE_SELECT:
			m_pScene = new CSelectCharacter;
			break;

		case CSceneMgr::SCENE_TUTORIAL:
			m_pScene = new CTutorial;
			break;

		case CSceneMgr::SCENE_WORLDMAP:
			m_pScene = new CWorldMap;
			break;

		case CSceneMgr::SCENE_CHPT1:
  			m_pScene = new CChpt1;
			break;

		case CSceneMgr::SCENE_CHPT1_ROCO:
			m_pScene = new CRoco;
			break;

		case CSceneMgr::SCENE_CHPT1_ROCO_DESTROY:
			m_pScene = new CRocoDestroy;
			break;

		case CSceneMgr::SCENE_CHPT1_RAVEN:
			m_pScene = new CCastle;
			break;

		case CSceneMgr::SCENE_CHPT1_INSIDE_RAVEN:
			m_pScene = new CInsideCastle;
			break;

		}
		m_pScene->Init();
		m_ePreScene = m_eCurScene;
	}
}

void CSceneMgr::GameStart(HDC hdc)
{
	HDC hMemDC = nullptr;


	if (ScrollEnding == false && TutorialStart == false)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindBackGroundImage(L"BackGroundScroll1"));
		if (dwBackScroll + 15 < GetTickCount())
		{
			// 잔상 제거용 출력
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * iframe, 0, SRCCOPY);
			iframe++;
			if (iframe >= 9)
			{
				ScrollEnding = true;
				iframe = 0;
			}
			dwBackScroll = GetTickCount();
		}
	}

	else if (ScrollEnding == true && TutorialStart == false && ScrollEnding1 == false)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindBackGroundImage(L"BackGroundScroll2"));
		if (dwBackScroll + 15 < GetTickCount())
		{
			// 잔상 제거용 출력
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * iframe, 0, SRCCOPY);
			iframe++;
			if (iframe >= 9)
			{
				ScrollEnding1 = true;
				iframe = 0;
			}
			dwBackScroll = GetTickCount();
		}
	}

	else if (ScrollEnding1 == true && TutorialStart == false)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindBackGroundImage(L"BackGroundScroll3"));
		if (dwBackScroll + 15 < GetTickCount())
		{
			// 잔상 제거용 출력
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * iframe, 0, SRCCOPY);
			iframe++;
			if (iframe >= 9)
			{
				TutorialStart = true;
			}
			dwBackScroll = GetTickCount();
		}
	}
	else
	{
		//기본 배경화면
		if (Select_Character == false)
		{
			//캐릭터 선택시 화면
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindBackGroundImage(L"BeforeBackGround"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		}
	}
}
