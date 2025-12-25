#include "EventCallBack.h"

CEventCallBack::CEventCallBack()
	: m_pGameInstance(CGameInstance::GetInstance())
{
	Safe_AddRef(m_pGameInstance);
}


// 현재 트리거 태그는 PLAYER 말고 반응하지 않음.
void CEventCallBack::onTrigger(PxTriggerPair* pairs, PxU32 count)
{
	for (PxU32 i = 0; i < count; i++)
	{
		const PxTriggerPair& pair = pairs[i];

		if (pair.flags & (PxTriggerPairFlag::eREMOVED_SHAPE_TRIGGER 
			| PxTriggerPairFlag::eREMOVED_SHAPE_OTHER))
			continue;

		PxShape* triggerShape = pair.triggerShape;
		PxShape* otherShape = pair.otherShape;

		CTrigger* trigger = reinterpret_cast<CTrigger*>(triggerShape->userData);
		CGameObject* otherObject = nullptr;

		if (nullptr != otherShape->getActor()->userData)
			otherObject = reinterpret_cast<CGameObject*>(otherShape->getActor()->userData);

		if (!otherObject || !trigger)
			return;

		

		// 트리거 접촉 시작 physX_Manager->Simulate() 단계 
		// 이 때 Set_Dead()->Destroy() 결정.
		// Set_Dead()는 Priority_Update()에서 제거됩니다.
		if (pair.status & PxPairFlag::eNOTIFY_TOUCH_FOUND) {
			trigger->On_Overlap_Enter(otherObject);
		}
		else if (pair.status & PxPairFlag::eNOTIFY_TOUCH_LOST) {
			trigger->On_Overlap_Exit(otherObject);
		}

	}
}

void CEventCallBack::onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, physx::PxU32 nbPairs)
{
}

void CEventCallBack::onConstraintBreak(PxConstraintInfo* constraints, PxU32 count)
{
}

void CEventCallBack::onWake(PxActor** actors, PxU32 count)
{
}

void CEventCallBack::onSleep(PxActor** actors, PxU32 count)
{
}



void CEventCallBack::onAdvance(const PxRigidBody* const* bodyBuffer, const PxTransform* poseBuffer, const PxU32 count)
{
}


CEventCallBack* CEventCallBack::Create()
{
	return new CEventCallBack();
}

void CEventCallBack::Free()
{
	Safe_Release(m_pGameInstance);
}
