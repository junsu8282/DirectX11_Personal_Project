#include "Coin.h"
#include "Layer.h"
#include "LevelUI.h"
#include "TrailRenderer.h"

CCoin::CCoin(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLandObject{ pDevice, pContext }
{
}

CCoin::CCoin(const CCoin& rhs)
	: CLandObject{ rhs }
{
}

HRESULT CCoin::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCoin::Initialize(void* pArg)
{
	GAMEOBJECT_DESC GameObjectDesc = {};
	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = 1.f;

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (pArg != nullptr)
	{
		COIN_DESC* CoinDesc = (COIN_DESC*)pArg;

		m_pTransformCom->Set_State(CTransform::STATE_POSITION, CoinDesc->vPosition);
		m_fDelayTime += CoinDesc->fDelayTime;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_RandomNumber = mt19937_64(m_RandomDevice());

	uniform_real_distribution<_float> disX(-2.f, 3.f);
	uniform_real_distribution<_float> disZ(-3.f, 2.f);
	m_fRandX = disX(m_RandomNumber);
	m_fRandZ = disZ(m_RandomNumber);
	m_fMaxHeight = 24.f;

	// 트레일 풀링
	for (size_t i = 0; i < 2; i++)
	{
		CTrailRenderer::TRAIL_DESC TrailDesc = {};
		TrailDesc.fMaxLifeTime = 0.2f;
		TrailDesc.vScale = { 2.f, 0.5f, 1.f };
		TrailDesc.strComponentTag = TEXT("Prototype_Component_Texture_Coin_Trail");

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

_bool CCoin::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	_vector vPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);

	m_fTimeDelta += fTimeDelta;
	if (m_fDelayTime < m_fTimeDelta)
	{
		if (1.f > m_fY)
		{
			_float fSpeed = 0.3f;
			vPos.m128_f32[0] += fSpeed * fTimeDelta * (m_fY + m_fRandX);
			vPos.m128_f32[1] = -m_fMaxHeight * m_fY * (m_fY - 1.f);
			vPos.m128_f32[2] += fSpeed * fTimeDelta * (m_fY + m_fRandZ);

			m_fY += fTimeDelta;

			m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
			m_isCollision = false;
		}
		else
		{
			m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 1.f, 0.f), fTimeDelta);
			CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
			if (nullptr == pLayer || 0 == (_uint)pLayer->Get_ListSize())
			{
				m_fChaseTime += fTimeDelta;
				if (0.5f < m_fChaseTime)
				{
					m_isCollision = true;
					m_fChaseDelayTime += fTimeDelta;
					if(m_fDelayTime < m_fChaseDelayTime)
					{
						CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
						if (nullptr != pPlayerTransform)
						{
							m_pTransformCom->Move_toTarget(pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION), fTimeDelta, 0.2f);

							_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
							_vector vPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION) - vLook;
							vPos += m_pTransformCom->Get_State_Vector(CTransform::STATE_RIGHT) * 0.1f;
							//vPos.m128_f32[1] -= m_fTrailY;
							//m_fTrailY += 0.001f;
							m_vecTrail[m_iCnt]->Set_Trail(vPos, vLook, _float3(1.f, 1.f, 1.f), 0.5f);
							++m_iCnt;
							if (2 <= m_iCnt)
							{
								m_iCnt = 0;
								//m_fTrailY = 0.f;
							}

							//m_fLifeTime = 0.f;
						}
					}
				}
			}
		}
	}
	
	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CCoin::Late_Tick(_float fTimeDelta)
{
	if (true == m_isCollision)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), TEXT("Com_Collider")))))
		{
			CLevelUI* pLevelUI = dynamic_cast<CLevelUI*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_LevelUI")));
			if (nullptr == pLevelUI)
				return;

			m_pGameInstance->StopSound(CSound::EFFECT_COIN);
			m_pGameInstance->PlaySoundW(TEXT("GetGoods2903001.wav"), CSound::EFFECT_COIN, 1.f);
			pLevelUI->Set_LevelExp();

			m_isDead = true;
		}
	}

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONLIGHT, this);
}

HRESULT CCoin::Render()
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

HRESULT CCoin::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Model_Coin"),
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

HRESULT CCoin::Bind_ShaderResources()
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

CCoin* CCoin::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCoin* pInstance = new CCoin(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CCoin"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CCoin::Clone(void* pArg)
{
	CCoin* pInstance = new CCoin(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CCoin"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCoin::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);

	for (auto iter : m_vecTrail)
		Safe_Release(iter);
	m_vecTrail.clear();
}
