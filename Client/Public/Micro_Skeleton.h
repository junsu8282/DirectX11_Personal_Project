#pragma once

#include "Client_Defines.h"
#include "Monster.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CMicro_Skeleton final : public CMonster
{
public:
	typedef struct tagMicro_Skeleton_Desc : public CMonster::MONSTER_DESC {
		_float vScale = {};
		_vector vSplitPos = {};
		_bool isRealDead = { false };
	}MICRO_SKELETON_DESC;

private:
	CMicro_Skeleton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMicro_Skeleton(const CMicro_Skeleton& rhs);
	virtual ~CMicro_Skeleton() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

private:
	CCollider* m_pColliderCom = { nullptr };

private:
	_uint						m_iCurrentAnimation = { 0 };
	_uint						m_iShaderPs = { 0 };

	_float						m_fMovingTime = { 0.f };		// 움직이는 시간
	_float						m_vScale = { 0.f };
	_float						m_fPersiveTime = { 0.f };		// 플레이어 인지 시간

	_bool						m_isRealDead = { false };

	_vector						m_vLook = {};
	_vector						m_vSplitPos = {};

	_ubyte						m_eState = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

private:
	void Change_State(_float fTimeDelta);
	void Set_State();

public:
	static CMicro_Skeleton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END