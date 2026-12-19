#include "stdafx.h"
#include "ObjMgr.h"
#include "Obj.h"
#include "Monster_Boom.h"

CObjMgr* CObjMgr::m_pInstance = nullptr;

CObjMgr::CObjMgr()
{
}


CObjMgr::~CObjMgr()
{
	Release();
}

void CObjMgr::AddObject(CObj * pObj, ObjID::ID eID)
{
	m_Objlist[eID].push_back(pObj);
}
void CObjMgr::AddObject(CObj * pObj, ObjID::ID eID, float _x, float _y)
{
	//대장간의 중점
	int RandX = rand() % int(_x) + 10;
	int RandY = rand() % int(_y) - 10;

	pObj->SetPos(RandX, RandY);

	m_Objlist[eID].push_back(pObj);
}
int  CObjMgr::Update()
{
	if (CKeyMgr::GetInstance()->KeyDown('W'))
	{
		m_Stop = true;
	}
	if (CKeyMgr::GetInstance()->KeyDown('E'))
	{
		m_Stop = false;
	}

	if (m_Stop == false)
	{
		for (int i = 0; i < ObjID::OBJ_END; ++i)
		{
			for (auto Iter = m_Objlist[i].begin(); Iter != m_Objlist[i].end();)
			{
				int Event = (*Iter)->Update();

				if (m_Objlist[i].empty())
				{
					return 1;
				}

				if (Event == DEAD_EVENT)
				{
					Iter = m_Objlist[i].erase(Iter);
				}
				else
				{
					++Iter;
				}

			}
		}
	}

	return 0;
}
void CObjMgr::LateUpdate()
{
	for (int i = 0; i < ObjID::OBJ_END; ++i)
	{
		for (auto& pObject : m_Objlist[i])
		{
			pObject->LateUpdate();			
			if (m_Objlist[i].empty())
			{
				return;
			}
		}
	}
	CColligionMgr::CollisionRectEx(m_Objlist[ObjID::OBJ_CASTLE], m_Objlist[ObjID::OBJ_MONSTER]);
	CColligionMgr::CollisionRectEx(m_Objlist[ObjID::OBJ_CASTLE], m_Objlist[ObjID::OBJ_DepPeople]);
	CColligionMgr::CollisionRectPM(m_Objlist[ObjID::OBJ_KNIGHTS], m_Objlist[ObjID::OBJ_MONSTER]);
	CColligionMgr::CollisionRectPM(m_Objlist[ObjID::OBJ_KNIGHTS], m_Objlist[ObjID::OBJ_DepPeople]);

	CColligionMgr::CheckCastleMasterViewPoint(m_Objlist[ObjID::OBJ_ALPONSO], m_Objlist[ObjID::OBJ_CASTLEMASTER]);
	
}
void CObjMgr::Render(HDC hdc)
{
	for (int i = 0; i < ObjID::OBJ_END; ++i)
	{
		for (auto& pObject : m_Objlist[i])
		{
			pObject->Render(hdc);
		}
	}
}

void CObjMgr::Release()
{
	for (int i = 0; i < ObjID::OBJ_END; ++i)
	{
		for_each(m_Objlist[i].begin(), m_Objlist[i].end(),
			[](auto& ptr)
		{
			if (ptr)
			{
				delete ptr;
				ptr = nullptr;
			}
		});
		m_Objlist[i].clear();
	}
}
