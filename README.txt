Legacy OpenGL Bikini Bottom - Collider Debug Rendering

Files in this patch:
- include/physics/DebugRenderer.h
- src/physics/DebugRenderer.cpp
- include/objects/City.h
- src/objects/City.cpp
- src/main.cpp

Installation:
1. Extract the archive into the project root, preserving the folder structure.
2. Allow the three existing files (City.h, City.cpp, main.cpp) to be replaced.
3. Reconfigure/rebuild the CMake project.

Controls:
- Press F3 to toggle collider debug rendering.
- Press F3 again to hide it.

Visualization:
- Red/orange wireframes: environment collision proxies.
- Cyan/blue wireframes: walkable ground/platform collision proxies.
- Yellow wireframe: player capsule (only in FirstPerson/ThirdPerson modes).

The renderer draws the actual world-space geometry returned by each collider's
calculateWorldGeometry() method. AABB, OBB, sphere, and capsule geometry are
supported. Disabled colliders are skipped. Debug rendering does not alter
collision state or physics behavior.
