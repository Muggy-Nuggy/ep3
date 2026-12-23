//========= Source SDK 2013 Stub for func_pipe_entrance.h =========//
#pragma once

#include "cbase.h"

class CFunc_Pipe_Entrance : public CBaseEntity
{
public:
	DECLARE_CLASS( CFunc_Pipe_Entrance, CBaseEntity );

	bool IsOpen( void ) const { return true; }
	Vector GetEntrancePosition( void ) const { return GetAbsOrigin(); }
	Vector GetExitPosition( void ) const { return GetAbsOrigin(); }
	CFunc_Pipe_Entrance *GetLinkedExit( void ) const { return NULL; }
};
