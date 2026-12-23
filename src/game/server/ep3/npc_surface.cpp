//========= Copyright © 1996-2005, Valve Corporation, All rights reserved. ============//
//
// Purpose:
//
// $NoKeywords: $
//=============================================================================//

#include "cbase.h"
#include "ep3_server_compat.h"

#include "npc_surface.h"

#include "ai_hull.h"
#include "saverestore_utlvector.h"
#include "dt_utlvector_send.h"
#include "physics_saverestore.h"
#include "vphysics/constraints.h"
#include "vcollide_parse.h"
#include "ragdoll_shared.h"
#include "physics_prop_ragdoll.h"
#include "collisionutils.h"
#include "te_effect_dispatch.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

#define SURFACE_MAX_LENGTH	500

IMPLEMENT_SERVERCLASS_ST(CNPC_Surface, DT_NPC_Surface)
	SendPropInt( SENDINFO( m_nActiveParticles ), 12, SPROP_UNSIGNED ),
	SendPropFloat( SENDINFO( m_flRadius ), 12, 0, 0.0, 100.0 ),

	SendPropUtlVector(
		SENDINFO_UTLVECTOR( m_vecSurfacePos ),
		MAX_SURFACE_ELEMENTS,
		SendPropVector( NULL, 0, sizeof( Vector ), -1, SPROP_COORD )),

	SendPropUtlVector(
		SENDINFO_UTLVECTOR( m_flSurfaceV ),
		MAX_SURFACE_ELEMENTS,
		SendPropFloat( NULL, 0, sizeof( float ), 6, 0, 0.0, 1.0 )),

	SendPropUtlVector(
		SENDINFO_UTLVECTOR( m_flSurfaceR ),
		MAX_SURFACE_ELEMENTS,
		SendPropFloat( NULL, 0, sizeof( float ), 6, 0, 0.0, 2.0 )),

END_SEND_TABLE()

BEGIN_DATADESC( CNPC_Surface )

	DEFINE_UTLVECTOR( m_vecSurfacePos,	FIELD_POSITION_VECTOR ),
	DEFINE_UTLVECTOR( m_flSurfaceV,	FIELD_FLOAT ),
	DEFINE_UTLVECTOR( m_flSurfaceR,	FIELD_FLOAT ),
	DEFINE_FIELD( m_flRadius,		FIELD_FLOAT ),

	DEFINE_AUTO_ARRAY(  m_bContact, FIELD_BOOLEAN ),

END_DATADESC()

static ConVar	sv_surface_tension( "surface_tension", "5", 0, "How strong the surface tries to keep its shape" );
static ConVar	sv_surface_radius( "surface_radius", "8", 0, "Radius of each sphere" );
static ConVar	sv_surface_ideal( "surface_ideal", "2", 0, "ideal distance (N * radius) between each sphere" );
static ConVar	sv_surface_nearby( "surface_nearby", "3", 0, "acceptable distance (N * radius) between each and still be considered touching" );
static ConVar	sv_surface_scale( "surface_scale", "0.5" );
static ConVar	sv_lj_strength( "lj_strength", "1", 0 );

void CNPC_Surface::Precache()
{
	PrecacheModel( "models/Hydra.mdl" );
	BaseClass::Precache();
}
 
void CNPC_Surface::Activate( void )
{
	BaseClass::Activate();
}

Class_T	CNPC_Surface::Classify( void )
{
	return CLASS_BARNACLE; 
}

void CNPC_Surface::Spawn()
{
	Precache();

	BaseClass::Spawn();

	SetModel( "models/Hydra.mdl" );

	SetHullType(HULL_SMALL_CENTERED);
	SetHullSizeNormal();

	SetSolid( SOLID_BBOX );
	AddSolidFlags( FSOLID_FORCE_WORLD_ALIGNED | FSOLID_NOT_STANDABLE );
	SetCollisionBounds( -Vector(400,400,100), Vector(400,400,400) );
	SetMoveType( MOVETYPE_VPHYSICS );

	AddSolidFlags( FSOLID_CUSTOMRAYTEST | FSOLID_CUSTOMBOXTEST );

	AddEFlags( EFL_NO_DISSOLVE );
	SetBloodColor( BLOOD_COLOR_YELLOW );
	ClearEffects();
	m_iHealth			= 200;
	m_flFieldOfView		= -1.0;
	m_NPCState			= NPC_STATE_NONE;

	SetAbsAngles( QAngle( 0, 0, 0 ) );

	m_vecSurfacePos.EnsureCount( MAX_SURFACE_ELEMENTS );
	m_flSurfaceV.EnsureCount( MAX_SURFACE_ELEMENTS );
	m_flSurfaceR.EnsureCount( MAX_SURFACE_ELEMENTS );

	m_vecStart = GetAbsOrigin( );

	m_vecSurfacePos[0] = m_vecStart;
	m_flSurfaceV[0] = 0.0;
	m_flSurfaceR[0] = 1.0;

	m_flRadius = sv_surface_radius.GetFloat();

	for (int i = 1; i < MAX_SURFACE_ELEMENTS; i++)
	{
		m_vecSurfacePos[i] = m_vecSurfacePos[i-1];
		m_flSurfaceV[i] = m_flSurfaceV[i-1];
		m_flSurfaceR[i] = m_flSurfaceR[i-1];
	}

	NPCInit();
}

void CNPC_Surface::VPhysicsCollision( int index, gamevcollisionevent_t *pEvent )
{
	BaseClass::VPhysicsCollision( index, pEvent );

	int nSphere = pEvent->pObjects[index]->GetGameIndex();

	m_bContact[nSphere] = true;
}

void CNPC_Surface::OnSave( IEntitySaveUtils *pUtils )
{
	BaseClass::OnSave( pUtils );
}

void CNPC_Surface::OnRestore( void )
{
	BaseClass::OnRestore();
	CreateVPhysics( true );
}

bool CNPC_Surface::CreateVPhysics()
{
	return CreateVPhysics( false );
}

bool CNPC_Surface::CreateVPhysics( bool bFromRestore )
{
	objectparams_t params = g_PhysDefaultObjectParams;
	params.pGameData = static_cast<void *>(this);

	int nMaterialIndex = physprops->GetSurfaceIndex("water");

	int i;
	for (i = 0; i < m_nActiveParticles; i++)
	{
		if (!bFromRestore)
		{
			m_vecSurfacePos[i] = GetAbsOrigin() + Vector( RandomFloat( -10, 10 ), RandomFloat( -10, 10 ), RandomFloat( 0, 2 ) ) * m_flRadius;
		}

		m_pSpheres[i] = physenv->CreateSphereObject( m_flRadius, nMaterialIndex, m_vecSurfacePos[i], GetAbsAngles(), &params, false );
		if ( m_pSpheres[i] )
		{
			Vector vVelocity = Vector( RandomFloat( -1, 1 ), RandomFloat( -1, 1 ), RandomFloat( 1, 2 ) ) * 10.0f;
			m_pSpheres[i]->SetVelocity( &vVelocity, NULL );
			PhysSetGameFlags( m_pSpheres[i], FVPHYSICS_NO_SELF_COLLISIONS | FVPHYSICS_MULTIOBJECT_ENTITY );
			m_pSpheres[i]->SetGameIndex( i );

			m_pSpheres[i]->SetMass( 10.0f );
			m_pSpheres[i]->EnableGravity( true );
			m_pSpheres[i]->EnableDrag( true );

			float flDamping = 0.5f;
			float flAngDamping = 0.5f;
			m_pSpheres[i]->SetDamping( &flDamping, &flAngDamping );
		}
	}

	return true;
}

int CNPC_Surface::VPhysicsGetObjectList( IPhysicsObject **pList, int listMax )
{
	int count = 0;
	for ( int i = 0; i < listMax && i < m_nActiveParticles; i++ )
	{
		if (m_flSurfaceR[i] > 0.0f)
		{
			pList[count++] = m_pSpheres[i];
		}
	}

	return count;
}

bool CNPC_Surface::VPhysicsIsFlesh( void )
{
	return false;
}

void CNPC_Surface::OnPhysGunPickup( CBasePlayer *pPhysGunUser, PhysGunPickup_t reason )
{
	CDefaultPlayerPickupVPhysics::OnPhysGunPickup( pPhysGunUser, reason );
}

void CNPC_Surface::OnPhysGunDrop( CBasePlayer *pPhysGunUser, PhysGunDrop_t Reason )
{
	CDefaultPlayerPickupVPhysics::OnPhysGunDrop( pPhysGunUser, Reason );
}

bool CNPC_Surface::OnAttemptPhysGunPickup( CBasePlayer *pPhysGunUser, PhysGunPickup_t reason )
{
	if ( reason == PUNTED_BY_CANNON )
	{
		Vector forward;
		pPhysGunUser->EyeVectors( &forward );

		Vector start, end;
		start = pPhysGunUser->Weapon_ShootPosition();

		float d1, d2;
		for ( int i = 0; i < m_nActiveParticles; i++ )
		{
			if (m_flSurfaceR[i] > 0.0f && IntersectInfiniteRayWithSphere( start, forward, m_vecSurfacePos[i], m_flRadius * 3, &d1, &d2 ))
			{
				Vector p1 = start + d1 * forward;
				m_pSpheres[i]->ApplyForceOffset( forward * 1000.0f, p1 );
			}
		}

		return false;
	}
	return CDefaultPlayerPickupVPhysics::OnAttemptPhysGunPickup( pPhysGunUser, reason );
}

void CNPC_Surface::ApplyDamageForce( const CTakeDamageInfo &info )
{
	float flMinDist2 = (10 * m_flRadius);
	flMinDist2 = flMinDist2 * flMinDist2;

	float flForce = info.GetDamageForce().Length();
	flMinDist2 *= MAX( 1.0, sqrt( flForce / 1000 ));

	if (! (info.GetDamageType() & DMG_BLAST))
	{
		for ( int i = 0; i < m_nActiveParticles; i++ )
		{
			if (m_flSurfaceR[i] > 0.0f)
			{
				float flDist2 = (m_vecSurfacePos[i] - info.GetDamagePosition()).LengthSqr();
				if (flDist2 < flMinDist2)
				{
					m_pSpheres[i]->ApplyForceOffset( info.GetDamageForce() * (1.0 - flDist2 / flMinDist2), info.GetDamagePosition() );
				}
			}
		}
	}
	else
	{
		for ( int i = 0; i < m_nActiveParticles; i++ )
		{
			if (m_flSurfaceR[i] > 0.0f)
			{
				float flDist2 = (m_vecSurfacePos[i] - info.GetDamagePosition()).LengthSqr();
				if (flDist2 < flMinDist2)
				{
					Vector dir = (m_vecSurfacePos[i] - info.GetDamagePosition()) / sqrt( flDist2 );
					m_pSpheres[i]->ApplyForceCenter( dir * flForce * (1.0 - flDist2 / flMinDist2) );
				}
			}
		}
	}
}

int CNPC_Surface::OnTakeDamage_Alive( const CTakeDamageInfo &info )
{
	CTakeDamageInfo tdInfo( info );
	tdInfo.SetDamage( 0 );

	if (tdInfo.GetDamageType() & (DMG_BULLET | DMG_CLUB))
	{
		ApplyDamageForce( tdInfo );
	}
	else if (info.GetDamageType() & DMG_BLAST)
	{
		ApplyDamageForce( tdInfo );
	}

	return BaseClass::OnTakeDamage_Alive( tdInfo );
}

bool CNPC_Surface::TestCollision( const Ray_t &ray, unsigned int fContentsMask, trace_t& tr )
{
	int nLastHit = -1;

	if (ray.m_IsRay)
	{
		float d1, d2;

		for ( int i = 0; i < m_nActiveParticles; i++ )
		{
			if (m_flSurfaceR[i] > 0.0f && IntersectRayWithSphere( ray.m_Start, ray.m_Delta, m_vecSurfacePos[i], m_flRadius, &d1, &d2 ))
			{
				if (d1 < tr.fraction)
				{
					nLastHit = i;
					tr.fraction = d1;
				}
			}
		}
		if (nLastHit != -1)
		{
			tr.m_pEnt = this;
			tr.startpos = ray.m_Start;
			tr.endpos = ray.m_Start + ray.m_Delta * tr.fraction; 
			tr.contents = CONTENTS_SOLID;
			tr.hitbox = nLastHit;
			tr.hitgroup = HITGROUP_GENERIC;
			tr.plane.dist = tr.endpos.Length();
			tr.plane.normal = (tr.endpos - m_vecSurfacePos[nLastHit]) * (1 / m_flRadius);
			tr.plane.type = 0;
			tr.physicsbone = nLastHit;
		}
	}
	else
	{
		Vector vecMin = Vector( -m_flRadius, -m_flRadius, -m_flRadius) - ray.m_Extents;
		Vector vecMax = Vector( m_flRadius, m_flRadius, m_flRadius) + ray.m_Extents;

		trace_t boxtrace;

		tr.fraction = 1.0;

		for ( int i = 0; i < m_nActiveParticles; i++ )
		{
			if (m_flSurfaceR[i] > 0.0f && IntersectRayWithBox( m_vecSurfacePos[i] - ray.m_Start, -ray.m_Delta, vecMin, vecMax, 0.0, &boxtrace ))
			{
				if (boxtrace.fraction < tr.fraction)
				{
					if (tr.startsolid && !IsBoxIntersectingSphere( ray.m_Start - ray.m_Extents, ray.m_Start + ray.m_Extents, m_vecSurfacePos[i], m_flRadius ))
					{
						tr.startsolid = false;
						tr.allsolid = false;
					}
					else if (tr.allsolid && !IsBoxIntersectingSphere( ray.m_Start + ray.m_Delta - ray.m_Extents, ray.m_Start + ray.m_Delta + ray.m_Extents, m_vecSurfacePos[i], m_flRadius ))
					{
						tr.allsolid = false;
					}

					tr = boxtrace;
					tr.startpos = ray.m_Start;
					tr.endpos = ray.m_Start + tr.fraction * ray.m_Delta;
					nLastHit = i;
				}
			}
		}

		if (tr.fraction < 1.0)
		{
			tr.contents = CONTENTS_SOLID;
			tr.m_pEnt = this;
			tr.hitbox = nLastHit;
			tr.hitgroup = HITGROUP_GENERIC;
			tr.physicsbone = nLastHit;
		}
	}

	return true;
}

void CNPC_Surface::RunAI( void )
{
	BaseClass::RunAI();
}

float CNPC_Surface::MaxYawSpeed()
{
	return 180;
}

int CNPC_Surface::TranslateSchedule( int scheduleType ) 
{
	return BaseClass::TranslateSchedule( scheduleType );
}

void CNPC_Surface::HandleAnimEvent( animevent_t *pEvent )
{
	BaseClass::HandleAnimEvent( pEvent );
}

void CNPC_Surface::PrescheduleThink()
{
	BaseClass::PrescheduleThink();
}	

int CNPC_Surface::SelectSchedule ()
{
	return BaseClass::SelectSchedule();
}

void CNPC_Surface::StartTask( const Task_t *pTask )
{
	BaseClass::StartTask( pTask );
}

void CNPC_Surface::RunTask( const Task_t *pTask )
{
	BaseClass::RunTask( pTask );
}

Vector CNPC_Surface::EyePosition( ) 
{
	return GetAbsOrigin(); 
}

const QAngle &CNPC_Surface::EyeAngles()
{
	return GetAbsAngles();
}

Vector CNPC_Surface::BodyTarget( const Vector &posSrc, bool bNoisy)
{
	int iShortest = 0;
	float flShortestDist = (posSrc - m_vecSurfacePos[iShortest]).LengthSqr();
	for (int i = 1; i < m_nActiveParticles; i++)
	{
		if (m_flSurfaceR[i] > 0.0f)
		{
			float flDist = (posSrc - m_vecSurfacePos[i]).LengthSqr();
			if (flDist < flShortestDist)
			{
				iShortest = i;
				flShortestDist = flDist;
			}
		}
	}

	return m_vecSurfacePos[iShortest];
}
