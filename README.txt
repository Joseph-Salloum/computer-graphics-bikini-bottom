GameObject deep-copy compatibility fix

Copy these files into the matching locations in your project, replacing the existing files:
- include/physics/Collider.h
- include/physics/AABBCollider.h
- include/physics/SphereCollider.h
- include/physics/OBBCollider.h
- include/physics/CapsuleCollider.h
- include/objects/GameObject.h
- src/objects/GameObject.cpp

Reason:
GameObject owns its Collider through unique_ptr. Deleting GameObject's copy operations broke existing scene code that stores Door, RectWindow, and Car objects by value and copies vectors of them. This patch restores value-copy semantics safely by adding a virtual clone() operation to Collider and deep-copying each object's collider.

Each copied GameObject receives an independent collider instance; copies do not share collider state.
The existing move constructor and move assignment remain available.
