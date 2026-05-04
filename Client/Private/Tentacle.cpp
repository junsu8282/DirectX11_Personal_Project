#include "Tentacle.h"
#include "Bullet.h"
#include "RedCircle.h"
#include "Area.h"
#include "Freezing.h"
#include "DeadEffect.h"

CTentacle::CTentacle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CMonster{ pDevice, pContext }
{
}

CTentacle::CTentacle(const CTentacle& rhs)
	: CMonster{ rhs }
{
}

HRESULT CTentacle::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTentacle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_pModelCom->Set_Animation(4, true);

    _float fMagicNumber = { 0.001f };
    for (size_t i = 0; i < 60; i++)
    {
        CRedCircle::REDCIRCLE_DESC RedCircleDesc = {};
        RedCircleDesc.fPosY += (_float)i * fMagicNumber;
        if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_RedCircle"), TEXT("Prototype_GameObject_RedCircle"), &RedCircleDesc)))
            return E_FAIL;

        list<CGameObject*>* pList = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_RedCircle"))->Get_List();

        if (nullptr != pList)
        {
            auto iter = pList->end();
            --iter;

            CRedCircle* pRedCircle = dynamic_cast<CRedCircle*>((*iter));
            m_vecRedCircle.emplace_back(pRedCircle);
            Safe_AddRef(pRedCircle);
        }
    }
    m_iHitCnt = 100;
    m_iRedCircleCnt = 20;
    m_iLandingEffectCnt = 6;

    m_pBossHpBar = dynamic_cast<CBossHpBar*>(m_pGameInstance->Clone_GameObject(TEXT("Prototype_GameObject_BossHpBar")));
    m_pBossHpBar->Set_MaxHp(m_iHitCnt);

	return S_OK;
}

_bool CTentacle::Tick(_float fTimeDelta)
{
    __super::Tick(fTimeDelta);

    m_pBossHpBar->Tick(fTimeDelta);

    // 빙결 효과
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
        m_pModelCom->LinearSet_Animation(3, false);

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

            return OBJ_DEAD;
        }
    }
    else
    {
        if (0 >= m_pBossHpBar->Get_BossHp())
        {
            m_pGameInstance->StopSound(CSound::BOSS);
            m_pGameInstance->PlaySoundW(TEXT("Dead_Boss5001.wav"), CSound::BOSS, 1.f);
            m_isDead = true;
        }

        m_fPatternTypeTime += fTimeDelta;
        if (2.5f < m_fPatternTypeTime)
        {
            if (m_iRedCircleCnt < m_vecRedCircle.size())
                ++m_iRedCircleCnt;

            m_iPatternType = rand() % 4;

            CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
            if (nullptr != pPlayerTransform)
                m_pTransformCom->Look_At(pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION));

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
            if (rand() % 2 == 0)
                Throw_Bullet();
            else
                Throw_FireBullet();

            m_isShoot = false;
        }

        m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());
    }
    //if (m_pGameInstance->Get_DIKeyState(DIK_R, CInput_Device::KEY_DOWN))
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

void CTentacle::Late_Tick(_float fTimeDelta)
{
    m_pBossHpBar->Late_Tick(fTimeDelta);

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

HRESULT CTentacle::Render()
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
        if (FAILED(m_pShaderCom->Begin(m_iPass)))
            return E_FAIL;

        m_pModelCom->Render((_uint)i);
    }

#ifdef _DEBUG
    m_pColliderCom->Render();
#endif

    return S_OK;
}

HRESULT CTentacle::Render_LightDepth()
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

HRESULT CTentacle::Add_Components()
{
    /* For.Com_Shader */
    if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxAnimModel"),
        TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
        return E_FAIL;

    /* For.Com_Model */
    if (FAILED(__super::Add_Component(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Monster_Tentacle"),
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

HRESULT CTentacle::Bind_ShaderResources()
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

void CTentacle::Throw_Bullet()
{
    if (true == m_isShoot)
    {
        CBullet::BULLET_DESC BulletDesc = {};

        BulletDesc.fSpeedPerSec = 0.8f;
        memcpy(&BulletDesc.vPosition, &m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION), sizeof(_float4));
        BulletDesc.vPosition.y += 2.5f;
        BulletDesc.vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
        BulletDesc.fMaxHeight = 3.f;
        BulletDesc.fMaxTime = 0.2f;
        BulletDesc.iBulletType = (_uint)CBullet::NORMAL_BULLET;

        if (rand() % 3 == 0)
        {
            BulletDesc.fAngle = XMConvertToRadians(20.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(0.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-20.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;
        }
        else if(rand() % 3 == 1)
        {
            BulletDesc.fAngle = XMConvertToRadians(30.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(10.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-10.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-30.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;
        }
        else
        {
            BulletDesc.isRandom = true;
            BulletDesc.fAngle = XMConvertToRadians(30.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(25.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(20.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(15.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(10.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(5.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(0.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-5.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-10.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-15.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-20.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-25.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;

            BulletDesc.fAngle = XMConvertToRadians(-30.f);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
                return;
        }
    }
}

void CTentacle::Throw_FireBullet()
{
    if (true == m_isShoot)
    {
        CBullet::BULLET_DESC BulletDesc = {};

        BulletDesc.fSpeedPerSec = 1.f;
        memcpy(&BulletDesc.vPosition, &m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION), sizeof(_float4));
        BulletDesc.vPosition.y += 2.5f;
        BulletDesc.vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
        BulletDesc.fMaxHeight = 4.f;
        BulletDesc.fMaxTime = 0.4f;
        BulletDesc.iBulletType = (_uint)CBullet::FIRE_BULLET;
        BulletDesc.fAngle = XMConvertToRadians(0.f);
        BulletDesc.fPosY += m_fPosY;
        m_fPosY += 0.001f;

        if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Bullet"), TEXT("Prototype_GameObject_Projectile_Bullet"), &BulletDesc)))
            return;
    }
}

void CTentacle::Change_State()
{
    if (1 == m_iPatternType || 2 == m_iPatternType)
    {
        m_eState |= STATE_ATT;

        if (m_eState & STATE_IDLE)
            m_eState ^= STATE_IDLE;
        if (m_eState & STATE_PRE_ATT)
            m_eState ^= STATE_PRE_ATT;

    }
    else if (2 == m_iPatternType || 3 == m_iPatternType)
    {
        m_eState |= STATE_PRE_ATT;
        m_eState |= STATE_END_ATT;

        if (m_eState & STATE_IDLE)
            m_eState ^= STATE_IDLE;
        if (m_eState & STATE_ATT)
            m_eState ^= STATE_ATT;
    }

    else
    {
        if (m_eState & STATE_ATT)
        {
            m_eState ^= STATE_ATT;
            m_eState |= STATE_IDLE;
        }

        if (m_eState & STATE_ATT)
            m_eState ^= STATE_ATT;
        if (m_eState & STATE_PRE_ATT)
            m_eState ^= STATE_PRE_ATT;

    }
}

void CTentacle::Set_State(_float fTimeDelta)
{
    if (m_eState & STATE_PRE_ATT)
    {
        m_pModelCom->Set_Animation(8, false);
        m_pModelCom->isStarted();

        CArea::AREA_DESC AreaDesc = {};

        AreaDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
        AreaDesc.isType = true;

        if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Fire_Area"), &AreaDesc)))
            return;

        m_isCollision = false;
        m_isAttack = true;
    }
    else if (true == m_isAttack)
    {
        if (true == m_pModelCom->isFinished())
        {
            if (false == m_isDelay)
            {
                // 들어갈 때 나올 때 이펙트
                CLandingEffect::LANDINGEFFECT_DESC LandingEffectDesc = {};

                LandingEffectDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
                LandingEffectDesc.fDistance = 0.15f;
                LandingEffectDesc.vColor = XMVectorSet(1.f, 1.f, 1.f, 0.5f);
                LandingEffectDesc.strComponentTag = TEXT("Prototype_Component_Texture_Dust");
                _float fMagicNumberY = 0.001f;

                for (size_t i = 0; i < m_iLandingEffectCnt; ++i)
                {
                    LandingEffectDesc.vPosition.m128_f32[1] += (_float)i * fMagicNumberY;
                    LandingEffectDesc.fAngle = (_float)i * 360.f / (_float)m_iLandingEffectCnt;
                    if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Landing"), TEXT("Prototype_GameObject_Effect_Landing"), &LandingEffectDesc)))
                        return;
                }

                for (size_t i = 0; i < m_iRedCircleCnt; i++)
                    m_vecRedCircle[i]->Set_RedCircle();
            }

            m_fLifeTime += fTimeDelta;
            if (2.f < m_fLifeTime)
            {
                m_pGameInstance->StopSound(CSound::BOSS);
                m_pGameInstance->PlaySoundW(TEXT("MonsterSkill3028.wav"), CSound::BOSS, 1.f);
                m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet((_float)(rand() % 11 + 4), 0.f, (_float)(rand() % 25 + 1), 1.f));

                // 들어갈 때 나올 때 이펙트
                CLandingEffect::LANDINGEFFECT_DESC LandingEffectDesc = {};

                LandingEffectDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
                LandingEffectDesc.fDistance = 0.15f;
                LandingEffectDesc.vColor = XMVectorSet(1.f, 1.f, 1.f, 0.5f);
                LandingEffectDesc.strComponentTag = TEXT("Prototype_Component_Texture_Dust");
                _float fMagicNumberY = 0.001f;

                for (size_t i = 0; i < m_iLandingEffectCnt; ++i)
                {
                    LandingEffectDesc.vPosition.m128_f32[1] += (_float)i * fMagicNumberY;
                    LandingEffectDesc.fAngle = (_float)i * 360.f / (_float)m_iLandingEffectCnt;
                    if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Landing"), TEXT("Prototype_GameObject_Effect_Landing"), &LandingEffectDesc)))
                        return;
                }

                m_pModelCom->Set_Animation(9, false);
                m_pModelCom->isStarted();

                CArea::AREA_DESC AreaDesc = {};

                AreaDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
                AreaDesc.isType = true;

                if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Fire_Area"), &AreaDesc)))
                    return;

                m_fLifeTime = 0.f;

                m_isCollision = false;
                m_isAttack = false;
                m_isDelay = false;
            }
            else
                m_isDelay = true;
        }
    }
    else if (m_eState & STATE_ATT)
    {
        m_pModelCom->LinearSet_Animation(2, false);
        m_pModelCom->isStarted();

        m_isCollision = true;
        m_isTiming = true;
    }
    else if (true == m_isTiming)
    {
        if (false == m_pModelCom->isSelectFinished(4))
        {
            if (m_pModelCom->Get_Duration() * 0.6f < m_pModelCom->Get_TrackPosition())
            {
                m_isTiming = false;
                m_isShoot = true;
            }
        }
    }
    else
    {
        m_isCollision = true;
        if (m_pModelCom->isFinished())
            m_pModelCom->Set_Animation(4, true);
    }
}

CTentacle* CTentacle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    CTentacle* pInstance = new CTentacle(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX(TEXT("Failed To Created : CTentacle"));

        Safe_Release(pInstance);
    }

    return pInstance;
}

CGameObject* CTentacle::Clone(void* pArg)
{
    CTentacle* pInstance = new CTentacle(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed To Cloned : CTentacle"));

        Safe_Release(pInstance);
    }

    return pInstance;
}

void CTentacle::Free()
{
    __super::Free();

    for (auto iter : m_vecRedCircle)
        Safe_Release(iter);
    m_vecRedCircle.clear();

    Safe_Release(m_pColliderCom);
    Safe_Release(m_pBossHpBar);
}
