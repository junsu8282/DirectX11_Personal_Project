#include "State.h"

CState::CState(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent{ pDevice, pContext }
{
}

CState::CState(const CState& rhs)
	: CComponent{ rhs }
{
}

HRESULT CState::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CState::Initialize(void* pArg)
{
	if (pArg == nullptr)
	{
		m_vecState[STATE_ATT] = 1;
		m_vecState[STATE_MAXHP] = 1;
		m_vecState[STATE_HP] = m_vecState[STATE_MAXHP];
		m_vecState[STATE_DEAD] = OBJ_NOEVENT;
	}
	else
	{
		STATE_DESC* StateDesc = (STATE_DESC*)pArg;

		//m_vecState[STATE_ATT] = StateDesc->fAtt;
		m_vecState[STATE_MAXHP] = StateDesc->fMaxHp;
		m_vecState[STATE_HP] = m_vecState[STATE_MAXHP];
		m_vecState[STATE_DEAD] = OBJ_NOEVENT;
	}

	return S_OK;
}

CState* CState::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CState* pInstance = new CState(pDevice, pContext);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CState"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CState::Clone(void* pArg)
{
	CState* pInstance = new CState(*this);
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CState"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CState::Free()
{
	__super::Free();
}
