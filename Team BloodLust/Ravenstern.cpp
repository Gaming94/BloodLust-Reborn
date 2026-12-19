#include "stdafx.h"
#include "DepPeople.h"
#include "Knights.h"
#include "Player.h"
#include "Catepault.h"
#include "CatepaultL.h"
#include "Castle.h"
#include "RavensternUI.h"
#include "Ravenstern.h"


CRavenstern::CRavenstern()
	:m_BuildingNum(0), m_iFrame(0),  Assemble_CastleMasterEvent(false), Monster_Spawn(false), 
	Catepault_Spawn(false), CatepaultL_Spawn(false), m_CatepaultCnt(0),  m_CatepaultLCnt(0), m_SwiftX(0), m_SwiftY(0), ScreenShake(false), ShakeCnt(0),
	ArmoryShake(false), TreeCampShake(false), OutWallShake(false), BarrokShake(false), Knights_Spawn(false), m_GeneralAssemble1(false), Hpbar_View(false),
	m_DestroySpawn(false), m_Stop(false), m_GeneralAssemble2(false), m_GeneralAssemble3(false)
{
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Enemy/ForceMaster.bmp", L"ForceMaster");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/HPBAR.bmp", L"HPBAR");

	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Inventory_Button.bmp", L"InventoryButton");
	



	//체력을 설정해주자
	m_KnightsCnt = 105;
	//m_KnightsCnt = 1;

	m_ArmoryHP = 300;
	//m_ArmoryHP = 5;
	m_ArmoryMaxHp = m_ArmoryHP;

	m_TreeCampHP = 500;
	//m_TreeCampHP = 5;
	m_TreeCampMaxHP = m_TreeCampHP;
	
	m_OutWallHP = 500;
	//m_OutWallHP = 20;
	m_OutWallMaxHP = m_OutWallHP;

	m_BarrokHP = 300;
	//m_BarrokHP = 20;
	m_BarrokMaxHP = m_BarrokHP;
	

	m_CastleHP = 200;
	//m_CastleHP = 1;
	m_CastleMaxHP = m_CastleHP;

	m_ibrfore1HP = m_ArmoryHP;
	m_ibrfore2HP = m_TreeCampHP;

	dwSpawnTime = GetTickCount();
	
}


CRavenstern::~CRavenstern()
{
	Release();
}

void CRavenstern::Init()
{
	pSellect = AbstractFactory<CPlayer>::CreateObj();
	SetMonsterCnt(dynamic_cast<CPlayer*>(pSellect)->All_MonsterCnt());

	pSellect = AbstractFactory<CKnights>::CreateObj();
	pSellect = AbstractFactory<CCatepault>::CreateObj();
	pSellect = AbstractFactory<CCatepaultL>::CreateObj();

	m_Armory.left = LONG(340);
	m_Armory.right = LONG(575);
	m_Armory.top = LONG(720);
	m_Armory.bottom = LONG(955);

	m_TreeCamp.left = LONG(880);
	m_TreeCamp.right = LONG(1100);
	m_TreeCamp.top = LONG(770);
	m_TreeCamp.bottom = LONG(915);
	
	m_OutWall.left = LONG(570);
	m_OutWall.right = LONG(760);
	m_OutWall.top = LONG(605);
	m_OutWall.bottom = LONG(772);
	
	m_Barrok.left = LONG(890);
	m_Barrok.right = LONG(1125);
	m_Barrok.top = LONG(460);
	m_Barrok.bottom = LONG(650);
	
	m_Castle.left = LONG(695);
	m_Castle.right = LONG(865);
	m_Castle.top = LONG(200);
	m_Castle.bottom = LONG(360);

	m_AttackFormation.left = LONG(1200);
	m_AttackFormation.right = LONG(1285);
	m_AttackFormation.top = LONG(615);
	m_AttackFormation.bottom = LONG(645);

	m_Cancle.left = LONG(1390);
	m_Cancle.right = LONG(1475);
	m_Cancle.top = LONG(615);
	m_Cancle.bottom = LONG(645);

	m_ArmoryHPBAR.left = LONG(335);
	m_ArmoryHPBAR.right = LONG(620);
	m_ArmoryHPBAR.top = LONG(685);
	m_ArmoryHPBAR.bottom = LONG(700);

	m_TreeCampHPBAR.left = LONG(835);
	m_TreeCampHPBAR.top = LONG(718);

	m_OutWallHPBAR.left = LONG(560);
	m_OutWallHPBAR.top = LONG(585);

	m_BarrokHPBAR.left = LONG(900);
	m_BarrokHPBAR.top = LONG(435);

	m_CastleHPBAR.left = LONG(700);
	m_CastleHPBAR.top = LONG(90);

	m_Inventory.left = LONG(WINCX - 150);
	m_Inventory.top = LONG(100);
	m_Inventory.right = LONG(WINCX);
	m_Inventory.bottom = LONG(222);

}

int CRavenstern::Update()
{
	//system("cls");
	//cout << m_CastleHP << endl;
	if (m_Stop == false)
	{
		POINT pt;
		GetCursorPos(&pt);
		ScreenToClient(g_hWnd, &pt);
		//대장간
		if (PtInRect(&m_Armory, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				m_BuildingNum = RAVEN_ARMORY;
				InfoView = true;
			}
		}
		//목재소
		if (PtInRect(&m_TreeCamp, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				m_BuildingNum = RAVEN_TREE;
				InfoView = true;
			}
		}
		//외성
		if (PtInRect(&m_OutWall, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				m_BuildingNum = RAVEN_OUTWALL;
				InfoView = true;
			}
		}
		//배럭
		if (PtInRect(&m_Barrok, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				m_BuildingNum = RAVEN_BARROK;
				InfoView = true;
			}
		}

		//성채
		if (PtInRect(&m_Castle, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				m_BuildingNum = RAVEN_CASTLE;
				InfoView = true;
			}
		}

		//인벤토리
		if (PtInRect(&m_Inventory, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				m_BuildingNum = RAVEN_INVENTORY;
				InfoView = true;
			}
		}

		//Hero
		if (CKeyMgr::GetInstance()->KeyDown('A'))
		{
			CSoundMgr::GetInstance()->PlaySound(L"Assemble_CastleMaster(Real).mp3", CSoundMgr::SOUNDEFFECT1);
			m_BuildingNum = ASSEMBLE_CASTLEMASTER;
			InfoView = true;
		}

		//건물정보 그만보기
		if (PtInRect(&m_Cancle, pt))
		{
			if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
			{
				m_BuildingNum = 0;
				InfoView = false;

				if (m_RavenUI != nullptr)
				{
					m_RavenUI->SeteID(0);
				}
			}
		}
		if (CKeyMgr::GetInstance()->KeyDown(VK_RBUTTON))
		{
			m_BuildingNum = 0;
			InfoView = false;

			if (m_RavenUI != nullptr)
			{
				m_RavenUI->SeteID(0);
			}
		}



		//몬스터생성
		if (CKeyMgr::GetInstance()->KeyDown('M'))
		{
			Monster_Spawn = true;
			Catepault_Spawn = true;
			CatepaultL_Spawn = true;
			Hpbar_View = true;
		}

		if (Monster_Spawn == true)
		{
			if (m_CastleHP >= 100 && m_MonsterCnt / 4 > NowMonster)
				//if (m_MonsterCnt > NowMonster)
				//if (NowMonster < 1)
			{
				m_Player = new CPlayer;
				m_Player->LateInit();
				CObjMgr::GetInstance()->AddObject(m_Player, ObjID::OBJ_MONSTER);
				NowMonster++;
			}
		}
		//캐터펄트 오른쪽 필드 생성
		if (m_CheckDestroyArmory == true)
		{
			if (CatepaultL_Spawn == true)
			{
				if (m_CatepaultLCnt < 6)
				{
					m_CatepaultL = new CCatepaultL;
					m_CatepaultL->LateInit();
					CObjMgr::GetInstance()->AddObject(m_CatepaultL, ObjID::OBJ_CATEPAULT);
					m_CatepaultLCnt++;
				}
			}
		}
		//캐터펄트 왼쪽 필드 생성
		if (m_CheckDestroyTreecamp == true)
		{
			if (Catepault_Spawn == true)
			{
				if (m_CatepaultCnt < 6)
				{
					m_Catepault = new CCatepault;
					m_Catepault->LateInit();
					CObjMgr::GetInstance()->AddObject(m_Catepault, ObjID::OBJ_CATEPAULT);
					m_CatepaultCnt++;
				}
			}
		}
		//영주측 유닛 생성
		if (Knights_Spawn == true)
		{
			if (dwSpawnTime + 500 < GetTickCount() && m_KnightsCnt > 0)
			{
				m_Knights = new CKnights;
				m_Knights->LateInit();
				CObjMgr::GetInstance()->AddObject(m_Knights, ObjID::OBJ_KNIGHTS);
				m_KnightsCnt--;
				dwSpawnTime = GetTickCount();
			}
		}


		if (CKeyMgr::GetInstance()->KeyDown('Q'))
		{
			Assemble_CastleMasterEvent = false;
		}

		if (dwVoiceTime + 3000 < GetTickCount())
		{
			m_GeneralAssemble1 = false;
			m_GeneralAssemble2 = false;
			m_GeneralAssemble3 = false;
		}

		LateUpdate();
	}


	return 0;
}

void CRavenstern::LateUpdate()
{

	if ((m_ArmoryHP == 0 && ArmoryShake == false))
	{
		ScreenShake = true;
	}
	
	if (m_TreeCampHP == 0 && TreeCampShake == false)
	{
		ScreenShake = true;
	}
	if (m_OutWallHP == 0 && OutWallShake == false)
	{
		ScreenShake = true;
	}
	if (m_BarrokHP == 0 && BarrokShake == false)
	{
		ScreenShake = true;
	}

	if (ScreenShake == true)
	{
		m_SwiftX = rand() % 7;
		m_SwiftY = rand() % 7;
		ShakeCnt++;
	}


	if (ScreenShake == true)
	{
		if (ShakeCnt >= 200)
		{
			ScreenShake = false;
			m_SwiftX = 0;
			m_SwiftY = 0;
			ShakeCnt = 0;
			if (Count == 0)
			{
				ArmoryShake = true;
				Count++;
			}
			else if (Count == 1)
			{
				TreeCampShake = true;
				Count++;
			}
			else if (Count == 2)
			{
				OutWallShake = true;
				Count++;
			}
			else if (Count == 3)
			{
				BarrokShake = true;
				Count++;
			}
		}
	}

	//임시 성 씬 취소
	if (CKeyMgr::GetInstance()->KeyDown(VK_SPACE))
	{
		CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1);
		return;
	}

	//대장간 붕괴
	if (m_ibrfore1HP > m_ArmoryHP || m_ArmoryHP <= 0)
	{
		if (m_ArmoryHP <= 0)
		{
			m_ArmoryHP = 0;
			m_CheckDestroyArmory = true;
			m_DestroySpawn = true;

			if (m_DestroySpawn == true)
			{
				int x = rand() % 100;
				if (m_DepPeopleCnt <= 30)
				{
					m_DepPeople = new CDepPeople;
					if (m_DepPeople != nullptr)
					{
						m_DepPeople->Init();
					}
					m_DepPeople->LateInit();
					int y = rand() % 50;
					m_DepPeople->SetPos(m_Armory.right - x, m_Armory.bottom - y);
					CObjMgr::GetInstance()->AddObject(m_DepPeople, ObjID::OBJ_DepPeople);
					m_DepPeopleCnt++;
				}
			}
		}
		m_ibrfore1HP = m_ArmoryHP;
	}

	//목재소 붕괴
	if (m_ibrfore2HP > m_TreeCampHP || m_TreeCampHP <= 0)
	{
		if (m_TreeCampHP <= 0)
		{
			m_TreeCampHP = 0;
			m_CheckDestroyTreecamp = true;
			Knights_Spawn = true;
		}
		m_ibrfore2HP = m_TreeCampHP;
	}

	//외성 붕괴
	if (m_OutWallHP <= 0)
	{
		m_OutWallHP = 0;
		m_CheckDestroyOutWall = true;
	}

	//배럭 붕괴
	if (m_BarrokHP <= 0)
	{
		m_BarrokHP = 0;
		m_CheckDestroyBarrok = true;
	}

	//성 붕괴
	if (m_CastleHP <= 0)
	{
		m_CastleHP = 0;
		m_CheckDestroyCastle = true;
	}

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(g_hWnd, &pt);

	//전체공격
	if (PtInRect(&m_AttackFormation, pt))
	{
		if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
		{
			m_BuildingNum = 0;
			if (m_CheckDestroyBarrok)
			{
				CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_CHPT1_INSIDE_RAVEN);

				return;
			}
		}
		if (m_Player != nullptr)
		{
			m_Player->Set_Order(1);
		}
	}
	

	//성채정보
	switch (m_BuildingNum)
	{
	case RAVEN_ARMORY:
		if (m_RavenUI == nullptr)
		{
			m_RavenUI = new CRavensternUI;
			m_RavenUI->Init();
			CObjMgr::GetInstance()->AddObject(m_RavenUI, ObjID::OBJ_CASTLEUI);
		}
		m_RavenUI->SeteID(1);
		break;

	case RAVEN_TREE:
		if (m_RavenUI == nullptr)
		{
			m_RavenUI = new CRavensternUI;
			m_RavenUI->Init();
			CObjMgr::GetInstance()->AddObject(m_RavenUI, ObjID::OBJ_CASTLEUI);
		}
		m_RavenUI->SeteID(2);
		break;

	case RAVEN_OUTWALL:
		if (m_RavenUI == nullptr)
		{
			m_RavenUI = new CRavensternUI;
			m_RavenUI->Init();
			CObjMgr::GetInstance()->AddObject(m_RavenUI, ObjID::OBJ_CASTLEUI);
		}
		m_RavenUI->SeteID(3);
		break;

	case RAVEN_BARROK:
		if (m_RavenUI == nullptr)
		{
			m_RavenUI = new CRavensternUI;
			m_RavenUI->Init();
			CObjMgr::GetInstance()->AddObject(m_RavenUI, ObjID::OBJ_CASTLEUI);
		}
		m_RavenUI->SeteID(4);
		break;

	case RAVEN_CASTLE:
		if (m_RavenUI == nullptr)
		{
			m_RavenUI = new CRavensternUI;
			m_RavenUI->Init();
			CObjMgr::GetInstance()->AddObject(m_RavenUI, ObjID::OBJ_CASTLEUI);
		}
		m_RavenUI->SeteID(5);
		break;
	case RAVEN_INVENTORY:
		if (m_RavenUI == nullptr)
		{
			m_RavenUI = new CRavensternUI;
			m_RavenUI->Init();
			CObjMgr::GetInstance()->AddObject(m_RavenUI, ObjID::OBJ_CASTLEUI);
		}
		m_RavenUI->SeteID(6);
		break;
	case ASSEMBLE_CASTLEMASTER:
		if (m_RavenUI == nullptr)
		{
			m_RavenUI = new CRavensternUI;
			m_RavenUI->Init();
			CObjMgr::GetInstance()->AddObject(m_RavenUI, ObjID::OBJ_CASTLEUI);
		}
		m_RavenUI->SeteID(7);
		break;
	default:
		break;
	}

	//보이스 실험용
	if (m_BuildingNum == RAVEN_INVENTORY)
	{

	}
	if (CKeyMgr::GetInstance()->KeyDown(VK_LBUTTON))
	{
		m_GeneralAssemble1 = true;
		CSoundMgr::GetInstance()->PlaySound(L"Castle_War_Hero_Assemble.mp3", CSoundMgr::SOUNDEFFECT);
		dwVoiceTime = GetTickCount();
	}

	if (CKeyMgr::GetInstance()->KeyDown('2'))
	{
		m_GeneralAssemble2 = true;
		CSoundMgr::GetInstance()->PlaySound(L"Castle_War_Hero_Assemble1.mp3", CSoundMgr::SOUNDEFFECT1);
		dwVoiceTime = GetTickCount();
	}

	if (CKeyMgr::GetInstance()->KeyDown('3'))
	{
		m_GeneralAssemble3 = true;
		CSoundMgr::GetInstance()->PlaySound(L"Castle_War_Hero_Assemble3.mp3", CSoundMgr::SOUNDEFFECT2);
		dwVoiceTime = GetTickCount();
	}

	if (m_ArmoryHP <= 10 && m_ArmoryDestroySound == false)
	{
		CSoundMgr::GetInstance()->PlaySound(L"BoomTest.mp3", CSoundMgr::SOUNDEFFECT);
		m_ArmoryDestroySound = true;
		//dwVoiceTime = GetTickCount();
	}

	if (m_TreeCampHP <= 10 && m_TreeCampDestroySound == false)
	{
		CSoundMgr::GetInstance()->PlaySound(L"BoomTest.mp3", CSoundMgr::SOUNDEFFECT);
		m_TreeCampDestroySound = true;
	}
	if (m_OutWallHP <= 10 && m_OutWallDestroySound == false)
	{
		CSoundMgr::GetInstance()->PlaySound(L"BoomTest.mp3", CSoundMgr::SOUNDEFFECT);
		m_OutWallDestroySound = true;
	}
	if (m_BarrokHP <= 10 && m_BarrokDestroySound == false)
	{
		CSoundMgr::GetInstance()->PlaySound(L"BoomTest.mp3", CSoundMgr::SOUNDEFFECT1);
		m_BarrokDestroySound = true;
	}

}

void CRavenstern::Render(HDC hdc)
{
	//이넘값에 따라서 그림 띄운다
	HDC hMemDC = nullptr;

	if (Assemble_CastleMasterEvent == false)
	{
		if (m_CheckDestroyArmory == false)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Castle_War_Begin"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		}
		if (m_ibrfore1HP > m_ArmoryHP || m_CheckDestroyArmory == true && m_CheckDestroyTreecamp == false)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Armory_Down"));
			BitBlt(hdc, 0 + m_SwiftX, 0 - m_SwiftX, WINCX + m_SwiftX, WINCY - m_SwiftX, hMemDC, 0, 0, SRCCOPY);
		}
		if (m_ibrfore2HP > m_TreeCampHP || m_CheckDestroyArmory == true && m_CheckDestroyTreecamp == true)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"TreeCamp_Down"));
			BitBlt(hdc, 0 + m_SwiftX, 0 - m_SwiftX, WINCX + m_SwiftX, WINCY - m_SwiftX, hMemDC, 0, 0, SRCCOPY);
		}
		if (m_CheckDestroyOutWall == true)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"OutWall_Down"));
			BitBlt(hdc, 0 + m_SwiftX, 0 - m_SwiftX, WINCX + m_SwiftX, WINCY - m_SwiftX, hMemDC, 0, 0, SRCCOPY);
		}
		if (m_CheckDestroyBarrok == true)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Barrock_Down1"));
			BitBlt(hdc, 0 + m_SwiftX, 0 - m_SwiftX, WINCX + m_SwiftX, WINCY - m_SwiftX, hMemDC, 0, 0, SRCCOPY);
		}
	}
	else
	{
		Assemble_CastleMaster(hdc);
	}

	//영주등장
	if (m_CastleHP <= 0)
	{
		Assemble_CastleMasterEvent = true;
	}

	//화연홍 등장
	if (m_GeneralAssemble1 == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Hadeath"));
		GdiTransparentBlt(hdc, (WINCX * 0.5) - 312, WINCY * 0.5 - 311,
			212, 211,
			hMemDC, 0, 0,
			212, 211, RGB(98, 124, 76));
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Join_Battle"));
		GdiTransparentBlt(hdc, (WINCX * 0.5) - 112, WINCY * 0.5 - 211,
			454, 100,
			hMemDC, 0, 0,
			454, 100, RGB(255, 255, 255));

	}
	if (m_GeneralAssemble2 == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Prey"));
		GdiTransparentBlt(hdc, (WINCX * 0.5) - 312, WINCY * 0.5 - 311,
			212, 211,
			hMemDC, 0, 0,
			212, 211, RGB(98, 124, 76));
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Join_Battle"));
		GdiTransparentBlt(hdc, (WINCX * 0.5) - 112, WINCY * 0.5 - 211,
			454, 100,
			hMemDC, 0, 0,
			454, 100, RGB(255, 255, 255));
	}
	if (m_GeneralAssemble3 == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Kafre"));
		GdiTransparentBlt(hdc, (WINCX * 0.5) - 312, WINCY * 0.5 - 311,
			212, 211,
			hMemDC, 0, 0,
			212, 211, RGB(98, 124, 76));
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Join_Battle"));
		GdiTransparentBlt(hdc, (WINCX * 0.5) - 112, WINCY * 0.5 - 211,
			454, 100,
			hMemDC, 0, 0,
			454, 100, RGB(255, 255, 255));
	}

	//충돌박스
	if (CKeyMgr::GetInstance()->KeyPressing(VK_RETURN))
	{
		Rectangle(hdc, m_Armory.left, m_Armory.top, m_Armory.right, m_Armory.bottom);
		Rectangle(hdc, m_TreeCamp.left, m_TreeCamp.top, m_TreeCamp.right, m_TreeCamp.bottom);
		Rectangle(hdc, m_OutWall.left, m_OutWall.top, m_OutWall.right, m_OutWall.bottom);
		Rectangle(hdc, m_Barrok.left, m_Barrok.top, m_Barrok.right, m_Barrok.bottom);
		Rectangle(hdc, m_Castle.left, m_Castle.top, m_Castle.right, m_Castle.bottom);
	}
	
	if (m_RavenUI != nullptr)
	{
		m_RavenUI->Render(hdc);
	}

	//대장간 체력바
	if (m_ArmoryHP > 0 && Hpbar_View == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_ArmoryHPBAR.left, m_ArmoryHPBAR.top,
			285, 15,
			hMemDC, 0, 15,
			200, 15, RGB(98, 124, 76));

		float SubHp = float(m_ArmoryMaxHp - m_ArmoryHP);
		float Percent = SubHp / m_ArmoryMaxHp * 100;
		float PerPx = 285.f / 100.f;
		float fValue = Percent * PerPx;

		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_ArmoryHPBAR.left, m_ArmoryHPBAR.top,
			285.f - fValue, 15,
			hMemDC, 0, 0,
			200, 15, RGB(98, 124, 76));
	}


	//목재소 체력바
	if (m_TreeCampHP > 0 && Hpbar_View == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_TreeCampHPBAR.left, m_TreeCampHPBAR.top,
			285, 15,
			hMemDC, 0, 15,
			200, 15, RGB(98, 124, 76));

		float SubHp = float(m_TreeCampMaxHP - m_TreeCampHP);
		float Percent = SubHp / m_TreeCampMaxHP * 100;
		float PerPx = 285.f / 100.f;
		float fValue = Percent * PerPx;

		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_TreeCampHPBAR.left, m_TreeCampHPBAR.top,
			285.f - fValue, 15,
			hMemDC, 0, 0,
			200, 15, RGB(98, 124, 76));
	}

	//외성 체력바
	if (m_OutWallHP > 0 && m_ArmoryHP <= 0)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_OutWallHPBAR.left, m_OutWallHPBAR.top,
			255, 15,
			hMemDC, 0, 15,
			200, 15, RGB(98, 124, 76));

		float SubHp = float(m_OutWallMaxHP - m_OutWallHP);
		float Percent = SubHp / m_OutWallMaxHP * 100;
		float PerPx = 285.f / 100.f;
		float fValue = Percent * PerPx;

		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_OutWallHPBAR.left, m_OutWallHPBAR.top,
			255.f - fValue, 15,
			hMemDC, 0, 0,
			200, 15, RGB(98, 124, 76));
	}

	//병영 체력바
	if (m_BarrokHP > 0 && m_TreeCampHP <= 0)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_BarrokHPBAR.left, m_BarrokHPBAR.top,
			255, 15,
			hMemDC, 0, 15,
			200, 15, RGB(98, 124, 76));

		float SubHp = float(m_BarrokMaxHP - m_BarrokHP);
		float Percent = SubHp / m_BarrokMaxHP * 100;
		float PerPx = 285.f / 100.f;
		float fValue = Percent * PerPx;

		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_BarrokHPBAR.left, m_BarrokHPBAR.top,
			255.f - fValue, 15,
			hMemDC, 0, 0,
			200, 15, RGB(98, 124, 76));
	}

	//성 체력바
	if (m_CastleHP > 0 && m_BarrokHP <= 0)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_CastleHPBAR.left, m_CastleHPBAR.top,
			230, 15,
			hMemDC, 0, 15,
			200, 15, RGB(98, 124, 76));

		float SubHp = float(m_CastleMaxHP - m_CastleHP);
		float Percent = SubHp / m_CastleMaxHP * 100;
		float PerPx = 285.f / 100.f;
		float fValue = Percent * PerPx;

		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"HPBAR"));
		GdiTransparentBlt(hdc, m_CastleHPBAR.left, m_CastleHPBAR.top,
			230.f - fValue, 15,
			hMemDC, 0, 0,
			200, 15, RGB(98, 124, 76));
	}

	//인벤토리 버튼
	//116, 122
	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"InventoryButton"));
	GdiTransparentBlt(hdc, WINCX - 150, 100,
		116, 122 ,
		hMemDC, 0, 0,
		116, 122, RGB(255, 255, 255));

	//Rectangle(hdc, m_Inventory.left, m_Inventory.top, m_Inventory.right, m_Inventory.bottom);



}

void CRavenstern::Release()
{
	CSoundMgr::GetInstance()->StopSound(CSoundMgr::GetInstance()->SOUNDEFFECT);
	CSoundMgr::GetInstance()->StopSound(CSoundMgr::GetInstance()->SOUNDEFFECT1);
	CSoundMgr::GetInstance()->StopSound(CSoundMgr::GetInstance()->SOUNDEFFECT2);
}

void CRavenstern::Assemble_CastleMaster(HDC hdc)
{
	//HDC hMemDC = nullptr;

	//if (Scroll_Fcls == false && Scroll_Scls == false)
	//{
	//	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"AssembleSC1"));
	//	if (dwOldTime + 50 < GetTickCount())
	//	{
	//		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
	//		m_iFrame++;
	//		if (m_iFrame >= 9)
	//		{
	//			m_iFrame = 0;
	//			Scroll_Fcls = true;
	//			//Scroll_Scls = true;
	//		}
	//		dwOldTime = GetTickCount();
	//	}
	//}
	//else if(Scroll_Fcls != false && Scroll_Scls == false)
	//{
	//	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"AssembleSC2"));
	//	if (dwOldTime + 50 < GetTickCount())
	//	{
	//		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
	//		m_iFrame++;
	//		if (m_iFrame >= 9)
	//		{
	//			m_iFrame = 0;
	//			Scroll_Scls = true;
	//		}
	//		dwOldTime = GetTickCount();
	//	}
	//}
	//else
	//{
	//	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"AssembleSC3"));
	//	BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
	//}


	//CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble_CastleMaster/CastleMasterSC1.bmp", L"AssembleSC1");
	//CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble_CastleMaster/CastleMasterSC2.bmp", L"AssembleSC2");
	//CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble_CastleMaster/CastleMasterSCLast.bmp", L"AssembleSCLast");
}

//HDC hMemDC = nullptr;
//if (Scroll_View == false && Scroll_Complete == false && m_iFrame < 100)
//{
//	NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial_Scroll2"));
//	if (dwOldTime + 20 < GetTickCount())
//	{
//		BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
//		m_iFrame--;
//		if (m_iFrame <= 0)
//		{
//			Scroll_View = true;
//			m_iFrame = 9;
//		}
//	}
//}