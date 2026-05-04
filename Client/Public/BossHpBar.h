#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CBossHpBar final : public CGameObject
{
private:
	CBossHpBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBossHpBar(const CBossHpBar& rhs);
	virtual ~CBossHpBar() = default;

public:
	void Set_Pos(_fvector vPos) {
		m_vMonsterPos = vPos;
	}

	void Set_BossHp(_bool isHitHp) {
		m_isHitHp = isHitHp;
	}

	void Set_MaxHp(_uint MonsterHp) {
		m_iMonsterHp = MonsterHp;
	}

	_uint Get_BossHp() {
		return m_iMonsterHp;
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
	CTexture* m_pTextureHpCom = { nullptr };
	CTexture* m_pTextureReduceCom = { nullptr };
	CTexture* m_pTextureIconCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

private:
	_float					m_fX = {}, m_fY = {}, m_fSizeX = {}, m_fSizeY = {};
	_float					m_fHpX = {}, m_fHpY = {}, m_fHpSizeX = {}, m_fHpSizeY = {};
	_float					m_fReduceX = {}, m_fReduceY = {}, m_fReduceSizeX = {}, m_fReduceSizeY = {};
	_float					m_fIconX ={}, m_fIconY = {}, m_fIconSizeX = {}, m_fIconSizeY = {};
	_float4x4				m_WorldMatrix = {}, m_ViewMatrix = {}, m_ProjMatrix = {};
	_float					m_fSpeed = { 0.f };

	// 체력바
	_float					m_fUpdateHpX = { 0.f };
	_float					m_fMaxHpX = { 0.f };
	_float					m_fUpdateHpPosX = { 0.f };

	// 감소바
	_float					m_fUpdateReduceX = { 0.f };
	_float					m_fMaxReduceX = { 0.f };
	_float					m_fUpdateReducePosX = { 0.f };

	_float					m_fTimeDelta = { 0.f };
	_float					m_fDelayTime = { 0.f };

	_bool					m_isDecrease = { false };
	_bool					m_isReduceDecrease = { false };
	_bool					m_isHitHp = { false };
	_bool					m_isHpSize = { false };
	_bool					m_isReduceSize = { false };

	_uint					m_iMonsterHp = { 0 };
	_vector					m_vMonsterPos = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	HRESULT Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY, _uint iPass = 2);

public:
	static CBossHpBar* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END