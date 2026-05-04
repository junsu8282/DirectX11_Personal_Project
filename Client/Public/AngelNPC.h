#pragma once

#include "Client_Defines.h"
#include "Projectile.h"

BEGIN(Engine)
class CTexture;
class CVIBuffer_Rect;
class CShader;
class CCollider;
END

BEGIN(Client)

class CAngelNPC final : public CGameObject
{
private:
	CAngelNPC(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CAngelNPC(const CAngelNPC& rhs);
	virtual ~CAngelNPC() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	void Look_At();
	void SetUp_BillBoard();

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CCollider* m_pColliderCom = { nullptr };
	const CTransform* m_pCameraTransformCom = { nullptr };

private:
	_vector					m_vLook = {};
	_float					m_fAngle = { 0.f };
	_float					m_fScaledX = { 0.f };
	_float					m_fScaledY = { 0.f };
	_float4					m_vPosition = {};

	_bool					m_isIncrease = { false };

public:
	static CAngelNPC* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END