/*
* cocoaWrapper.cpp
*
*  Created on: Aug 10, 2015
*      Author: Roger Dass
*		Copyright Frustum Interactive Inc. - All rights reserved.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#if FI_GFX_METAL
#else
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#endif

#include "fi/app/cocoaWrapper.h"

extern "C" void CWOpenWindowC(int x0,int y0,int wid,int hei,int useDoubleBuffer, float *scaleFactor, bool sizeInPixels);
extern "C" void CWGetWindowSizeC(int *wid,int *hei);
extern "C" int CWConsumeResizeEventC(int *wid,int *hei);
extern "C" void CWGetScreenSizeC(int *w, int *h);
extern "C" void CWPollDeviceC(void);
extern "C" void CWWaitForEventsC(int timeoutMs);
extern "C" void CWFocusWindowC(void);
extern "C" bool CWConsumeRedrawEventC(void);
extern "C" void CWSetLiveResizeDrawCallbackC(CWLiveResizeDrawCallback cb);
extern "C" void CWSleepC(int ms);
extern "C" int CWPassedTimeC(void);
extern "C" void CWMouseC(int *lb,int *mb,int *rb,int *mx,int *my);
extern "C" int CWGetMouseEventC(int *lb,int *mb,int *rb,int *mx,int *my,float *dx,float *dy,bool *control);
extern "C" void CWSwapBufferC(void);
extern "C" void CWWaitForDisplayRefreshC(void);
extern "C" eKeyCode CWInkeyC(bool *pressed);
extern "C" char CWInkeyCharC(void);
extern "C" int CWKeyStateC(eKeyCode kc);
extern "C" void CWChangeToProgramDirC(void);
extern "C" int CWCheckQuitMessageC(void);
extern "C" void CWWarpMouseCursorPositionC(unsigned x, unsigned y);
extern "C" void CWWarpMouseCursorPositionInWindowC(unsigned x, unsigned y);
extern "C" void CWSetVSyncC(int enabled, int monitorDisplayRefresh);

#if FI_GFX_METAL
	extern "C" void* CWGetMetalLayerC(void);
	extern "C" void* CWGetNativeViewC(void);

	void* CWGetMetalLayer() { return CWGetMetalLayerC(); }
	void* CWGetNativeView() { return CWGetNativeViewC(); }
#endif



void CWOpenWindow(int x0, int y0, int width, int height, int useDoubleBuffer, float *scaleFactor, bool sizeInPixels)
{
	CWOpenWindowC(x0,y0,width,height,useDoubleBuffer, scaleFactor, sizeInPixels);
}

void CWGetWindowSize(int &width,int &height)
{
	CWGetWindowSizeC(&width, &height);
}

int CWConsumeResizeEvent(int *width, int *height)
{
	return CWConsumeResizeEventC(width, height);
}

void CWGetScreenSize(int &w, int &h)
{
	CWGetScreenSizeC(&w, &h);
}

void CWPollDevice(void)
{
	CWPollDeviceC();
}

void CWWaitForEvents(int timeoutMs)
{
	CWWaitForEventsC(timeoutMs);
}

void CWFocusWindow()
{
	CWFocusWindowC();
}

bool CWConsumeRedrawEvent()
{
	return CWConsumeRedrawEventC();
}

void CWSetLiveResizeDrawCallback(CWLiveResizeDrawCallback cb)
{
	CWSetLiveResizeDrawCallbackC(cb);
}

void CWSleep(int ms)
{
	CWSleepC(ms);
}

int CWPassedTime(void)
{
	return CWPassedTimeC();
}

void CWGetMouseState(int *lb, int *mb, int *rb, int *mx, int *my)
{
	CWMouseC(lb,mb,rb,mx,my);
}

int CWGetMouseEvent(int *lb,int *mb,int *rb,int *mx,int *my,float *dx,float *dy,bool *control)
{
	float dummyDx = 0.0f;
	float dummyDy = 0.0f;
	if(!dx) dx = &dummyDx;
	if(!dy) dy = &dummyDy;
	return CWGetMouseEventC(lb,mb,rb,mx,my,dx,dy,control);
}

void CWSwapBuffers(void)
{
	CWSwapBufferC();
}

void CWWaitForDisplayRefresh(void)
{
	CWWaitForDisplayRefreshC();
}

eKeyCode CWInkey(void)
{
	return CWInkeyC(nullptr);
}

eKeyCode CWInkey(bool &pressed)
{
	return CWInkeyC(&pressed);
}

char CWInkeyChar(void)
{
	return CWInkeyCharC();
}

int CWGetKeyState(eKeyCode kc)
{
	return CWKeyStateC(kc);
}

int CWCheckQuitMessage(void)
{
	return CWCheckQuitMessageC();
}

void CWChangeToProgramDir(void)
{
	CWChangeToProgramDirC();
}

void CWWarpMouseCursorPosition(unsigned x, unsigned y)
{
	CWWarpMouseCursorPositionC(x, y);
}

void CWWarpMouseCursorPositionInWindow(unsigned x, unsigned y)
{
	CWWarpMouseCursorPositionInWindowC(x, y);
}

void CWSetVSync(bool enabled)
{
	CWSetVSync(enabled, true);
}

void CWSetVSync(bool enabled, bool monitorDisplayRefresh)
{
	CWSetVSyncC(enabled, monitorDisplayRefresh);
}
