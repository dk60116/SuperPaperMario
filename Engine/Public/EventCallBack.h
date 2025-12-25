#pragma once

BEGIN(Engine)
class CEventCallBack final : public physx::PxSimulationEventCallback
{
public:
    virtual ~CEventCallBack() {};

private:
    explicit CEventCallBack();
    

public:
    // 충돌 발생 시 호출
    virtual void onContact(const physx::PxContactPairHeader& pairHeader,
        const physx::PxContactPair* pairs, physx::PxU32 nbPairs) override;

    virtual void onConstraintBreak(PxConstraintInfo* constraints, PxU32 count) override;
    virtual void onWake(PxActor** actors, PxU32 count) override;
    virtual void onSleep(PxActor** actors, PxU32 count) override;
    virtual void onTrigger(PxTriggerPair* pairs, PxU32 count) override;
    virtual void onAdvance(const PxRigidBody* const* bodyBuffer, const PxTransform* poseBuffer, const PxU32 count) override;



private:
    CGameInstance* m_pGameInstance = { nullptr };

public:
    static CEventCallBack* Create();
    void Free();

};
END
