#include "SDK.hpp"
#include "GlobalVars.hpp"

uintptr_t SDK::g_dwClientBase = 0;
uintptr_t SDK::g_dwEntityList = 0;
uintptr_t SDK::g_dwViewMatrix = 0;
uintptr_t SDK::g_dwLocalPlayer = 0;
uintptr_t SDK::g_dwForceJump = 0;

static IVDebugOverlay* g_pDebugOverlay = nullptr;

bool SDK::IsValidPointer( uintptr_t dwAddress )
{
	// Базовая проверка границ
	if ( dwAddress == 0 || dwAddress < 0x10000 || dwAddress > 0x7FFFFFFEFFFF )
		return false;

	// Используем IsBadReadPtr для быстрой проверки (быстрее чем VirtualQuery)
	// Но только для критических мест, в остальных - просто проверка границ
	return true;
}

uintptr_t SDK::ReadMemoryPtr( uintptr_t dwAddress, uintptr_t defaultValue )
{
	if ( dwAddress == 0 || dwAddress < 0x10000 || dwAddress > 0x7FFFFFFEFFFF )
		return defaultValue;
	
	// Быстрая проверка доступности памяти
	if ( IsBadReadPtr( reinterpret_cast< void* >( dwAddress ), sizeof( uintptr_t ) ) )
		return defaultValue;
	
	return *reinterpret_cast< uintptr_t* >( dwAddress );
}

int SDK::ReadMemoryInt( uintptr_t dwAddress, int defaultValue )
{
	if ( dwAddress == 0 || dwAddress < 0x10000 || dwAddress > 0x7FFFFFFEFFFF )
		return defaultValue;
	
	if ( IsBadReadPtr( reinterpret_cast< void* >( dwAddress ), sizeof( int ) ) )
		return defaultValue;
	
	return *reinterpret_cast< int* >( dwAddress );
}

float SDK::ReadMemoryFloat( uintptr_t dwAddress, float defaultValue )
{
	if ( dwAddress == 0 || dwAddress < 0x10000 || dwAddress > 0x7FFFFFFEFFFF )
		return defaultValue;
	
	if ( IsBadReadPtr( reinterpret_cast< void* >( dwAddress ), sizeof( float ) ) )
		return defaultValue;
	
	return *reinterpret_cast< float* >( dwAddress );
}

void SDK::FindOffsets( )
{
	// Проверяем имя процесса
	char szProcessName[MAX_PATH];
	GetModuleFileNameA( nullptr, szProcessName, MAX_PATH );
	std::string strProcessName = szProcessName;
	
	if ( strProcessName.find( "csso_win32.exe" ) == std::string::npos )
	{
		printf_s( "Warning: Process name doesn't match csso_win32.exe\n" );
		printf_s( "Current process: %s\n", szProcessName );
	}

	// Получаем базовый адрес клиента
	g_dwClientBase = reinterpret_cast< uintptr_t >( GetModuleHandleA( "client.dll" ) );
	if ( g_dwClientBase == 0 )
	{
		printf_s( "Failed to find client.dll base address.\n" );
		return;
	}

	printf_s( "client.dll base: 0x%p\n", reinterpret_cast< void* >( g_dwClientBase ) );

	// Вычисляем адреса
	g_dwEntityList = g_dwClientBase + dwEntityList;
	g_dwViewMatrix = g_dwClientBase + dwViewMatrix;
	g_dwLocalPlayer = g_dwClientBase + dwLocalPlayer;
	g_dwForceJump = g_dwClientBase + dwForceJump;

	printf_s( "EntityList: 0x%p\n", reinterpret_cast< void* >( g_dwEntityList ) );
	printf_s( "ViewMatrix: 0x%p\n", reinterpret_cast< void* >( g_dwViewMatrix ) );
	printf_s( "LocalPlayer: 0x%p\n", reinterpret_cast< void* >( g_dwLocalPlayer ) );
	
	// Проверяем ViewMatrix
	ViewMatrix vm = GetViewMatrix( );
	bool bValidMatrix = false;
	if ( vm.matrix[0] != 0.f || vm.matrix[1] != 0.f || vm.matrix[2] != 0.f || vm.matrix[3] != 0.f )
	{
		bValidMatrix = true;
		printf_s( "ViewMatrix: VALID (first row: %.3f, %.3f, %.3f, %.3f)\n", 
				  vm.matrix[0], vm.matrix[1], vm.matrix[2], vm.matrix[3] );
	}
	else
	{
		printf_s( "ViewMatrix: INVALID or NULL! Check offset 0x%X\n", dwViewMatrix );
		printf_s( "ViewMatrix address: 0x%p\n", reinterpret_cast< void* >( g_dwViewMatrix ) );
		
		// Пробуем прочитать напрямую для отладки
		if ( !IsBadReadPtr( reinterpret_cast< void* >( g_dwViewMatrix ), sizeof( float ) * 16 ) )
		{
			float testValue = ReadMemoryFloat( g_dwViewMatrix, 0.f );
			printf_s( "ViewMatrix[0] value: %.3f\n", testValue );
		}
	}
	
	// Отладочная информация - проверяем что читается из EntityList
	printf_s( "\nChecking EntityList...\n" );
	
	// Проверяем первые несколько сущностей напрямую
	int iValidEntities = 0;
	for ( int i = 0; i < 64; i++ )
	{
		uintptr_t dwTestEntity = GetEntity( i );
		if ( dwTestEntity != 0 )
		{
			int iTestHealth = ReadMemoryInt( dwTestEntity + m_iHealth, 0 );
			int iTestTeam = ReadMemoryInt( dwTestEntity + m_iTeamNum, 0 );
			
			if ( iTestHealth > 0 && iTestHealth <= 300 && ( iTestTeam == 2 || iTestTeam == 3 ) )
			{
				Vec3 vecTestOrigin = GetEntityOrigin( dwTestEntity );
				printf_s( "Entity[%d]: 0x%p | HP: %d | Team: %d | Pos: (%.1f, %.1f, %.1f)\n", 
						 i, reinterpret_cast< void* >( dwTestEntity ), iTestHealth, iTestTeam,
						 vecTestOrigin.x, vecTestOrigin.y, vecTestOrigin.z );
				iValidEntities++;
				
				if ( iValidEntities >= 10 ) // Показываем первые 10 валидных
					break;
			}
		}
	}
	
	printf_s( "Found %d valid entities\n", iValidEntities );
}

bool SDK::WorldToScreen( const Vec3& vecWorld, Vec2& vecScreen )
{
	if ( g_dwViewMatrix == 0 || g_pD3Device == nullptr )
		return false;

	ViewMatrix vm = GetViewMatrix( );
	
	// Проверяем что матрица валидная (не нулевая)
	bool bMatrixValid = false;
	for ( int i = 0; i < 12; i++ )
	{
		if ( vm.matrix[i] != 0.0f )
		{
			bMatrixValid = true;
			break;
		}
	}
	
	if ( !bMatrixValid )
		return false;
	
	// Вычисляем w компонент
	float w = vm.matrix[12] * vecWorld.x + vm.matrix[13] * vecWorld.y + vm.matrix[14] * vecWorld.z + vm.matrix[15];

	if ( w < 0.001f )
		return false;

	// Вычисляем x и y в clip space
	float x = vm.matrix[0] * vecWorld.x + vm.matrix[1] * vecWorld.y + vm.matrix[2] * vecWorld.z + vm.matrix[3];
	float y = vm.matrix[4] * vecWorld.x + vm.matrix[5] * vecWorld.y + vm.matrix[6] * vecWorld.z + vm.matrix[7];

	D3DVIEWPORT9 viewport;
	if ( FAILED( g_pD3Device->GetViewport( &viewport ) ) )
		return false;

	float screenWidth = static_cast< float >( viewport.Width );
	float screenHeight = static_cast< float >( viewport.Height );

	// Преобразуем в экранные координаты
	float invW = 1.0f / w;
	vecScreen.x = ( screenWidth / 2.0f ) + ( 0.5f * x * invW * screenWidth );
	vecScreen.y = ( screenHeight / 2.0f ) - ( 0.5f * y * invW * screenHeight );

	return true;
}

uintptr_t SDK::GetEntityList( )
{
	// EntityList - это прямой адрес в памяти
	return g_dwEntityList;
}

uintptr_t SDK::GetLocalPlayer( )
{
	if ( g_dwLocalPlayer == 0 )
		return 0;

	// LocalPlayer - это указатель на локального игрока
	uintptr_t dwLocalPlayer = ReadMemoryPtr( g_dwLocalPlayer, 0 );
	
	return dwLocalPlayer;
}

bool SDK::InitializeDebugOverlay( )
{
	if ( g_pDebugOverlay != nullptr )
		return true;

	HMODULE hEngine = GetModuleHandleA( "engine.dll" );
	if ( hEngine == nullptr )
		return false;

	CreateInterfaceFn pCreateInterface = reinterpret_cast< CreateInterfaceFn >( GetProcAddress( hEngine, "CreateInterface" ) );
	if ( pCreateInterface == nullptr )
		return false;

	// Пробуем найти DebugOverlay
	char szName[ 64 ];
	for ( int i = 0; i < 10; i++ )
	{
		sprintf_s( szName, sizeof( szName ), "VDebugOverlay%03d", i );
		void* pInterface = pCreateInterface( szName, nullptr );
		if ( pInterface != nullptr )
		{
			g_pDebugOverlay = reinterpret_cast< IVDebugOverlay* >( pInterface );
			printf_s( "Found DebugOverlay: %s at 0x%p\n", szName, pInterface );
			return true;
		}
	}

	return false;
}

IVDebugOverlay* SDK::GetDebugOverlay( )
{
	return g_pDebugOverlay;
}

uintptr_t SDK::GetEntity( int iIndex )
{
	if ( iIndex < 0 || iIndex >= 64 )
		return 0;

	// Читаем напрямую из адреса: (g_ClientBase + dwEntityList) + (index * 0x10)
	// Это прямой массив указателей на сущности
	uintptr_t dwEntityAddress = g_dwEntityList + ( iIndex * 0x10 );
	
	if ( dwEntityAddress == 0 || dwEntityAddress < 0x10000 )
		return 0;

	// Проверяем доступность памяти
	if ( IsBadReadPtr( reinterpret_cast< void* >( dwEntityAddress ), sizeof( uintptr_t ) ) )
		return 0;

	// Читаем указатель на сущность
	return *reinterpret_cast< uintptr_t* >( dwEntityAddress );
}

Vec3 SDK::GetEntityOrigin( uintptr_t dwEntity )
{
	Vec3 vecOrigin = { 0.f, 0.f, 0.f };
	
	if ( dwEntity == 0 || dwEntity < 0x10000 )
		return vecOrigin;

	uintptr_t dwOriginAddress = dwEntity + m_vecOrigin;
	
	if ( dwOriginAddress == 0 || dwOriginAddress < 0x10000 )
		return vecOrigin;
	
	vecOrigin.x = ReadMemoryFloat( dwOriginAddress, 0.f );
	vecOrigin.y = ReadMemoryFloat( dwOriginAddress + 0x4, 0.f );
	vecOrigin.z = ReadMemoryFloat( dwOriginAddress + 0x8, 0.f );

	return vecOrigin;
}

int SDK::GetEntityTeam( uintptr_t dwEntity )
{
	if ( dwEntity == 0 || dwEntity < 0x10000 )
		return 0;

	uintptr_t dwTeamAddress = dwEntity + m_iTeamNum;
	return ReadMemoryInt( dwTeamAddress, 0 );
}

int SDK::GetEntityHealth( uintptr_t dwEntity )
{
	if ( dwEntity == 0 || dwEntity < 0x10000 )
		return 0;

	uintptr_t dwHealthAddress = dwEntity + m_iHealth;
	return ReadMemoryInt( dwHealthAddress, 0 );
}

bool SDK::IsValidEntity( uintptr_t dwEntity )
{
	if ( dwEntity == 0 || dwEntity < 0x10000 )
		return false;

	// Проверяем доступность памяти перед чтением
	if ( IsBadReadPtr( reinterpret_cast< void* >( dwEntity ), 0x1000 ) )
		return false;

	// Быстрая проверка - читаем здоровье и команду
	int iHealth = ReadMemoryInt( dwEntity + m_iHealth, 0 );
	int iTeam = ReadMemoryInt( dwEntity + m_iTeamNum, 0 );

	// Проверяем что здоровье валидное
	if ( iHealth <= 0 || iHealth > 300 )
		return false;

	// Команды: 0 = нет команды, 1 = наблюдатели, 2 = T, 3 = CT
	// Игнорируем наблюдателей и нет команды
	if ( iTeam < 2 || iTeam > 3 )
		return false;

	return true;
}

ViewMatrix SDK::GetViewMatrix( )
{
	ViewMatrix vm = { 0 };
	
	if ( g_dwViewMatrix == 0 || !IsValidPointer( g_dwViewMatrix ) )
		return vm;

	if ( !IsValidPointer( g_dwViewMatrix + ( sizeof( float ) * 16 ) - 1 ) )
		return vm;

	if ( !IsValidPointer( g_dwViewMatrix + ( sizeof( float ) * 16 ) - 1 ) )
	{
		memset( &vm.matrix, 0, sizeof( float ) * 16 );
		return vm;
	}
	
	memcpy( &vm.matrix, reinterpret_cast< void* >( g_dwViewMatrix ), sizeof( float ) * 16 );
	
	return vm;
}

bool SDK::WriteMemoryInt( uintptr_t dwAddress, int value )
{
	if ( dwAddress == 0 || dwAddress < 0x10000 || dwAddress > 0x7FFFFFFEFFFF )
		return false;
	
	// Проверяем доступность памяти для записи
	if ( IsBadWritePtr( reinterpret_cast< void* >( dwAddress ), sizeof( int ) ) )
		return false;
	
	*reinterpret_cast< int* >( dwAddress ) = value;
	return true;
}

int SDK::GetEntityFlags( uintptr_t dwEntity )
{
	if ( dwEntity == 0 || dwEntity < 0x10000 )
		return 0;
	
	uintptr_t dwFlagsAddress = dwEntity + m_fFlags;
	return ReadMemoryInt( dwFlagsAddress, 0 );
}

bool SDK::SetForceJump( int value )
{
	if ( g_dwForceJump == 0 )
		return false;
	
	return WriteMemoryInt( g_dwForceJump, value );
}

