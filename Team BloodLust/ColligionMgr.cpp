#include "stdafx.h"
#include "Obj.h"

#include "SelectCharacter.h"

CColligionMgr::CColligionMgr()
{
}


CColligionMgr::~CColligionMgr()
{
}

void CColligionMgr::CollisionRectEx(OBJLIST & dstLst, OBJLIST & srcLst)
{
	float fMoveX = 0.f, fMoveY = 0.f;

	for (auto& pDst : dstLst)
	{
		for (auto& pSrc : srcLst)
		{
			//대장간
			if (CheckArmoryRect(pDst, pSrc, &fMoveX, &fMoveY))
			{
				if ((pDst->GetCheckArmory() != 1))
				{
					CSoundMgr::GetInstance()->PlaySound(L"Monster_Colligion.mp3", CSoundMgr::SOUNDEFFECT1);
					pDst->SetNowMonster(1);
					pDst->SetArmoryHP(1);
					pSrc->SetDead();
				}
				
			}
			//목재소
			if (CheckTreeCampRect(pDst, pSrc, &fMoveX, &fMoveY))
			{
				if ((pDst->GetCheckTreeCamp() != 1))
				{
					CSoundMgr::GetInstance()->PlaySound(L"Monster_Colligion.mp3", CSoundMgr::SOUNDEFFECT2);
					pDst->SetNowMonster(1);
					pDst->SetTreeCampHP(1);
					pSrc->SetDead();
				}
			}
			//외성
			if (CheckOutWallRect(pDst, pSrc, &fMoveX, &fMoveY))
			{
				if ((pDst->GetCheckOutWall() != 1))
				{
					CSoundMgr::GetInstance()->PlaySound(L"Monster_Colligion.mp3", CSoundMgr::SOUNDEFFECT1);
					pDst->SetNowMonster(1);
					pDst->SetOutWallHP(1);
					pSrc->SetDead();
				}
			}

			//병영
			if (CheckOutBarrok(pDst, pSrc, &fMoveX, &fMoveY))
			{
				if ((pDst->GetCheckBarrok() != 1))
				{
					CSoundMgr::GetInstance()->PlaySound(L"Monster_Colligion.mp3", CSoundMgr::SOUNDEFFECT2);
					pDst->SetNowMonster(1);
					pDst->SetBarrokHP(1);
					pSrc->SetDead();
				}
			}

			//영주성
			if (CheckCastle(pDst, pSrc, &fMoveX, &fMoveY))
			{
				if ((pDst->GetCheckCastle() != 1))
				{
					CSoundMgr::GetInstance()->PlaySound(L"Monster_Colligion.mp3", CSoundMgr::SOUNDEFFECT1);
					pDst->SetNowMonster(1);
					pDst->SetCastleHP(1);
					pSrc->SetDead();
				}
			}
		}
	}
}

void CColligionMgr::CollisionRectPM(OBJLIST & dstLst, OBJLIST & srcLst)
{
	RECT rc = {};
	for (auto& pDst : dstLst)
	{
		for (auto& pSrc : srcLst)
		{
			if (IntersectRect(&rc, &pDst->GetRect(), &pSrc->GetRect()))
			{
				pDst->SetDead();
				pSrc->SetDead();
			}
		}
	}
}


void CColligionMgr::CheckCastleMasterViewPoint(OBJLIST & pDstlist, OBJLIST & pSrclist)
{


	float DeltaX = 0.f;
	float DeltaY = 0.f;
	for (auto& pDst : pDstlist)
	{
		for (auto& pSrc : pSrclist)
		{


			DeltaX = pDst->GetInfo().FX - pSrc->GetInfo().FX;
			DeltaY = pDst->GetInfo().FY - pSrc->GetInfo().FY;
			float Length = sqrt(DeltaX * DeltaX + DeltaY * DeltaY);

			//알폰소를 공격한다
			if (Length < pDst->GetInfo().FCX + pSrc->GetInfo().FCX)
			{	
				pSrc->SetCastleMaster_CurStance(CastleMasterID::ATTACK);
			}
			else
			{
				pSrc->SetCastleMaster_CurStance(CastleMasterID::WALK);
			}


			//아나콘다일때 끌려간다
			if (pDst->GetAlponso_CurStance() == AlponsoID::RECT_ANACONDA)
			{
				if (pSrc->GetInfo().FY > 500)
				{
					pSrc->SetCastleMasterPositionY(-4);
				}	if (pSrc->GetInfo().FY < 300)
				{
					pSrc->SetCastleMasterPositionY(4);
				}
				else if (pSrc->GetInfo().FX < 1105)
				{
					pSrc->SetCastleMasterPositionX(10);
				}
				else
				{
					pSrc->SetSkillOn(true);
				}

				if (pSrc->GetInfo().FX > 1095 && pSrc->GetInfo().FX < 1120)
				{
					pSrc->SetCastleMaster_CurStance(CastleMasterID::STANDDOWN);
				}
				else
				{
					pSrc->SetCastleMaster_CurStance(CastleMasterID::WALK);
				}
			}



			//드래곤브레스일때 밀려난다
			if (pDst->GetAlponso_CurStance() == AlponsoID::SUMMON_DRAGON)
			{
				pSrc->SetCastleMasterPositionX(6);
				if (pSrc->GetInfo().FY > 430)
				{
					pSrc->SetCastleMasterPositionY(-14);
				}
				if (pSrc->GetInfo().FX < 1000)
				{
					pSrc->SetCastleMasterPositionX(20);
				}

				if (pSrc->GetInfo().FX > 1095)
				{
					pSrc->SetCastleMaster_CurStance(CastleMasterID::STANDDOWN);
				}
				else
				{
					pSrc->SetCastleMaster_CurStance(CastleMasterID::WALK);
				}
			}
		}
	}
}

bool CColligionMgr::CheckArmoryRect(CObj * pDst, CObj * pSrc, float * pMoveX, float * pMoveY)
{
	// 두 사각형의 가로, 세로 축 반지름 합을 각각 구한다.
	float fSumRadX = (pSrc->GetInfo().FCX + (pDst->GetArmoryInfo().right - pDst->GetArmoryInfo().left)*0.5);
	float fSumRadY = (pSrc->GetInfo().FCY + (pDst->GetArmoryInfo().bottom - pDst->GetArmoryInfo().top)*0.5);

	// 두 사각형의 x, y축 중점 간의 거리를 각각 구한다.
	// fabs(X): X에 대한 절대값을 구해주는 함수다. <cmath>에서 제공.
	float fDistX = fabs((585) - pSrc->GetInfo().FX);
	float fDistY = fabs((955) - pSrc->GetInfo().FY);

	// 각 반지름의 합이 각 거리보다 커지면 두 사각형은 충돌이다.
	if (fSumRadX >= fDistX && fSumRadY >= fDistY)
	{
		 //파고든 거리를 구한다.
		*pMoveX = fSumRadX - fDistX;
		*pMoveY = fSumRadY - fDistY;
		return true;
	}

	return false;
}

bool CColligionMgr::CheckTreeCampRect(CObj * pDst, CObj * pSrc, float * pMoveX, float * pMoveY)
{
	// 두 사각형의 가로, 세로 축 반지름 합을 각각 구한다.
	float fSumRadX = (pSrc->GetInfo().FCX + (pDst->GetArmoryInfo().right - pDst->GetArmoryInfo().left)*0.5);
	float fSumRadY = (pSrc->GetInfo().FCY + (pDst->GetArmoryInfo().bottom - pDst->GetArmoryInfo().top)*0.5);

	// 두 사각형의 x, y축 중점 간의 거리를 각각 구한다.
	// fabs(X): X에 대한 절대값을 구해주는 함수다. <cmath>에서 제공.
	float fDistX = fabs((910) - pSrc->GetInfo().FX);
	float fDistY = fabs((845) - pSrc->GetInfo().FY);

	// 각 반지름의 합이 각 거리보다 커지면 두 사각형은 충돌이다.
	if (fSumRadX >= fDistX && fSumRadY >= fDistY)
	{
		//파고든 거리를 구한다.
		*pMoveX = fSumRadX - fDistX;
		*pMoveY = fSumRadY - fDistY;
		return true;
	}

	return false;
}

bool CColligionMgr::CheckOutWallRect(CObj * pDst, CObj * pSrc, float * pMoveX, float * pMoveY)
{
	// 두 사각형의 가로, 세로 축 반지름 합을 각각 구한다.
	float fSumRadX = (pSrc->GetInfo().FCX + (pDst->GetArmoryInfo().right - pDst->GetArmoryInfo().left)*0.5);
	float fSumRadY = (pSrc->GetInfo().FCY + (pDst->GetArmoryInfo().bottom - pDst->GetArmoryInfo().top)*0.5);

	// 두 사각형의 x, y축 중점 간의 거리를 각각 구한다.
	// fabs(X): X에 대한 절대값을 구해주는 함수다. <cmath>에서 제공.
	float fDistX = fabs((800) - pSrc->GetInfo().FX);
	float fDistY = fabs((565) - pSrc->GetInfo().FY);

	// 각 반지름의 합이 각 거리보다 커지면 두 사각형은 충돌이다.
	if (fSumRadX >= fDistX && fSumRadY >= fDistY)
	{
		//파고든 거리를 구한다.
		*pMoveX = fSumRadX - fDistX;
		*pMoveY = fSumRadY - fDistY;
		return true;
	}

	return false;
}

bool CColligionMgr::CheckOutBarrok(CObj * pDst, CObj * pSrc, float * pMoveX, float * pMoveY)
{
	// 두 사각형의 가로, 세로 축 반지름 합을 각각 구한다.
	float fSumRadX = (pSrc->GetInfo().FCX + (pDst->GetArmoryInfo().right - pDst->GetArmoryInfo().left)*0.5);
	float fSumRadY = (pSrc->GetInfo().FCY + (pDst->GetArmoryInfo().bottom - pDst->GetArmoryInfo().top)*0.5);

	// 두 사각형의 x, y축 중점 간의 거리를 각각 구한다.
	// fabs(X): X에 대한 절대값을 구해주는 함수다. <cmath>에서 제공.
	float fDistX = fabs((895) - pSrc->GetInfo().FX);
	float fDistY = fabs((405) - pSrc->GetInfo().FY);

	// 각 반지름의 합이 각 거리보다 커지면 두 사각형은 충돌이다.
	if (fSumRadX >= fDistX && fSumRadY >= fDistY)
	{
		//파고든 거리를 구한다.
		*pMoveX = fSumRadX - fDistX;
		*pMoveY = fSumRadY - fDistY;
		return true;
	}

	return false;
}

bool CColligionMgr::CheckCastle(CObj * pDst, CObj * pSrc, float * pMoveX, float * pMoveY)
{
	// 두 사각형의 가로, 세로 축 반지름 합을 각각 구한다.
	float fSumRadX = (pSrc->GetInfo().FCX + (pDst->GetArmoryInfo().right - pDst->GetArmoryInfo().left)*0.5);
	float fSumRadY = (pSrc->GetInfo().FCY + (pDst->GetArmoryInfo().bottom - pDst->GetArmoryInfo().top)*0.5);

	// 두 사각형의 x, y축 중점 간의 거리를 각각 구한다.
	// fabs(X): X에 대한 절대값을 구해주는 함수다. <cmath>에서 제공.
	float fDistX = fabs((765) - pSrc->GetInfo().FX);
	float fDistY = fabs((230) - pSrc->GetInfo().FY);

	// 각 반지름의 합이 각 거리보다 커지면 두 사각형은 충돌이다.
	if (fSumRadX >= fDistX && fSumRadY >= fDistY)
	{
		//파고든 거리를 구한다.
		*pMoveX = fSumRadX - fDistX;
		*pMoveY = fSumRadY - fDistY;
		return true;
	}

	return false;
}
