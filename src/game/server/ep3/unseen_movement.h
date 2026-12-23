//========= Source SDK 2013 Stub for unseen_movement.h =========//
#pragma once

#include "cbase.h"
#include "utlvector.h"

inline int FindUnseenNodes( CBaseEntity *pSearcher, const Vector &vecOrigin, float flMaxDist, CUtlVector<int> &outNodes )
{
	return 0;
}

inline bool IsPositionSeenByPlayers( const Vector &vecPos, float flFOVCos = 0.5f )
{
	for ( int i = 1; i <= gpGlobals->maxClients; ++i )
	{
		CBasePlayer *pPlayer = UTIL_PlayerByIndex( i );
		if ( pPlayer && pPlayer->IsAlive() )
		{
			if ( pPlayer->FInViewCone( vecPos ) && pPlayer->FVisible( vecPos ) )
				return true;
		}
	}
	return false;
}
