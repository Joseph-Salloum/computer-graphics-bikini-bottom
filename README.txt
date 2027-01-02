Dynamic AABB collision-response patch

Apply these files from the project root, preserving the include/ and src/ directory structure:

- include/physics/CollisionManager.h
- src/physics/CollisionManager.cpp
- src/physics/PhysicsWorld.cpp

This patch connects PhysicsWorld to CollisionManager for dynamic bodies whose enabled collider
produces AABBGeometry. Their movement is resolved against registered static and kinematic AABB
colliders. Movement is subdivided into small steps and resolved one axis at a time, allowing
basic sliding along obstacles. Velocity on a blocked axis is cleared, so gravity does not keep
accelerating a body into the supporting surface.

Important integration requirements:
1. The rocket must have an AABBCollider.
2. The rocket must be registered with both PhysicsWorld and CollisionManager.
3. The launch pad must have an AABBCollider and be registered with CollisionManager.
4. Keep unregister calls before the registered GameObjects are destroyed.

Limitations of this milestone:
- Dynamic AABB vs static/kinematic AABB only.
- Dynamic-vs-dynamic collision response is not implemented.
- Capsule, sphere, and OBB dynamic-body response is not implemented.
- Restitution, friction, angular motion, and continuous collision detection are deferred.

CMake uses source globbing in this project. If necessary, re-run CMake configure after replacing
these files, then build normally.
