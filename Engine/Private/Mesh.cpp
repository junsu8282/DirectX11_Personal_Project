#include "..\Public\Mesh.h"
#include "Bone.h"

CMesh::CMesh(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CVIBuffer{ pDevice, pContext }
{
}

CMesh::CMesh(const CMesh& rhs)
	: CVIBuffer{ rhs }
{
}

HRESULT CMesh::Initialize_Prototype(CModel::TYPE eModelType, const aiMesh* pAIMesh, const vector<CBone*>& Bones, _fmatrix TransformMatrix)
{
	strcpy_s(m_szName, pAIMesh->mName.data);
	m_iMaterialIndex = pAIMesh->mMaterialIndex;
	m_iNumVertices = pAIMesh->mNumVertices;
	m_iNumIndices = pAIMesh->mNumFaces * 3;
	m_iNumTriangle = pAIMesh->mNumFaces;
	m_iIndexStride = sizeof(_uint);
	m_iNumVertexBuffers = 1;
	m_eIndexFormat = DXGI_FORMAT_R32_UINT;
	m_ePrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER

	HRESULT hr = CModel::TYPE_NONANIM == eModelType ? Ready_Vertices_For_NonAnimModel(pAIMesh, TransformMatrix) : Ready_Vertices_For_AnimModel(pAIMesh, Bones);
	if (FAILED(hr))
		return E_FAIL;

#pragma endregion


#pragma region INDEX_BUFFER

	ZeroMemory(&m_BufferDesc, sizeof m_BufferDesc);

	/* 인덱스 버퍼의 byte크기 */
	m_BufferDesc.ByteWidth = m_iIndexStride * m_iNumIndices;
	m_BufferDesc.Usage = D3D11_USAGE_DEFAULT;
	m_BufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	m_BufferDesc.CPUAccessFlags = 0;
	m_BufferDesc.MiscFlags = 0;
	m_BufferDesc.StructureByteStride = 0;



	_uint* pIndices = new _uint[m_iNumIndices];
	m_pIndicesInfo = new _uint[m_iNumIndices];
	ZeroMemory(pIndices, sizeof(_uint) * m_iNumIndices);

	_uint		iNumIndices = { 0 };

	for (size_t i = 0; i < pAIMesh->mNumFaces; i++)
	{
		pIndices[iNumIndices++] = m_pIndicesInfo[iNumIndices] = pAIMesh->mFaces[i].mIndices[0];
		pIndices[iNumIndices++] = m_pIndicesInfo[iNumIndices] = pAIMesh->mFaces[i].mIndices[1];
		pIndices[iNumIndices++] = m_pIndicesInfo[iNumIndices] = pAIMesh->mFaces[i].mIndices[2];
	}

	ZeroMemory(&m_InitialData, sizeof m_InitialData);
	m_InitialData.pSysMem = pIndices;

	if (FAILED(__super::Create_Buffer(&m_pIB)))
		return E_FAIL;

	Safe_Delete_Array(pIndices);

#pragma endregion

	return S_OK;
}

HRESULT CMesh::Initialize_Prototype_NonAnim(ifstream& fin)
{
	_char szName[MAX_PATH] = { "" };
	_uint iNameLength = { 0 };

	fin.read(reinterpret_cast<_char*>(&iNameLength), sizeof(_uint));
	fin.read(reinterpret_cast<_char*>(&szName), sizeof(_char) * iNameLength);
	strcpy_s(m_szName, szName);

	_uint iMaterialIndex = { 0 };
	fin.read(reinterpret_cast<_char*>(&iMaterialIndex), sizeof(_uint));
	m_iMaterialIndex = iMaterialIndex;

	_uint iNumVertices = { 0 };
	fin.read(reinterpret_cast<_char*>(&iNumVertices), sizeof(_uint));
	m_iNumVertices = iNumVertices;
	m_iVertexStride = sizeof(VTXMESH);
	m_pVerticesPos = new _float3[m_iNumVertices];

	_uint iNumIndices = { 0 };
	fin.read(reinterpret_cast<_char*>(&iNumIndices), sizeof(_uint));
	m_iNumIndices = iNumIndices;
	m_iNumTriangle = iNumIndices / 3;

	m_iIndexStride = sizeof(_uint);
	m_iNumVertexBuffers = 1;
	m_eIndexFormat = DXGI_FORMAT_R32_UINT;
	m_ePrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER
	ZeroMemory(&m_BufferDesc, sizeof m_BufferDesc);

	/* 정점버퍼의 byte크기 */
	m_BufferDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
	m_BufferDesc.Usage = D3D11_USAGE_DEFAULT;
	m_BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	m_BufferDesc.CPUAccessFlags = 0;
	m_BufferDesc.MiscFlags = 0;
	m_BufferDesc.StructureByteStride = m_iVertexStride;

	VTXMESH* pVertivesPos = new VTXMESH[m_iNumVertices];
	ZeroMemory(pVertivesPos, sizeof(VTXMESH) * m_iNumVertices);

	for (size_t i = 0; i < m_iNumVertices; i++)
	{
		fin.read(reinterpret_cast<_char*>(&pVertivesPos[i]), sizeof(VTXMESH));

		m_pVerticesPos[i] = pVertivesPos[i].vPosition;
	}

	ZeroMemory(&m_InitialData, sizeof m_InitialData);
	m_InitialData.pSysMem = pVertivesPos;

	if (FAILED(__super::Create_Buffer(&m_pVB)))
		return E_FAIL;

	Safe_Delete_Array(pVertivesPos);

#pragma endregion


#pragma region INDEX_BUFFER

	ZeroMemory(&m_BufferDesc, sizeof m_BufferDesc);

	/* 인덱스 버퍼의 byte크기 */
	m_BufferDesc.ByteWidth = m_iIndexStride * m_iNumIndices;
	m_BufferDesc.Usage = D3D11_USAGE_DEFAULT;
	m_BufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	m_BufferDesc.CPUAccessFlags = 0;
	m_BufferDesc.MiscFlags = 0;
	m_BufferDesc.StructureByteStride = 0;



	_uint* pIndices = new _uint[m_iNumIndices];
	m_pIndicesInfo = new _uint[m_iNumIndices];
	ZeroMemory(pIndices, sizeof(_uint) * m_iNumIndices);

	_uint		iNumIndex = { 0 };

	for (size_t i = 0; i < m_iNumIndices; i++)
	{
		fin.read(reinterpret_cast<_char*>(&m_pIndicesInfo[i]), sizeof(_uint));
		pIndices[i] = m_pIndicesInfo[i];
	}

	ZeroMemory(&m_InitialData, sizeof m_InitialData);
	m_InitialData.pSysMem = pIndices;

	if (FAILED(__super::Create_Buffer(&m_pIB)))
		return E_FAIL;

	Safe_Delete_Array(pIndices);

#pragma endregion

	return S_OK;
}

HRESULT CMesh::Initialize_Prototype_Anim(ifstream& fin)
{
	return S_OK;
}

HRESULT CMesh::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CMesh::Refill_Matrices(const vector<CBone*>& Bones, _float4x4* pMeshBoneMatrices)
{
	for (_uint i = 0; i < m_iNumBones; ++i)
	{
		XMStoreFloat4x4(&pMeshBoneMatrices[i], XMLoadFloat4x4(&m_OffsetMatrices[i]) * XMLoadFloat4x4(Bones[m_Bones[i]]->Get_CombinedTransformMatrix()));
	}

	return S_OK;
}

HRESULT CMesh::Save_Data_NonAniMesh(ofstream& fout)
{
/*
m_szName
m_iMaterialIndex
m_iNumVertices
m_iNumIndices
m_pVerticesPos[i]
m_pIndicesInfo[iNumIndices]
*/
	_uint iNameLength = strlen(m_szName) + 1;

	fout.write(reinterpret_cast<const _char*>(&iNameLength), sizeof(_uint));
	fout.write(reinterpret_cast<const _char*>(&m_szName), sizeof(_char) * iNameLength);
	fout.write(reinterpret_cast<const _char*>(&m_iMaterialIndex), sizeof(_uint));
	fout.write(reinterpret_cast<const _char*>(&m_iNumVertices), sizeof(_uint));
	fout.write(reinterpret_cast<const _char*>(&m_iNumIndices), sizeof(_uint));

	for (size_t i = 0; i < m_iNumVertices; i++)
	{
		fout.write(reinterpret_cast<const _char*>(&m_pVertices[i]), sizeof(VTXMESH));
	}

	_uint		iNumIndices = { 0 };

	for (size_t i = 0; i < m_iNumIndices; i++)
	{
		fout.write(reinterpret_cast<const _char*>(&m_pIndicesInfo[i]), sizeof(_uint));
	}

	return S_OK;
}

HRESULT CMesh::Save_Data_AniMesh(ofstream& fout)
{
	_uint iNameLength = strlen(m_szName) + 1;

	fout.write(reinterpret_cast<const _char*>(&iNameLength), sizeof(_uint));
	fout.write(reinterpret_cast<const _char*>(&m_szName), sizeof(_char) * iNameLength);
	fout.write(reinterpret_cast<const _char*>(&m_iMaterialIndex), sizeof(_uint));
	fout.write(reinterpret_cast<const _char*>(&m_iNumVertices), sizeof(_uint));
	fout.write(reinterpret_cast<const _char*>(&m_iNumIndices), sizeof(_uint));

	for (size_t i = 0; i < m_iNumVertices; i++)
	{
		fout.write(reinterpret_cast<const _char*>(&m_pAnimVertices[i]), sizeof(VTXANIMMESH));
	}

	_uint		iNumIndices = { 0 };

	for (size_t i = 0; i < m_iNumIndices; i++)
	{
		fout.write(reinterpret_cast<const _char*>(&m_pIndicesInfo[i]), sizeof(_uint));
	}

	for (auto iBoneIndex : m_Bones)
		fout.write(reinterpret_cast<const _char*>(&iBoneIndex), sizeof(_uint));

	for (auto& offsetMatrix : m_OffsetMatrices)
		fout.write(reinterpret_cast<const _char*>(&offsetMatrix), sizeof(_float4x4));

	return S_OK;
}

HRESULT CMesh::Ready_Vertices_For_NonAnimModel(const aiMesh* pAIMesh, _fmatrix TransformationMatrix)
{
	m_pVerticesPos = new _float3[m_iNumVertices];
	ZeroMemory(m_pVerticesPos, sizeof(_float3) * m_iNumVertices);
	m_iVertexStride = sizeof(VTXMESH);

	ZeroMemory(&m_BufferDesc, sizeof m_BufferDesc);

	/* 정점버퍼의 byte크기 */
	m_BufferDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
	m_BufferDesc.Usage = D3D11_USAGE_DEFAULT;
	m_BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	m_BufferDesc.CPUAccessFlags = 0;
	m_BufferDesc.MiscFlags = 0;
	m_BufferDesc.StructureByteStride = m_iVertexStride;

	m_pVertices = new VTXMESH[m_iNumVertices];
	ZeroMemory(m_pVertices, sizeof(VTXMESH) * m_iNumVertices);

	for (size_t i = 0; i < m_iNumVertices; i++)
	{
		memcpy(&m_pVertices[i].vPosition, &pAIMesh->mVertices[i], sizeof(_float3));
		XMStoreFloat3(&m_pVertices[i].vPosition, XMVector3TransformCoord(XMLoadFloat3(&m_pVertices[i].vPosition), TransformationMatrix));

		memcpy(&m_pVertices[i].vNormal, &pAIMesh->mNormals[i], sizeof(_float3));
		XMStoreFloat3(&m_pVertices[i].vNormal, XMVector3TransformNormal(XMLoadFloat3(&m_pVertices[i].vNormal), TransformationMatrix));

		memcpy(&m_pVertices[i].vTexcoord, &pAIMesh->mTextureCoords[0][i], sizeof(_float2));
		memcpy(&m_pVertices[i].vTangent, &pAIMesh->mTangents[i], sizeof(_float3));

		m_pVerticesPos[i] = m_pVertices[i].vPosition;
	}

	ZeroMemory(&m_InitialData, sizeof m_InitialData);
	m_InitialData.pSysMem = m_pVertices;

	if (FAILED(__super::Create_Buffer(&m_pVB)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMesh::Ready_Vertices_For_AnimModel(const aiMesh* pAIMesh, const vector<CBone*>& Bones)
{
	m_iVertexStride = sizeof(VTXANIMMESH);

	ZeroMemory(&m_BufferDesc, sizeof m_BufferDesc);

	/* 정점버퍼의 byte크기 */
	m_BufferDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
	m_BufferDesc.Usage = D3D11_USAGE_DEFAULT;
	m_BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	m_BufferDesc.CPUAccessFlags = 0;
	m_BufferDesc.MiscFlags = 0;
	m_BufferDesc.StructureByteStride = m_iVertexStride;

	m_pAnimVertices = new VTXANIMMESH[m_iNumVertices];
	ZeroMemory(m_pAnimVertices, sizeof(VTXANIMMESH) * m_iNumVertices);

	for (size_t i = 0; i < m_iNumVertices; i++)
	{
		memcpy(&m_pAnimVertices[i].vPosition, &pAIMesh->mVertices[i], sizeof(_float3));
		memcpy(&m_pAnimVertices[i].vNormal, &pAIMesh->mNormals[i], sizeof(_float3));
		memcpy(&m_pAnimVertices[i].vTexcoord, &pAIMesh->mTextureCoords[0][i], sizeof(_float2));
		memcpy(&m_pAnimVertices[i].vTangent, &pAIMesh->mTangents[i], sizeof(_float3));
	}

	m_iNumBones = pAIMesh->mNumBones;

	for (size_t i = 0; i < m_iNumBones; i++)
	{
		aiBone* pAIBone = pAIMesh->mBones[i];

		_float4x4 OffsetMatrix;
		memcpy(&OffsetMatrix, &pAIBone->mOffsetMatrix, sizeof(_float4x4));
		XMStoreFloat4x4(&OffsetMatrix, XMMatrixTranspose(XMLoadFloat4x4(&OffsetMatrix)));

		m_OffsetMatrices.push_back(OffsetMatrix);

		_int iBoneIndex = { -1 };

		auto iter = find_if(Bones.begin(), Bones.end(), [&](CBone* pBone)->_bool
			{
				++iBoneIndex;
				return pBone->Compare_Name(pAIBone->mName.data);
			});

		m_Bones.push_back(iBoneIndex);

		// 이 뼈는 몇개의 정점들에게 영향을 준다.
		_uint iNumWeights = pAIBone->mNumWeights;

		for (size_t j = 0; j < iNumWeights; j++)
		{
			if (0.0f == m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.x)
			{
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendIndices.x = i;
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.x = pAIBone->mWeights[j].mWeight;
			}
			else if (0.0f == m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.y)
			{
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendIndices.y = i;
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.y = pAIBone->mWeights[j].mWeight;

			}
			else if (0.0f == m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.z)
			{
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendIndices.z = i;
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.z = pAIBone->mWeights[j].mWeight;

			}
			else if (0.0f == m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.w)
			{
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendIndices.w = i;
				m_pAnimVertices[pAIBone->mWeights[j].mVertexId].vBlendWeights.w = pAIBone->mWeights[j].mWeight;

			}
		}
	}

	if (0 == m_iNumBones)
	{
		m_iNumBones = 1;

		_int iBoneIndex = { -1 };

		auto iter = find_if(Bones.begin(), Bones.end(), [&](CBone* pBone)->_bool
			{
				++iBoneIndex;
				return pBone->Compare_Name(m_szName);
			});

		m_Bones.push_back(iBoneIndex);

		_float4x4 OffsetMatrix;

		XMStoreFloat4x4(&OffsetMatrix, XMMatrixIdentity());

		m_OffsetMatrices.push_back(OffsetMatrix);
	}

	ZeroMemory(&m_InitialData, sizeof m_InitialData);
	m_InitialData.pSysMem = m_pAnimVertices;

	if (FAILED(__super::Create_Buffer(&m_pVB)))
		return E_FAIL;

	return S_OK;
}

CMesh* CMesh::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, CModel::TYPE eModelType, const aiMesh* pAIMesh, const vector<CBone*>& Bones, _fmatrix TransformMatrix)
{
	CMesh* pInstance = new CMesh(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype(eModelType, pAIMesh, Bones, TransformMatrix)))
	{
		MSG_BOX(TEXT("Failed To Created : CMesh"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CMesh* CMesh::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, CModel::TYPE eModelType, ifstream& fin)
{
	CMesh* pInstance = new CMesh(pDevice, pContext);

	if (CModel::TYPE_NONANIM == eModelType)
	{
		if (FAILED(pInstance->Initialize_Prototype_NonAnim(fin)))
		{
			MSG_BOX(TEXT("Failed To Created : NonAnim to CMesh"));

			Safe_Release(pInstance);
		}
	}
	else if(CModel::TYPE_ANIM == eModelType)
	{
		if (FAILED(pInstance->Initialize_Prototype_Anim(fin)))
		{
			MSG_BOX(TEXT("Failed To Created : Anim to CMesh"));

			Safe_Release(pInstance);
		}
	}

	return pInstance;
}

CMesh* CMesh::Clone(void* pArg)
{
	CMesh* pInstance = new CMesh(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CMesh"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMesh::Free()
{
	__super::Free();

	Safe_Delete_Array(m_pVertices);
	Safe_Delete_Array(m_pAnimVertices);
}
