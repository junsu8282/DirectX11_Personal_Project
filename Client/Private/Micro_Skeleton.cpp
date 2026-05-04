#include "Micro_Skeleton.h"
#include "Coin.h"
#include "Freezing.h"
#include "DeadEffect.h"

CMicro_Skeleton::CMicro_Skeleton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CMonster{ pDevice, pContext }
{
}

CMicro_Skeleton::CMicro_Skeleton(const CMicro_Skeleton& rhs)
	: CMonster{ rhs }
{
}

HRESULT CMicro_Skeleton::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CMicro_Skeleton::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		MICRO_SKELETON_DESC* pMicro_SkeletonDesc = (MICRO_SKELETON_DESC*)pArg;

		m_vScale = pMicro_SkeletonDesc->vScale;
		m_vSplitPos = pMicro_SkeletonDesc->vSplitPos;
		m_isRealDead = pMicro_SkeletonDesc->isRealDead;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	if(true == m_isRealDead)
	{
		m_iShaderPs = 1;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vSplitPos);
		m_pTransformCom->Set_Scaled(m_vScale, m_vScale, m_vScale);
	}

	m_pModelCom->Set_Animation(0, true);

	return S_OK;
}

_bool CMicro_Skeleton::Tick(_float fTimeDelta)
{
	__super::Tick(fTimeDelta);

	// 빙결 효과
	// 빙결 효과 Tick 멈춤
	if (3 < m_iFreezeCnt)
	{
		m_isFreeze = true;

		CFreezing::FREEZING_DESC FreezingDesc = {};

		FreezingDesc.fScale = 1.5f;
		FreezingDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
		FreezingDesc.vPosition.m128_f32[1] += 0.5f;
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Freezing"), &FreezingDesc)))
		{
			MSG_BOX(TEXT("Failed to Cloend : CFreezing to CMicro_Skeleton"));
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
		
		if (false == m_isRealDead)
		{
			MICRO_SKELETON_DESC Micro_SkeletonDesc = {};
			Micro_SkeletonDesc.vSplitPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
			Micro_SkeletonDesc.vScale = 0.7f;
			Micro_SkeletonDesc.isRealDead = true;
			Micro_SkeletonDesc.fLeft = WALL_LEFT;
			Micro_SkeletonDesc.fRight = WALL_RIGHT;
			Micro_SkeletonDesc.fUp = WALL_UP;
			Micro_SkeletonDesc.fDown = WALL_DOWN;
			Micro_SkeletonDesc.iHitCnt = 10;

			Micro_SkeletonDesc.vSplitPos.m128_f32[0] += 1.f;
			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Monster"), TEXT("Prototype_GameObject_Monster_Micro_Skeleton"), &Micro_SkeletonDesc)))
			{
				MSG_BOX(TEXT("Failed to Cloned : CMicro_Skeleton to CMicro_Skeleton"));
				return OBJ_NOEVENT;
			}

			Micro_SkeletonDesc.vSplitPos.m128_f32[0] -= 1.f;
			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Monster"), TEXT("Prototype_GameObject_Monster_Micro_Skeleton"), &Micro_SkeletonDesc)))
			{
				MSG_BOX(TEXT("Failed to Cloned : CMicro_Skeleton to CMicro_Skeleton"));
				return OBJ_NOEVENT;
			}

			return OBJ_DEAD;
		}
		else
		{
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
			for (size_t i = 0; i < 2; ++i)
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

		Change_State(fTimeDelta);
		Set_State();
	}

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CMicro_Skeleton::Late_Tick(_float fTimeDelta)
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

HRESULT CMicro_Skeleton::Render()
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
		if (FAILED(m_pShaderCom->Begin(m_iShaderPs)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}

#ifdef _DEBUG
	m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT CMicro_Skeleton::Render_LightDepth()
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

HRESULT CMicro_Skeleton::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxAnimModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Model_Monster_Micro_Skeleton"),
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

HRESULT CMicro_Skeleton::Bind_ShaderResources()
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

void CMicro_Skeleton::Change_State(_float fTimeDelta)
{
	CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
	if (nullptr != pPlayerTransform)
	{
		m_fPersiveTime += fTimeDelta;
		if (1.f < m_fPersiveTime)
			m_pTransformCom->Move_toTarget(pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION), fTimeDelta * 0.1f, 0.5f);

		m_eState |= STATE_RUN;

		if (m_eState & STATE_IDLE)
			m_eState ^= STATE_IDLE;
	}
	else
	{
		if (m_eState & STATE_RUN)
		{
			m_eState ^= STATE_RUN;
			m_eState |= STATE_IDLE;
		}

		if (m_eState & STATE_RUN)
			m_eState ^= STATE_RUN;
	}
}

void CMicro_Skeleton::Set_State()
{
	if (m_eState & STATE_IDLE)
	{
		m_pModelCom->LinearSet_Animation(0, true);
	}

	else if (m_eState & STATE_RUN)
	{
		m_pModelCom->Set_Animation(4, true);
	}
	else
	{
		m_pModelCom->LinearSet_Animation(0, true);
	}
}

CMicro_Skeleton* CMicro_Skeleton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CMicro_Skeleton* pInstance = new CMicro_Skeleton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CMicro_Skeleton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CMicro_Skeleton::Clone(void* pArg)
{
	CMicro_Skeleton* pInstance = new CMicro_Skeleton(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CMicro_Skeleton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMicro_Skeleton::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);
}
