//========= Copyright Valve Corporation, All rights reserved. ============//
#ifndef WEAPON_ICEGUN_H
#define WEAPON_ICEGUN_H
#ifdef _WIN32
#pragma once
#endif

#include "basehlcombatweapon.h"

#define ICE_SPHERE_MAX_NEIGHBORS 8

enum IceSculptureLifeStatus_t
{
	ICE_SCULPTURE_LIFE_STATUS_HEALTHY = 0,
	ICE_SCULPTURE_LIFE_STATUS_MELTING,
	ICE_SCULPTURE_LIFE_STATUS_SHATTERING,
};

struct outer_collision_obb_t
{
	Vector vecPos;
	QAngle angAngles;
	Vector vecMins;
	Vector vecMaxs;
	bool bDirty;
	CUtlVector<short> iSpheres;
};

class CIceSculpture;

struct icesphere_t
{
	DECLARE_SIMPLE_DATADESC();

	icesphere_t();
	~icesphere_t();

	CHandle<CIceSculpture> m_hSculpture;
	IPhysicsObject *m_pPhysObject;
	short m_iNeighborSpheres[ICE_SPHERE_MAX_NEIGHBORS];
	bool m_bRootedToWorld;
	bool m_bPeeked;
	Vector m_vecOrigin;
	Vector m_vecExtrudeDir;
	Vector m_vecPrevDelta;
	Vector m_vecNextDelta;
	Vector m_vecMid;
	Vector m_vecNextMid;
	int m_iHealth;
	int m_iOBB;
	float m_flDieTime;
	float m_flRadius;
	float m_flCreationTime;
};

class CIceSculpture : public CBaseAnimating
{
public:
	DECLARE_CLASS( CIceSculpture, CBaseAnimating );
	DECLARE_DATADESC();
	DECLARE_SERVERCLASS();

	static CIceSculpture *CreateIceSculpture( const Vector &vecPos, const Vector &vecNormal );
	static CIceSculpture *GetOldestIceSculpture( void );

	CIceSculpture();
	virtual void Spawn( void );
	virtual void Precache( void );
	virtual bool CreateVPhysics( void );
	virtual void OnRestore( void );
	virtual int VPhysicsGetObjectList( IPhysicsObject **pList, int listMax );
	virtual void VPhysicsDestroyObject( void );
	virtual void VPhysicsUpdate( IPhysicsObject *pPhysics );
	virtual int OnTakeDamage( const CTakeDamageInfo &info );
	virtual bool TestCollision( const Ray_t &ray, unsigned int fContentsMask, trace_t& tr );
	virtual void ComputeWorldSpaceSurroundingBox( Vector *pMins, Vector *pMaxs );

	icesphere_t *GetTouchSphere( const Ray_t& ray, trace_t& tr );
	void RecenterAbsOrigin( void );
	void AddNeighborSphereLinks( int iSphere );
	void RemoveNeighborSphereLinks( int iSphere );
	bool BuildIceChunk( CUtlVector<short> &chunk, short iSphere, const Vector *pvPlaneNormal = NULL, const Vector *pvPlanePoint = NULL );
	void CheckForNonRootedIceChunks( void );
	void RemoveFromOBB( int iSphere );
	void RebuildCollisionOBB( short iOBB );
	void RebuildSimplifiedCollision( bool bCleanRebuild = false );
	void AddBaseSphere( int iSphere );
	void AddSphere( int iSphere );
	void AddPhysicsObjectForSphere( icesphere_t *pSphere );
	void RemoveSphere( int iSphere, bool bFast = false );
	int GetIceSphere( Vector vPosition, icesphere_t **ppIceSphere = NULL );
	icesphere_t *GetSphere( int i ) { return ( i >= 0 && i < m_IceSpheres.Count() ) ? &m_IceSpheres[i] : NULL; }
	int GetSphereCount( void ) const { return m_IceSpheres.Count(); }
	void Melt( void );
	void Shatter( Vector vecPos, float flDelay );
	void RemoveSphereThink( void );
	void GetSculptureGestureDir( Vector &vecDir );
	bool PlayerIsOnSculpture( CBasePlayer *pPlayer, icesphere_t *pLastGround );
	void DrawSimplifiedOBB( void );
	void DumpSpheres( void );

	CNetworkVar( bool, m_bOriginsRelativeToCenter );
	CUtlVector<Vector> m_vecBaseOrigins;
	CUtlVector<Vector> m_vecOrigins;
	CUtlVector<icesphere_t> m_IceSpheres;
	CUtlVector<outer_collision_obb_t> m_CollisionOBBs;
	int m_eLifeStatus;
	Vector m_vecNormal;
	float m_flNextShatterSoundTime;
	float m_flCreationTime;
	int m_iCachedWorldBoundsUpdateTick;
	Vector m_vCachedWorldMins;
	Vector m_vCachedWorldMaxs;

	static CUtlVector<IPhysicsObject*> m_PhysicsObjects;
	static int m_iPhysicsObjectsRef;
};

class CWeaponIceGun : public CBaseHLCombatWeapon
{
public:
	DECLARE_CLASS( CWeaponIceGun, CBaseHLCombatWeapon );
	DECLARE_SERVERCLASS();
	DECLARE_DATADESC();

	CWeaponIceGun();

	virtual void Precache( void );
	virtual void PrimaryAttack( void );
	virtual void SecondaryAttack( void );
	virtual void ItemPostFrame( void );
	virtual bool Holster( CBaseCombatWeapon *pSwitchingTo = NULL );
	virtual void Drop( const Vector &vecVelocity );
	virtual bool ShouldDrawWaterImpacts( void ) { return false; }

	void ExtrudeIce( void );
	void FireChunk( void );
	bool GetExtrudeDir( Vector &vecStart, Vector &vecDir, Vector &vecHitPos, Vector &vecHitNormal );
	bool TestExtrude( const Vector &vecPos, const Vector &vecNormal, float flRadius );

	CHandle<CIceSculpture> m_hCurrentSculpture;
	int m_iCurrentSphere;
	float m_flNextExtrudeTime;
	float m_flLastAttackTime;
	Vector m_vecLastExtrudePos;
	Vector m_vecLastExtrudeNormal;
	bool m_bExtruding;
};

#endif // WEAPON_ICEGUN_H
