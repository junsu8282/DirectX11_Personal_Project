#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CAttackSpeedBg final : public CGameObject
{
private:
	CAttackSpeedBg(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CAttackSpeedBg(const CAttackSpeedBg& rhs);
	virtual ~CAttackSpeedBg() = default;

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

	_float3					m_vScreenPos = {};
	_float					m_fAlpha = { 0.f };
	_float					m_fRGB = { 0.f };
	_float					m_fAngle = { 0.f };
	_float					m_fRed = { 0.f };
	_float					m_fGreen = { 0.f };
	_float					m_fBlue = { 0.f };
	_vector					m_vColor = { 0.f };

private:
	_tchar					m_szLevelUp[MAX_PATH] = TEXT("");

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CAttackSpeedBg* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END