#ifndef CINEVENTS_H
#define CINEVENTS_H

#include "CinEventManager.h"
#include "StdString.h"
#include "StdIDString.h"
#include "StdMathVector.h"
#include "StdColor.h"
#include "IFXGroup.h"
#include "TFXStripInstance.h"
class TFXHandle; class TSoundSet;

// TCinMeshRenderLink -- A sub-mesh of a cinematic mesh drawn through its own render link.
class TCinMeshRenderLink
{
public:
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	TString m_subMeshName;
};

// The XML element name each event is read under.
#define CINEVENT_XML_NAME(Name) virtual const char* XML_GetInstName() const { return "CinEvent_" #Name; } static const char* XML_GetName() { return "CinEvent_" #Name; }





// TCinEvent_EnableAutoMeshLoading -- Turns the streaming system's automatic mesh loading on or off.
class TCinEvent_EnableAutoMeshLoading : public TCinEventNode
{
public:
	PROPERTY_RTTI(TCinEvent_EnableAutoMeshLoading, TCinEventNode)
	CINEVENT_XML_NAME(LoadDefaultMeshes)

	TCinEvent_EnableAutoMeshLoading() : m_enable(true) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	bool m_enable;
};


// TCinEvent_LoadMesh -- Loads a mesh for the cinematic, ghosted or shown at the start and the end.
class TCinEvent_LoadMesh : public TCinEventNode
{
public:
	PROPERTY_RTTI(TCinEvent_LoadMesh, TCinEventNode)
	CINEVENT_XML_NAME(LoadMesh)

	TCinEvent_LoadMesh() : m_startGhosted(false), m_startAnimGhosted(false), m_endGhosted(true), m_disableFromStreaming(false) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	bool m_startGhosted;
	bool m_startAnimGhosted;
	bool m_endGhosted;
	bool m_disableFromStreaming;
	TString m_meshName;
	TString m_meshPath;
	TString m_subMesh;
	TString m_textureSuffix;
	TString m_className;
	TString m_DialogueId;
	TArray<TCinMeshRenderLink> m_renderLinks;
};


// TCinEvent_LinkInstance -- Links a level instance to one of the cinematic's meshes.
class TCinEvent_LinkInstance : public TCinEventNode
{
public:
	PROPERTY_RTTI(TCinEvent_LinkInstance, TCinEventNode)
	CINEVENT_XML_NAME(LinkInstance)

	TCinEvent_LinkInstance() : m_endGhosted(false) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	TString m_meshName;
	TString m_instanceName;
	bool m_endGhosted;
	TString m_DialogueId;
};


// TCinEvent_LoadFX -- Spawns an effect attached to a cinematic mesh for the length of the cinematic.
class TCinEvent_LoadFX : public TCinEventNode
{
public:
	PROPERTY_RTTI(TCinEvent_LoadFX, TCinEventNode)
	CINEVENT_XML_NAME(LoadFX)

	TCinEvent_LoadFX() : m_offset(0.0f, 0.0f, 0.0f), m_rotation(0.0f, 0.0f, 0.0f), m_autoUntrigger(true) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine);
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	TString m_meshName;
	TIDString m_fxID;
	TString m_refID;
	TIDString m_attachmentName;
	TVector m_offset;
	TVector m_rotation;
	bool m_autoUntrigger;
	TFXHandle* m_pFX;
};




// TCinEvent_ControlWeapon -- Hands a character's weapon to a cinematic mesh while the cinematic plays.
class TCinEvent_ControlWeapon : public TCinEventNode
{
public:
	PROPERTY_RTTI(TCinEvent_ControlWeapon, TCinEventNode)
	CINEVENT_XML_NAME(ControlWeapon)

	TCinEvent_ControlWeapon() {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine);
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);

	TString m_meshName;
	TString m_ownerName;
};







// TCinEvent_TickEvent -- An event that fires on one frame of the cinematic.
class TCinEvent_TickEvent : public TCinEventNode
{
public:
	PROPERTY_RTTI(TCinEvent_TickEvent, TCinEventNode)
	TCinEvent_TickEvent() : m_tick(0) {}
	virtual void FrameTick(int tick, IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	int m_tick;
};







// TCinEvent_GhostObject -- Hides or shows a cinematic mesh.
class TCinEvent_GhostObject : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_GhostObject, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(GhostObject)

	TCinEvent_GhostObject() : m_hide(false) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	bool m_hide;
	TString m_meshName;
};


// TCinEvent_HideMaterial -- Hides or shows one material of a cinematic mesh.
class TCinEvent_HideMaterial : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_HideMaterial, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(HideMaterial)

	TCinEvent_HideMaterial() : m_hide(false) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	bool m_hide;
	TString m_meshName;
	TString m_materialName;
};




// TCinEvent_PlaySound -- Plays a sound set.
class TCinEvent_PlaySound : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_PlaySound, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(PlaySound)

	TCinEvent_PlaySound() : m_volume(80.0f), m_pitch(1.0f), m_range(1000.0f), m_pSoundSet(0) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	float m_volume;
	float m_pitch;
	float m_range;
	TString m_soundFile;
	TSoundSet* m_pSoundSet;
};



// TCinEvent_TriggerFX -- Sends an event to an effect loaded by a LoadFX event.
class TCinEvent_TriggerFX : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_TriggerFX, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerFX)

	TCinEvent_TriggerFX() {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	TString m_meshName;
	TString m_refID;
	TString m_eventName;
	EParticleEventMsg m_event;
};




// TCinEvent_TriggerText -- Shows a line of text on screen.
class TCinEvent_TriggerText : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_TriggerText, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerText)
	TCinEvent_TriggerText();
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	float m_xCordinate;
	float m_yCordinate;
	float m_duration;
	float m_fadeInTime;
	float m_fadeOutTime;
	TColor m_color;
	bool m_bCenterJustify;
	int m_fontID;
	TIDString m_textTag;
};








// TCinEvent_TriggerImage -- Shows an image on screen.
class TCinEvent_TriggerImage : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_TriggerImage, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerImage)
	TCinEvent_TriggerImage();
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	float m_xCordinate;
	float m_yCordinate;
	float m_width;
	float m_height;
	float m_duration;
	float m_fadeInTime;
	float m_fadeOutTime;
	TString m_filename;
	void* m_textureHandle;
};





// TCinEvent_TriggerIObject -- Triggers or untriggers a level object.
class TCinEvent_TriggerIObject : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_TriggerIObject, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerIObject)
	TCinEvent_TriggerIObject() : m_id(0), m_bTrigger(true) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	int m_id;
	bool m_bTrigger;
};







// TCinEvent_GhostLevelObject -- Hides or shows a level object, and optionally leaves it so at the end.
class TCinEvent_GhostLevelObject : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_GhostLevelObject, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(GhostLevelObject)
	TCinEvent_GhostLevelObject();
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);

	bool m_GhostObject;
	bool m_EndGhosted;
	TString m_ObjectName;
};



// TCinEvent_AttachToBone -- Binds a level instance to a bone of a cinematic mesh.
class TCinEvent_AttachToBone : public TCinEvent_TickEvent
{
public:
	PROPERTY_RTTI(TCinEvent_AttachToBone, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(AttachToBone)
	TCinEvent_AttachToBone();
	virtual void Event_Trigger(IStreamedCinematicManager* cine);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);

	TGObjectBind m_binding;
	TVector m_offset;
	TVector m_rotation;
	TString m_cinObjectName;
	TString m_instanceName;
	TString m_boneName;
	bool m_enable;
};

#endif
