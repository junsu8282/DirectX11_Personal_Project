#pragma once

#include "Client_Defines.h"
#include "Monster.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CBat final : public CMonster
{
public:
	typedef struct tagBat_Desc : public CMonster::MONSTER_DESC {
	}BAT_DESC;

private:
	CBat(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBat(const CBat& rhs);
	virtual ~CBat() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

private:
	CCollider*					m_pColliderCom = { nullptr };

private:
	_uint						m_iCurrentAnimation = { 0 };
	_float						m_fPatternTypeTime = { 0.f };
	_float						m_fPersiveTime = { 0.f };		// 플레이어 인지 시간
	_float						m_fCollisionTime = { 0.f };
	_uint						m_iPatternType = { 0 };

	_float						m_fMovingTime = { 0.f };		// 움직이는 시간
	
	_vector						m_vLook = {};

	_bool						m_isCollision = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

private:
	void Moving_Pattern(_float fTimeDelta);

	void Change_State();
	void Look_At();

public:
	static CBat* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END