#include "Arrow.h"
#include "Stone_Golem.h"
#include "Treant.h"
#include "Plant.h"
#include "Bat.h"
#include "Micro_Skeleton.h"
#include "Ghost.h"
#include "Tentacle.h"
#include "Box.h"
#include "Player.h"
#include "TrailRenderer.h"
#include "HitEffect.h"
#include "Camera_Free.h"

CArrow::CArrow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CProjectile{ pDevice, pContext }
{
}

CArrow::CArrow(const CArrow& rhs)
	: CProjectile{ rhs }
{
}

HRESULT CArrow::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CArrow::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
	if (nullptr == pPlayerTransform)
		return E_FAIL;

	m_pTransformCom->Look_At_Angle(pPlayerTransform->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(0.f, 1.f, 0.f, 0.f), m_fAngle);

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);

	// 트레일 풀링
	for (size_t i = 0; i < 10; i++)
	{
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Trail"), TEXT("Prototype_GameObject_Effect_Trail"))))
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

_bool CArrow::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_HitEffectTime += fTimeDelta;
	m_fLifeTime += fTimeDelta;

	m_pTransformCom->Go_Straight(fTimeDelta);

	if (2.f > m_fLifeTime)
	{
		_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
		_vector vPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION) - vLook * 0.7f;
		//vPos.m128_f32[1] -= m_fTrailY;
		//m_fTrailY += 0.001f;
		m_vecTrail[m_iTrailCnt]->Set_Trail(vPos, vLook);
		++m_iTrailCnt;
		if (10 <= m_iTrailCnt)
		{
			m_iTrailCnt = 0;
			//m_fTrailY = 0.f;
		}

		m_fLifeTime = 0.f;
	}

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());


	return OBJ_NOEVENT;
}

void CArrow::Late_Tick(_float fTimeDelta)
{
	m_fTimeDelta += fTimeDelta;
	if (0.1f < m_fTimeDelta)
	{
		m_isCollision = false;
		m_fTimeDelta = 0.f;
	}

	CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
	if (nullptr == pPlayer)
		return;

	//__super::Late_Tick(fTimeDelta);
	Reflect_Arrow(pPlayer);
	if(true == pPlayer->Get_IsSkillAct(SK_REFLECT))
		AABB_ReflectBox_Collision();
	else
		Box_Collision();

	// 반동 어빌리티 
	if (true == pPlayer->Get_IsSkillAct(SK_RICOCHET))
		Ricochet();
	else
	{
		CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
		if (nullptr == pLayer)
			return;

		size_t iNumMonster = pLayer->Get_ListSize();

		for (size_t i = 0; i < iNumMonster; ++i)
		{
			if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), TEXT("Com_Collider"), (_uint)i))))
			{
				if (true == pPlayer->Get_IsSkillAct(SK_PENETRATE))
				{
					if (false == m_isCollision)
					{
						m_isCollision = true;

						// 카메라 셰이킹
						CCamera_Free* pCamera = dynamic_cast<CCamera_Free*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Camera")));
						if (nullptr == pCamera)
							return;

						pCamera->Set_Shake(0.1f, 0.1f);

						// 해골 몬스터
						CMicro_Skeleton* pMicroSkeleton = dynamic_cast<CMicro_Skeleton*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
						if (nullptr != pMicroSkeleton)
						{
							pMicroSkeleton->Set_EffectScale(5.f, 0.5f);
							pMicroSkeleton->Set_HitCnt();
							pMicroSkeleton->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

							// 넉백
							_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
							_float4 vMonPos = pMicroSkeleton->Get_Pos();
							_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
							pMicroSkeleton->Set_Pos(vKnockBack);
						}

						// 골렘 몬스터
						CStone_Golem* pStoneGolem = dynamic_cast<CStone_Golem*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
						if (nullptr != pStoneGolem)
						{
							// 골렘 피격 이펙트
							CLandingEffect::LANDINGEFFECT_DESC LandingEffectDesc = {};

							LandingEffectDesc.vPosition = XMLoadFloat4(&pStoneGolem->Get_Pos());
							LandingEffectDesc.fDistance = 0.20f;
							LandingEffectDesc.vColor = XMVectorSet(0.8275f, 0.7373f, 0.4471f, 0.8f);
							LandingEffectDesc.strComponentTag = TEXT("Prototype_Component_Texture_FootStep");
							_float fMagicNumberY = 0.001f;

							for (size_t i = 0; i < 20; ++i)
							{
								LandingEffectDesc.vPosition.m128_f32[1] = 1.f;
								LandingEffectDesc.vPosition.m128_f32[1] += (_float)i * fMagicNumberY;
								LandingEffectDesc.fAngle = (_float)i * 360.f / 20.f;
								if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Landing"), TEXT("Prototype_GameObject_Effect_Landing"), &LandingEffectDesc)))
									return;
							}

							pStoneGolem->Set_EffectScale(8.f);
							pStoneGolem->Set_HitCnt();
							pStoneGolem->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_GOLEM_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Stone2100002.wav"), CSound::MONSTER_GOLEM_HIT, 1.f);

							// 넉백
							_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
							_float4 vMonPos = pStoneGolem->Get_Pos();
							_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
							pStoneGolem->Set_Pos(vKnockBack);
						}

						// 나무 몬스터
						CTreant* pTreant = dynamic_cast<CTreant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
						if (nullptr != pTreant)
						{
							pTreant->Set_EffectScale(6.f);
							pTreant->Set_HitCnt();
							pTreant->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_TREANT_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Wood2100004.wav"), CSound::MONSTER_TREANT_HIT, 1.f);

							// 넉백
							_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
							_float4 vMonPos = pTreant->Get_Pos();
							_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
							pTreant->Set_Pos(vKnockBack);
						}

						// 박쥐 몬스터
						CBat* pBat = dynamic_cast<CBat*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
						if (nullptr != pBat)
						{
							pBat->Set_EffectScale(4.f);
							pBat->Set_HitCnt();
							pBat->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

							// 넉백
							_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
							_float4 vMonPos = pBat->Get_Pos();
							_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
							pBat->Set_Pos(vKnockBack);
						}

						// 식물 몬스터
						CPlant* pPlant = dynamic_cast<CPlant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
						if (nullptr != pPlant)
						{
							pPlant->Set_EffectScale(5.f, 0.7f);
							pPlant->Set_HitCnt();
							pPlant->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

							// 넉백
							_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
							_float4 vMonPos = pPlant->Get_Pos();
							_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
							pPlant->Set_Pos(vKnockBack);
						}

						// 유령 몬스터
						CGhost* pGhost = dynamic_cast<CGhost*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
						if (nullptr != pGhost)
						{
							pGhost->Set_EffectScale(4.f, 0.5f);
							pGhost->Set_HitCnt();
							pGhost->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

							// 넉백
							_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
							_float4 vMonPos = pGhost->Get_Pos();
							_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
							pGhost->Set_Pos(vKnockBack);
						}

						// 보스 몬스터
						CTentacle* pTentacle = dynamic_cast<CTentacle*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
						if (nullptr != pTentacle)
						{
							if (true == pTentacle->Get_IsCollision())
							{
								pTentacle->Set_EffectScale(7.f, 0.5f);
								pTentacle->Set_BossHitCnt();
								pTentacle->Set_Hit(true);

								// 사운드
								m_pGameInstance->StopSound(CSound::MONSTER_HIT);
								m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);
							}
						}
					}
				}
				else
				{
					m_isDead = true;

					// 카메라 셰이킹
					CCamera_Free* pCamera = dynamic_cast<CCamera_Free*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Camera")));
					if (nullptr == pCamera)
						return;

					pCamera->Set_Shake(0.15f, 0.1f);

					// 해골 몬스터
					CMicro_Skeleton* pMicroSkeleton = dynamic_cast<CMicro_Skeleton*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pMicroSkeleton)
					{
						pMicroSkeleton->Set_EffectScale(5.f, 0.5f);
						pMicroSkeleton->Set_HitCnt();
						pMicroSkeleton->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pMicroSkeleton->Get_Pos();
						_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
						pMicroSkeleton->Set_Pos(vKnockBack);
					}

					// 골렘 몬스터
					CStone_Golem* pStoneGolem = dynamic_cast<CStone_Golem*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pStoneGolem)
					{
						// 골렘 피격 이펙트
						CLandingEffect::LANDINGEFFECT_DESC LandingEffectDesc = {};

						LandingEffectDesc.vPosition = XMLoadFloat4(&pStoneGolem->Get_Pos());
						LandingEffectDesc.fDistance = 0.20f;
						LandingEffectDesc.vColor = XMVectorSet(0.8275f, 0.7373f, 0.4471f, 0.8f);
						LandingEffectDesc.strComponentTag = TEXT("Prototype_Component_Texture_FootStep");
						_float fMagicNumberY = 0.001f;

						for (size_t i = 0; i < 20; ++i)
						{
							LandingEffectDesc.vPosition.m128_f32[1] = 1.f;
							LandingEffectDesc.vPosition.m128_f32[1] += (_float)i * fMagicNumberY;
							LandingEffectDesc.fAngle = (_float)i * 360.f / 20.f;
							if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Landing"), TEXT("Prototype_GameObject_Effect_Landing"), &LandingEffectDesc)))
								return;
						}

						pStoneGolem->Set_EffectScale(8.f);
						pStoneGolem->Set_HitCnt();
						pStoneGolem->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_GOLEM_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Stone2100002.wav"), CSound::MONSTER_GOLEM_HIT, 0.7f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pStoneGolem->Get_Pos();
						_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
						pStoneGolem->Set_Pos(vKnockBack);
					}

					// 나무 몬스터
					CTreant* pTreant = dynamic_cast<CTreant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pTreant)
					{
						pTreant->Set_EffectScale(6.f);
						pTreant->Set_HitCnt();
						pTreant->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_TREANT_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Wood2100004.wav"), CSound::MONSTER_TREANT_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pTreant->Get_Pos();
						_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
						pTreant->Set_Pos(vKnockBack);
					}

					// 박쥐 몬스터
					CBat* pBat = dynamic_cast<CBat*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pBat)
					{
						pBat->Set_EffectScale(4.f);
						pBat->Set_HitCnt();
						pBat->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pBat->Get_Pos();

						_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);

						pBat->Set_Pos(vKnockBack);
					}

					// 식물 몬스터
   					CPlant* pPlant = dynamic_cast<CPlant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pPlant)
					{
						pPlant->Set_EffectScale(5.f, 0.7f);
						pPlant->Set_HitCnt();
						pPlant->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pPlant->Get_Pos();

						_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);

						pPlant->Set_Pos(vKnockBack);
					}


					// 유령 몬스터
					CGhost* pGhost = dynamic_cast<CGhost*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pGhost)
					{
						pGhost->Set_EffectScale(4.f, 0.5f);
						pGhost->Set_HitCnt();
						pGhost->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pGhost->Get_Pos();
						_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
						pGhost->Set_Pos(vKnockBack);
					}

					// 보스 몬스터
					CTentacle* pTentacle = dynamic_cast<CTentacle*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pTentacle)
					{
						if (true == pTentacle->Get_IsCollision())
						{
							pTentacle->Set_EffectScale(7.f, 0.5f);
							pTentacle->Set_BossHitCnt();
							pTentacle->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);
						}
					}
				}
			}
		}
	}

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
}

HRESULT CArrow::Render()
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

HRESULT CArrow::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Model_Projectile_Arrow"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_Sphere::BOUNDING_SPHERE_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.fRadius = 0.1f;

	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CArrow::Bind_ShaderResources()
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

void CArrow::Look_At(_fvector vLookAt)
{
	_vector vLook = vLookAt;
	_vector	vRight = XMVector3Cross(XMVectorSet(0.f, 1.f, 0.f, 0.f), vLook);
	_vector	vUp = XMVector3Cross(vLook, vRight);

	_float3	vScaled = m_pTransformCom->Get_Scaled();

	m_pTransformCom->Set_State(CTransform::STATE_RIGHT, XMVector3Normalize(vRight) * vScaled.x);
	m_pTransformCom->Set_State(CTransform::STATE_UP, XMVector3Normalize(vUp) * vScaled.y);
	m_pTransformCom->Set_State(CTransform::STATE_LOOK, XMVector3Normalize(vLook) * vScaled.z);

	m_pTransformCom->Set_State(CTransform::STATE_LOOK, vLook);
}

void CArrow::Reflect_Arrow(CPlayer* pPlayer)
{
	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

	if (2 > m_iReflectCnt)
	{
		if (m_fLeft > vPos.x)/* || 14.5 < vPos.x || 0.5f > vPos.z || 25.5f < vPos.z)*/
		{
			if (true == pPlayer->Get_IsSkillAct(SK_REFLECT))
			{
				_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(1.f, 0.f, 0.f, 0.f));
				Look_At(reflectedLook);

				m_iReflectCnt++;
			}
			else
				Set_Dead();
		}
		else if (m_fRight < vPos.x)
		{
			if (true == pPlayer->Get_IsSkillAct(SK_REFLECT))
			{
				_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(-1.f, 0.f, 0.f, 0.f));
				Look_At(reflectedLook);

				m_iReflectCnt++;
			}
			else
				Set_Dead();
		}
		else if (m_fDown > vPos.z)
		{
			if (true == pPlayer->Get_IsSkillAct(SK_REFLECT))
			{
				_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(0.f, 0.f, 1.f, 0.f));
				Look_At(reflectedLook);

				m_iReflectCnt++;
			}
			else
				Set_Dead();
		}
		else if (m_fUp < vPos.z)
		{
			if (true == pPlayer->Get_IsSkillAct(SK_REFLECT))
			{
				_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(0.f, 0.f, -1.f, 0.f));
				Look_At(reflectedLook);

				m_iReflectCnt++;
			}
			else
				Set_Dead();
		}
	}
	else
		Set_Dead();
}

void CArrow::Ricochet()
{
	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pLayer)
		return;

	size_t iNumMonster = pLayer->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; ++i)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), TEXT("Com_Collider"), (_uint)i))))
		{
			if (false == m_isCollision)
			{
				m_isCollision = true;

				// 카메라 셰이킹
				CCamera_Free* pCamera = dynamic_cast<CCamera_Free*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Camera")));
				if (nullptr == pCamera)
					return;

				pCamera->Set_Shake(0.15f, 0.1f);

				if(2 > m_iRecochetCnt)
				{
					// 해골 몬스터
					CMicro_Skeleton* pMicroSkeleton = dynamic_cast<CMicro_Skeleton*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pMicroSkeleton)
					{
						pMicroSkeleton->Set_EffectScale(5.f);
						pMicroSkeleton->Set_HitCnt();
						pMicroSkeleton->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pMicroSkeleton->Get_Pos();
						_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
						pMicroSkeleton->Set_Pos(vKnockBack);

						// 반동 화살 다음 타겟
						Target_Monster((_uint)i, pMicroSkeleton->Get_Pos());
						++m_iRecochetCnt;
					}

					// 골렘 몬스터
					CStone_Golem* pStoneGolem = dynamic_cast<CStone_Golem*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pStoneGolem)
					{
						// 골렘 피격 이펙트
						CLandingEffect::LANDINGEFFECT_DESC LandingEffectDesc = {};

						LandingEffectDesc.vPosition = XMLoadFloat4(&pStoneGolem->Get_Pos());
						LandingEffectDesc.fDistance = 0.20f;
						LandingEffectDesc.vColor = XMVectorSet(0.8275f, 0.7373f, 0.4471f, 0.8f);
						LandingEffectDesc.strComponentTag = TEXT("Prototype_Component_Texture_FootStep");
						_float fMagicNumberY = 0.001f;

						for (size_t i = 0; i < 20; ++i)
						{
							LandingEffectDesc.vPosition.m128_f32[1] += (_float)i * fMagicNumberY;
							LandingEffectDesc.fAngle = (_float)i * 360.f / 20.f;
							if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Landing"), TEXT("Prototype_GameObject_Effect_Landing"), &LandingEffectDesc)))
								return;
						}

						pStoneGolem->Set_EffectScale(8.f);
						pStoneGolem->Set_HitCnt();
						pStoneGolem->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_GOLEM_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Stone2100002.wav"), CSound::MONSTER_GOLEM_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pStoneGolem->Get_Pos();
						_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
						pStoneGolem->Set_Pos(vKnockBack);

						// 반동 화살 다음 타겟
						Target_Monster((_uint)i, pStoneGolem->Get_Pos());
						++m_iRecochetCnt;
					}

					// 나무 몬스터
					CTreant* pTreant = dynamic_cast<CTreant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pTreant)
					{
						pTreant->Set_EffectScale(6.f);
						pTreant->Set_HitCnt();
						pTreant->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_TREANT_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Wood2100004.wav"), CSound::MONSTER_TREANT_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pTreant->Get_Pos();
						_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
						pTreant->Set_Pos(vKnockBack);

						// 반동 화살 다음 타겟
						Target_Monster((_uint)i, pTreant->Get_Pos());
						++m_iRecochetCnt;
					}

					// 박쥐 몬스터
					CBat* pBat = dynamic_cast<CBat*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pBat)
					{
						pBat->Set_EffectScale(4.f);
						pBat->Set_HitCnt();
						pBat->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pBat->Get_Pos();
						_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
						pBat->Set_Pos(vKnockBack);

						// 반동 화살 다음 타겟
						Target_Monster((_uint)i, pBat->Get_Pos());
						++m_iRecochetCnt;
					}

					// 식물 몬스터
					CPlant* pPlant = dynamic_cast<CPlant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pPlant)
					{
						pPlant->Set_EffectScale(5.f, 0.7f);
						pPlant->Set_HitCnt();
						pPlant->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pPlant->Get_Pos();
						_vector vKnockBack = vLook * 0.1f + XMLoadFloat4(&vMonPos);
						pPlant->Set_Pos(vKnockBack);

						// 반동 화살 다음 타겟
						Target_Monster((_uint)i, pPlant->Get_Pos());
						++m_iRecochetCnt;
					}

					// 유령 몬스터
					CGhost* pGhost = dynamic_cast<CGhost*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pGhost)
					{
						pGhost->Set_EffectScale(4.f, 0.5f);
						pGhost->Set_HitCnt();
						pGhost->Set_Hit(true);

						// 사운드
						m_pGameInstance->StopSound(CSound::MONSTER_HIT);
						m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

						// 넉백
						_vector vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
						_float4 vMonPos = pGhost->Get_Pos();
						_vector vKnockBack = vLook * 0.2f + XMLoadFloat4(&vMonPos);
						pGhost->Set_Pos(vKnockBack);

						// 반동 화살 다음 타겟
						Target_Monster((_uint)i, pGhost->Get_Pos());
						++m_iRecochetCnt;
					}

					// 보스 몬스터
					CTentacle* pTentacle = dynamic_cast<CTentacle*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
					if (nullptr != pTentacle)
					{
						if (true == pTentacle->Get_IsCollision())
						{
							pTentacle->Set_EffectScale(7.f, 0.5f);
							pTentacle->Set_BossHitCnt();
							pTentacle->Set_Hit(true);

							// 사운드
							m_pGameInstance->StopSound(CSound::MONSTER_HIT);
							m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

							// 반동 화살 다음 타겟
							Target_Monster((_uint)i, pTentacle->Get_Pos());
							++m_iRecochetCnt;
						}
					}
				}
				else
					Set_Dead();
			}
		}
	}
}

void CArrow::Target_Monster(_uint iCnt, _float4 vPos)
{
	_float shortestDistance = FLT_MAX;
	_bool bFindMonster = { false };
	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pLayer)
		return;

	size_t iNumMonster = pLayer->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; i++)
	{
		if (iCnt == i)
			continue;

		CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), g_strTransformTag, (_uint)i));
		if (nullptr != pMonsterTransform)
		{
			m_pMonsterPos = pMonsterTransform->Get_State_Vector(CTransform::STATE_POSITION);

			_vector vDistance = XMVectorSubtract(m_pMonsterPos, XMLoadFloat4(&vPos));

			_float fDistance = XMVectorGetX(XMVector3Length(vDistance));

			// 가장 짧은 거리 업데이트
			if (fDistance < shortestDistance)
			{
				shortestDistance = fDistance;
				m_ShortestMonsterPos = m_pMonsterPos;
				bFindMonster = true;
			}
		}
	}

	// 가장 가까운 몬스터를 찾았다면, 플레이어가 그 몬스터를 바라보도록 함
	if (bFindMonster)
	{
		m_pTransformCom->Look_At(XMVectorSetY(m_ShortestMonsterPos, 0.f));
	}
	else
		Set_Dead();
}

void CArrow::Box_Collision()
{
	CLayer* pBoxLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"));
	if (nullptr == pBoxLayer)
		return;

	size_t iNumBox = pBoxLayer->Get_ListSize();

	for (size_t i = 0; i < iNumBox; ++i)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Box"), TEXT("Com_Collider"), (_uint)i))))
		{
			m_isDead = true;

			CModel* pBoxCollider = dynamic_cast<CModel*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Box"), TEXT("Com_Model"), (_uint)i));
			if (nullptr != pBoxCollider)
			{
				CBox* pBox = dynamic_cast<CBox*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Box"), (_uint)i));
				if (nullptr != pBox)
					pBox->Set_Dead();
			}
		}
	}
}

void CArrow::AABB_ReflectBox_Collision()
{
	_float fX(0.f), fZ(0.f);

	CLayer* pBoxLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"));
	if (nullptr == pBoxLayer)
		return;

	size_t iNumBox = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"))->Get_ListSize();

	for (size_t i = 0; i < iNumBox; i++)
	{
		CTransform* pBoxTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Box"), g_strTransformTag, (_uint)i));
		_float4 vBoxPos = pBoxTransform->Get_State_Float4(CTransform::STATE_POSITION);
		_float4 vArrowPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

		if (Check_Rect(pBoxTransform, &fX, &fZ))
		{
			if (fX > fZ)
			{
				// 상하
				if (vArrowPos.z > vBoxPos.z)
				{
					_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(0.f, 0.f, 1.f, 0.f));
					Look_At(reflectedLook);

					CBox* pBox = dynamic_cast<CBox*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Box"), (_uint)i));
					pBox->Set_Dead();
					++m_iReflectCnt;
				}
				else
				{
					_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(0.f, 0.f, -1.f, 0.f));
					Look_At(reflectedLook);

					CBox* pBox = dynamic_cast<CBox*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Box"), (_uint)i));
					pBox->Set_Dead();
					++m_iReflectCnt;
				}
			}
			else
			{
				// 좌우
				if (vArrowPos.x > pBoxTransform->Get_State_Float4(CTransform::STATE_POSITION).x - 0.5f)
				{
					_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(-1.f, 0.f, 0.f, 0.f));
					Look_At(reflectedLook);

					CBox* pBox = dynamic_cast<CBox*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Box"), (_uint)i));
					pBox->Set_Dead();
					++m_iReflectCnt;
				}
				else
				{
					_vector reflectedLook = XMVector3Reflect(m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK), XMVectorSet(1.f, 0.f, 0.f, 0.f));
					Look_At(reflectedLook);

					CBox* pBox = dynamic_cast<CBox*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Box"), (_uint)i));
					pBox->Set_Dead();
					++m_iReflectCnt;
				}
			}
		}
	}
}

_bool CArrow::Check_Rect(CTransform* pTransform, _float* pX, _float* pZ)
{
	_float4 vArrowPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	_float4 vCollisionPos = pTransform->Get_State_Float4(CTransform::STATE_POSITION);

	_float3 fArrowSize = m_pTransformCom->Get_Scaled();
	_float3 fCollisionSize = pTransform->Get_Scaled();

	_float fWidth = abs(vArrowPos.x - vCollisionPos.x);
	_float fHeight = abs(vArrowPos.z - vCollisionPos.z);

	_float fRadiusX = (fArrowSize.x * 0.1f + fCollisionSize.x) * 0.5f;
	_float fRadiusZ = (fArrowSize.z * 0.1f + fCollisionSize.z) * 0.5f;

	if ((fRadiusX >= fWidth) && (fRadiusZ >= fHeight))
	{
		*pX = (fRadiusX - fWidth) * 0.25f;
		*pZ = (fRadiusZ - fHeight) * 0.25f;

		return true;
	}
	return false;
}

CArrow* CArrow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CArrow* pInstance = new CArrow(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CArrow"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CArrow::Clone(void* pArg)
{
	CArrow* pInstance = new CArrow(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CArrow"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CArrow::Free()
{
	__super::Free();

	for (auto iter : m_vecTrail)
		Safe_Release(iter);
	m_vecTrail.clear();
}
