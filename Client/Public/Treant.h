#pragma once

#include "Client_Defines.h"
#include "Monster.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CTreant final : public CMonster
{
public:
	typedef struct tagTreant_Desc : public CMonster::MONSTER_DESC {
	}TREANT_DESC;

private:
	CTreant(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTreant(const CTreant& rhs);
	virtual ~CTreant() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

private:
	CCollider* m_pColliderCom = { nullptr };

private:
	_uint						m_iCurrentAnimation = { 0 };
	_float						m_fPatternTypeTime = { 0.f };
	_uint						m_iPatternType = { 0 };

	_vector						m_vRandPos = {};
	_float						m_fMovingTime = { 0.f };		// 움직이는 시간

	_bool						m_isAttack = { false };
	_bool						m_isShoot = { false };

	_ubyte						m_eState = {};

	// 포물선 공식에 필요한 변수
	_float4						m_vStartPos = {};		// 스킬 시작했을 때의 초기지점
	_float4						m_vEndPos = {};			// 스킬의 목적지 지점
	_float						m_fAxisX = {};			// X축으로의 속도
	_float						m_fAxisY = {};			// Y축으로의 속도
	_float						m_fAxisZ = {};			// Z축으로의 속도

	_float						m_fGravity = {};		// Y축으로의 중력가속도
	_float						m_fEndTime = {};		// 도착지점까지 도달 시간
	_float						m_fMaxHeight = { 3.0f };// 최대 높이
	_float						m_fHeight = {};			// 최대 높이Y- 시작지점높이의 Y
	_float						m_fEndHight = {};		// 도착지점 높이 Y - 시작지점 높이 Y
	_float						m_fTime = { 0.f };		// 흐르는 시간
	_float						m_fMaxTime = { 0.8f };	// 최대높이 까지 가는 시간

	// 점프공격
	_float4						m_vGoPos = {}; // 포물선을 그릴 때 포물선 공식을 계속 더해줄 값

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

private:
	void Set_Parabola();	// 포물선 함수
	void JumpAttak();		// 포물선을 그리며 날리기

	void Throw_Seed();

	void Change_State();
	void Set_State(_float fTimeDelta);

public:
	static CTreant* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END