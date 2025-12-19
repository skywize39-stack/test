#pragma once
#include "../utils/Utils.hpp"
#include "../Common.hpp"

// CS:GO Offsets (32-bit)
constexpr uintptr_t dwEntityList = 0x675924;
constexpr uintptr_t dwViewMatrix = 0x2898;
constexpr uintptr_t dwLocalPlayer = 0x668CD8;
constexpr uintptr_t m_vecOrigin = 0x43C;
constexpr uintptr_t m_iTeamNum = 0x9C;
constexpr uintptr_t m_iHealth = 0x94;
constexpr uintptr_t m_fFlags = 0x454;
constexpr uintptr_t dwForceJump = 0x6AE844;

// DebugOverlay для рисования ESP
struct Vector { float x, y, z; };

class IVDebugOverlay
{
public:
	virtual void AddEntityTextOverlay( int ent_index, int line_offset, float duration, int r, int g, int b, int a, const char* format, ... ) = 0;
	virtual void AddBoxOverlay( const Vector& origin, const Vector& mins, const Vector& maxs, const Vector& orientation, int r, int g, int b, int a, float duration ) = 0;
	virtual void AddTextOverlayRGB( const Vector& origin, float duration, float r, float g, float b, float a, const char* text ) = 0;
};

typedef void* ( *CreateInterfaceFn )( const char* pName, int* pReturnCode );

// Entity structure
struct Entity
{
	uintptr_t dwBase;
};

// View Matrix (4x4 matrix)
struct ViewMatrix
{
	float matrix[16];
};

namespace SDK
{
	extern uintptr_t g_dwClientBase;
	extern uintptr_t g_dwEntityList;
	extern uintptr_t g_dwViewMatrix;
	extern uintptr_t g_dwLocalPlayer;
	extern uintptr_t g_dwForceJump;
	
	bool IsValidPointer( uintptr_t dwAddress );
	
	// Функции чтения памяти (доступны извне для оптимизации)
	uintptr_t ReadMemoryPtr( uintptr_t dwAddress, uintptr_t defaultValue = 0 );
	int ReadMemoryInt( uintptr_t dwAddress, int defaultValue = 0 );
	float ReadMemoryFloat( uintptr_t dwAddress, float defaultValue = 0.f );
	
	// Функции записи в память
	bool WriteMemoryInt( uintptr_t dwAddress, int value );
	int GetEntityFlags( uintptr_t dwEntity );
	bool SetForceJump( int value );
	
	
	void FindOffsets( );
	bool WorldToScreen( const Vec3& vecWorld, Vec2& vecScreen );
	uintptr_t GetEntityList( );
	uintptr_t GetEntity( int iIndex );
	uintptr_t GetLocalPlayer( );
	Vec3 GetEntityOrigin( uintptr_t dwEntity );
	int GetEntityTeam( uintptr_t dwEntity );
	int GetEntityHealth( uintptr_t dwEntity );
	bool IsValidEntity( uintptr_t dwEntity );
	ViewMatrix GetViewMatrix( );
	
	// DebugOverlay
	bool InitializeDebugOverlay( );
	IVDebugOverlay* GetDebugOverlay( );
}
