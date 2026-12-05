/**
 * @file types.h
 *
 * Include OS headers and set compiler state.
 */
#ifndef _TYPES_H
#define _TYPES_H

#define WIN32_LEAN_AND_MEAN

#include "resource.h"

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <ddraw.h>
#include <dsound.h>
// ZZDECL<n>(p): n unused declarations, named zzdecl<p>... VC5's register allocation and instruction order depend
// on how many names were declared before the globals a function uses (modulo 64); these stand in for
// declarations of the original headers that are not known yet.
#define ZZDECL(p)    extern int zzdecl##p;
#define ZZDECL4(p)   ZZDECL(p##0) ZZDECL(p##1) ZZDECL(p##2) ZZDECL(p##3)
#define ZZDECL8(p)   ZZDECL4(p##0) ZZDECL4(p##1)
#define ZZDECL16(p)  ZZDECL8(p##0) ZZDECL8(p##1)
#define ZZDECL32(p)  ZZDECL16(p##0) ZZDECL16(p##1)
#ifdef DX7_SDK
// Diablo 1.09 was compiled against DirectX 7 SDK headers (ddraw.h, dsound.h, d3dtypes.h). The copies we build
// with (August 2000) declare 4 more names than the originals did (modulo 64): 60 make up the difference.
ZZDECL32(1) ZZDECL16(2) ZZDECL8(3) ZZDECL4(4)
#endif
#include <io.h>
#include <limits.h>
#include <math.h>
#include <time.h>
#include <process.h>
#include <shlobj.h>
#include <shellapi.h>

#ifdef __GNUC__
#include <ctype.h>
#endif

// tell Visual C++ to shut the hell up
#ifdef _MSC_VER
#pragma warning(disable : 4305) // truncation of int
#pragma warning(disable : 4018) // signed/unsigned mismatch
#pragma warning(disable : 4700) // used without having been initialized
#pragma warning(disable : 4244) // conversion loss
#pragma warning(disable : 4146) // negative unsigned
#pragma warning(disable : 4996) // deprecation warning
#pragma warning(disable : 4309) // VC2017: truncation of constant value
#pragma warning(disable : 4267) // VC2017: conversion from 'size_t' to 'char'
#pragma warning(disable : 4302) // VC2017: type cast truncation
#pragma warning(disable : 4334) // VC2017: result of 32-bit shift implicitly converted to 64 bits
#endif

#include "defs.h"
#include "enums.h"
#include "structs.h"
#if VERSION == 108
// 1.08's headers declared about 23 names more than ours (modulo 64; 21-25 all match) before the globals of
// items.cpp and control.cpp (SpawnHealer, CalcPlrItemVals, DrawSpellList); which ones is unknown.
ZZDECL16(5) ZZDECL4(6) ZZDECL(70) ZZDECL(71) ZZDECL(72)
#endif

#if (_MSC_VER >= 800) && (_MSC_VER <= 1200)
#define USE_ASM
#endif

// If defined, use copy protection [Default -> Defined]
#if !defined(_DEBUG) && !defined(SPAWN)
#define COPYPROT
#endif

// If defined, don't reload for debuggers [Default -> Undefined]
// Note that with patch 1.03 the command line was hosed, this is required to pass arguments to the game
#ifdef _DEBUG
#define DEBUGGER
#endif

// If defined, don't fry the CPU [Default -> Undefined]
#ifdef _DEBUG
#define SLEEPFIX
#endif

// If defined, fix palette glitch in Windows Vista+ [Default -> Undefined]
//#define COLORFIX

#endif
