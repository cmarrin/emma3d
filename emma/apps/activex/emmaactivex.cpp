// emmaactivex.cpp : Implementation of DLL Exports.
//
// Note: COM+ 1.0 Information:
//      Please remember to run Microsoft Transaction Explorer to install the component(s).
//      Registration is not done by default. 

#include "stdafx.h"
#include "resource.h"
#include "compreg.h"

// The module attribute causes DllMain, DllRegisterServer and DllUnregisterServer to be automatically implemented for you
[ module(dll, uuid = "{E8CB7B69-77FF-46FB-B2D5-FA7A787A4E22}", 
		 name = "EmmaActiveXControl", 
		 helpstring = "Emma ActiveX 1.0 Type Library",
		 resource_name = "IDR_EMMAACTIVEX", 
		 custom = { "a817e7a1-43fa-11d0-9e44-00aa00b6770a", "{E09AC169-F78E-4A73-8BAB-3EEAB64FC862}"}) ]
class CemmaactivexModule
{
public:
// Override CAtlDllModuleT members
};
		 
