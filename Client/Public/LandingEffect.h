#pragma once

#include "Client_Defines.h"
#include "BlendObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CLandingEffect final : public CBlendObject
{
public:
	typedef struct tagLandingEffect_Desc : public CGameObject::GAMEOBJECT_DESC {
		_float fAngle = { 0.f };
		_float fDistance = { 0.f };
		wstring strComponentTag = { L"" };
		_vector vPosition = {};
		_vector vColor = {};
	}LANDINGEFFECT_DESC;

private:
	CLandingEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CLandingEffect(const CLandingEffect& rhs);
	virtual ~CLandingEffect() = default;

public:
	void Set_FootStep(_fvector vPos, _float fTimeDelta) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta);
		m_fScale = 1.f;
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

private:
	random_device				m_RandomDevice;
	mt19937_64					m_RandomNumber;

	_float		m_fScale = { 0.f };
	_float		m_fSpeed = { 0.f };
	_float		m_fTimeDelta = { 0.f };
	_float		m_fDistance = { 0.f };
	_float		m_fAngle = { 0.f };

	_vector		m_vPosition = {};
	_vector		m_vColor = { 0.f };

	wstring		m_strComponentTag = { L"" };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CLandingEffect* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END