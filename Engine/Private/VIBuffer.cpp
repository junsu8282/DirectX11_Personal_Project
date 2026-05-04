#include "..\Public\VIBuffer.h"
#include "GameInstance.h"

CVIBuffer::CVIBuffer(ID3D11Device * pDevice, ID3D11DeviceContext * pContext)
	: CComponent{ pDevice, pContext }
{
}

CVIBuffer::CVIBuffer(const CVIBuffer & rhs)
	: CComponent{ rhs }
	, m_pVB{ rhs.m_pVB }
	, m_pIB{ rhs.m_pIB }
	, m_BufferDesc{ rhs.m_BufferDesc }
	, m_InitialData{ rhs.m_InitialData }
	, m_iVertexStride{ rhs.m_iVertexStride }
	, m_iIndexStride { rhs.m_iIndexStride}
	, m_iNumVertices { rhs.m_iNumVertices }
	, m_iNumIndices { rhs.m_iNumIndices }
	, m_iNumTriangle{ rhs.m_iNumTriangle }
	, m_iNumVertexBuffers { rhs.m_iNumVertexBuffers }
	, m_eIndexFormat { rhs.m_eIndexFormat }
	, m_ePrimitiveTopology { rhs.m_ePrimitiveTopology }
	, m_pVerticesPos{ rhs.m_pVerticesPos }
	, m_pIndicesInfo{ rhs.m_pIndicesInfo }
{
	Safe_AddRef(m_pVB);
	Safe_AddRef(m_pIB);
}

HRESULT CVIBuffer::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CVIBuffer::Initialize(void * pArg)
{
	return S_OK;
}

HRESULT CVIBuffer::Render()
{
	if (nullptr == m_pContext)
		return E_FAIL;

	/* 인덱스버퍼의 값을 이용하여 정점 버퍼의 정점들을 그려낸다. */
	m_pContext->DrawIndexed(m_iNumIndices, 0, 0);

	return S_OK;
}

HRESULT CVIBuffer::Bind_Buffers()
{
	ID3D11Buffer*		pVertexBuffers[] = {
		m_pVB, 
	
	};

	_uint				iVertexStrides[] = {
		m_iVertexStride
	};

	_uint				iOffsets[] = {
		0
	};

	/* 정점버퍼들을 장치에 바인딩한다. */
	m_pContext->IASetVertexBuffers(0, m_iNumVertexBuffers, pVertexBuffers, iVertexStrides, iOffsets);

	/* 인덱스버퍼들을 장치에 바인딩한다. */
	m_pContext->IASetIndexBuffer(m_pIB, m_eIndexFormat, 0);

	/* 그릴때 어떤 형태로 정점들을 이어 그릴건지. */
	m_pContext->IASetPrimitiveTopology(m_ePrimitiveTopology);



	return S_OK;
}

_float3 CVIBuffer::Compute_Picking(CTransform* pTransform)
{
	_float3		vRayDir, vRayPos;

	m_pGameInstance->Transform_PickingToLocalSpace(pTransform, &vRayDir, &vRayPos);

	_float3	vOut(0.f, 0.f, 0.f);

	_uint iIndex = { 0 };

	for (size_t i = 0; i < m_iNumTriangle; i++)
	{
		_float fDist;

		/* 오른쪽 위 삼각형과 충돌인가? */
		if (true == ::TriangleTests::Intersects(XMLoadFloat3(&vRayPos),
			XMVector3Normalize(XMLoadFloat3(&vRayDir)),
			XMLoadFloat3(&m_pVerticesPos[m_pIndicesInfo[iIndex]]),
			XMLoadFloat3(&m_pVerticesPos[m_pIndicesInfo[iIndex + 1]]),
			XMLoadFloat3(&m_pVerticesPos[m_pIndicesInfo[iIndex + 2]]),
			fDist))
		{
			_vector dir = XMVector3Normalize(XMLoadFloat3(&vRayDir));
			_vector pos = XMLoadFloat3(&vRayPos);

			_vector result = pos + dir * fDist;

			XMStoreFloat3(&vOut, result);
			XMStoreFloat3(&vOut, XMVector3TransformCoord(XMLoadFloat3(&vOut), pTransform->Get_WorldMatrix()));
		}

		iIndex += 3;
	}

	return vOut;
}

_float3 CVIBuffer::Compute_Picking_CenterPos(CTransform* pTransform)
{
	_float3		vRayDir, vRayPos;

	m_pGameInstance->Transform_PickingToLocalSpace(pTransform, &vRayDir, &vRayPos);

	//if (nullptr == m_pVerticesPos)
	//	return _float3(0.f, 0.f, 0.f);

	//if (nullptr == m_pIndicesInfo)
	//	return _float3(0.f, 0.f, 0.f);

	_float3	vOut(0.f, 0.f, 0.f);

	_uint iIndex = { 0 };

	for (size_t i = 0; i < m_iNumTriangle; i++)
	{
		_float fDist;

		/* 오른쪽 위 삼각형과 충돌인가? */
		if (true == ::TriangleTests::Intersects(XMLoadFloat3(&vRayPos),
			XMVector3Normalize(XMLoadFloat3(&vRayDir)),
			XMLoadFloat3(&m_pVerticesPos[m_pIndicesInfo[iIndex]]),
			XMLoadFloat3(&m_pVerticesPos[m_pIndicesInfo[iIndex + 1]]),
			XMLoadFloat3(&m_pVerticesPos[m_pIndicesInfo[iIndex + 2]]),
			fDist))
		{
			vOut.x = m_pVerticesPos[m_pIndicesInfo[iIndex]].x + 0.5f;
			vOut.y = 0.f;
			vOut.z = m_pVerticesPos[m_pIndicesInfo[iIndex]].z - 0.5f;

			XMStoreFloat3(&vOut, XMVector3TransformCoord(XMLoadFloat3(&vOut), pTransform->Get_WorldMatrix()));
		}
		iIndex += 3;
	}

	return vOut;
}



HRESULT CVIBuffer::Create_Buffer(ID3D11Buffer ** ppBuffer)
{
	return m_pDevice->CreateBuffer(&m_BufferDesc, &m_InitialData, ppBuffer);
}

void CVIBuffer::Free()
{
	__super::Free();

	if (false == m_isCloned)
	{
		Safe_Delete_Array(m_pVerticesPos);
		Safe_Delete_Array(m_pIndicesInfo);
	}

	Safe_Release(m_pVB);
	Safe_Release(m_pIB);
}
