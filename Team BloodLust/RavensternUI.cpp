#include "stdafx.h"
#include "RavensternUI.h"


CRavensternUI::CRavensternUI()
	:eID(0), Scroll_Fcls(false), Scroll_Scls(false), m_iFrame(0), m_AssembleX(0), m_AssembleY(0),
	Assemble1Cls(false), Assemble2Cls(false)
{
	dwOldTime = GetTickCount();
}


CRavensternUI::~CRavensternUI()
{
	Release();
}

void CRavensternUI::Init()
{
	//성채정보
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Armory.bmp",		L"Raven_Armory");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/TreeCamp.bmp",		L"Raven_TreeCamp");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Barrok.bmp",		L"Raven_Barrok");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/OutCastle.bmp",		L"Raven_OutCastle");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/InSideCastle.bmp",	L"Raven_InSideCastle");
	
	//카드
	//CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/Lord_Fallen.bmp", L"CharacterCard");
	//CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/The_Flu.bmp", L"Skill_Flu");
	//CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/To the hell.bmp", L"Skill_Hell");

	//인벤토리
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Inventory.bmp", L"Inventory");
	
	//영d출현
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble_CastleMaster/CastleMasterSC1.bmp", L"AssembleSC1");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble_CastleMaster/CastleMasterSC2.bmp", L"AssembleSC2");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Assemble_CastleMaster/CastleMasterSCLast.bmp", L"AssembleSCLast");

	//
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Town_Battle/RBitMap/Lord_Fallen.bmp", L"Lord_Fallen");

	//영웅들
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Hadeath.bmp", L"Hadeath");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Prey.bmp", L"Prey");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Kafre.bmp", L"Kafre");

	//영웅카드
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/DEATH_PATCH.bmp", L"DEATH_PATCH");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Liberated.bmp", L"Liberated");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Slaughterer.bmp", L"Slaughterer");

	CBMPMgr::GetInstance()->InsertImg(L"../Image/Castle_War/Join_Battle.bmp", L"Join_Battle");

	


	m_tInfo.FCX = 218;
	m_tInfo.FCY = 169;

	m_tInfo.FX = WINCX / 2 - 200;
	m_tInfo.FY = WINCY / 2 - 200;
}

int CRavensternUI::Update()
{
	if (eID == INVENTORY_INFO)
	{
		if (CKeyMgr::GetInstance()->KeyDown('1'))
		{
			FalseInventory++;
		}
	}
	if (FalseInventory >= 4)
	{
		FalseInventory = 0;
	}


	return 0;
}

void CRavensternUI::LateUpdate()
{
}

void CRavensternUI::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	switch (eID)
	{
	case ARMORY_INFO:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Raven_Armory"));
		BitBlt(hdc, 0 + WINCX / 2 + WINCX / 5 - 10, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case TREECAMP_INFO:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Raven_TreeCamp"));
		BitBlt(hdc, 0 + WINCX / 2 + WINCX / 5 - 10, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case OUTWALL_INFO:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Raven_OutCastle"));
		BitBlt(hdc, 0 + WINCX / 2 + WINCX / 5 - 10, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case BARROK_INFO:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Raven_Barrok"));
		BitBlt(hdc, 0 + WINCX / 2 + WINCX / 5 - 10, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case CASTLE_INFO:
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Raven_InSideCastle"));
		BitBlt(hdc, 0 + WINCX / 2 + WINCX / 5 - 10, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
		break;
	case INVENTORY_INFO:
		if (FalseInventory == 0)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Inventory"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 150, 0, 946, 858,
				hMemDC, 0, 0, 946, 858, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Lord_Fallen"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 200, 90, 324 * 0.8, 481 * 0.8,
				hMemDC, 0, 0,
				324, 481, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"DEATH_PATCH"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 70, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Liberated"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 190, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Slaughterer"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 300, 50, 320 * 0.35, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));
		}

		if (FalseInventory == 1)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Inventory"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 150, 0, 946, 858,
				hMemDC, 0, 0, 946, 858, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"DEATH_PATCH"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 200, 90, 324 * 0.8, 481 * 0.8,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Liberated"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 70, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Slaughterer"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 190, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Lord_Fallen"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 300, 50, 320 * 0.35, 490 * 0.38,
				hMemDC, 0, 0,
				324, 481, RGB(98, 124, 76));
		}

		if (FalseInventory == 2)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Inventory"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 150, 0, 946, 858,
				hMemDC, 0, 0, 946, 858, RGB(98, 124, 76)); 

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Liberated"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 200, 90, 324 * 0.8, 481 * 0.8,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Slaughterer"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 70, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Lord_Fallen"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 190, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				324, 481, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"DEATH_PATCH"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 300, 50, 320 * 0.35, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));
		}

		if (FalseInventory == 3)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Inventory"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 150, 0, 946, 858,
				hMemDC, 0, 0, 946, 858, RGB(98, 124, 76)); 

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Slaughterer"));
			GdiTransparentBlt(hdc, WINCX * 0.5 - 200, 90, 324 * 0.8, 481 * 0.8,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Lord_Fallen"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 70, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				324, 481, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"DEATH_PATCH"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 190, 50, 320 * 0.37, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));

			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Liberated"));
			GdiTransparentBlt(hdc, WINCX * 0.5 + 300, 50, 320 * 0.35, 490 * 0.38,
				hMemDC, 0, 0,
				480, 720, RGB(98, 124, 76));
		}
		break;
	case ASSEMBLE_CASTLEMASTER:
		if (Assemble1Cls == false)
		{
			if (dwOldTime + 50 < GetTickCount())
			{
				//if (m_AssembleX <= 9)
				{
					m_AssembleX++;
				}
				if (m_AssembleX > 9)
				{
					m_AssembleX = 0;
					m_AssembleY++;
				}
				if (m_AssembleY >= 2)
				{
					//cout << "X = " << m_AssembleX << " Y = " << m_AssembleY << endl;
					//system("cls");
					int a = m_AssembleY;

				}
				if (m_AssembleX >= 7 && m_AssembleY >= 4)
				{
					m_AssembleX = 0;
					m_AssembleY = 0;
					Assemble1Cls = true;
				}
				dwOldTime = GetTickCount();
			}
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Assemble1"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1575 * m_AssembleX, 1050 * m_AssembleY, SRCCOPY);	
		}
		if (Assemble1Cls == true && Assemble2Cls == false)
		{
			if (dwOldTime + 50 < GetTickCount())
			{
				if (m_AssembleX <= 9)
				{
					m_AssembleX++;
				}
				if (m_AssembleX > 9)
				{
					m_AssembleX = 0;
					m_AssembleY++;
				}
				if (m_AssembleX >= 9 && m_AssembleY >= 4)
				{
					m_AssembleX = 0;
					m_AssembleY = 0;
					Assemble2Cls = true;
					//eID = 8;
				}
				dwOldTime = GetTickCount();
			}
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Assemble2"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1575 * m_AssembleX, 1050 * m_AssembleY, SRCCOPY);
		}

		if (Assemble2Cls == true && Scroll_Fcls == false && Scroll_Scls == false)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"AssembleSC1"));
			if (dwOldTime + 50 < GetTickCount())
			{
				m_iFrame++;
				if (m_iFrame >= 9)
				{
					m_iFrame = 0;
					Scroll_Fcls = true;
				}
				dwOldTime = GetTickCount();
			}
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
		}
		else if (Assemble2Cls == true && Scroll_Fcls != false && Scroll_Scls == false)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"AssembleSC2"));
			if (dwOldTime + 50 < GetTickCount())
			{
				if (m_iFrame >= 9)
				{
					m_iFrame = 0;
					Scroll_Scls = true;
				}
				dwOldTime = GetTickCount();
			m_iFrame++;
			}
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
		}
		else if(Scroll_Scls == true && Assemble2Cls == true)
		{
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"AssembleSCLast"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
		}
		break;
	case 8:

		break;
	default:
		break;
	}

	//시간대비 인물들 나와서 대사친다
	//NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"ForceMaster"));
	//GdiTransparentBlt(hdc, m_tInfo.FX, m_tInfo.FY, m_tInfo.FCX, m_tInfo.FCY,
	//	hMemDC, 0, 0,
	//	218, 169, RGB(98, 124, 76));
}

void CRavensternUI::Release()
{
}