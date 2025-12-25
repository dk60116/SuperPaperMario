#pragma once

#pragma warning(disable : 4251)

#include <d3d9.h>
#include <d3dx9.h>
#include <array>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <algorithm>
#include <functional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <ctime>
#include <fstream>
using namespace std;

#include <physx/PxPhysics.h>
#include <physx/PxPhysicsAPI.h>

using namespace physx;

#include <thread>
#include <io.h>
#include <iostream>
#include "fmod.hpp"
//#include "inc/fmod_errors.h"

#pragma comment (lib, "fmod_vc.lib")

#include "Engine_Enum.h"
#include "Engine_Macro.h"
#include "Engine_Struct.h"
#include "Engine_Typedef.h"
#include "Engine_Function.h"

#ifdef _DEBUG

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#ifndef DBG_NEW 

#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ ) 
#define new DBG_NEW 

#endif
#endif


using namespace Engine;


