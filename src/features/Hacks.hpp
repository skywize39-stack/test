#pragma once
#include "../core/SDK.hpp"
#include "../core/D3D.hpp"

namespace Hacks
{
	void OnRender( );
	void HandleMenu( );
	void DrawMenu( );
	void RenderESP( );
	void RunBhop( );
	void DrawLine( float x1, float y1, float x2, float y2, Color col );
	void DrawRect( float x, float y, float width, float height, Color col );
	void DrawFilledRect( float x, float y, float width, float height, Color col );
}
