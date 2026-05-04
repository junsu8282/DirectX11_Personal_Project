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

class CBullet final : public CGameObject
{
public:
	typedef struct tagBullet_Desc : public CGameObject::GAMEOBJECT_DESC
	{
		_bool	isRandom = { false };
		_uint iBulletType = { 0 };
		_float	fMaxHeight = { 0.f };
		_float	fMaxTime = { 0.f };	// 최대높이 까지 가는 시간
		_float	fAngle = { 0.f };
		_float	fPosY = { 0.f };
		_vector vLook = {};
		_float4 vPosition = { 0.f, 0.f, 0.f, 0.f };
	}BULLET_DESC;

	enum BULLET_TYPE { NORMAL_BULLET, FIRE_BULLET, BULLET_END };

private:
	CBullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBullet(const CBullet& rhs);
	virtual ~CBullet() = default;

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

	void Set_Parabola();	// 포물선 함수
	void JumpAttak();		// 포물선을 그리며 날리기

private:
	CShader*							m_pShaderCom = { nullptr };
	CTexture*							m_pTextureCom = { nullptr };
	CVIBuffer_Rect*						m_pVIBufferCom = { nullptr };
	CCollider*							m_pColliderCom = { nullptr };
	const CTransform*					m_pCameraTransformCom = { nullptr };

	vector<class CTrailRenderer*>		m_vecTrail = {};
	_uint								m_iCnt = { 0 };
	_float								m_fTrailY = { 0.f };
	_float								m_fLifeTime = { 0.f };

private:

	_vector					m_vLook = {};
	_float4					m_vPosition = {};
	_float					m_fAngle = { 0.f };
	_float					m_fSpeed = { 0.f };
	_float					m_fFrame = { 0.f };
	_float					m_fPosY = { 0.f };

	_bool					m_isRandom = { false };

	_uint					m_iBulletType = { 0 }; // 어떤 텍스처의 불릿을 쓸지
	wstring					m_strComponentTag = { L"" };

	// 포물선 공식에 필요한 변수
	_float4 m_vStartPos = {};		// 스킬 시작했을 때의 초기지점
	_float4 m_vEndPos = {};			// 스킬의 목적지 지점
	_float	m_fAxisX = {};			// X축으로의 속도
	_float	m_fAxisY = {};			// Y축으로의 속도
	_float	m_fAxisZ = {};			// Z축으로의 속도

	_float	m_fGravity = {};		// Y축으로의 중력가속도
	_float	m_fEndTime = {};		// 도착지점까지 도달 시간
	_float	m_fMaxHeight = { 3.0f };// 최대 높이
	_float	m_fHeight = {};			// 최대 높이Y- 시작지점높이의 Y
	_float	m_fEndHight = {};		// 도착지점 높이 Y - 시작지점 높이 Y
	_float	m_fTime = { 0.f };		// 흐르는 시간
	_float	m_fMaxTime = { 0.2f };	// 최대높이 까지 가는 시간

	// 점프공격
	_float4 m_vGoPos = {}; // 포물선을 그릴 때 포물선 공식을 계속 더해줄 값

public:
	static CBullet* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END