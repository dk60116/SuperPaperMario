#include "Animation.h"


CAnimation::CAnimation()
{
}

void CAnimation::Free()
{
	for (auto it = m_mTextureList.begin(); it != m_mTextureList.end(); ++it)
		Safe_Release((*it).second);

	m_mTextureList.clear();
}

_float CAnimation::Get_FullTime()
{
	float result = m_bIsPlaying ? m_sOptions.startDuration + m_sOptions.endDuration + m_sOptions.interval : 0.f;

	return result;
}

CAnimation* CAnimation::Create()
{
	return new CAnimation();
}

HRESULT CAnimation::InitAnimation(const wstring name, CModularCreature* pModule, tagAnimationDesc options)
{
	m_strName = name;
	m_pModuleCreature = pModule;
	m_mTextureList = options.texture;
	m_sOptions = options;

	return S_OK;
}

void CAnimation::Update(_float fTimeDelta)
{
	if (m_bStarting)
		m_fElapsed += fTimeDelta;

	if (m_fElapsed >= m_sOptions.startDuration)
		ReturnTransform(fTimeDelta);
}

void CAnimation::Play()
{
	auto list = m_pModuleCreature->Get_ModuleList();

	for (auto* pModule : list)
	{
		if (!pModule->Get_AbleAnimation())
			return;

		_int partIndex = pModule->Get_PartIndex();

		pModule->Change_Texture(m_sOptions.texture[partIndex]);

		auto itDuration = m_sOptions.duration.find(partIndex);
		auto itStartPos = m_sOptions.startPos.find(partIndex);
		auto itEndPos = m_sOptions.endPos.find(partIndex);

		auto itStartRot = m_sOptions.startRotZ.find(partIndex);
		auto itEndRot = m_sOptions.endRotZ.find(partIndex);

		if (itStartPos != m_sOptions.startPos.end() && itEndPos != m_sOptions.endPos.end())
		{
			_float z = pModule->Get_Transform()->Get_State(STATE::LOCALPOS).z;

			_float rX = pModule->Get_Transform()->Get_State(STATE::LOCALANGLE).x;
			_float rY = pModule->Get_Transform()->Get_State(STATE::LOCALANGLE).y;

			_float3 startPos = _float3(itStartPos->second.x, itStartPos->second.y, z) + m_sOptions.vOffset;
			_float3 endPos = _float3(itEndPos->second.x, itEndPos->second.y, z) + m_sOptions.vOffset;

			_float3 startRot = _float3(rX, rY, itStartRot->second);
			_float3 endRot = _float3(rX, rY, itEndRot->second);

			pModule->Get_Transform()->Set_State(STATE::LOCALPOS, startPos);
			pModule->Get_Transform()->Do_Move_Local(endPos, itDuration->second);

			pModule->Get_Transform()->Set_State(STATE::LOCALANGLE, startRot);
			pModule->Get_Transform()->Do_Turn_Local(endRot, itDuration->second);
		}
	}

	m_bIsPlaying = true;
	m_bStarting = true;
	m_fElapsed = 0.f;
}

void CAnimation::Stop()
{
	m_bIsPlaying = false;
	m_fElapsed = 0.f;

	auto list = m_pModuleCreature->Get_ModuleList();

	for (auto* pModule : list)
	{
		_int partIndex = pModule->Get_PartIndex();

		auto itStartPos = m_sOptions.startPos.find(partIndex);

		auto itStartRot = m_sOptions.startRotZ.find(partIndex);
 
		if (itStartPos != m_sOptions.startPos.end())
		{
			_float z = pModule->Get_Transform()->Get_State(STATE::LOCALPOS).z;

			_float rX = pModule->Get_Transform()->Get_State(STATE::LOCALANGLE).x;
			_float rY = pModule->Get_Transform()->Get_State(STATE::LOCALANGLE).y;

			_float3 startPos = _float3(itStartPos->second.x, itStartPos->second.y, z) + m_sOptions.vOffset;
			_float3 startRot = _float3(rX, rY, itStartRot->second);

			pModule->Get_Transform()->Set_State(STATE::LOCALPOS, startPos);
			pModule->Get_Transform()->Set_State(STATE::LOCALANGLE, startRot);
		}
	}
}

void CAnimation::ReturnTransform(_float fTimeDelta)
{
	m_bStarting = false;
	m_fElapsed = 0.f;

	auto list = m_pModuleCreature->Get_ModuleList();

	for (auto* pModule : list)
	{
		if (!pModule->Get_AbleAnimation())
			return;

		_int partIndex = pModule->Get_PartIndex();

		auto itStartPos = m_sOptions.startPos.find(partIndex);
		auto itStartRot = m_sOptions.startRotZ.find(partIndex);

		if (itStartPos != m_sOptions.startPos.end())
		{
			_float z = pModule->Get_Transform()->Get_State(STATE::LOCALPOS).z;

			_float rX = pModule->Get_Transform()->Get_State(STATE::LOCALANGLE).x;
			_float rY = pModule->Get_Transform()->Get_State(STATE::LOCALANGLE).y;

			_float3 startPos = _float3(itStartPos->second.x, itStartPos->second.y, z) + m_sOptions.vOffset;
			_float3 startRot = _float3(rX, rY, itStartRot->second);

			pModule->Get_Transform()->Do_Move_Local(startPos, m_sOptions.endDuration);
			pModule->Get_Transform()->Do_Turn_Local(startRot, m_sOptions.endDuration);
		}
	}
}

void CAnimation::EditAnimationDescription(ANIMATIONDESC& _target, _int part, _float duration, _float2 startPos, _float2 endPos, _float startRot, _float endRot)
{
	_target.duration[part] = duration;
	_target.startPos[part] = startPos;
	_target.endPos[part] = endPos;
	_target.startRotZ[part] = startRot;
	_target.endRotZ[part] = endRot;
}
