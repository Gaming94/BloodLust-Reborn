#pragma once
class CSelectCharacter;
class CColligionMgr
{
public:
	CColligionMgr();
	~CColligionMgr();
public:
	static void CollisionRectEx(OBJLIST& dstLst, OBJLIST& srcLst);
	static void CollisionRectPM(OBJLIST& dstLst, OBJLIST& srcLst);
	static void CheckCastleMasterViewPoint(OBJLIST & pDst, OBJLIST & pSrc);
private:

	static bool CheckArmoryRect(CObj* pDst, CObj* pSrc, float* pMoveX, float* pMoveY);
	static bool CheckTreeCampRect(CObj* pDst, CObj* pSrc, float* pMoveX, float* pMoveY);
	static bool CheckOutWallRect(CObj* pDst, CObj* pSrc, float* pMoveX, float* pMoveY);
	static bool CheckOutBarrok(CObj* pDst, CObj* pSrc, float* pMoveX, float* pMoveY);
	static bool CheckCastle(CObj* pDst, CObj* pSrc, float* pMoveX, float* pMoveY);
};

