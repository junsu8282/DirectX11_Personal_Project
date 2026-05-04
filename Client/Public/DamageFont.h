#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CDamageFont final : public CGameObject
{
public:
	typedef struct tagDamageFontDesc : public CGameObject::GAMEOBJECT_DESC
	{
		const _vector* vPos = {};
	}DAMAGEFONT_DESC;

private:
	CDamageFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CDamageFont(const CDamageFont& rhs);
	virtual ~CDamageFont() = default;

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
	_float					m_fX = { 0.f }, m_fY = { 0.f }, m_fSizeX = { 0.f }, m_fSizeY = { 0.f };
	_float4x4				m_WorldMatrix = {}, m_ViewMatrix = {}, m_ProjMatrix = {};

	const _vector*			m_pPosition = {};

	_float3					m_vScreenPos = {};

	_vector					m_vMonsterPos = {};

	_float					m_fTimeDelta = { 0.f };
	_float					m_fFontTime = { 0.f };
	_float					m_fRandX = { 0.f }, m_fRandY = { 0.f };

	_uint					m_iDamage = { 0 };

private:
	_tchar					m_szDamage[MAX_PATH] = TEXT("");

private:
	HRESULT Bind_ShaderResources();

public:
	static CDamageFont* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END