//========= Source SDK 2013 Stub for EntityFreezing.h =========//
#pragma once

#include "cbase.h"

class CEntityFreezing : public CBaseEntity
{
public:
	DECLARE_CLASS( CEntityFreezing, CBaseEntity );

	static CEntityFreezing *Create( CBaseEntity *pTarget ) { return NULL; }
	void Freeze( float flAmount = 1.0f ) {}
};
