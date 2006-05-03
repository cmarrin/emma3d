/* -*- Mode: C++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */
/* ***** BEGIN LICENSE BLOCK *****
* Version: NPL 1.1/GPL 2.0/LGPL 2.1
*
* The contents of this file are subject to the Netscape Public License
* Version 1.1 (the "License"); you may not use this file except in
* compliance with the License. You may obtain a copy of the License at
* http://www.mozilla.org/NPL/
*
* Software distributed under the License is distributed on an "AS IS" basis,
* WITHOUT WARRANTY OF ANY KIND, either express or implied. See the License
* for the specific language governing rights and limitations under the
* License.
*
* The Original Code is mozilla.org code.
*
* The Initial Developer of the Original Code is 
* Netscape Communications Corporation.
* Portions created by the Initial Developer are Copyright (C) 1998
* the Initial Developer. All Rights Reserved.
*
* Contributor(s):
*
* Alternatively, the contents of this file may be used under the terms of
* either the GNU General Public License Version 2 or later (the "GPL"), or 
* the GNU Lesser General Public License Version 2.1 or later (the "LGPL"),
* in which case the provisions of the GPL or the LGPL are applicable instead
* of those above. If you wish to allow use of your version of this file only
* under the terms of either the GPL or the LGPL, and not to allow others to
* use your version of this file under the terms of the NPL, indicate your
* decision by deleting the provisions above and replace them with the notice
* and other provisions required by the GPL or the LGPL. If you do not delete
* the provisions above, a recipient may use your version of this file under
* the terms of any one of the NPL, the GPL or the LGPL.
*
* ***** END LICENSE BLOCK ***** */

#ifndef __PLUGIN_H__
#define __PLUGIN_H__

#include "pluginbase.h"

#define FUSION_INT32_DEFINED

#include "Emma.h"
#include "EmmaIBaseApp.h"
#include "EmmaIInstance.h"
#include "EmmaIWindow.h"
#include "IAppHttpCallback.h"
#include "EmmaAppHttp.h"
#include "FusionString.h"


class nsPluginInstance :
	public Emma::IAppHttpCallback,
	public nsPluginInstanceBase,  
	public Emma::IWindow,
	public Emma::ExternalCallHandler
{
public:
	nsPluginInstance(nsPluginCreateData*); //NPP aInstance);
	~nsPluginInstance();

	//IWindow
	virtual void * getHandle()
	{
		return mhWnd;
	}
	virtual unsigned int getWidth()
	{
		return myWidth;
	}
	virtual unsigned int getHeight()
	{
		return myHeight;
	}



	NPBool init(NPWindow* aWindow);
	void shut();
	NPBool isInitialized();

	// overridden from nsPluginInstanceBase

	// we need to provide implementation of this method as it will be
	// used by Mozilla to retrive the scriptable peer
	virtual NPError		GetValue(NPPVariable variable, void *value);

	virtual NPError		NewStream(NPMIMEType type, NPStream* stream, 
                            NPBool seekable, uint16* stype);
	virtual int32		WriteReady (NPStream *stream);
	virtual int32		Write (NPStream *stream, int32 offset, int32 len, void *buffer);
	virtual NPError		DestroyStream (NPStream *stream, NPError reason);
	virtual void		URLNotify(const char* url, NPReason reason, void* notifyData);
	// end overridden


	// overridden from ExternalCallHandler
	virtual bool		handleExternalCall(const char* func, 
											const Fusion::Vector<const char*>& args);

	// locals
	void showVersion();
	void clear();

	static LRESULT CALLBACK	kbHookProc(int code, WPARAM wParam, LPARAM lParam);

	void				setHeight(unsigned int v) {	myHeight = v; }
	void				setWidth(unsigned int v) {	myWidth = v; }

	NPP&				getNPP() { return mInstance; }

	virtual Emma::IInstance*	getEmmaInstance() { return myEmmaInstance; }

	//Emma::IAppHttpCallback
	virtual bool				callGetUrl(char*myURL, void* data);
	// end Emma::IAppHttpCallback

	NPObject*			getWindowObj()				{ return myWindowObj; }
	NPObject*			getScriptableObject();

private:
	void				_resolveSRC();
	void				_createInstance();

	NPP					mInstance;
	NPObject*			myWindowObj;

	NPBool				mInitialized;
	HWND				mhWnd;
	NPObject*			myScriptableObject;
	Emma::IInstance*	myEmmaInstance;
	Fusion::String	mySRC;
	Fusion::String	myResolvedSRC;

	unsigned int		myHeight;
	unsigned int		myWidth;

	bool				mybCalledSetSRC;

	WNDPROC				mylpOldProc;
    HHOOK				myKeyboardHook;

	Emma::AppHttpFactory	myHttpFactory;

public:
	char mString[128];
};

#endif // __PLUGIN_H__
