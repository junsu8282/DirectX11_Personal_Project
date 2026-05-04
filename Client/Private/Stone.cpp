#include "Stone.h"
#include "TrailRenderer.h"
#include "Player.h"

CStone::CStone(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CProjectile{ pDevice, pContext }
{
}

CStone::CStone(const CStone& rhs)
	: CProjectile{ rhs }
{
}

HRESULT CStone::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CStone::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_vColor = XMVectorSet(0.8f, 0.8f, 0.8f, 0.8f);

	Look_At();

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);
	//_vector vLook = XMVectorSet(0.f, 1.f, 0.f, 0.f);

	// 트레일 풀링
	for (size_t i = 0; i < 2; i++)
	{
		CTrailRenderer::TRAIL_DESC TrailDesc = {};
		TrailDesc.fMaxLifeTime = 0.2f;
		TrailDesc.vScale = { 2.f, 0.5f, 1.f };
		TrailDesc.strComponentTag = TEXT("Prototype_Component_Texture_Bullet_Trail");

		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Trail"), TEXT("Prototype_GameObject_Effect_Trail"), &TrailDesc)))
			return E_FAIL;

		list<CGameObject*>* pList = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Trail"))->Get_List();

		if (nullptr != pList)
		{
			auto iter = pList->end();
			--iter;

			CTrailRenderer* pTrail = dynamic_cast<CTrailRenderer*>((*iter));
			m_vecTrail.emplace_back(pTrail);
			Safe_AddRef(pTrail);
		}
	}

	return S_OK;
}

_bool CStone::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fLifeTime += fTimeDelta;

	m_pTransformCom->Go_Straight(fTimeDelta);

	if (2.f > m_fLifeTime)
	{
		_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
		_vector vPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION) - vLook;
		vPos += m_pTransformCom->Get_State_Vector(CTransform::STATE_RIGHT) * 0.1f;
		//vPos.m128_f32[1] -= m_fTrailY;
		//m_fTrailY += 0.001f;
		m_vecTrail[m_iCnt]->Set_Trail(vPos, vLook, _float3(0.5f, 0.5f, 0.5f), 0.2f);
		++m_iCnt;
		if (2 <= m_iCnt)
		{
			m_iCnt = 0;
			//m_fTrailY = 0.f;
		}

		m_fLifeTime = 0.f;
	}

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CStone::Late_Tick(_float fTimeDelta)
{
	__super::Late_Tick(fTimeDelta);

	m_fHitTimeDelta += fTimeDelta;
	if (1.f < m_fHitTimeDelta)
	{
		m_isCollision = false;
		m_fHitTimeDelta = 0.f;
	}

	if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), TEXT("Com_Collider")))))
	{
		if(false == m_isCollision)
		{
			m_isCollision = true;
			Set_Dead();

			// 사운드
			m_pGameInstance->StopSound(CSound::PLAYER_HIT);
			m_pGameInstance->PlaySoundW(TEXT("BodyHit4100001.wav"), CSound::PLAYER_HIT, 1.f);

			CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
			if (nullptr != pPlayer)
				pPlayer->Set_HitCnt();
		}
	}

	AABB_Box_Collision();

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);

	CLayer* pLayer = m_pGameInstance->Get_Layer(LEVEL_STATIC, TEXT("Layer_Shield"));
	if (nullptr == pLayer)
		return;

	size_t iNumShield = pLayer->Get_ListSize();

	for (size_t i = 0; i < iNumShield; ++i)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Shield"), TEXT("Com_Collider"), (_uint)i))))
			m_isDead = true;
	}
}

HRESULT CStone::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", (_uint)i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}

#ifdef _DEBUG
	m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT CStone::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Model_Projectile_Stone"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_Sphere::BOUNDING_SPHERE_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.fRadius = 0.2f;

	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CStone::Bind_ShaderResources()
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

void CStone::Look_At()
{
	m_pTransformCom->Look_At_Angle(m_vLook, XMVectorSet(0.f, 1.f, 0.f, 0.f), m_fAngle);
	//_vector	vRight = XMVector3Cross(XMVectorSet(0.f, 1.f, 0.f, 0.f), vLook);
	//_vector	vUp = XMVector3Cross(vLook, vRight);

	//_float3	vScaled = m_pTransformCom->Get_Scaled();

	//m_pTransformCom->Set_State(CTransform::STATE_RIGHT, XMVector3Normalize(vRight) * vScaled.x);
	//m_pTransformCom->Set_State(CTransform::STATE_UP, XMVector3Normalize(vUp) * vScaled.y);
	//m_pTransformCom->Set_State(CTransform::STATE_LOOK, XMVector3Normalize(vLook) * vScaled.z);
	//m_pTransformCom->Turn(vLook, XMConvertToRadians(45.f));

	//m_pTransformCom->Set_State(CTransform::STATE_LOOK, vLook);
}

void CStone::AABB_Box_Collision()
{
	_float fX(0.f), fZ(0.f);

	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"));
	if (nullptr == pLayer)
		return;

	size_t iNumBox = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"))->Get_ListSize();

	for (size_t i = 0; i < iNumBox; i++)
	{
		CTransform* pBoxTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Box"), g_strTransformTag, (_uint)i));
		_float4 vBoxPos = pBoxTransform->Get_State_Float4(CTransform::STATE_POSITION);
		_float4 vStonePos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

		if (Check_Rect(pBoxTransform, &fX, &fZ))
		{
			Set_Dead();

			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Effect_ProjectileCollision"))))
				return;
		}
	}
}

_bool CStone::Check_Rect(CTransform* pTransform, _float* pX, _float* pZ)
{
	_float4 vStonePos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	_float4 vBoxPos = pTransform->Get_State_Float4(CTransform::STATE_POSITION);

	_float3 fStoneSize = m_pTransformCom->Get_Scaled();
	_float3 fBoxSize = pTransform->Get_Scaled();

	_float fWidth = abs(vStonePos.x - vBoxPos.x);
	_float fHeight = abs(vStonePos.z - vBoxPos.z);

	_float fRadiusX = (fStoneSize.x + fBoxSize.x) * 0.5f;
	_float fRadiusZ = (fStoneSize.z + fBoxSize.z) * 0.5f;

	if ((fRadiusX >= fWidth) && (fRadiusZ >= fHeight))
	{
		*pX = (fRadiusX - fWidth) * 0.25f;
		*pZ = (fRadiusZ - fHeight) * 0.25f;

		return true;
	}
	return false;
}

CStone* CStone::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CStone* pInstance = new CStone(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CStone"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CStone::Clone(void* pArg)
{
	CStone* pInstance = new CStone(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CStone"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CStone::Free()
{
	__super::Free();

	for (auto iter : m_vecTrail)
		Safe_Release(iter);
	m_vecTrail.clear();
}
