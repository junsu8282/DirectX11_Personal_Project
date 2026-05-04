#include "Treant.h"
#include "Seed.h"
#include "Freezing.h"
#include "Coin.h"
#include "DeadEffect.h"

CTreant::CTreant(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CMonster{ pDevice, pContext }
{
}

CTreant::CTreant(const CTreant& rhs)
	: CMonster{ rhs }
{
}

HRESULT CTreant::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTreant::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_iHitCnt = 10;				// 몬스터 체력

	m_pModelCom->Set_Animation(0, true);

	return S_OK;
}

_bool CTreant::Tick(_float fTimeDelta)
{
	__super::Tick(fTimeDelta);

	// 빙결 효과 Tick 멈춤
	if (3 < m_iFreezeCnt)
	{
		m_isFreeze = true;

		CFreezing::FREEZING_DESC FreezingDesc = {};

		FreezingDesc.fScale = 2.5f;
		FreezingDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Freezing"), &FreezingDesc)))
		{
			MSG_BOX(TEXT("Failed to Cloend : CFreezing to CTentacle"));
			return OBJ_NOEVENT;
		}
	}

	if (true == m_isFreeze)
	{
		m_fStunTime += fTimeDelta;
		m_iFreezeCnt = 0;

		if (1.5f > m_fStunTime)
		{
			fTimeDelta = 0.f;
			m_iPass = 2;
		}
		else
		{
			m_isFreeze = false;
			m_fStunTime = 0.f;
			m_iPass = 0;
		}
	}

	if (m_isDead)
	{
		m_pModelCom->LinearSet_Animation(2, false);

		if (m_pModelCom->isFinished())
		{
			CLandingEffect::LANDINGEFFECT_DESC LandingEffectDesc = {};

			LandingEffectDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
			LandingEffectDesc.fDistance = 0.15f;
			LandingEffectDesc.vColor = XMVectorSet(1.f, 1.f, 1.f, 0.5f);
			LandingEffectDesc.strComponentTag = TEXT("Prototype_Component_Texture_Smoke");
			_float fMagicNumberY = 0.001f;

			for (size_t i = 0; i < m_iLandingEffectCnt; ++i)
			{
				LandingEffectDesc.vPosition.m128_f32[1] += (_float)i * fMagicNumberY;
				LandingEffectDesc.fAngle = (_float)i * 360.f / (_float)m_iLandingEffectCnt;
				if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Landing"), TEXT("Prototype_GameObject_Effect_Landing"), &LandingEffectDesc)))
					return OBJ_NOEVENT;
			}

			// 죽었을 때 유령 이펙트
			CDeadEffect::DEADEFFECT_DESC DeadEffectDesc = {};
			DeadEffectDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Effect_Dead"), &DeadEffectDesc)))
			{
				MSG_BOX(TEXT("Failed to Cloned : CDeadEffect to CBat"));
				return OBJ_NOEVENT;
			}

			// 경험치 코인
			CCoin::COIN_DESC CoinDesc = {};
			CoinDesc.vPosition = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

			m_pGameInstance->PlaySoundW(TEXT("DropExp.wav"), CSound::EFFECT_COIN, 1.f);
			for (size_t i = 0; i < 4; ++i)
			{
				if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Coin"), TEXT("Prototype_GameObject_Coin"), &CoinDesc)))
					return OBJ_NOEVENT;
				CoinDesc.fDelayTime += 0.1f;
			}

			return OBJ_DEAD;
		}
	}
	else
	{
		if (0 >= m_pMonsterHp->Get_Hp())
			m_isDead = true;

		m_fPatternTypeTime += fTimeDelta;
		if (3.f < m_fPatternTypeTime)
		{
			Set_Parabola();
			m_iPatternType = rand() % 2;
			m_fPatternTypeTime = 0.f;
		}
		else
		{
			m_iPatternType = 0;
		}

		Change_State();
		Set_State(fTimeDelta);

		// 몬스터 공격 타이밍
		if (true == m_isShoot)
		{
			Throw_Seed();
			m_isShoot = false;
		}

		m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

		return OBJ_NOEVENT;
	}
	//if (m_pGameInstance->Get_DIKeyState(DIK_T, CInput_Device::KEY_DOWN))
	//{
	//    if (m_iCurrentAnimation < m_pModelCom->Get_NumAnimation())
	//    {
	//        m_pModelCom->LinearSet_Animation(m_iCurrentAnimation, true);
	//        ++m_iCurrentAnimation;
	//    }
	//    else
	//        m_iCurrentAnimation = 0;
	//}

	return OBJ_NOEVENT;
}

void CTreant::Late_Tick(_float fTimeDelta)
{
	// 빙결 효과 Late_Tick 멈춤
	if (true == m_isFreeze)
	{
		if (1.5f > m_fStunTime)
		{
			fTimeDelta = 0.f;
		}
	}

	__super::Late_Tick(fTimeDelta);

	m_pModelCom->Linear_Animation(fTimeDelta);

	m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), TEXT("Com_Collider"))));

	//CCollider* pCollider = dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_GAMEPLAY, TEXT("Layer_Arrow"), TEXT("Com_Collider")));
	//if (nullptr != pCollider)
	//	m_pColliderCom->Intersect(pCollider);
		//if (true == m_pColliderCom->Intersect(pCollider))
		//{
		//	m_pModelCom->LinearSet_Animation(5, false);
		//	//m_pModelCom->isStarted();
		//}

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_SHADOW, this);
}

HRESULT CTreant::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", (_uint)i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", (_uint)i)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}

#ifdef _DEBUG
	m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT CTreant::Render_LightDepth()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &m_pTransformCom->Get_WorldFloat4x4())))
		return E_FAIL;

	_float4x4		ViewMatrix, ProjMatrix;

	XMStoreFloat4x4(&ViewMatrix, XMMatrixLookAtLH(XMVectorSet(-1.f, 30.f, 10.f, 1.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), XMVectorSet(0.f, 1.f, 0.f, 0.f)));
	XMStoreFloat4x4(&ProjMatrix, XMMatrixPerspectiveFovLH(XMConvertToRadians(120.0f), (_float)g_iWinSizeX / g_iWinSizeY, 0.1f, 2000.f));

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &ViewMatrix)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &ProjMatrix)))
		return E_FAIL;


	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(4)))
			return E_FAIL;

		m_pModelCom->Render(i);
	}

	return S_OK;
}

HRESULT CTreant::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxAnimModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Model_Monster_Treant"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_AABB::BOUNDING_AABB_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.vSize = _float3(0.8f, 2.f, 0.8f);
	ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vSize.y * 0.5f, 0.f);


	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CTreant::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	return S_OK;
}

void CTreant::Set_Parabola()
{
	_uint iRandX = (_uint)m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).x + ((rand() % 6) - 3);
	_uint iRandZ = (_uint)m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).z - ((rand() % 6) - 3);

	if (4 > iRandX)
		iRandX = 4;
	else if (14 < iRandX)
		iRandX = 14;
	
	if (2 > iRandZ)
		iRandZ = 2;
	else if (27 < iRandZ)
		iRandZ = 27;

	// 포물선 세팅을 위한 변수
	m_vStartPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	XMStoreFloat4(&m_vEndPos, XMVectorSet((_float)iRandX/*(rand() % 10) + 4*/, 0.f, (_float)iRandZ/*(rand() % 25) + 2*/, 1.f));
	m_vGoPos = m_vStartPos;

	m_fEndHight = m_vEndPos.y - m_vStartPos.y; // 도착지점의 높이와 시작지점 높이의 차를 구해줌
	m_fHeight = m_fMaxHeight - m_vStartPos.y; // 

	m_fGravity = 2.f * m_fHeight / (m_fMaxTime * m_fMaxTime);

	m_fAxisY = sqrtf(2.f * m_fGravity * m_fHeight);

	_float b = -2.f * m_fAxisY;
	_float c = 2.f * m_fEndHight;

	m_fEndTime = (-b + sqrtf(b * b - 4.f * m_fGravity * c)) / (2.f * m_fGravity);

	m_fAxisX = -(m_vStartPos.x - m_vEndPos.x) / m_fEndTime;
	m_fAxisZ = -(m_vStartPos.z - m_vEndPos.z) / m_fEndTime;
}

void CTreant::JumpAttak()
{
	m_vGoPos.x = m_vStartPos.x + m_fAxisX * m_fTime;
	m_vGoPos.y = m_vStartPos.y + (m_fAxisY * m_fTime) - (0.5f * m_fGravity * m_fTime * m_fTime);
	m_vGoPos.z = m_vStartPos.z + m_fAxisZ * m_fTime;

	if (0.f < m_vGoPos.y)
	{
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vGoPos);
	}
	else
	{
		if (m_eState & STATE_PRE_ATT)
			m_eState ^= STATE_PRE_ATT;

		m_isMove = false;
		m_isShoot = true;
		m_fTime = 0.f;
	}
}

void CTreant::Throw_Seed()
{
	if (true == m_isShoot)
	{
		m_pGameInstance->StopSound(CSound::MONSTER_TREANT_WEAPON);
		m_pGameInstance->PlaySoundW(TEXT("BulletCreate2003006.wav"), CSound::MONSTER_TREANT_WEAPON, 1.f);

		CSeed::PROJECTILE_DESC ProjectileDesc = {};

		ProjectileDesc.fSpeedPerSec = 6.f;
		memcpy(&ProjectileDesc.vPosition, &m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION), sizeof(_float4));
		ProjectileDesc.vPosition.y += 0.8f;
		ProjectileDesc.vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
		ProjectileDesc.fLeft = m_fLeft;
		ProjectileDesc.fRight = m_fRight;
		ProjectileDesc.fUp = m_fUp;
		ProjectileDesc.fDown = m_fDown;

		ProjectileDesc.fAngle = XMConvertToRadians(-90.f);
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Seed"), TEXT("Prototype_GameObject_Projectile_Seed"), &ProjectileDesc)))
			return;

		ProjectileDesc.fAngle = XMConvertToRadians(0.f);
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Seed"), TEXT("Prototype_GameObject_Projectile_Seed"), &ProjectileDesc)))
			return;

		ProjectileDesc.fAngle = XMConvertToRadians(90.f);
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Seed"), TEXT("Prototype_GameObject_Projectile_Seed"), &ProjectileDesc)))
			return;

		ProjectileDesc.fAngle = XMConvertToRadians(180.f);
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Seed"), TEXT("Prototype_GameObject_Projectile_Seed"), &ProjectileDesc)))
			return;
	}
}

void CTreant::Change_State()
{

	if (1 == m_iPatternType/*m_pGameInstance->Get_DIKeyState(DIK_E, CInput_Device::KEY_DOWN)*/)
	{
		m_pGameInstance->StopSound(CSound::MONSTER_TREANT);
		m_pGameInstance->PlaySoundW(TEXT("MonsterSkill3013.wav"), CSound::MONSTER_TREANT, 1.f);
		m_eState |= STATE_PRE_ATT;
		m_eState |= STATE_END_ATT;

		m_isMove = true;

		if (m_eState & STATE_IDLE)
			m_eState ^= STATE_IDLE;
	}
	else
	{
		//m_eState |= STATE_IDLE;
		if (m_eState & STATE_PRE_ATT)
			m_eState ^= STATE_PRE_ATT;
	}
}

void CTreant::Set_State(_float fTimeDelta)
{
				// 몬스터 움직임
	if (true == m_isMove)
	{
		if (m_eState & STATE_PRE_ATT)
		{
			m_pModelCom->Set_Animation(3, false);
			m_pModelCom->isStarted();

			m_isAttack = true;
		}
		else if (true == m_isAttack)
		{
			if (true == m_pModelCom->isFinished())
			{

				m_pModelCom->Set_Animation(4, false);
				m_pModelCom->isStarted();

				m_isAttack = false;
			}
		}
		else
		{
			if (m_pModelCom->isSelectFinished(4))
			{
				m_pModelCom->Set_Animation(0, true);
			}
		}

		m_fTime += fTimeDelta;
		JumpAttak();
	}
}

CTreant* CTreant::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTreant* pInstance = new CTreant(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CTreant"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CTreant::Clone(void* pArg)
{
	CTreant* pInstance = new CTreant(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CTreant"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CTreant::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);
}
