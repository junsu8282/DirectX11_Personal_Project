#include "Picking.h"
#include "GameInstance.h"

CPicking::CPicking()
	: m_pGameInstance{ CGameInstance::Get_Instance() }
{
	Safe_AddRef(m_pGameInstance);
}

HRESULT CPicking::Initialize(HWND hWnd, _uint iWinSizeX, _uint iWinSizeY)
{
	m_hWnd = hWnd;

	m_iWinSizeX = iWinSizeX;
	m_iWinSizeY = iWinSizeY;

	return S_OK;
}

void CPicking::Update()
{
	//마우스의 뷰포트위치를 가져옴.
	POINT ptMouse = {};
	GetCursorPos(&ptMouse);
	ScreenToClient(m_hWnd, &ptMouse);

	//마우스를 투영스페이스로 변환
	_float3 vMousePos = {};
	vMousePos.x = ptMouse.x / (m_iWinSizeX * 0.5f) - 1.f;
	vMousePos.y = ptMouse.y / -(m_iWinSizeY * 0.5f) + 1.f;
	vMousePos.z = 0.f;

	//뷰행렬과 투영행렬의 역행렬을 구함.
	_float4x4 ViewMatrixInv, ProjectionMatrixInv;

	XMStoreFloat4x4(&ViewMatrixInv, m_pGameInstance->Get_Transform_Matrix_Inverse(CPipeLine::D3DTS_VIEW));
	XMStoreFloat4x4(&ProjectionMatrixInv, m_pGameInstance->Get_Transform_Matrix_Inverse(CPipeLine::D3DTS_PROJ));

	//마우스를 뷰 스페이스로 변환, 레이포즈와 레이디렉션을 구함.
	XMStoreFloat3(&m_vRayDir, XMVector3TransformCoord(XMLoadFloat3(&vMousePos), XMLoadFloat4x4(&ProjectionMatrixInv)));
	m_vRayPos = { 0.f,0.f,0.f };

	//레이포즈와 레이디렉션을 월드까지 변환한다
	XMStoreFloat3(&m_vRayPos, XMVector3TransformCoord(XMLoadFloat3(&m_vRayPos), XMLoadFloat4x4(&ViewMatrixInv)));
	XMStoreFloat3(&m_vRayDir, XMVector3TransformNormal(XMLoadFloat3(&m_vRayDir), XMLoadFloat4x4(&ViewMatrixInv)));
}

void CPicking::Transform_PickingToLocalSpace(class CTransform* pTransform, _float3* pRayDir, _float3* pRayPos)
{
	//레이포즈와 레이디렉션을 매개변수로 들어온 객체의 트랜스폼을 이용해서 객체의 로컬로 변환해서 아웃에 넣어줌.
	XMStoreFloat3(pRayDir, XMVector3TransformNormal(XMLoadFloat3(&m_vRayDir), pTransform->Get_WorldMatrix_Inverse()));
	XMStoreFloat3(pRayPos, XMVector3TransformCoord(XMLoadFloat3(&m_vRayPos), pTransform->Get_WorldMatrix_Inverse()));
}

void CPicking::Transform_PickingToLocalSpace(_float4x4 WorldMaxrixInv, _float3* pRayDir, _float3* pRayPos)
{
	_matrix ObjWorldMaxrixInv = XMLoadFloat4x4(&WorldMaxrixInv);

	//레이포즈와 레이디렉션을 매개변수로 들어온 객체의 트랜스폼을 이용해서 객체의 로컬로 변환해서 아웃에 넣어줌.
	XMStoreFloat3(pRayDir, XMVector3TransformNormal(XMLoadFloat3(&m_vRayDir), ObjWorldMaxrixInv));
	XMStoreFloat3(pRayPos, XMVector3TransformCoord(XMLoadFloat3(&m_vRayPos), ObjWorldMaxrixInv));
}

CPicking* CPicking::Create(HWND hWnd, _uint iWinSizeX, _uint iWinSizeY)
{
	CPicking* pInstance = new CPicking();
	if (FAILED(pInstance->Initialize(hWnd, iWinSizeX, iWinSizeY)))
	{
		MSG_BOX(TEXT("Failed to Created : CPicking"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPicking::Free()
{
	__super::Free();

	Safe_Release(m_pGameInstance);
}
