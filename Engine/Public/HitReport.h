#pragma once

BEGIN(Engine)
class ENGINE_DLL CHitReport final : public PxUserControllerHitReport 
{
public:
	enum class COLLIDERSTATUS { ENTER, STAY, COLL_END };

	typedef struct ColliderPair
	{
		CGameObject* pA;
		CGameObject* pB;

		bool Equals(const ColliderPair& other) const
		{
			return (pA == other.pA && pB == other.pB) ||
				(pA == other.pB && pB == other.pA);
		}
	}COLLIDER;


public:
	virtual ~CHitReport();
private:
	explicit CHitReport();
public:
	// PxUserControllerHitReport을(를) 통해 상속됨
	void onShapeHit(const PxControllerShapeHit& hit) override;
	void onControllerHit(const PxControllersHit& hit) override;
	void onObstacleHit(const PxControllerObstacleHit& hit) override;


public:
	void Update();
	void Clear();

public:
	static CHitReport* Create();
	void Free();

private:
	class CGameInstance* m_pGameInstance = nullptr;
	std::vector<ColliderPair> m_prevFrameCollisions; // 이전 프레임
	std::vector<ColliderPair> m_currFrameCollisions; // 이번 프레임

};
END

