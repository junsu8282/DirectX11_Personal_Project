#include "Model.h"
#include "Bone.h"
#include "Mesh.h"
#include "Channel.h"
#include "Shader.h"
#include "Texture.h"

CModel::CModel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent{ pDevice, pContext }
{
}

CModel::CModel(const CModel& rhs)
	: CComponent{ rhs }
	, m_iNumMeshes{ rhs.m_iNumMeshes }
	, m_Meshes{ rhs.m_Meshes }
	, m_iNumMaterials{ rhs.m_iNumMaterials }
	, m_Materials{ rhs.m_Materials }
	, m_TransformMatrix{ rhs.m_TransformMatrix }
	, m_iNumAnimations{ rhs.m_iNumAnimations }
	, m_iBeforeAnimIndex { rhs.m_iBeforeAnimIndex }
{
	for (auto& pPrototypeAnimation : rhs.m_Animations)
		m_Animations.push_back(pPrototypeAnimation->Clone());

	for (auto& pPrototypeBone : rhs.m_Bones)
		m_Bones.push_back(pPrototypeBone->Clone());

	for (auto& pMesh : m_Meshes)
		Safe_AddRef(pMesh);

	for (auto& Material : m_Materials)
	{
		for (size_t i = 0; i < AI_TEXTURE_TYPE_MAX; i++)
			Safe_AddRef(Material.MaterialTextures[i]);
	}
}

CBone* CModel::Get_BonePtr(const _char* pBoneName) const
{
	auto	iter = find_if(m_Bones.begin(), m_Bones.end(), [&](CBone* pBone)->_bool
		{
			return pBone->Compare_Name(pBoneName);
		});

	return *iter;
}

HRESULT CModel::Initialize_Prototype(TYPE eType, const string& strModelFilePath, _fmatrix TransformMatrix, _bool bBinaryCheck)
{
	if (false == bBinaryCheck)
	{
		m_eModelType = eType;

		_uint		iOption = { aiProcessPreset_TargetRealtime_Fast | aiProcess_ConvertToLeftHanded };

		iOption = eType == TYPE_NONANIM ? iOption | aiProcess_PreTransformVertices : iOption;

		// 파일 path 저장
		m_strModelFilePath = strModelFilePath;

		// 파일의 정보를 읽어서 aiScene안에 모든 데이터를 담아주게된다.
		m_pAIScene = m_Importer.ReadFile(strModelFilePath.c_str(), iOption);
		if (nullptr == m_pAIScene)
			return E_FAIL;

		XMStoreFloat4x4(&m_TransformMatrix, TransformMatrix);

		// 읽은 정보를 바탕으로해서 내가 사용하기 좋게 정리한다.
		if (FAILED(Ready_Bones(m_pAIScene->mRootNode)))
			return E_FAIL;

		// 모델을 구성하는 메쉬들을 생성한다
		// 모델 = 메쉬 + 메쉬 + ..
		if (FAILED(Ready_Meshes()))
			return E_FAIL;

		if (FAILED(Ready_Materials(strModelFilePath.c_str())))
			return E_FAIL;

		if (FAILED(Ready_Animations()))
			return E_FAIL;

		if (TYPE_NONANIM == m_eModelType)
		{
			if (FAILED(Save_NonAniModel()))
				return E_FAIL;
		}
		else if (TYPE_ANIM == m_eModelType)
		{
			if (FAILED(Save_AniModel()))
				return E_FAIL;
		}
	}
	else if (true == bBinaryCheck)
	{
		ifstream fin;

		fin.open(strModelFilePath, ios::in | ios::binary);

		if (!fin.is_open())
			return E_FAIL;

		if (TYPE_NONANIM == m_eModelType)
		{
			if (FAILED(Load_NonAniModel(fin)))
				return E_FAIL;
		}
		else if (TYPE_ANIM == m_eModelType)
		{
			if (FAILED(Load_AniModel(fin)))
				return E_FAIL;
		}

	}
	
	return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CModel::Bind_BoneMatrices(CShader* pShader, const _char* pConstantName, _uint iMeshIndex)
{
	ZeroMemory(m_MeshBoneMatrices, sizeof(_float4x4) * MAX_BONES);

	m_Meshes[iMeshIndex]->Refill_Matrices(m_Bones, m_MeshBoneMatrices);

	return pShader->Bind_Matrices(pConstantName, m_MeshBoneMatrices, MAX_BONES);
}

HRESULT CModel::Bind_ShaderResource(CShader* pShader, const _char* pConstantName, _uint iMeshIndex, aiTextureType eTextureType)
{
	if (iMeshIndex >= m_iNumMeshes)
		return E_FAIL;

	_uint iMeshMaterialIndex = { m_Meshes[iMeshIndex]->Get_MaterialIndex() };

	if (iMeshMaterialIndex >= m_iNumMaterials)
		return E_FAIL;

	if (nullptr != m_Materials[iMeshMaterialIndex].MaterialTextures[eTextureType])
		m_Materials[iMeshMaterialIndex].MaterialTextures[eTextureType]->Bind_ShaderResource(pShader, pConstantName);

	return S_OK;
}

HRESULT CModel::Play_Animation(_float fTimeDelta)
{
	// 현재 애니메이션에 맞는 뼈의 상태(m_TransformMatrix)를 갱신해준다
	m_Animations[m_iCurrentAnimIndex]->Invalidate_TransformationMatrix(fTimeDelta, m_Bones, m_isLoop);

	for (auto& pBone : m_Bones)
		pBone->Invalidate_CombinedTransformationMatrix(m_Bones, XMLoadFloat4x4(&m_TransformMatrix));

	return S_OK;
}

HRESULT CModel::Linear_Animation(_float fTimeDelta)
{
	if (true == m_bSwitch)
	{
		m_fRatio += fTimeDelta / m_fLinearTime;

		if (1.f > m_fRatio)
			m_Animations[m_iBeforeAnimIndex]->Change_Animation(m_Bones, (*m_Animations[m_iCurrentAnimIndex]->Get_Channel()), m_fRatio);
		else
		{
			m_bSwitch = false;
			m_Animations[m_iBeforeAnimIndex]->Initialize_Animation();
		}
	}
	else if (false == m_bSwitch)
	{
		m_Animations[m_iCurrentAnimIndex]->Invalidate_TransformationMatrix(fTimeDelta, m_Bones, m_isLoop);
		//m_iCurrentAnimIndex = m_iBeforeAnimIndex;
	}

	for (auto& pBone : m_Bones)
		pBone->Invalidate_CombinedTransformationMatrix(m_Bones, XMLoadFloat4x4(&m_TransformMatrix));

	return S_OK;
}

HRESULT CModel::Render(_uint iMeshIndex)
{
	m_Meshes[iMeshIndex]->Bind_Buffers();
	m_Meshes[iMeshIndex]->Render();

	return S_OK;
}

_bool CModel::Check_Picking(class CTransform* pTransform)
{
	_float3 vPickingPos(0.f, 0.f, 0.f);

	for (auto& pMesh : m_Meshes)
		vPickingPos = pMesh->Compute_Picking(pTransform);

	if (vPickingPos.y == 0.f)
		return false;
	else
		return true;
}

HRESULT CModel::Save_NonAniModel()
{
	_char			szDrive[MAX_PATH] = { "" };
	_char			szDirectory[MAX_PATH] = { "" };
	_char			szFileName[MAX_PATH] = { "" };

	_splitpath_s(m_strModelFilePath.c_str(), szDrive, MAX_PATH, szDirectory, MAX_PATH, szFileName, MAX_PATH, nullptr, 0);

	_char			szFullPath[MAX_PATH] = { "" };
	_char			szEXT[MAX_PATH] = { ".dat" };

	strcpy_s(szFullPath, szDrive);
	strcat_s(szFullPath, szDirectory);
	strcat_s(szFullPath, szFileName);
	strcat_s(szFullPath, szEXT);

	_tchar			szPerfectPath[MAX_PATH] = { L"" };

	MultiByteToWideChar(CP_ACP, 0, szFullPath, strlen(szFullPath), szPerfectPath, MAX_PATH);

	ofstream fout;

	fout.open(szFullPath, ios::out | ios::binary);

	if (!fout)
		return E_FAIL;

	if (fout.is_open()) 
	{
		fout.write(reinterpret_cast<const _char*>(&m_iNumMeshes), sizeof(_uint));

		for (auto pMesh : m_Meshes)
		{
			if (FAILED(pMesh->Save_Data_NonAniMesh(fout)))
				return E_FAIL;
		}

		fout.write(reinterpret_cast<const _char*>(&m_iNumMaterials), sizeof(_uint));

 		for (size_t i = 0; i < m_iNumMaterials; i++)
		{
			aiMaterial* pAIMaterial = m_pAIScene->mMaterials[i];

			MESH_MATERIAL			MeshMaterial{};
			_uint					iNumTextures = { 0 };

			for (size_t j = aiTextureType_DIFFUSE; j < AI_TEXTURE_TYPE_MAX; j++)
			{
				aiString		strTextureFilePath;


				if (FAILED(pAIMaterial->GetTexture(aiTextureType(j), 0, &strTextureFilePath)))
					continue;

				++iNumTextures;
			}

			fout.write(reinterpret_cast<const _char*>(&iNumTextures), sizeof(_uint));

			for (size_t j = aiTextureType_DIFFUSE; j < AI_TEXTURE_TYPE_MAX; j++)
			{
				aiString		strTextureFilePath;


				if (FAILED(pAIMaterial->GetTexture(aiTextureType(j), 0, &strTextureFilePath)))
					continue;

				_char			szDrive[MAX_PATH] = { "" };
				_char			szDirectory[MAX_PATH] = { "" };
				_splitpath_s(m_strModelFilePath.c_str(), szDrive, MAX_PATH, szDirectory, MAX_PATH, nullptr, 0, nullptr, 0);


				_char			szFileName[MAX_PATH] = { "" };
				_char			szEXT[MAX_PATH] = { "" };

				/* ..\Bin\Resources\Models\Fiona\ */
				_splitpath_s(strTextureFilePath.data, nullptr, 0, nullptr, 0, szFileName, MAX_PATH, szEXT, MAX_PATH);

				_char			szFullPath[MAX_PATH] = { "" };
				strcpy_s(szFullPath, szDrive);
				strcat_s(szFullPath, szDirectory);
				strcat_s(szFullPath, szFileName);
				strcat_s(szFullPath, szEXT);

				_tchar			szPerfectPath[MAX_PATH] = { L"" };

				MultiByteToWideChar(CP_ACP, 0, szFullPath, strlen(szFullPath), szPerfectPath, MAX_PATH);

				_uint iPerfectPathLength = wcslen(szPerfectPath) + 1;
				fout.write(reinterpret_cast<const _char*>(&j), sizeof(_uint));
				fout.write(reinterpret_cast<const _char*>(&iPerfectPathLength), sizeof(_uint));
				fout.write(reinterpret_cast<const _char*>(&szPerfectPath), sizeof(_tchar) * iPerfectPathLength);
			}

			//m_Materials.push_back(MeshMaterial);
		}
	}

	fout.close();

	return S_OK;
}

HRESULT CModel::Save_AniModel()
{
	_char			szDrive[MAX_PATH] = { "" };
	_char			szDirectory[MAX_PATH] = { "" };
	_char			szFileName[MAX_PATH] = { "" };

	_splitpath_s(m_strModelFilePath.c_str(), szDrive, MAX_PATH, szDirectory, MAX_PATH, szFileName, MAX_PATH, nullptr, 0);

	_char			szFullPath[MAX_PATH] = { "" };
	_char			szEXT[MAX_PATH] = { ".dat" };

	strcpy_s(szFullPath, szDrive);
	strcat_s(szFullPath, szDirectory);
	strcat_s(szFullPath, szFileName);
	strcat_s(szFullPath, szEXT);

	_tchar			szPerfectPath[MAX_PATH] = { L"" };

	MultiByteToWideChar(CP_ACP, 0, szFullPath, strlen(szFullPath), szPerfectPath, MAX_PATH);

	ofstream fout;

	fout.open(szFullPath, ios::out | ios::binary);

	if (!fout)
		return E_FAIL;

	if (fout.is_open())
	{
		fout.write(reinterpret_cast<const _char*>(&m_TransformMatrix), sizeof(_float4x4));

		_uint iNumBone = (_uint)m_Bones.size();
		fout.write(reinterpret_cast<const _char*>(&iNumBone), sizeof(_uint));

		for (auto pBone : m_Bones)
		{
			if(FAILED(pBone->Save_Data_Bone(fout)))
				return E_FAIL;
		}

		fout.write(reinterpret_cast<const _char*>(&m_iNumMeshes), sizeof(_uint));

		for (auto pMesh : m_Meshes)
		{
			if (FAILED(pMesh->Save_Data_AniMesh(fout)))
				return E_FAIL;
		}

		fout.write(reinterpret_cast<const _char*>(&m_iNumMaterials), sizeof(_uint));

		for (size_t i = 0; i < m_iNumMaterials; i++)
		{
			aiMaterial* pAIMaterial = m_pAIScene->mMaterials[i];

			MESH_MATERIAL			MeshMaterial{};
			_uint					iNumTextures = { 0 };

			for (size_t j = aiTextureType_DIFFUSE; j < AI_TEXTURE_TYPE_MAX; j++)
			{
				aiString		strTextureFilePath;


				if (FAILED(pAIMaterial->GetTexture(aiTextureType(j), 0, &strTextureFilePath)))
					continue;

				++iNumTextures;
			}

			fout.write(reinterpret_cast<const _char*>(&iNumTextures), sizeof(_uint));

			for (size_t j = aiTextureType_DIFFUSE; j < AI_TEXTURE_TYPE_MAX; j++)
			{
				aiString		strTextureFilePath;


				if (FAILED(pAIMaterial->GetTexture(aiTextureType(j), 0, &strTextureFilePath)))
					continue;

				_char			szDrive[MAX_PATH] = { "" };
				_char			szDirectory[MAX_PATH] = { "" };
				_splitpath_s(m_strModelFilePath.c_str(), szDrive, MAX_PATH, szDirectory, MAX_PATH, nullptr, 0, nullptr, 0);


				_char			szFileName[MAX_PATH] = { "" };
				_char			szEXT[MAX_PATH] = { "" };

				/* ..\Bin\Resources\Models\Fiona\ */
				_splitpath_s(strTextureFilePath.data, nullptr, 0, nullptr, 0, szFileName, MAX_PATH, szEXT, MAX_PATH);

				_char			szFullPath[MAX_PATH] = { "" };
				strcpy_s(szFullPath, szDrive);
				strcat_s(szFullPath, szDirectory);
				strcat_s(szFullPath, szFileName);
				strcat_s(szFullPath, szEXT);

				_tchar			szPerfectPath[MAX_PATH] = { L"" };

				MultiByteToWideChar(CP_ACP, 0, szFullPath, strlen(szFullPath), szPerfectPath, MAX_PATH);

				_uint iPerfectPathLength = (_uint)wcslen(szPerfectPath) + 1;
				fout.write(reinterpret_cast<const _char*>(&j), sizeof(_uint));
				fout.write(reinterpret_cast<const _char*>(&iPerfectPathLength), sizeof(_uint));
				fout.write(reinterpret_cast<const _char*>(&szPerfectPath), sizeof(_tchar) * iPerfectPathLength);
			}

			//m_Materials.push_back(MeshMaterial);
		}

		fout.write(reinterpret_cast<const _char*>(&m_iNumAnimations), sizeof(_uint));

		for (auto pAnimation : m_Animations)
		{
			if (FAILED(pAnimation->Save_Data_Animation(fout)))
				return E_FAIL;
		}
	}

	fout.close();

	return S_OK;
}

HRESULT CModel::Load_NonAniModel(ifstream& fin)
{
	fin.read(reinterpret_cast<_char*>(&m_iNumMeshes), sizeof(_uint));

	for (size_t i = 0; i < m_iNumMeshes; i++)
	{
		CMesh* pMesh = CMesh::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, fin);
		if (nullptr == pMesh)
			return E_FAIL;

		m_Meshes.push_back(pMesh);
	}

	fin.read(reinterpret_cast<_char*>(&m_iNumMaterials), sizeof(_uint));

	for (size_t i = 0; i < m_iNumMaterials; i++)
	{
		MESH_MATERIAL			MeshMaterial{};
		_uint					iNumTextures = { 0 };

		fin.read(reinterpret_cast<_char*>(&iNumTextures), sizeof(_uint));

		for (size_t j = 0; j < iNumTextures; j++)
		{
			_uint iMtrlTextureIndex = { 0 };
			_uint iPerfectPathLength = { 0 };
			_tchar szPerfectPath[MAX_PATH] = { L"" };

			fin.read(reinterpret_cast<_char*>(&iMtrlTextureIndex), sizeof(_uint));
			fin.read(reinterpret_cast<_char*>(&iPerfectPathLength), sizeof(_uint));
			fin.read(reinterpret_cast<_char*>(&szPerfectPath), sizeof(_tchar) * iPerfectPathLength);

			MeshMaterial.MaterialTextures[iMtrlTextureIndex] = CTexture::Create(m_pDevice, m_pContext, szPerfectPath);
			if (nullptr == MeshMaterial.MaterialTextures[iMtrlTextureIndex])
				return E_FAIL;
		}
		m_Materials.push_back(MeshMaterial);
	}

	return S_OK;
}

HRESULT CModel::Load_AniModel(ifstream& fin)
{
	return S_OK;
}

HRESULT CModel::Ready_Meshes()
{
	m_iNumMeshes = m_pAIScene->mNumMeshes;

	for (size_t i = 0; i < m_iNumMeshes; i++)
	{
		CMesh* pMesh = CMesh::Create(m_pDevice, m_pContext, m_eModelType, m_pAIScene->mMeshes[i], m_Bones, XMLoadFloat4x4(&m_TransformMatrix));
		if (nullptr == pMesh)
			return E_FAIL;

		m_Meshes.push_back(pMesh);
	}

	return S_OK;
}

HRESULT CModel::Ready_Materials(const _char* pModelFilePath)
{
	m_iNumMaterials = m_pAIScene->mNumMaterials;

	for (size_t i = 0; i < m_iNumMaterials; i++)
	{
		aiMaterial* pAIMaterial = m_pAIScene->mMaterials[i];

		MESH_MATERIAL			MeshMaterial{};

		for (size_t j = aiTextureType_DIFFUSE; j < AI_TEXTURE_TYPE_MAX; j++)
		{
			aiString		strTextureFilePath;

			if (FAILED(pAIMaterial->GetTexture(aiTextureType(j), 0, &strTextureFilePath)))
				continue;

			_char			szDrive[MAX_PATH] = { "" };
			_char			szDirectory[MAX_PATH] = { "" };
			_splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDirectory, MAX_PATH, nullptr, 0, nullptr, 0);


			_char			szFileName[MAX_PATH] = { "" };
			_char			szEXT[MAX_PATH] = { "" };

			/* ..\Bin\Resources\Models\Fiona\ */
			_splitpath_s(strTextureFilePath.data, nullptr, 0, nullptr, 0, szFileName, MAX_PATH, szEXT, MAX_PATH);

			_char			szFullPath[MAX_PATH] = { "" };
			strcpy_s(szFullPath, szDrive);
			strcat_s(szFullPath, szDirectory);
			strcat_s(szFullPath, szFileName);
			strcat_s(szFullPath, szEXT);

			_tchar			szPerfectPath[MAX_PATH] = { L"" };

			MultiByteToWideChar(CP_ACP, 0, szFullPath, strlen(szFullPath), szPerfectPath, MAX_PATH);

			MeshMaterial.MaterialTextures[j] = CTexture::Create(m_pDevice, m_pContext, szPerfectPath);
			if (nullptr == MeshMaterial.MaterialTextures[j])
				return E_FAIL;
		}

		m_Materials.push_back(MeshMaterial);

	}

	return S_OK;
}

HRESULT CModel::Ready_Bones(aiNode* pAINode, _int iParentIndex)
{
	CBone* pBone = CBone::Create(pAINode, iParentIndex);
	if (nullptr == pBone)
		return E_FAIL;

	m_Bones.push_back(pBone);

	_int iParent = (_int)m_Bones.size() - 1;

	for (size_t i = 0; i < pAINode->mNumChildren; i++)
		Ready_Bones(pAINode->mChildren[i], iParent);

	return S_OK;
}

HRESULT CModel::Ready_Animations()
{
	m_iNumAnimations = m_pAIScene->mNumAnimations;

	for (size_t i = 0; i < m_iNumAnimations; i++)
	{
		CAnimation* pAnimation = CAnimation::Create(m_pAIScene->mAnimations[i], m_Bones);
		if (nullptr == pAnimation)
			return E_FAIL;

		m_Animations.push_back(pAnimation);
	}

	return S_OK;
}

CModel* CModel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, TYPE eType, const string& strModelFilePath, _fmatrix TransformMatrix, _bool bBinaryCheck)
{
	CModel* pInstance = new CModel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype(eType, strModelFilePath, TransformMatrix, bBinaryCheck)))
	{
		MSG_BOX(TEXT("Failed To Created : CModel"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CModel::Clone(void* pArg)
{
	CModel* pInstance = new CModel(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CModel"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CModel::Free()
{
	__super::Free();

	//------------------------------------------
	for (auto& pAnimation : m_Animations)
		Safe_Release(pAnimation);

	m_Animations.clear();

	for (auto& pBone : m_Bones)
		Safe_Release(pBone);

	m_Bones.clear();

	//------------------------------------------
	for (auto& Material : m_Materials)
	{
		for (size_t i = 0; i < AI_TEXTURE_TYPE_MAX; i++)
		{
			Safe_Release(Material.MaterialTextures[i]);
		}
	}

	m_Materials.clear();

	//------------------------------------------
	for (auto& pMesh : m_Meshes)
		Safe_Release(pMesh);

	m_Meshes.clear();

	m_Importer.FreeScene();
}
