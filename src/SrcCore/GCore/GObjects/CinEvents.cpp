// CinEvents.cpp -- The events a streamed cinematic's event file can hold, and what each does when it fires.
#include "CinEvents.h"
#include "IStreamedCinematicManager.h"
#include "IFXHandleManager.h"
#include "ICharacter.h"
#include "ICinematicsPlayer.h"
#include "IPickup.h"
#include "CharacterInventory.h"
#include "Types_Instance.h"
#include "../GO.h"
#include "EGInterface.h"
#include "EGlobalInterfaceTexture.h"
#include "StdFileName.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/StdGlobal/EGlobalMeshRenderTypes.h"
#include "../CinematicSubtitle.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "TXMLPropertyFormatter.h"
#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"









void TCinEvent_EnableAutoMeshLoading::Init(IStreamedCinematicManager* pCine)
{
	pCine->m_attemptToLoadUnspecifiedMeshes = m_enable;
}


void TCinEvent_EnableAutoMeshLoading::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("Enable", m_enable);
}





void TCinEvent_TickEvent::FrameTick(int tick, IStreamedCinematicManager* pCine)
{
	if (tick == m_tick)
		Event_Trigger(pCine);
}



void TCinEvent_TickEvent::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("Frame", m_tick);
}



void TCinEvent_LoadMesh::Init(IStreamedCinematicManager* pCine)
{
	if (!m_className.IsEmpty())
		pCine->LoadMesh(TIDString(m_meshName), *m_className, 0, 0, m_DialogueId, false, m_renderLinks, m_startGhosted, m_startAnimGhosted, m_endGhosted, m_disableFromStreaming);
	else
		pCine->LoadMesh(TIDString(m_meshName), *m_meshPath, *m_subMesh, *m_textureSuffix, m_DialogueId, true, m_renderLinks, m_startGhosted, m_startAnimGhosted, m_endGhosted, m_disableFromStreaming);

	m_meshName.Empty();
	m_meshPath.Empty();
	m_className.Empty();
	m_subMesh.Empty();
	m_textureSuffix.Empty();
}



void TCinEvent_LoadMesh::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("File", m_meshPath);
	formatter.XML_Attr("SubMesh", m_subMesh);
	formatter.XML_Attr("TextureSuffix", m_textureSuffix);
	formatter.XML_Attr("ClassName", m_className);
	formatter.XML_Attr("StartGhosted", m_startGhosted);
	formatter.XML_Attr("StartAnimGhosted", m_startAnimGhosted);
	formatter.XML_Attr("EndGhosted", m_endGhosted);
	formatter.XML_Attr("DisableStreaming", m_disableFromStreaming);
	formatter.XML_Attr("DialogueId", m_DialogueId);
	formatter.XML_ElementList("CinMeshRenderLink", m_renderLinks);
}



void TCinEvent_LinkInstance::Init(IStreamedCinematicManager* pCine)
{
	if (!m_instanceName.IsEmpty())
	{
		if (IObject* pObject = TGO::GetObjectByName(TIDString(m_instanceName)))
		{
			pObject->managerFlags |= 0x1000000;
			if (!m_DialogueId.IsEmpty())
				pObject->m_SpeakerTag = m_DialogueId;
		}

		pCine->ReserveMeshInstance(TIDString(m_meshName));
	}
}



void TCinEvent_LinkInstance::Event_StartPlaying(IStreamedCinematicManager* pCine)
{
	if (!m_instanceName.IsEmpty())
	{
		IObject* pObject = TGO::GetObjectByName(TIDString(m_instanceName));
		if (pObject)
		{
			pCine->AssignMeshInstance(TIDString(m_meshName), pObject, m_endGhosted);
		}
	}




}



void TCinEvent_LinkInstance::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("InstanceName", m_instanceName);
	formatter.XML_Attr("EndGhosted", m_endGhosted);
	formatter.XML_Attr("DialogueId", m_DialogueId);
}



void TCinEvent_LoadFX::Init(IStreamedCinematicManager* pCine)
{
	if (!m_fxID.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_fxID);
}



void TCinEvent_LoadFX::Event_StartPlaying(IStreamedCinematicManager* pCine)
{
	if (!m_fxID.IsEmpty())
	{
		m_pFX = IFXHandleManager::SpawnHandle(m_fxID, pCine);
		pCine->LoadFX(TIDString(m_meshName), m_pFX, *m_refID, m_offset, m_rotation, m_attachmentName);
	}
}



void TCinEvent_LoadFX::Event_StopPlaying(IStreamedCinematicManager* pCine)
{
	if (m_autoUntrigger && m_pFX)
	{
		m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));
		IFXHandleManager::ReleaseHandle(m_pFX, false);
	}
}



void TCinEvent_LoadFX::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("ID", m_fxID);
	formatter.XML_Attr("RefID", m_refID);
	formatter.XML_Attr("OffsetX", m_offset.x);
	formatter.XML_Attr("OffsetY", m_offset.y);
	formatter.XML_Attr("OffsetZ", m_offset.z);
	formatter.XML_Attr("RotX", m_rotation.x);
	formatter.XML_Attr("RotY", m_rotation.y);
	formatter.XML_Attr("RotZ", m_rotation.z);
	formatter.XML_Attr("AttachmentName", m_attachmentName);
	formatter.XML_Attr("AutoUnTrigger", m_autoUntrigger);
}



void TCinEvent_ControlWeapon::Init(IStreamedCinematicManager* pCine)
{
	pCine->ReserveMeshInstance(TIDString(m_meshName));
}



void TCinEvent_ControlWeapon::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("OwnerName", m_ownerName);
}



void TCinEvent_ControlWeapon::Event_StartPlaying(IStreamedCinematicManager* pCine)
{
	IObject* pObject = TGO::GetObjectByName(TIDString(m_ownerName));
	if (!pObject)
		if (TStreamedCinematicObject* pCinObject = pCine->FindObject(TIDString(m_ownerName)))
			pObject = pCinObject->m_pObject;

	if (pObject)
	{
		if (pObject->Disabled())
			return;



		if (rtti_cast<ICinematicsPlayer>(pObject))
			pObject = TGO::GetPlayer();

		if (ICharacter* pCharacter = rtti_cast<ICharacter>(pObject))
		{

			if (pCharacter->Ghosted())
				pCharacter->UnGhost();
			if (pCharacter->Inventory())
			{
				if (IPickup* pWeapon = pCharacter->Inventory()->HeldItem())
				{
					if (pCine->AssignMeshInstance(TIDString(m_meshName), pWeapon, true))
					{
						pWeapon->m_moveMode = 0;
						pWeapon->m_fTickDuringStreamedCinematic = true;
					}
				}
			}
		}
	}








}



void TCinEvent_ControlWeapon::Event_StopPlaying(IStreamedCinematicManager* pCine)
{
	if (TStreamedCinematicObject* pObject = pCine->FindObject(TIDString(m_meshName)))
	{
		if (IPickup* pWeapon = rtti_cast<IPickup>(pObject->m_pObject))
		{
			pWeapon->m_moveMode = 2;
			pWeapon->UnGhost();
		}
	}
}



void TCinEvent_GhostObject::Event_Trigger(IStreamedCinematicManager* pCine)
{
	pCine->HideObject(TIDString(m_meshName), m_hide);
}



void TCinEvent_GhostObject::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("Hide", m_hide);
}



void TCinEvent_HideMaterial::Event_Trigger(IStreamedCinematicManager* pCine)
{
	if (m_materialName.IsEmpty())
		return;
	if (TStreamedCinematicObject* pObject = pCine->FindObject(TIDString(m_meshName)))
	{
		if (pObject->m_pObject)
		{
			if (TGMMesh* pMesh = pObject->m_pObject->Mesh())
			{
				if (pMesh->m_IF)
					pMesh->m_IF->MaterialSetVis(*m_materialName, !m_hide);
			}
		}
	}
}



void TCinEvent_HideMaterial::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("MaterialName", m_materialName);
	formatter.XML_Attr("Hide", m_hide);
}



void TCinEvent_PlaySound::Init(IStreamedCinematicManager* pCine)
{
	if (!m_soundFile.IsEmpty())
	{
		m_pSoundSet = new TSoundSet;
		m_pSoundSet->m_baseFilename = m_soundFile;
		m_pSoundSet->m_defPitch = m_pitch;
		m_pSoundSet->m_defVolume = m_volume;
		m_pSoundSet->m_defRange = m_range;
		if (!m_pSoundSet->Init(TGO::GetCamera()->GetID(), 0))
		{

			delete m_pSoundSet;
			m_pSoundSet = 0;
		}
	}
}



void TCinEvent_PlaySound::Event_Trigger(IStreamedCinematicManager* pCine)
{
	if (m_pSoundSet)
	{


		m_pSoundSet->PlaySound(-1, 1, 1, 100.0f, 1.0f, false, 0);
	}
}



void TCinEvent_PlaySound::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);
	formatter.XML_Attr("File", m_soundFile);
	formatter.XML_Attr("Volume", m_volume);
	formatter.XML_Attr("Pitch", m_pitch);
	formatter.XML_Attr("Range", m_range);
}



void TCinEvent_TriggerFX::Init(IStreamedCinematicManager* pCine)
{
	for (int i = 0; PARTICLE_EVENT_NAMES[i]; ++i)
	{
		if (StrICmp(PARTICLE_EVENT_NAMES[i], *m_eventName) == 0)
		{
			m_event = static_cast<EParticleEventMsg>(i);
			break;
		}
	}
}



void TCinEvent_TriggerFX::Event_Trigger(IStreamedCinematicManager* pCine)
{
	pCine->TriggerFX(TIDString(m_meshName), *m_refID, m_event);
}



void TCinEvent_TriggerFX::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("RefID", m_refID);
	formatter.XML_Attr("Event", m_eventName);
}

TCinEvent_TriggerText::TCinEvent_TriggerText()
	: m_xCordinate(0.0f), m_yCordinate(0.0f), m_duration(5.0f), m_fadeInTime(0.0f), m_fadeOutTime(0.0f), m_color(255, 255, 255, 255), m_bCenterJustify(false), m_fontID(0)




{
}






void TCinEvent_TriggerText::Init(IStreamedCinematicManager*) {}



void TCinEvent_TriggerText::Event_Trigger(IStreamedCinematicManager* pCine)
{
	TCinematicText* pText = new TCinematicText(m_fontID, m_xCordinate, m_yCordinate, m_textTag, m_duration, m_fadeInTime, m_fadeOutTime, m_color, m_bCenterJustify);

	if (pCine->m_p2DItemManager) pCine->m_p2DItemManager->AddCinematic2DItem(pText);
}



void TCinEvent_TriggerText::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);

	formatter.XML_Attr("FontID", m_fontID);
	formatter.XML_Attr("X", m_xCordinate);
	formatter.XML_Attr("Y", m_yCordinate);
	formatter.XML_Attr("Duration", m_duration);
	formatter.XML_Attr("FadeInTime", m_fadeInTime);
	formatter.XML_Attr("FadeOutTime", m_fadeOutTime);
	formatter.XML_Attr("TextTag", m_textTag);
	formatter.XML_Attr("Red", m_color.r);
	formatter.XML_Attr("Blue", m_color.b);
	formatter.XML_Attr("Green", m_color.g);
	formatter.XML_Attr("Alpha", m_color.a);
	formatter.XML_Attr("CenterJustify", m_bCenterJustify);
}

TCinEvent_TriggerImage::TCinEvent_TriggerImage()
	: m_xCordinate(0.0f), m_yCordinate(0.0f), m_width(0.0f), m_height(0.0f), m_duration(5.0f), m_fadeInTime(0.0f), m_fadeOutTime(0.0f)



{
}



void TCinEvent_TriggerImage::Init(IStreamedCinematicManager* pCine)
{
	int textureWidth;
	int textureHeight;
	TFileName fileName(m_filename, CaseType(1));




	m_textureHandle = StdGetInterface()->base.pIF->pTexture->Cache(fileName, &textureWidth, &textureHeight, true, false, true);


	if (m_width == 0.0f)
		m_width = textureWidth;


	if (m_height == 0.0f)
		m_height = textureHeight;

	TVector2_i res;

	TGORender::GetResolution(&res.x, &res.y);





	TVector2 size(textureWidth, textureHeight);
	TVector2 scale((1.0f / 640.0f) * res.x, (1.0f / 480.0f) * res.y);


	size.x *= scale.x; size.y *= scale.y;
	textureWidth = int(size.x);
	textureHeight = int(size.y);
	TVector2 pos;
	pos.x = m_xCordinate;
	pos.y = m_yCordinate;
	pos.x *= scale.x; pos.y *= scale.y;
	m_xCordinate = pos.x;
	m_yCordinate = pos.y;



}



void TCinEvent_TriggerImage::Event_Trigger(IStreamedCinematicManager* pCine)
{
	TCinematicTexture* pTexture = new TCinematicTexture(m_textureHandle, m_xCordinate, m_yCordinate, m_height, m_width, m_duration, m_fadeInTime, m_fadeOutTime);

	if (pCine->m_p2DItemManager) pCine->m_p2DItemManager->AddCinematic2DItem(pTexture);
}



void TCinEvent_TriggerImage::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);

	formatter.XML_Attr("X", m_xCordinate);
	formatter.XML_Attr("Y", m_yCordinate);
	formatter.XML_Attr("Height", m_height);
	formatter.XML_Attr("Width", m_width);
	formatter.XML_Attr("Duration", m_duration);
	formatter.XML_Attr("FadeInTime", m_fadeInTime);
	formatter.XML_Attr("FadeOutTime", m_fadeOutTime);
	formatter.XML_Attr("FileName", m_filename);
}






void TCinEvent_TriggerIObject::Event_Trigger(IStreamedCinematicManager* pCine)
{
	IObject* pObject = TGO::GetObject(m_id);
	if (pObject)
	{
		if (m_bTrigger)
			pObject->Trigger();
		else
			pObject->UnTrigger();
	}
}



void TCinEvent_TriggerIObject::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);

	formatter.XML_Attr("ObjectID", m_id);
	formatter.XML_Attr("Trigger", m_bTrigger);
}













TCinEvent_GhostLevelObject::TCinEvent_GhostLevelObject() : m_GhostObject(true), m_EndGhosted(false)
{


}





void TCinEvent_GhostLevelObject::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);

	formatter.XML_Attr("GhostObject", m_GhostObject);
	formatter.XML_Attr("EndGhosted", m_EndGhosted);
	formatter.XML_Attr("ObjectName", m_ObjectName);
}





void TCinEvent_GhostLevelObject::Event_Trigger(IStreamedCinematicManager* pCine)
{
	IObject* pObject = TGO::GetObjectByName(m_ObjectName);
	if (!pObject)
		return;

	if (m_GhostObject)
		pObject->Ghost();
	else
		pObject->UnGhost();
}





void TCinEvent_GhostLevelObject::Event_StopPlaying(IStreamedCinematicManager* pCine)
{
	IObject* pObject = TGO::GetObjectByName(m_ObjectName);
	if (!pObject)
		return;

	if (m_EndGhosted)
		pObject->Ghost();
	else
		pObject->UnGhost();
}


TCinEvent_AttachToBone::TCinEvent_AttachToBone() : m_offset(0.0f, 0.0f, 0.0f), m_rotation(0.0f, 0.0f, 0.0f), m_enable(true)
{
}

void TCinEvent_AttachToBone::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TCinEvent_TickEvent::XML_Serialize(formatter);
	formatter.XML_Attr("Enable", m_enable);
	formatter.XML_Attr("InstanceName", m_instanceName);
	formatter.XML_Attr("MeshName", m_cinObjectName);
	formatter.XML_Attr("BoneName", m_boneName);
	formatter.XML_Attr("OffsetX", m_offset.x);
	formatter.XML_Attr("OffsetY", m_offset.y);
	formatter.XML_Attr("OffsetZ", m_offset.z);
	formatter.XML_Attr("RotX", m_rotation.x);
	formatter.XML_Attr("RotY", m_rotation.y);
	formatter.XML_Attr("RotZ", m_rotation.z);
}

void TCinEvent_AttachToBone::Event_Trigger(IStreamedCinematicManager* pCine)
{
	if (m_enable)
	{
		IObject* pObject = TGO::GetObjectByName(TIDString(m_instanceName));
		if (!pObject)
			return;

		m_binding = TGObjectBind(pObject->GetID(), TIDString(m_boneName), m_offset);
	}

	if (TStreamedCinematicObject* pCinObject = pCine->FindObject(TIDString(m_cinObjectName)))

		pCinObject->m_boneAttach = m_enable ? this : 0;


}
