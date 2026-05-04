#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CGameOverButton final : public CGameObject
{
private:
	CGameOverButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CGameOverButton(const CGameOverButton& rhs);
	virtual ~CGameOverButton() = default;

public:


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
	_float					m_fX, m_fY, m_fSizeX, m_fSizeY;
	_float4x4				m_WorldMatrix, m_ViewMatrix, m_ProjMatrix;

	_float					m_fTimeDelta = { 0.f };
	_bool					m_isButton = { false };
	_bool					m_isAd = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();



public:
	static CGameOverButton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END