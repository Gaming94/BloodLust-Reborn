#include "stdafx.h"
#include "Tutorial.h"


CTutorial::CTutorial()
	:m_TutoNum(0), m_iFrame(9), Scroll_View(false), Scroll_Complete(false), Open_View(false), Open_Complete(false), m_iOpenFrame(0)
{
	dwOldTime = GetTickCount();
}


CTutorial::~CTutorial()
{
	Release();
}

void CTutorial::Init()
{
	CSoundMgr::GetInstance()->PlayBGM(L"Tutorial.mp3");

	//대사
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial1.bmp", L"Tutorial1");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial2.bmp", L"Tutorial2");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial3.bmp", L"Tutorial3");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial4.bmp", L"Tutorial4");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial5.bmp", L"Tutorial5");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial6.bmp", L"Tutorial6");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial7.bmp", L"Tutorial7");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial8.bmp", L"Tutorial8");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial9.bmp", L"Tutorial9");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial10.bmp", L"Tutorial10");
	//스크롤
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial_Scroll/Scroll1.bmp", L"Tutorial_Scroll1");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial_Scroll/Scroll2.bmp", L"Tutorial_Scroll2");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial_Scroll/Open_Scroll1.bmp", L"Tutorial_Scroll3");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial_Scroll/Open_Scroll2.bmp", L"Tutorial_Scroll4");
	//2차 대사
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial11.bmp", L"Tutorial11");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial12.bmp", L"Tutorial12");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial13.bmp", L"Tutorial13");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial14.bmp", L"Tutorial14");
	CBMPMgr::GetInstance()->InsertImg(L"../Image/Story/Tutorial/Tutorial15.bmp", L"Tutorial15");

}

void CTutorial::Update()
{
	if (CKeyMgr::GetInstance()->KeyDown(VK_SPACE))
	{
		m_TutoNum++;
		if (m_TutoNum > 15)
		{
			CSceneMgr::GetInstance()->SceneChange(CSceneMgr::SCENE_WORLDMAP);
			return;
		}
	}
}

void CTutorial::LateUpdate()
{

}

void CTutorial::Render(HDC hdc)
{
	HDC hMemDC = nullptr;

	switch (m_TutoNum)
	{
		case TUTO_1:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial1"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_2:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial2"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_3:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial3"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_4:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial4"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_5:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial5"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_6:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial6"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_7:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial7"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_8:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial8"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_9:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial9"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case TUTO_10:
			//스크롤 닫기
			Close_Scroll(hdc);
			//스크롤 열기
			Open_Scroll(hdc);
			break;
		case 10:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial10"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case 11:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial11"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case 12:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial12"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case 13:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial13"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case 14:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial14"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
		case 15:
			NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial15"));
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);
			break;
	}
}

void CTutorial::Close_Scroll(HDC hdc)
{
	HDC hMemDC = nullptr;
	if (Scroll_View == false && Scroll_Complete == false && m_iFrame < 100)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial_Scroll2"));
		if (dwOldTime + 20 < GetTickCount())
		{
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
			m_iFrame--;
			if (m_iFrame <= 0)
			{
				Scroll_View = true;
				m_iFrame = 9;
			}
		}
	}
	if (Scroll_View == true && Scroll_Complete == false && m_iFrame < 100)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial_Scroll1"));
		if (dwOldTime + 20 < GetTickCount())
		{
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iFrame, 0, SRCCOPY);
			m_iFrame--;
			if (m_iFrame < 0)
			{
				Scroll_Complete = true;
				Open_View = true;
				m_iFrame = 100;
			}
		}
	}
}

void CTutorial::Open_Scroll(HDC hdc)
{
	HDC hMemDC = nullptr;
	if (Open_View == true && Open_Complete == false)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial_Scroll3"));
		if (dwOldTime + 20 < GetTickCount())
		{
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iOpenFrame, 0, SRCCOPY);
			m_iOpenFrame++;
			if (m_iOpenFrame >= 9)
			{
				Open_View = false;
				Open_Complete = true;
				m_iOpenFrame = 0;
			}
		}
	}
	if (Open_View == false && Open_Complete == true)
	{
		NULL_CHECK(hMemDC = CBMPMgr::GetInstance()->FindImg(L"Tutorial_Scroll4"));
		if (dwOldTime + 20 < GetTickCount())
		{
			BitBlt(hdc, 0, 0, WINCX, WINCY, hMemDC, 1565 * m_iOpenFrame, 0, SRCCOPY);
			m_iOpenFrame++;
			if (m_iOpenFrame >= 5)
			{
				m_TutoNum++;
				m_iOpenFrame = 0;
			}
		}
	}
}

void CTutorial::Release()
{
	
}