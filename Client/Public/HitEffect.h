#pragma once

#include "Client_Defines.h"
#include "GameObject.h"
#include "Monster.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CHitEffect final : public CGameObject
{
public:
	//typedef struct tagRedCircle_Desc : public CGameObject::GAMEOBJECT_DESC {
	//	_vector vPosition = {};
	//}REDCIRCLE_DESC;

private:
	CHitEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CHitEffect(const CHitEffect& rhs);
	virtual ~CHitEffect() = default;

public:
	void Set_Pos(_float4 vPos) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}

	void Set_HitEffect(_float fScale, _float fTimeDelta, _float fY = 1.f) {
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta * 100.f);
		_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
		vPos.y = fY;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
		m_fScale = fScale;
		m_isDead = false;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CMonster* m_pMonster = { nullptr };

private:
	_float		m_fScale = { 0.f };
	_float		m_fLifeTime = { 0.f };

	_uint		m_iIndex = { 0 };

	_vector		m_vColor = { 0.f };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CHitEffect* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END