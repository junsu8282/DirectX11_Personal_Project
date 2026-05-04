#pragma once

#include "Client_Defines.h"
#include "Monster.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CStone_Golem final : public CMonster
{
public:
	typedef struct tagStoneGolem_Desc : public CMonster::MONSTER_DESC {
	}STONE_GOLEM_DESC;

private:
	CStone_Golem(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CStone_Golem(const CStone_Golem& rhs);
	virtual ~CStone_Golem() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

private:
	CCollider*	m_pColliderCom = { nullptr };

private:
	_uint						m_iPatternType = { 0 };

	_float						m_fMovingTime = { 0.f };		// 움직이는 시간
	_float						m_fMovingCoolTime = { 2.f };	// 움직이고 나서 쿨타임
	_float						m_fPatternTypeTime = { 0.f };
	_float						m_fPatternCoolTime = { 0.f };	// 패턴 간의 쿨타임
	_float						m_fRandomDirY = { 0.f };

	_bool						m_isAttack = { false };
	_bool						m_isMove = { false };
	_bool						m_isTurn = { false };
	_bool						m_isMoving = { false };
	_bool						m_isShoot = { false };

	_ubyte						m_eState = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

private:
	void Moving_Pattern(_float fTimeDelta);
	void Throw_Stone();

	void Change_State();
	void Set_State();

public:
	static CStone_Golem* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END