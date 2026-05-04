#include "Projectile.h"
#include "ProjectileCollision.h"

CProjectile::CProjectile(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CGameObject{ pDevice, pContext }
{
}

CProjectile::CProjectile(const CProjectile& rhs)
    : CGameObject{ rhs }
{
}

HRESULT CProjectile::Initialize_Prototype()
{
    if (FAILED(__super::Initialize_Prototype()))
        return E_FAIL;

    return S_OK;
}

HRESULT CProjectile::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        PROJECTILE_DESC* pProjectileDesc = (PROJECTILE_DESC*)pArg;

        //pProjectileDesc->fSpeedPerSec = 16.f;
        pProjectileDesc->fRotationPerSec = XMConvertToRadians(90.0f);
        m_vPosition = pProjectileDesc->vPosition;
        m_vLook = pProjectileDesc->vLook;
        m_fAngle = pProjectileDesc->fAngle;
        // º® Ãæµ¹
        m_fLeft = pProjectileDesc->fLeft;
        m_fRight = pProjectileDesc->fRight;
        m_fUp = pProjectileDesc->fUp;
        m_fDown = pProjectileDesc->fDown;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

_bool CProjectile::Tick(_float fTimeDelta)
{
    if (m_isDead)
        return OBJ_DEAD;

    return OBJ_NOEVENT;
}

void CProjectile::Late_Tick(_float fTimeDelta)
{
    _float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

    if (m_fLeft > vPos.x || m_fRight < vPos.x || m_fDown > vPos.z || m_fUp < vPos.z)
    {
        Set_Dead();

        CProjectileCollision::PROJECTILECOLLISION_DESC ProjectileCollision = {};

        ProjectileCollision.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
        ProjectileCollision.vColor = m_vColor;
        if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Effect_ProjectileCollision"), &ProjectileCollision)))
            return;
    }
}

HRESULT CProjectile::Render()
{
	return S_OK;
}

void CProjectile::Free()
{
    __super::Free();

    Safe_Release(m_pShaderCom);
    Safe_Release(m_pModelCom);
    Safe_Release(m_pColliderCom);
}
