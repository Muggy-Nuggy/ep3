//========= Copyright Valve Corporation, All rights reserved. ============//
// Purpose: Source SDK 2013 compatibility header for Episode 3 server code
//=============================================================================//
#ifndef EP3_SERVER_COMPAT_H
#define EP3_SERVER_COMPAT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include "ehandle.h"
#include "hl2_shareddefs.h"
#include "ai_hull.h"
#include "ai_navtype.h"
#include "soundflags.h"
#include "te_effect_dispatch.h"
#include "util.h"
#include "recipientfilter.h"
#include "blob_shareddefs.h"

//-----------------------------------------------------------------------------
// Forward declarations
//-----------------------------------------------------------------------------
class CBlobParticle;
class CBlobGroup;
class CBlobTentacle;

//-----------------------------------------------------------------------------
// Blob particle & tentacle enums
// Note: blob_shareddefs.h already defines BLOB_PARTICLE_TENTACLE in an enum,
// so we use BLOB_PARTICLE_TENTACLE_TYPE inside BlobParticleType to avoid C2365.
//-----------------------------------------------------------------------------
#ifndef BLOB_SHAREDDEFS_ENUMS_DEFINED
#define BLOB_SHAREDDEFS_ENUMS_DEFINED

enum BlobParticleType
{
	BLOB_PARTICLE_NORMAL = 0,
	BLOB_PARTICLE_ROOT,
	BLOB_PARTICLE_CORE,
	BLOB_PARTICLE_STICKY,
	BLOB_PARTICLE_SKIN,
	BLOB_PARTICLE_TENTACLE_TYPE,
	BLOB_PARTICLE_UNDEFINED,
	BLOB_NUM_PARTICLE_TYPES
};

enum BlobTentacleAction
{
	BLOB_TENTACLE_ACTION_NONE = 0,
	BLOB_TENTACLE_ACTION_IDLE,
	BLOB_TENTACLE_ACTION_EXTEND,
	BLOB_TENTACLE_ACTION_RETRACT,
	BLOB_TENTACLE_ACTION_GRAB,
	BLOB_TENTACLE_ACTION_STRIKE,
	BLOB_TENTACLE_ACTION_ATTACK_LEFT,
	BLOB_TENTACLE_ACTION_ATTACK_RIGHT,
	BLOB_TENTACLE_ACTION_ATTACK_FRONT,
	BLOB_TENTACLE_ACTION_SWIPE,
	BLOB_TENTACLE_ACTION_SPIT
};

enum BlobTentacleState
{
	BLOB_TENTACLE_STATE_NONE = 0,
	BLOB_TENTACLE_STATE_EXTRUDE,
	BLOB_TENTACLE_STATE_SPIT_EXTRUDE,
	BLOB_TENTACLE_STATE_SPIT_HOLD,
	BLOB_TENTACLE_STATE_IDLE,
	BLOB_TENTACLE_STATE_LUNGE,
	BLOB_TENTACLE_STATE_SWIPE,
	BLOB_TENTACLE_STATE_RECEDE,
	BLOB_TENTACLE_STATE_HAUL
};

#endif // BLOB_SHAREDDEFS_ENUMS_DEFINED

//-----------------------------------------------------------------------------
// Expanded network/render particle data expected by npc_blob.cpp
//-----------------------------------------------------------------------------
struct ExpandedParticleData_t
{
	Vector	vecPosition;
	float	flRadius;
	int		nFlags;
	int		iGroupID;
};

//-----------------------------------------------------------------------------
// Missing Ep3 Collision Groups, Blood, Hulls, Masks, Nav & Sound Constants
//-----------------------------------------------------------------------------
#ifndef HL2COLLISION_GROUP_BLOB
#define HL2COLLISION_GROUP_BLOB LAST_SHARED_COLLISION_GROUP
#endif

#ifndef HL2COLLISION_GROUP_BLOB_TINY
#define HL2COLLISION_GROUP_BLOB_TINY LAST_SHARED_COLLISION_GROUP
#endif

#ifndef HL2COLLISION_GROUP_FUEL
#define HL2COLLISION_GROUP_FUEL LAST_SHARED_COLLISION_GROUP
#endif

#ifndef HL2COLLISION_GROUP_FIRE
#define HL2COLLISION_GROUP_FIRE LAST_SHARED_COLLISION_GROUP
#endif

#ifndef BLOOD_COLOR_BLOB
#define BLOOD_COLOR_BLOB BLOOD_COLOR_YELLOW
#endif

#ifndef CLASS_BLOB
#define CLASS_BLOB CLASS_ANTLION
#endif

#ifndef HULL_TINY_FLUID
#define HULL_TINY_FLUID HULL_TINY
#endif

#ifndef MASK_NPCFLUID
#define MASK_NPCFLUID MASK_NPCSOLID
#endif

#ifndef NAV_CRAWL
#define NAV_CRAWL NAV_GROUND
#endif

#ifndef bits_CAP_NO_LOCAL_NAV_CRAWL
#define bits_CAP_NO_LOCAL_NAV_CRAWL 0
#endif

#ifndef SOUND_CONTEXT_FROM_FIRE
#define SOUND_CONTEXT_FROM_FIRE 0x00010000
#endif

#ifndef SOUND_CONTEXT_FOLLOW_OWNER
#define SOUND_CONTEXT_FOLLOW_OWNER 0x00020000
#endif

//-----------------------------------------------------------------------------
// Missing Ep3 Utility & Effect Shims
//-----------------------------------------------------------------------------
inline int EP3_PointContents( const Vector &vecAbsPosition, int contentsMask = MASK_ALL )
{
	return UTIL_PointContents( vecAbsPosition );
}

inline void EP3_DispatchEffect( const char *pszName, const CEffectData &data )
{
	DispatchEffect( pszName, data );
}

inline void EP3_DispatchEffect( IRecipientFilter &filter, float flDelay, const char *pszName, const CEffectData &data )
{
	DispatchEffect( pszName, data );
}

#ifndef PrecacheEffect
#define PrecacheEffect( name ) ((void)0)
#endif

#ifndef IgniteUseCheapEffect
#define IgniteUseCheapEffect( bCheap ) ((void)0)
#endif

#ifndef TEST_COORD
#define TEST_COORD( vec ) Assert( (vec).IsValid() )
#endif

#endif // EP3_SERVER_COMPAT_H
