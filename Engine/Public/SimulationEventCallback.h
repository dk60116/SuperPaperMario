#pragma once
class CSimulationEventCallback : public PxSimulationEventCallback
{
	virtual void onTrigger(PxTriggerPair* pairs, PxU32 count) override {};

	// 얘내들을 써볼 일이 있을려나 
	virtual void onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs) override {}
	virtual void onConstraintBreak(PxConstraintInfo* constraints, PxU32 count) override {}
	virtual void onWake(PxActor** actors, PxU32 count) override {}
	virtual void onSleep(PxActor** actors, PxU32 count) override {}
	virtual void onAdvance(const PxRigidBody* const* bodyBuffer, const PxTransform* poseBuffer, const PxU32 count) override {}
};

