#pragma once

#include "Client_Defines.h"
#include "Monster.h"
#include "BossHpBar.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CTentacle final : public CMonster
{
public:
	enum TENTACLE_STATE {
		STATE_IDLE = 0x01,
		STATE_ATT = 0x02,
		STATE_PRE_ATT = 0x04,
		STATE_END_ATT = 0x08,
		STATE_DEATH = 0x16
	};

public:
	typedef struct tagTentacle_Desc : public CMonster::MONSTER_DESC {
	}TENTACLE_DESC;

private:
	CTentacle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTentacle(const CTentacle& rhs);
	virtual ~CTentacle() = default;

public:
	void Set_BossHitCnt() {
		m_pBossHpBar->Set_BossHp(true);
	}

	_bool Get_IsCollision() {
		return m_isCollision;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

private:
	CCollider*						m_pColliderCom = { nullptr };
	vector<class CRedCircle*>		m_vecRedCircle = {};
	class CBossHpBar*				m_pBossHpBar = { nullptr };

private:
	_uint						m_iRedCircleCnt = { 0 };
	_uint						m_iCurrentAnimation = { 0 };
	_uint						m_iPatternType = { 0 };

	_float						m_fMovingCoolTime = { 2.f };	// 움직이고 나서 쿨타임
	_float						m_fPatternTypeTime = { 0.f };
	_float						m_fPatternCoolTime = { 0.f };	// 패턴 간의 쿨타임
	_float						m_fLifeTime = { 0.f };
	_float						m_fPosY = { 0.f };

	_bool						m_isAttack = { false };
	_bool						m_isShoot = { false };
	_bool						m_isTiming = { false };
	_bool						m_isDelay = { false };
	_bool						m_isCollision = { false };

	_ubyte						m_eState = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

private:
	void Throw_Bullet();
	void Throw_FireBullet();

	void Change_State();
	void Set_State(_float fTimeDelta);

public:
	static CTentacle* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END