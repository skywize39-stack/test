#include "Hacks.hpp"
#include "../core/SDK.hpp"
#include "../core/GlobalVars.hpp"
#include "../core/D3D.hpp"

void Hacks::OnRender( )
{
	// Watermark
	D3D::DrawString( { 10.f, 10.f }, { 83U, 230U, 79U, 255U }, "DX9 Cheat Base - CS:GO ESP" );

	if ( g_pD3Device == nullptr || SDK::g_dwClientBase == 0 )
		return;

	// Обработка меню
	HandleMenu( );

	// Рисуем меню если открыто
	if ( g_bMenuOpen )
	{
		DrawMenu( );
	}

	// ESP через DebugOverlay (работает лучше чем D3D)
	if ( g_bESPEnabled )
	{
		RenderESP( );
	}

	// Bhop
	if ( g_bBhopEnabled )
	{
		RunBhop( );
	}
}

void Hacks::HandleMenu( )
{
	// Обработка INSERT для открытия/закрытия меню
	static bool bInsertPressed = false;
	bool bInsertDown = ( GetAsyncKeyState( VK_INSERT ) & 0x8000 ) != 0;

	if ( bInsertDown && !bInsertPressed )
	{
		g_bMenuOpen = !g_bMenuOpen;
		bInsertPressed = true;
	}
	else if ( !bInsertDown )
	{
		bInsertPressed = false;
	}

	// Обработка кнопок меню
	if ( g_bMenuOpen )
	{
		static bool bKeysPressed[ 10 ] = { false };
		
		// Toggle ESP
		if ( GetAsyncKeyState( '1' ) & 1 && !bKeysPressed[ 0 ] )
		{
			g_bESPEnabled = !g_bESPEnabled;
			bKeysPressed[ 0 ] = true;
		}
		else if ( !( GetAsyncKeyState( '1' ) & 1 ) )
		{
			bKeysPressed[ 0 ] = false;
		}

		// Toggle Boxes
		if ( GetAsyncKeyState( '2' ) & 1 && !bKeysPressed[ 1 ] )
		{
			g_bESPBoxes = !g_bESPBoxes;
			bKeysPressed[ 1 ] = true;
		}
		else if ( !( GetAsyncKeyState( '2' ) & 1 ) )
		{
			bKeysPressed[ 1 ] = false;
		}

		// Toggle Names
		if ( GetAsyncKeyState( '3' ) & 1 && !bKeysPressed[ 2 ] )
		{
			g_bESPNames = !g_bESPNames;
			bKeysPressed[ 2 ] = true;
		}
		else if ( !( GetAsyncKeyState( '3' ) & 1 ) )
		{
			bKeysPressed[ 2 ] = false;
		}

		// Toggle Health
		if ( GetAsyncKeyState( '4' ) & 1 && !bKeysPressed[ 3 ] )
		{
			g_bESPHealth = !g_bESPHealth;
			bKeysPressed[ 3 ] = true;
		}
		else if ( !( GetAsyncKeyState( '4' ) & 1 ) )
		{
			bKeysPressed[ 3 ] = false;
		}

		// Toggle Bhop
		if ( GetAsyncKeyState( '5' ) & 1 && !bKeysPressed[ 4 ] )
		{
			g_bBhopEnabled = !g_bBhopEnabled;
			bKeysPressed[ 4 ] = true;
		}
		else if ( !( GetAsyncKeyState( '5' ) & 1 ) )
		{
			bKeysPressed[ 4 ] = false;
		}
	}
}

void Hacks::DrawMenu( )
{
	if ( g_pD3Device == nullptr )
		return;

	D3DVIEWPORT9 viewport;
	if ( FAILED( g_pD3Device->GetViewport( &viewport ) ) )
		return;

	float screenWidth = static_cast< float >( viewport.Width );
	float screenHeight = static_cast< float >( viewport.Height );

	// Улучшенный дизайн меню
	float menuX = screenWidth / 2.0f - 220.0f;
	float menuY = screenHeight / 2.0f - 250.0f;
	float menuWidth = 440.0f;
	float menuHeight = 500.0f;

	// Тень меню
	DrawFilledRect( menuX + 4.0f, menuY + 4.0f, menuWidth, menuHeight, { 0U, 0U, 0U, 180U } );
	
	// Основной фон с градиентом эффектом (темный)
	DrawFilledRect( menuX, menuY, menuWidth, menuHeight, { 18U, 18U, 25U, 250U } );
	
	// Верхняя полоса с градиентом
	DrawFilledRect( menuX, menuY, menuWidth, 50.0f, { 25U, 25U, 35U, 255U } );
	
	// Красивая рамка (двойная)
	DrawRect( menuX, menuY, menuWidth, menuHeight, { 60U, 120U, 220U, 255U } );
	DrawRect( menuX + 1.0f, menuY + 1.0f, menuWidth - 2.0f, menuHeight - 2.0f, { 100U, 150U, 255U, 200U } );
	
	// Верхняя линия под заголовком
	DrawFilledRect( menuX, menuY + 50.0f, menuWidth, 2.0f, { 100U, 150U, 255U, 255U } );

	// Заголовок с эффектом
	D3D::DrawString( { menuX + 15.0f, menuY + 15.0f }, { 100U, 200U, 255U, 255U }, "CS:GO Cheat Menu", true, false );
	
	float yPos = menuY + 75.0f;
	float spacing = 38.0f;
	float itemHeight = 32.0f;

	// Функция для рисования пункта меню
	auto DrawMenuItem = [&]( const char* key, const char* name, bool enabled, float y ) {
		// Фон пункта меню
		Color bgColor = enabled ? Color{ 30U, 60U, 30U, 200U } : Color{ 60U, 30U, 30U, 200U };
		DrawFilledRect( menuX + 15.0f, y - 2.0f, menuWidth - 30.0f, itemHeight, bgColor );
		
		// Рамка пункта
		Color borderColor = enabled ? Color{ 0U, 200U, 0U, 150U } : Color{ 200U, 0U, 0U, 150U };
		DrawRect( menuX + 15.0f, y - 2.0f, menuWidth - 30.0f, itemHeight, borderColor );
		
		// Текст
		char szText[ 128 ];
		sprintf_s( szText, sizeof( szText ), "[%s] %s: %s", key, name, enabled ? "ON" : "OFF" );
		Color textColor = enabled ? Color{ 100U, 255U, 100U, 255U } : Color{ 255U, 100U, 100U, 255U };
		D3D::DrawString( { menuX + 25.0f, y + 5.0f }, textColor, szText, true, false );
	};

	// ESP Enabled
	DrawMenuItem( "1", "ESP", g_bESPEnabled, yPos );
	yPos += spacing;

	// ESP Boxes
	DrawMenuItem( "2", "Boxes", g_bESPBoxes, yPos );
	yPos += spacing;

	// ESP Names
	DrawMenuItem( "3", "Names", g_bESPNames, yPos );
	yPos += spacing;

	// ESP Health
	DrawMenuItem( "4", "Health", g_bESPHealth, yPos );
	yPos += spacing;

	// Bhop
	DrawMenuItem( "5", "Bhop", g_bBhopEnabled, yPos );
	yPos += spacing * 1.5f;

	// Разделитель перед подсказками
	DrawFilledRect( menuX + 15.0f, yPos, menuWidth - 30.0f, 1.0f, { 100U, 150U, 255U, 150U } );
	yPos += 15.0f;

	// Подсказки с улучшенным стилем
	D3D::DrawString( { menuX + 20.0f, yPos }, { 150U, 180U, 220U, 255U }, "Press INSERT to toggle menu", true, false );
	yPos += spacing - 10.0f;
	D3D::DrawString( { menuX + 20.0f, yPos }, { 150U, 180U, 220U, 255U }, "Press number keys to toggle options", true, false );
	yPos += spacing - 10.0f;
	D3D::DrawString( { menuX + 20.0f, yPos }, { 120U, 150U, 200U, 255U }, "Hold SPACE for Bhop (when enabled)", true, false );
}

void Hacks::RenderESP( )
{
	// Используем DebugOverlay для рисования ESP
	IVDebugOverlay* pOverlay = SDK::GetDebugOverlay( );
	if ( pOverlay == nullptr )
		return;

	if ( SDK::g_dwClientBase == 0 )
		return;

	// Получаем локального игрока
	uintptr_t dwLocalPlayer = SDK::GetLocalPlayer( );
	if ( dwLocalPlayer == 0 )
		return;

	int iLocalTeam = SDK::GetEntityTeam( dwLocalPlayer );
	if ( iLocalTeam < 2 || iLocalTeam > 3 )
		return;

	// Рендерим ESP для всех игроков (начинаем с индекса 1, так как 0 обычно World)
	for ( int i = 1; i < 64; i++ )
	{
		uintptr_t dwEntity = SDK::GetEntity( i );
		
		if ( dwEntity == 0 )
			continue;
		
		if ( dwEntity == dwLocalPlayer )
			continue;

		// Проверяем здоровье и команду напрямую
		int iHealth = SDK::GetEntityHealth( dwEntity );
		if ( iHealth < 1 || iHealth > 1337 )
			continue;

		int iTeam = SDK::GetEntityTeam( dwEntity );
		
		// Показываем только врагов (T или CT)
		if ( iTeam == iLocalTeam )
			continue;
		
		if ( iTeam != 2 && iTeam != 3 )
			continue;

		// Получаем координаты
		Vec3 vecOrigin = SDK::GetEntityOrigin( dwEntity );
		
		// Проверяем что координаты валидные
		if ( vecOrigin.x == 0.f && vecOrigin.y == 0.f && vecOrigin.z == 0.f )
			continue;
		
		// Проверяем что координаты разумные
		if ( vecOrigin.x < -10000.f || vecOrigin.x > 10000.f ||
			 vecOrigin.y < -10000.f || vecOrigin.y > 10000.f ||
			 vecOrigin.z < -10000.f || vecOrigin.z > 10000.f )
			continue;

		// Преобразуем Vec3 в Vector для DebugOverlay
		Vector pos = { vecOrigin.x, vecOrigin.y, vecOrigin.z };

		// Рисуем простой бокс через DebugOverlay
		if ( g_bESPBoxes )
		{
			// Размеры бокса вокруг игрока
			Vector mins = { -16.0f, -16.0f, 0.0f };
			Vector maxs = { 16.0f, 16.0f, 72.0f };
			Vector orientation = { 0.0f, 0.0f, 0.0f };
			
			// Цвет в зависимости от команды
			int r = 255, g = 0, b = 0; // Красный для T
			if ( iTeam == 3 ) // CT - синий
			{
				r = 0;
				g = 100;
				b = 255;
			}
			
			// Рисуем бокс через DebugOverlay (он сам преобразует 3D->2D)
			pOverlay->AddBoxOverlay( pos, mins, maxs, orientation, r, g, b, 200, 0.05f );
		}

		// Рисуем health bar через DebugOverlay (используем текстовый оверлей)
		if ( g_bESPHealth )
		{
			Vector healthPos = pos;
			healthPos.z += 80.0f; // Немного выше бокса
			
			char szHealth[ 32 ];
			sprintf_s( szHealth, sizeof( szHealth ), "HP: %d", iHealth );
			
			// Цвет текста в зависимости от здоровья
			float healthPercent = static_cast< float >( iHealth ) / 100.0f;
			if ( healthPercent > 1.0f ) healthPercent = 1.0f;
			
			float textR = 1.0f, textG = 1.0f, textB = 1.0f;
			if ( healthPercent > 0.5f )
			{
				// Зеленый -> Желтый
				float factor = ( healthPercent - 0.5f ) * 2.0f;
				textR = 1.0f - factor;
				textG = 1.0f;
				textB = 0.0f;
			}
			else
			{
				// Желтый -> Красный
				float factor = healthPercent * 2.0f;
				textR = 1.0f;
				textG = factor;
				textB = 0.0f;
			}
			
			// Рисуем текст здоровья (r, g, b, a в диапазоне 0.0-1.0)
			pOverlay->AddTextOverlayRGB( healthPos, 0.05f, textR, textG, textB, 1.0f, szHealth );
		}
	}
}

void Hacks::RunBhop( )
{
	if ( SDK::g_dwClientBase == 0 || SDK::g_dwForceJump == 0 )
		return;

	// Проверяем нажата ли клавиша SPACE
	if ( GetAsyncKeyState( VK_SPACE ) & 0x8000 )
	{
		uintptr_t localPlayer = SDK::GetLocalPlayer( );

		if ( localPlayer != 0 )
		{
			// Получаем флаги игрока
			int flags = SDK::GetEntityFlags( localPlayer );

			// FL_ONGROUND = (1 << 0) = 1
			const int FL_ONGROUND = ( 1 << 0 );

			if ( flags & FL_ONGROUND )
			{
				// Игрок на земле - прыгаем
				SDK::SetForceJump( 5 ); // +jump
			}
			else
			{
				// Игрок в воздухе - отпускаем прыжок
				SDK::SetForceJump( 4 ); // -jump
			}
		}
	}
	else
	{
		// SPACE не нажата - отпускаем прыжок
		SDK::SetForceJump( 4 ); // -jump
	}
}

void Hacks::DrawLine( float x1, float y1, float x2, float y2, Color col )
{
	if ( g_pD3Device == nullptr )
		return;

	struct Vertex
	{
		float x, y, z, rhw;
		D3DCOLOR color;
	};

	Vertex vertices[ 2 ] = {
		{ x1, y1, 0.0f, 1.0f, col.GetD3DColor( ) },
		{ x2, y2, 0.0f, 1.0f, col.GetD3DColor( ) }
	};

	IDirect3DStateBlock9* pStateBlock = nullptr;
	if ( FAILED( g_pD3Device->CreateStateBlock( D3DSBT_ALL, &pStateBlock ) ) )
		return;

	if ( pStateBlock == nullptr )
		return;

	pStateBlock->Capture( );

	g_pD3Device->SetRenderState( D3DRS_LIGHTING, FALSE );
	g_pD3Device->SetRenderState( D3DRS_ZENABLE, D3DZB_FALSE );
	g_pD3Device->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
	g_pD3Device->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
	g_pD3Device->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
	g_pD3Device->SetFVF( D3DFVF_XYZRHW | D3DFVF_DIFFUSE );
	g_pD3Device->DrawPrimitiveUP( D3DPT_LINELIST, 1, vertices, sizeof( Vertex ) );

	pStateBlock->Apply( );
	pStateBlock->Release( );
}

void Hacks::DrawRect( float x, float y, float width, float height, Color col )
{
	DrawLine( x, y, x + width, y, col );
	DrawLine( x + width, y, x + width, y + height, col );
	DrawLine( x + width, y + height, x, y + height, col );
	DrawLine( x, y + height, x, y, col );
}

void Hacks::DrawFilledRect( float x, float y, float width, float height, Color col )
{
	if ( g_pD3Device == nullptr )
		return;

	struct Vertex
	{
		float x, y, z, rhw;
		D3DCOLOR color;
	};

	Vertex vertices[ 4 ] = {
		{ x, y, 0.0f, 1.0f, col.GetD3DColor( ) },
		{ x + width, y, 0.0f, 1.0f, col.GetD3DColor( ) },
		{ x, y + height, 0.0f, 1.0f, col.GetD3DColor( ) },
		{ x + width, y + height, 0.0f, 1.0f, col.GetD3DColor( ) }
	};

	IDirect3DStateBlock9* pStateBlock = nullptr;
	if ( FAILED( g_pD3Device->CreateStateBlock( D3DSBT_ALL, &pStateBlock ) ) )
		return;

	if ( pStateBlock == nullptr )
		return;

	pStateBlock->Capture( );

	g_pD3Device->SetRenderState( D3DRS_LIGHTING, FALSE );
	g_pD3Device->SetRenderState( D3DRS_ZENABLE, D3DZB_FALSE );
	g_pD3Device->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
	g_pD3Device->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
	g_pD3Device->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
	g_pD3Device->SetFVF( D3DFVF_XYZRHW | D3DFVF_DIFFUSE );
	g_pD3Device->DrawPrimitiveUP( D3DPT_TRIANGLESTRIP, 2, vertices, sizeof( Vertex ) );

	pStateBlock->Apply( );
	pStateBlock->Release( );
}
