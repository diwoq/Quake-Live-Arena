/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

#ifdef _WIN32

#define COBJMACROS
#define INITGUID
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_4.h>

#include "../qcommon/q_shared.h"
#include "tr_screen.h"

#define SCREEN_AWAKE_MS 16

typedef HRESULT ( WINAPI *createFactory_t )( REFIID riid, void **factory );

static struct {
	HANDLE thread;
	HANDLE stop;
	LUID luid;
} screen;

#define SCREEN_RELEASE( type, object ) do { if ( object ) { type##_Release( object ); object = NULL; } } while ( 0 )

static qboolean Screen_Adapter( HWND window, LUID *luid ) {
	DISPLAYCONFIG_PATH_INFO *paths;
	DISPLAYCONFIG_MODE_INFO *modes;
	DISPLAYCONFIG_SOURCE_DEVICE_NAME name;
	MONITORINFOEXW monitor;
	UINT32 pathCount = 0, modeCount = 0, i;
	qboolean found = qfalse;

	monitor.cbSize = sizeof( monitor );
	if ( !GetMonitorInfoW( MonitorFromWindow( window, MONITOR_DEFAULTTONEAREST ), (MONITORINFO *)&monitor ) ||
		GetDisplayConfigBufferSizes( QDC_ONLY_ACTIVE_PATHS, &pathCount, &modeCount ) != ERROR_SUCCESS || !pathCount ) {
		return qfalse;
	}

	paths = (DISPLAYCONFIG_PATH_INFO *)HeapAlloc( GetProcessHeap(), HEAP_ZERO_MEMORY, pathCount * sizeof( *paths ) );
	modes = (DISPLAYCONFIG_MODE_INFO *)HeapAlloc( GetProcessHeap(), HEAP_ZERO_MEMORY, ( modeCount + 1 ) * sizeof( *modes ) );

	if ( paths && modes && QueryDisplayConfig( QDC_ONLY_ACTIVE_PATHS, &pathCount, paths, &modeCount, modes, NULL ) == ERROR_SUCCESS ) {
		for ( i = 0; i < pathCount; i++ ) {
			name.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
			name.header.size = sizeof( name );
			name.header.adapterId = paths[i].sourceInfo.adapterId;
			name.header.id = paths[i].sourceInfo.id;
			if ( DisplayConfigGetDeviceInfo( &name.header ) == ERROR_SUCCESS && !lstrcmpW( name.viewGdiDeviceName, monitor.szDevice ) ) {
				*luid = paths[i].sourceInfo.adapterId;
				found = qtrue;
				break;
			}
		}
	}

	HeapFree( GetProcessHeap(), 0, modes );
	HeapFree( GetProcessHeap(), 0, paths );

	return found;
}

qboolean Screen_OnOtherGPU( void *window, const byte *luid ) {
	LUID owner;

	return Screen_Adapter( (HWND)window, &owner ) && memcmp( &owner, luid, sizeof( owner ) ) ? qtrue : qfalse;
}

static DWORD WINAPI Screen_Thread( void *unused ) {
	static const FLOAT black[4];
	HMODULE d3d11Library = LoadLibraryExW( L"d3d11.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32 );
	HMODULE dxgiLibrary = LoadLibraryExW( L"dxgi.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32 );
	PFN_D3D11_CREATE_DEVICE createDevice = d3d11Library ? (PFN_D3D11_CREATE_DEVICE)GetProcAddress( d3d11Library, "D3D11CreateDevice" ) : NULL;
	createFactory_t createFactory = dxgiLibrary ? (createFactory_t)GetProcAddress( dxgiLibrary, "CreateDXGIFactory1" ) : NULL;
	D3D11_TEXTURE2D_DESC desc;
	IDXGIFactory4 *factory = NULL;
	IDXGIAdapter1 *adapter = NULL;
	ID3D11Device *device = NULL;
	ID3D11DeviceContext *context = NULL;
	ID3D11Texture2D *texture = NULL;
	ID3D11RenderTargetView *view = NULL;

	ZeroMemory( &desc, sizeof( desc ) );
	desc.Width = 64;
	desc.Height = 64;
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.BindFlags = D3D11_BIND_RENDER_TARGET;

	if ( createDevice && createFactory &&
		SUCCEEDED( createFactory( &IID_IDXGIFactory4, (void **)&factory ) ) &&
		SUCCEEDED( IDXGIFactory4_EnumAdapterByLuid( factory, screen.luid, &IID_IDXGIAdapter1, (void **)&adapter ) ) &&
		SUCCEEDED( createDevice( (IDXGIAdapter *)adapter, D3D_DRIVER_TYPE_UNKNOWN, NULL,
			D3D11_CREATE_DEVICE_SINGLETHREADED | D3D11_CREATE_DEVICE_PREVENT_INTERNAL_THREADING_OPTIMIZATIONS,
			NULL, 0, D3D11_SDK_VERSION, &device, NULL, &context ) ) &&
		SUCCEEDED( ID3D11Device_CreateTexture2D( device, &desc, NULL, &texture ) ) &&
		SUCCEEDED( ID3D11Device_CreateRenderTargetView( device, (ID3D11Resource *)texture, NULL, &view ) ) ) {
		while ( WaitForSingleObject( screen.stop, SCREEN_AWAKE_MS ) == WAIT_TIMEOUT ) {
			ID3D11DeviceContext_ClearRenderTargetView( context, view, black );
			ID3D11DeviceContext_Flush( context );
		}
	}

	SCREEN_RELEASE( ID3D11RenderTargetView, view );
	SCREEN_RELEASE( ID3D11Texture2D, texture );
	SCREEN_RELEASE( ID3D11DeviceContext, context );
	SCREEN_RELEASE( ID3D11Device, device );
	SCREEN_RELEASE( IDXGIAdapter1, adapter );
	SCREEN_RELEASE( IDXGIFactory4, factory );

	return 0;
}

void Screen_KeepAwake( void *window, const byte *luid ) {
	if ( screen.thread || !Screen_Adapter( (HWND)window, &screen.luid ) || !memcmp( &screen.luid, luid, sizeof( LUID ) ) ) {
		return;
	}
	if ( !screen.stop ) {
		screen.stop = CreateEventW( NULL, TRUE, FALSE, NULL );
	}
	if ( screen.stop ) {
		screen.thread = CreateThread( NULL, 0, Screen_Thread, NULL, 0, NULL );
	}
}

void Screen_LetSleep( void ) {
	if ( screen.thread ) {
		SetEvent( screen.stop );
		WaitForSingleObject( screen.thread, INFINITE );
		CloseHandle( screen.thread );
		screen.thread = NULL;
	}
	if ( screen.stop ) {
		CloseHandle( screen.stop );
		screen.stop = NULL;
	}
}

#endif
