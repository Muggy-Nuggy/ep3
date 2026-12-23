//========= Copyright Valve Corporation, All rights reserved. ============//
// Purpose: Compatibility stub for leaked Ep3 blob particle classes
//=============================================================================//
#ifndef BLOB_PARTICLE_H
#define BLOB_PARTICLE_H
#pragma once

#include "ep3_server_compat.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include "blobulator/smartarray.h"
#include "blobulator/implicit/impparticle.h"
#include "blob_shareddefs.h"

class CBlobGroup;
class CBlobParticle;
class IPhysicsObject;

struct BlobNeighbor_t
{
	CBlobParticle *particle;
	float dist;
	float distSqr;
	Vector vec;
};

class CBlobParticle
{
public:
	CBlobParticle()
	{
		m_position.Init();
		m_velocity.Init();
		m_smoothedVelocity.Init();
		m_force.Init();
		m_vecMoveGoal.Init();
		m_vecPrevWaypointPosition.Init();
		m_surface.Init();
		m_vphysParticle = NULL;
		m_group = NULL;
		m_parent = NULL;
		m_pgoal = NULL;
		m_type = BLOB_PARTICLE_NORMAL;
		m_nArm = 0;
		m_nWaypointTargetIndex = -1;
		m_bMovingTowardFinalGoal = false;
		m_flags = 0;
		m_isInContact = false;
		m_bIsTentacle = false;
		m_mass = 1.0f;
		m_support = 0.0f;
		m_contact = 0.0f;
		m_fLastContactCountdown = 0.0f;
		m_flBirthTime = 0.0f;
		m_flDeathTime = 0.0f;
		m_temp = NULL;
		iEntityIndex = -1;
		iNetworkBypassIndex = -1;
		pNeighbor = NULL;
	}

	bool isSticky() const { return m_type == BLOB_PARTICLE_STICKY; }

	Vector m_position;
	Vector m_velocity;
	Vector m_smoothedVelocity;
	Vector m_force;
	Vector m_vecMoveGoal;
	Vector m_vecPrevWaypointPosition;
	IPhysicsObject *m_vphysParticle;
	CBlobGroup *m_group;
	CBlobParticle *m_parent;
	CBlobParticle *m_pgoal;
	BlobParticleType m_type;
	int m_nArm;
	int m_nWaypointTargetIndex;
	bool m_bMovingTowardFinalGoal;
	int m_flags;
	bool m_isInContact;
	bool m_bIsTentacle;
	float m_mass;
	float m_support;
	float m_contact;
	float m_fLastContactCountdown;
	float m_flBirthTime;
	float m_flDeathTime;
	void *m_temp;
	int iEntityIndex;
	int iNetworkBypassIndex;
	CBlobParticle *pNeighbor;
	SmartArray<BlobNeighbor_t, false, 16> m_neighbors;
	ImpParticle m_impParticle;
	Vector m_surface;
	CUtlVector<Vector> m_surfaces;
	CUtlVector<float> m_intercepts;
	CUtlVector<float> m_lastContactTime;
};

class CBlobGroup
{
public:
	CBlobGroup() : m_root( NULL ), m_bIsTentacle( false ) {}
	CUtlVector<CBlobParticle *> m_members;
	CUtlVector<CBlobParticle *> m_particlesByType[BLOB_NUM_PARTICLE_TYPES];
	CUtlVector<Vector> m_waypoints;
	CBlobParticle *m_root;
	bool m_bIsTentacle;
};

class CBlobTentacle
{
public:
	DECLARE_SIMPLE_DATADESC();

	CBlobTentacle()
	{
		m_nAction = BLOB_TENTACLE_ACTION_NONE;
		m_nPhase = BLOB_TENTACLE_STATE_NONE;
		m_blobGroup = NULL;
		m_pRoot = NULL;
		m_fLength = 0.0f;
		m_fLastLength = 0.0f;
		m_fSpeedMultiplier = 1.0f;
		m_fPhaseStart = 0.0f;
		m_fPhaseDuration = 0.0f;
		m_bPhaseIncomplete = false;
		m_bHasSwooshed = false;
		m_bSwipeLeftToRight = false;
		m_vecTarget.Init();
		m_vecTargetOffset.Init();
		m_vecDirection.Init();
		m_vecLastDirection.Init();
		m_vecEyePosition.Init();
		m_vecLastValidSpitPos.Init();
		m_hTarget = NULL;
		m_hTargetEnt = NULL;
		m_hAnimationEnt = NULL;
	}

	BlobTentacleAction m_nAction;
	BlobTentacleState m_nPhase;
	CBlobGroup *m_blobGroup;
	CBlobParticle *m_pRoot;
	float m_fLength;
	float m_fLastLength;
	float m_fSpeedMultiplier;
	float m_fPhaseStart;
	float m_fPhaseDuration;
	bool m_bPhaseIncomplete;
	bool m_bHasSwooshed;
	bool m_bSwipeLeftToRight;
	Vector m_vecTarget;
	Vector m_vecTargetOffset;
	Vector m_vecDirection;
	Vector m_vecLastDirection;
	Vector m_vecEyePosition;
	Vector m_vecLastValidSpitPos;
	EHANDLE m_hTarget;
	EHANDLE m_hTargetEnt;
	EHANDLE m_hAnimationEnt;
	CUtlVector<EHANDLE> m_SwipeHitTargets;
	CUtlVector<CBlobParticle *> m_particles;
};

#endif // BLOB_PARTICLE_H
