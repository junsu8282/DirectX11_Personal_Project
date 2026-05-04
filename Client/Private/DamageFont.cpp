#include "DamageFont.h"

CDamageFont::CDamageFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CDamageFont::CDamageFont(const CDamageFont& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CDamageFont::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDamageFont::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		DAMAGEFONT_DESC* pDamageFont = (DAMAGEFONT_DESC*)pArg;

		m_pPosition = pDamageFont->vPos;
	}

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<_int> RandPosX(10, 30);
	uniform_int_distribution<_int> RandPosY(0, 15);
	uniform_int_distribution<_int> RandDamage(90, 120);

	m_fRandX = (_float)RandPosX(gen);
	m_fRandY = (_float)RandPosY(gen);
	m_iDamage = RandDamage(gen);

	return S_OK;
}

_bool CDamageFont::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fTimeDelta = fTimeDelta;

	_float4x4 ViewMatrix, ProjectionMatrix;

	XMStoreFloat4x4(&ViewMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_VIEW));
	XMStoreFloat4x4(&ProjectionMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_PROJ));

	_vector ProjSpacePos = XMVector3TransformCoord(*m_pPosition, XMLoadFloat4x4(&ViewMatrix) * XMLoadFloat4x4(&ProjectionMatrix));

	// w 나누기
	_float3 ndcPos;
	ndcPos.x = ProjSpacePos.m128_f32[0] / ProjSpacePos.m128_f32[3];
	ndcPos.y = ProjSpacePos.m128_f32[1] / ProjSpacePos.m128_f32[3];

	m_vScreenPos.x = (ndcPos.x + 1.0f) * 0.5f * g_iWinSizeX;
	m_vScreenPos.y = (1.0f - ndcPos.y) * 0.5f * g_iWinSizeY;
	m_vScreenPos.z = 0.0f;

	m_fX = m_vScreenPos.x;
	m_fY = m_vScreenPos.y - 110.f;

	return OBJ_NOEVENT;
}

void CDamageFont::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CDamageFont::Render()
{
	wsprintf(m_szDamage, TEXT("-%d"), m_iDamage);

	m_fFontTime += m_fTimeDelta;
	if (1.f > m_fFontTime)
		m_pGameInstance->Render_Font(TEXT("Font_Size15"), m_szDamage, _float2(m_fX - m_fRandX, m_fY - m_fRandY), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
	else
		m_isDead = true;

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(7)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CDamageFont::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_ViewMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_ProjMatrix)))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

CDamageFont* CDamageFont::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDamageFont* pInstance = new CDamageFont(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CDamageFont"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CDamageFont::Clone(void* pArg)
{
	CDamageFont* pInstance = new CDamageFont(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CDamageFont"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CDamageFont::Free()
{
	__super::Free();
}
