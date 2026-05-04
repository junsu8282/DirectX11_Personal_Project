#pragma once

#include "Client_Defines.h"
#include "LandObject.h"
#include "Body_Player.h"
#include "Layer.h"
#include "PlayerHpBar.h"

BEGIN(Engine)
class CCollider;
class CPartObject;
END

BEGIN(Client)

class CPlayer final : public CLandObject
{
public:
	enum STATE {
		STATE_IDLE = 0x01,
		STATE_RUN = 0x02,
		STATE_PRE_ATT = 0x04,
		STATE_END_ATT = 0x08,
	};

private:
	CPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPlayer(const CPlayer& rhs);
	virtual ~CPlayer() = default;

public:
	_bool Get_IsNextStage() {
		return m_isNextStage;
	}

	_bool Get_IsAttack() {
		return m_isAttack;
	}

	_bool Get_IsDeath() {
		return m_isDeath;
	}

	void Set_ResetHp(_float fHp) {
		m_pPlayerHpBar->Set_ResetHp(fHp);
		m_iHitCnt = 20;
	}

	void Set_IsDeath(_bool isDeath) {
		m_isDeath = isDeath;
	}

	void Set_IsAttack(_bool isAttack) {
		m_isAttack = isAttack;
	}

	void Set_IsAuto(_bool isAuto) {
		m_isAuto = isAuto;
	}

	void Set_NonKeyInput(_bool isNonKeyInput) {
		m_isNonKeyInput = isNonKeyInput;
	}
	void Set_HitCnt() {
		m_isHit = true;
		m_iHitCnt -= 1;
		m_pPlayerHpBar->Set_Hp(true);
	}

	void Set_MaxHp() {
		m_pPlayerHpBar->Set_MaxHp();
	}

public:
	virtual HRESULT Initialize_Prototype() override; 
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	map<const wstring, CPartObject*>	m_PartObjects;
	_ubyte								m_eState = {};
	CCollider*							m_pColliderCom = { nullptr };
	CTransform*							m_pTargetTransform = { nullptr };

	class CBody_Player*					m_pBodyPlayer = { nullptr };
	class CWeapon*						m_pWeapon = { nullptr };
	class CPlayerHpBar*					m_pPlayerHpBar = { nullptr };

	list<class CLayer*>					m_pLayerObj = { nullptr };

	vector<class CFootStep*>			m_vecFootStep = {};
	_uint								m_iCnt = { 0 };
	_float								m_fLifeTime = { 0.f };

private:
	_bool						m_isMove = { false };
	_bool						m_isNonKeyInput = { false };
	_bool						m_isLanding = { false };
	_bool						m_isDeath = { false };
	_bool						m_isNextStage = { false };
	_bool						m_isCollision = { false };
	_bool						m_isAttack = { true };
	_bool						m_isAuto = { false };
	_bool						m_isStartSkill = { false };
	_bool						m_isHit = { false };
	_bool						m_isEnd = { false };

	_float3						m_vTargetPos = {};		// 마우스 피킹 좌표
	_float						m_fCollisionTimeDelta = { 0.f };
	_float						m_fStepTimeDelta = { 0.f };
	_float						m_fSkillSelectTime = { 0.f };
	_float						m_fHitTime = { 0.f };

	_bool						m_bFindMonster = { false };
	_vector						m_ShortestMonsterPos = {};
	_vector						m_pMonsterPos = {};

	_uint						m_iLandingEffectCnt = { 0 };
	_uint						m_iHitCnt = { 0 };
	_uint						m_iPass = { 0 };

private:
	HRESULT Add_Components();
	HRESULT Add_PartObjects();

	_float3 Compute_MovePos();
	void Change_State();
	void Target_Monster();
	void Set_Skill();

	void Splinter_Collision();
	void Wheel_Collision();

	// AABB 충돌 밀어내기
	void AABB_Monster_Collision();
	void AABB_Water_Collision();
	void AABB_Box_Collision();
	_bool Check_Rect(CTransform* pTransform, _float* pX, _float* pZ);
	_bool Check_Rect_Box(CTransform* pTransform, _float* pX, _float* pZ);

	// Sphere 충돌 밀어내기
	void Sphere_Collision();
	_bool Check_Sphere(CTransform* pTransform, _float* fDist);

public:
	static CPlayer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END