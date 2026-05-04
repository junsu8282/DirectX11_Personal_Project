#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CLevelUI final : public CGameObject
{
private:
	CLevelUI(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CLevelUI(const CLevelUI& rhs);
	virtual ~CLevelUI() = default;

public:
	_uint Get_Level() {
		return m_iLevel;
	}

	void Set_LevelExp() {
		m_isLevelExp = true;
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
	CTexture* m_pTextureBgCom = { nullptr };
	CTexture* m_pTextureExpCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

private:
	_float					m_fX, m_fY, m_fSizeX, m_fSizeY;
	_float					m_fExpSizeX, m_fExpX;

	_float					m_fOriginExpSizeX, m_fOriginExpSizeY;
	_float4x4				m_WorldMatrix, m_ViewMatrix, m_ProjMatrix;
	_float4x4				m_vFirstWorldMatrix = {};
	//_float3					m_vScreenPos = {};

	_float					m_fSpeed = { 0.f };
	_float					m_fFontSpeed = { 2.5f };
	_float					m_fFontY = { 0.f };
	_float					m_fRatio = { 0.f };
	_float					m_fCurExp = { 0.f };
	_float					m_fTimeDelta = { 0.f };

	_uint					m_iLevel = { 1 };

	_bool					m_isFontDescend = { false };
	_bool					m_isIncrease = { false };
	_bool					m_isLevelUp = { false };
	_bool					m_isLevelExp = { false };

private:
	_tchar					m_szLevel[MAX_PATH] = TEXT("");
	_tchar					m_szLevelUp[MAX_PATH] = TEXT("");

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	HRESULT Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY);

public:
	static CLevelUI* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END