#pragma once

#include "Client_Defines.h"
#include "BlendObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
class CCollider;
END

BEGIN(Client)

class CRedCircle final : public CBlendObject
{
public:
	typedef struct tagRedCircle_Desc : public CGameObject::GAMEOBJECT_DESC {
		_float fPosY = { 0.f };
	}REDCIRCLE_DESC;

private:
	CRedCircle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CRedCircle(const CRedCircle& rhs);
	virtual ~CRedCircle() = default;

public:
	void Set_RedCircle() {
		random_device rd;
		mt19937 gen(rd());
		uniform_int_distribution<_int> RandPosX(4, 14);
		uniform_int_distribution<_int> RandPosZ(1, 26);

		m_fRandX = (_float)RandPosX(gen);
		m_fRandY = (_float)RandPosZ(gen);
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(m_fRandX, m_fPosY, m_fRandY, 1.f));

		m_fScale = 0.f;
		m_fSpeed += 0.1f;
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
	CTexture* m_pTextureRedCircle1Com = { nullptr };
	CTexture* m_pTextureRedCircle2Com = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CCollider* m_pColliderCom = { nullptr };

private:
	_float		m_fLifeTime = { 0.f };
	_float		m_fRandX = { 0.f };
	_float		m_fRandY = { 0.f };
	_float		m_fScale = { 0.f };
	_float		m_fPosY = { 0.f };
	_float		m_fAlpha = { 0.f };
	_float		m_fSpeed = { 0.f };

	_uint		m_iPass = { 0 };

	_vector		m_vColor = { 0.f };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	HRESULT Render_Again(_uint iPass, _float fScale = 1.f);

public:
	static CRedCircle* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END