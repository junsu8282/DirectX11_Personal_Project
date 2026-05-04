#pragma once

#include "Client_Defines.h"
#include "LandObject.h"
#include "MonsterHpBar.h"
#include "LandingEffect.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CMonster abstract : public CLandObject
{
public:
	enum MONSTER_STATE {
		STATE_IDLE = 0x01,
		STATE_RUN = 0x02,
		STATE_PRE_ATT = 0x04,
		STATE_END_ATT = 0x08,
		STATE_DEATH = 0x16
	};

public:
	typedef struct tagMonster_Desc : public CLandObject::LANDOBJECT_DESC {
	}MONSTER_DESC;

protected:
	CMonster(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMonster(const CMonster& rhs);
	virtual ~CMonster() = default;

public:
	_float4 Get_Pos() {
		return m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	}

	_bool Get_Hit() {
		return m_isHit;
	}

	void Set_Hit(_bool isHit) {
		m_isHit = isHit;
	}

	void Set_EffectScale(_float fScale, _float fY = 1.f) {
		m_fEffectScale = fScale;
		m_fY = fY;
	}

	void Set_Pos(_vector vPosition) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosition);
	}

	void Set_FreezeCnt() {
		m_iFreezeCnt += 1;
	}

	void Set_HitCnt() {
		m_pMonsterHp->Set_Hp(true);
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() { return S_OK; }

protected:
	class CMonsterHpBar*				m_pMonsterHp = { nullptr };
	vector<class CHitEffect*>			m_vecHitEffect = {};

	_uint								m_iCurrentAnimation = { 0 };
	_uint								m_iFreezeCnt = { 0 };
	_uint								m_iHitCnt = { 0 };
	_uint								m_iPass = { 0 };
	_uint								m_iLandingEffectCnt = { 0 };
	_uint								m_iHitEffCnt = { 0 };

	_float								m_fStunTime = { 0.f };			// 기절 시간
	_float								m_fEffectScale = { 0.f };
	_float								m_fY = { 0.f };

	_bool								m_isMove = { false };
	_bool								m_isHit = { false };
	_bool								m_isFreeze = { false };

protected:
	// AABB 충돌 밀어내기
	void AABB_Collision();
	void AABB_Water_Collision();
	void AABB_Box_Collision();
	_bool Check_Rect(CTransform* pTransform, _float* pX, _float* pZ);

	// Sphere 충돌 밀어내기
	void Sphere_Collision();
	_bool Check_Sphere(CTransform* pTransform, _float* fDist);

public:
	virtual CGameObject* Clone(void* pArg) = 0;
	virtual void Free() override;
};

END