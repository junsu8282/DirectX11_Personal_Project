#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CPlayerHpBar final : public CGameObject
{
public:
	//typedef struct tagMonsterHpDesc : public CGameObject::PARTOBJECT_DESC
	//{
	//}MONSTERHP_DESC;

private:
	CPlayerHpBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPlayerHpBar(const CPlayerHpBar& rhs);
	virtual ~CPlayerHpBar() = default;

public:
	void Set_Pos(_fvector vPos) {
		m_vPlayerPos = vPos;
	}

	void Set_Hp(_bool isHitHp) {
		m_isHitHp = isHitHp;
	}

	void Set_MaxHp() {
		m_fHpSizeX = m_fMaxHpX;
		m_fUpdateHpX = m_fHpSizeX;
	}

	void Set_ResetHp(_float fHp) {
		m_fHpSizeX = fHp;
		m_fUpdateHpX = m_fHpSizeX;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	HRESULT Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY);

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CTexture* m_pTextureBgCom = { nullptr };
	CTexture* m_pTextureHpCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

private:
	_float					m_fX, m_fY, m_fSizeX, m_fSizeY;
	_float					m_fHpX, m_fHpY, m_fHpSizeX, m_fHpSizeY;

	_float4x4				m_WorldMatrix, m_ViewMatrix, m_ProjMatrix;

	// Ã¼·Â¹Ù
	_float					m_fUpdateHpX = { 0.f };
	_float					m_fMaxHpX = { 0.f };
	_float					m_fUpdateHpPosX = { 0.f };

	_float					m_fTimeDelta = { 0.f };
	_float					m_fDelayTime = { 0.f };

	_float3					m_vScreenPos = {};

	_bool					m_isDecrease = { false };
	_bool					m_isReduceDecrease = { false };
	_bool					m_isHitHp = { false };

	_vector					m_vPlayerPos = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CPlayerHpBar* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END