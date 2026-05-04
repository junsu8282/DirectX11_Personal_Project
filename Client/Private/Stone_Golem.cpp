#include "Stone_Golem.h"
#include "Stone.h"
#include "Coin.h"
#include "Freezing.h"
#include "DeadEffect.h"

CStone_Golem::CStone_Golem(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CMonster{ pDevice, pContext }
{
}

CStone_Golem::CStone_Golem(const CStone_Golem& rhs)
    : CMonster{ rhs }
{
}

HRESULT CStone_Golem::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CStone_Golem::Initialize(void* pArg)
{
    //GAMEOBJECT_DESC		GameObjectDesc{};

    //GameObjectDesc.fSpeedPerSec = 10.f;
    //GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Add_Components()))
        return E_FAIL;

    m_pModelCom->Set_Animation(0, true);

    return S_OK;
}

_bool CStone_Golem::Tick(_float fTimeDelta)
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
            MSG_BOX(TEXT("Failed to Cloend : CFreezing to CStone_Golem"));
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
            // 죽었을 때 이펙트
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
                {
                    MSG_BOX(TEXT("Failed to Cloned : CLandingEffect to CStone_Golem"));
                    return OBJ_NOEVENT;
                }
            }

            // 죽었을 때 유령 이펙트
            CDeadEffect::DEADEFFECT_DESC DeadEffectDesc = {};
            DeadEffectDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
            if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Effect_Dead"), &DeadEffectDesc)))
            {
                MSG_BOX(TEXT("Failed to Cloned : CDeadEffect to CStone_Golem"));
                return OBJ_NOEVENT;
            }

            // 경험치 코인
            CCoin::COIN_DESC CoinDesc = {};
            CoinDesc.vPosition = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

            m_pGameInstance->PlaySoundW(TEXT("DropExp.wav"), CSound::EFFECT_COIN, 1.f);
            for (size_t i = 0; i < 4; ++i)
            {
                if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Coin"), TEXT("Prototype_GameObject_Coin"), &CoinDesc)))
                {
                    MSG_BOX(TEXT("Failed to Cloned : CCoin to CStone_Golem"));
                    return OBJ_NOEVENT;
                }
                CoinDesc.fDelayTime += 0.1f;
            }

            return OBJ_DEAD;
        }
    }
    else
    {
        if (0 >= m_pMonsterHp->Get_Hp())
            m_isDead = true;

        // 몬스터 상태 타입을 정한다
        m_fPatternTypeTime += fTimeDelta;
        if (2.f < m_fPatternTypeTime)
        {
            m_iPatternType = rand() % 3;

            if (2 == m_iPatternType)
            {
                // 몬스터가 플레이어를 바라본다
                CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
                if (nullptr != pPlayerTransform)
                    m_pTransformCom->Look_At(pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION));
            }

            m_fPatternTypeTime = 0.f;
        }
        else
        {
            m_iPatternType = 0;
        }

        Change_State();
        Set_State();

        // 몬스터 움직임
        if (true == m_isMove)
            Moving_Pattern(fTimeDelta);

        // 몬스터 공격 타이밍
        if (true == m_isShoot)
        {
            Throw_Stone();
            m_isShoot = false;
        }

        m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

        return OBJ_NOEVENT;
    }

    return OBJ_NOEVENT;
}

void CStone_Golem::Late_Tick(_float fTimeDelta)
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

HRESULT CStone_Golem::Render()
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

//#ifdef _DEBUG
//    m_pColliderCom->Render();
//#endif

    return S_OK;
}

HRESULT CStone_Golem::Render_LightDepth()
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

HRESULT CStone_Golem::Add_Components()
{
    /* For.Com_Shader */
    if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxAnimModel"),
        TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
        return E_FAIL;

    /* For.Com_Model */
    if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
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

HRESULT CStone_Golem::Bind_ShaderResources()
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

void CStone_Golem::Moving_Pattern(_float fTimeDelta)
{
    //m_pModelCom->LinearSet_Animation(0, true);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<_int> dis1(0, 360);

    if (true == m_isTurn)
    {
        m_pTransformCom->Turn_Randomly(XMVectorSet(0.f, m_fRandomDirY, 0.f, 0.f), (_float)dis1(gen), fTimeDelta);
        m_isTurn = false;
    }

    m_fMovingTime += fTimeDelta;

    if (0.2f > m_fMovingTime)
    {
        m_pTransformCom->Go_Straight(fTimeDelta);
    }
    else
    {
        m_isMove = false;
        m_fMovingTime = 0;
    }
}

void CStone_Golem::Throw_Stone()
{
    if (true == m_isShoot)
    {
        m_pGameInstance->StopSound(CSound::MONSTER_GOLEM_WEAPON);
        m_pGameInstance->PlaySoundW(TEXT("BulletCreate2003006.wav"), CSound::MONSTER_GOLEM_WEAPON, 1.f);

        CStone::PROJECTILE_DESC ProjectileDesc = {};

        ProjectileDesc.fSpeedPerSec = 10.f;
        memcpy(&ProjectileDesc.vPosition, &m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION), sizeof(_float4));
        ProjectileDesc.vPosition.y += 1.f;
        ProjectileDesc.vLook = m_pTransformCom->Get_State_Vector(CTransform::STATE_LOOK);
        ProjectileDesc.fLeft = m_fLeft;
        ProjectileDesc.fRight = m_fRight;
        ProjectileDesc.fUp = m_fUp;
        ProjectileDesc.fDown = m_fDown;

        ProjectileDesc.fAngle = XMConvertToRadians(-30.f);
        if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Stone"), TEXT("Prototype_GameObject_Object_Projectile_Stone"), &ProjectileDesc)))
            return;

        ProjectileDesc.fAngle = XMConvertToRadians(0.f);
        if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Stone"), TEXT("Prototype_GameObject_Object_Projectile_Stone"), &ProjectileDesc)))
            return;

        ProjectileDesc.fAngle = XMConvertToRadians(30.f);
        if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Stone"), TEXT("Prototype_GameObject_Object_Projectile_Stone"), &ProjectileDesc)))
            return;
    }
}

void CStone_Golem::Change_State()
{
    if (1 == m_iPatternType)
    {
        m_isMove = true;
        m_isTurn = true;
        m_fRandomDirY = rand() % 2 * 2.f - 1.f;
    }
    else if (2 == m_iPatternType)
    {
        m_eState |= STATE_PRE_ATT;
        m_eState |= STATE_END_ATT;

        if (m_eState & STATE_IDLE)
            m_eState ^= STATE_IDLE;
    }
    else
    {
        if (m_eState & STATE_PRE_ATT)
            m_eState ^= STATE_PRE_ATT;
    }
}

void CStone_Golem::Set_State()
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
            if (m_eState & STATE_END_ATT)
                m_isShoot = true;

            m_pModelCom->Set_Animation(4, false);
            m_pModelCom->isStarted();

            m_isAttack = false;
        }
    }
    else
    {
        if (m_pModelCom->isFinished())
            m_pModelCom->Set_Animation(0, true);
    }
}

CStone_Golem* CStone_Golem::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    CStone_Golem* pInstance = new CStone_Golem(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX(TEXT("Failed To Created : CStone_Golem"));

        Safe_Release(pInstance);
    }

    return pInstance;
}

CGameObject* CStone_Golem::Clone(void* pArg)
{
    CStone_Golem* pInstance = new CStone_Golem(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed To Cloned : CStone_Golem"));

        Safe_Release(pInstance);
    }

    return pInstance;
}

void CStone_Golem::Free()
{
    __super::Free();

    Safe_Release(m_pColliderCom);
}
