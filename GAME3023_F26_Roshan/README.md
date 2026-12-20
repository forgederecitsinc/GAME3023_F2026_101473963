LIVEWIRE - GAME3023 TERM PROJECT

LiveWire is a top-down electrical substation arena game built in Unreal Engine 5.8 for GAME3023 Unreal Engine Development. In the game, you navigate a hazard-filled substation, find shape-matched batteries, power laser cylinders to light up transformer bushings, avoid AI drones and battery thieves, and activate the main Power Generator to restore power and win.


PROJECT INFORMATION

- Project Title: LiveWire (GAME3023_F26_Roshan)
- Course: GAME3023 Unreal Engine Development
- Engine Version: Unreal Engine 5.8
- Made by: Roshan Christy R (Individual Project)
- Opponent Mode: AI-Controlled Opponents (Enemy Drones and Battery Thieves)
- Default Map: /Game/ThirdPerson/Lvl_ThirdPerson


YOUTUBE VIDEOS

- Devlog Playlist: https://youtube.com/playlist?list=PLTrp4MPfDxnU&si=yTCVesVuADo6oicV
- Why This UE5 Generator Checks Every Bushing: https://youtu.be/jF_931LlJDE?si=LdeBOBmDTWgw-FnL
- How My UE5 Battery Thief AI & Spawner Works: https://youtu.be/nYRkJrJ3fxQ?si=9PRh8dxyty-_tqPf
- How My UE5 Drone Cover Detection Works (And 2 AI Code Bugs): https://youtu.be/b0eTFGpO-CM
- How the Tesla Tower Win Condition Works in UE5: https://youtu.be/8HVP7N5MQJY
- Playtesting My Stealth Puzzle Game End-to-End in UE5: https://youtu.be/wvPmhfetThQ


HOW TO LAUNCH AND PLAY

From Unreal Editor
1. Open GAME3023_F26_Roshan.uproject in Unreal Engine 5.8.
2. If prompted to rebuild modules, allow the editor to compile GAME3023_F26_Roshan.
3. The startup map /Game/ThirdPerson/Lvl_ThirdPerson loads automatically.
4. Press Play to start.

From Packaged Build (when packaged)
1. Extract the packaged build folder.
2. Run the executable (GAME3023_F26_Roshan.app on macOS).


CONTROLS

- Move: W, A, S, D, Arrow Keys, or Left Stick
- Look / Aim: Mouse or Right Stick
- Interact / Socket Battery / Activate Generator (Hold): E or Gamepad Face Button Left (Square / X)
- Drop Carried Battery: R, Q, or Gamepad Face Button Right (Circle / B)

Note: Jumping is intentionally disabled to fit the top-down arena design.


GAMEPLAY LOOP

1. Collect and Match Batteries
Find battery capsules around the arena and match their shape (Cube, Sphere, Cone, or Cylinder) to the matching Power Cylinder. Press E to pick up a battery and E again near a Power Cylinder to insert it.

2. Power Laser Targets and Transformer Bushings
Inserting the right battery powers up the cylinder's laser beam. When the beam hits its target, the linked transformer bushing lights up.

3. Avoid Hazards and AI Opponents
- Enemy Drones patrol overhead, track you with a spotlight, shoot laser projectiles, and dive to latch onto you if you do not break line of sight before the 5-second escape timer runs out.
- Battery Thieves patrol the arena, steal working batteries out of cylinders (with a 10-second removal timer) to hide them at drop spots, or chase you down if they touch you.
- Grid Lasers and Cylinder Beams are environmental hazards that deal damage if you walk into them.

4. Health, Lives, and Respawn
You have 100 HP and 3 Lives shown on the HUD. Losing all your health costs 1 life and respawns you back at the start point while resetting pursuing enemies. Losing all 3 lives ends the match (Game Over).

5. Win Condition
Once all transformer bushings are lit, the main Power Generator unlocks. Hold E at the generator for 2.5 seconds to activate it and win.


WHAT EACH AI AND SYSTEM CHECKS

1. Enemy Drone (EnemyDrone)
- Player in Spotlight: Checks if the player is inside its spotlight cone and close enough to spot.
- Cover Above Player & Line of Sight: Runs two line traces (one straight up above the player and one from the drone's light to the player) to check if a roof or object is blocking the view.
- Blocking Collisions: Ignores itself and the player in those traces, while still checking walls, roofs, and dropped batteries on the ground.
- Escape Timer & Latching: Checks how long the player stays spotted; if the player does not hide in time, the drone dives to latch onto them.
- Laser Projectiles: Shoots drone laser particles that use overlap collision to detect and damage the player.

2. Battery Thief (EnemyBatteryThief)
- Powered Cylinders: Looks for Power Cylinders that currently have a battery inside so it can go steal it.
- Player Touch / Proximity: Checks if the player gets too close or touches it, and switches to chasing the player if that happens.
- Floor & Walls on NavMesh: Uses line traces against static world geometry to check the ground and walls when picking spots to patrol or hide stolen batteries.

3. Power Cylinders (RedPowerCylinder)
- Battery Shape Match: Checks if the battery the player is holding matches the cylinder's shape (Cube, Sphere, Cone, or Cylinder).
- Interaction Sight & Laser Hit: Checks line of sight when the player tries to interact, and shoots a laser toward its linked LaserTarget to light up the matching transformer bushing (while also damaging the player if they step into the beam).

4. Grid Lasers (GridLaser)
- Player Overlap: Uses a trigger box to check if the player walks into or stays inside the laser beam and applies damage.

5. Power Generator (PowerGenerator)
- Lit Bushings: Checks if all required transformer bushings (or all bushings in the level if none are assigned) are lit up before unlocking.
- Player Hold Interaction: Checks if the player is alive, in range, and holds E for the full activation time to win.

6. Player (GAME3023_F26_RoshanCharacter)
- Nearby Interactables: Uses a sphere overlap check around the player (ignoring the player and any carried battery) to find the closest battery, Power Cylinder, or Power Generator and show the right interaction prompt.
- Carried Battery Slot: Checks if the player is already holding a battery before letting them pick up a new one, and checks if a battery is held when pressing R or Q to drop it.
- Health, Lives, and Respawn: Checks current health and remaining lives when taking damage; if health hits 0, it removes 1 life and respawns the player at the start (or ends the game if no lives are left), while blocking actions if the player is dead.


KNOWN LIMITATIONS

1. Player Combat: Right now the player relies on movement, evasion, and objective play rather than having a dedicated weapon or attack to fight enemies directly.
2. Win / Game Over Feedback: Win and Game Over states currently use on-screen status messages and quit after a short delay on Game Over rather than a full end-of-match menu screen.
3. Art Style: The arena uses blockout geometry and simple materials rather than final production art assets.
4. Packaged Build: A standalone packaged release build still needs to be generated and tested for final submission.
5. Scene Lighting: The level only uses the Directional Light and the Enemy Drone spotlights right now, with no extra Spot Lights, Rect Lights, or Point Lights placed around the map.


KNOWN ISSUES

1. Bushing Activation Feedback: The player cannot see the transformer bushings lighting up. I added an option to play a sound on activation, but the player still has no clear way to tell what the sound means.
2. Win Condition Bushing Assignment: Right now, the win condition checks for assigned required bushings, and if none are assigned, it checks all bushings in the level instead. It needs to be an explicit either-or option because one bushing is only there as a tutorial for the player and should not count toward winning.
3. Drone Line-of-Sight Exploit (Headwall): The player can hide under a small piece of headwall to break line of sight and escape from Enemy Drones, even though the drone should still be able to see them there. I plan to remove this headwall piece.
4. Drone Projectile Aiming Offset: Enemy Drone laser projectiles shoot at a slightly slanted angle when the player is running, which makes them miss or look off target. This needs to be fixed by either increasing the projectile speed or aiming the line trace directly at the player.
5. Battery Thief Speed and Patrol Loops: The Battery Thief moves fairly slowly and stays in too small an area. When it hits an object, it stops, turns, and often runs into another nearby object in a loop, keeping it stuck in one zone instead of moving around the rest of the NavMesh.
6. Player Damage Balance: Current damage values feel too forgiving, making it easy to win especially with 3 lives. Making the damage harsher would give the game better challenge.


RESOLVED ISSUES

1. Battery Thief Multi-Spawn Overlap and Height: Spawning two Battery Thieves at the exact same spot caused collider issues, and the spawn height was a bit too low so they collided with the floor mat. Fixed by adding a spawn delay between thieves at each location and raising the spawn point slightly above the mat.
2. Battery-to-Cylinder ID-Matching Errors: Entering IDs manually for batteries and Power Cylinders could easily break things if a designer made a spelling mistake. Switched to a 4-shape enum (Cube, Sphere, Cone, Cylinder) with a dropdown list so there are no typing errors.
3. Unnecessary Hold-to-Socket Interaction: Attaching a battery to a Power Cylinder used to require holding the interact key because I originally planned for an enemy to attack the player while socketing. After dropping that idea, holding no longer made sense, so I changed it to snap right in on press.
4. Battery Thief Wall-Climbing and Center Structure Access: Battery Thieves used to walk up walls and follow the player up the stairs onto the center structure. I lowered the NavMesh bounds to ground level so thieves stay on the floor and cannot patrol or chase onto the center structure, giving the player a bit of breathing room from thieves while still being watched by drones.
5. Enemy Drone Cover Check and Speed Tuning: Removed the carried-battery ignore check from IsPawnHidingUnderCover (EnemyDrone.cpp) since picking up a battery already turns off its collision (SetAttachmentCollisionEnabled(false) in BatteryCapsule.cpp), so it cannot block the line trace anyway. Also lowered Enemy Drone MovementSpeed from 450.0f to 350.0f (EnemyDrone.h).
6. Redundant Drone Laser Particle Check: In IsPawnHidingUnderCover (EnemyDrone.cpp), both the overhead and sight line-trace checks were filtering out drone laser particles even though those particles only use overlap collision and have no blocking mesh collision, so the line trace can never hit them anyway. Commented out those particle checks while keeping the battery check since dropped batteries on the ground still have collision.
7. Battery Thief Walking Through Walls & Stealing Tutorial Battery: The thief used to walk through walls (no wall check on movement and a straight-line fallback when cylinders weren't on the NavMesh) and could steal the tutorial battery. Fixed by adding wall collision checks in FollowCurrentNavPath (EnemyBatteryThief.cpp), removing the straight-line fallback, and adding a bCanBeStolenByThief toggle to skip tutorial cylinders.
8. Bushing Stays Lit After Battery Is Stolen: After a thief stole a battery, the linked bushing stayed lit and still let the player win because SetLitUp (TransformerBushing.cpp) returned early when bStayLitOnceActivated was enabled. Fixed by letting SetLitUp turn the bushing back off whenever the laser stops hitting it.


AI AND EXTERNAL RESOURCE DISCLOSURE

Google Antigravity was used to assist with writing, debugging, and organizing the C++ code for this project (including player health and respawn, AI enemy behaviors, interactive battery/cylinder/generator mechanics, and HUD widgets). All AI-assisted code was reviewed, integrated, and tested in Unreal Engine 5.8. The project is built on top of the Unreal Engine 5.8 Third Person template using standard engine modules and plugins (AIModule, UMG, EnhancedInput, ModelingToolsEditorMode).


DEVELOPMENT LOG

2026-10-05 - Project Kickoff and Initial Setup
- Set up the Unreal Engine 5.8 project repository with Git LFS and .gitignore.
- Cleaned up default template assets and set up the initial level workspace.

2026-10-13 - First Gameplay Foundations
- Created the first C++ classes for the Power Cylinders and set up their Blueprints.

2026-11-01 to 2026-11-02 - Core Battery and Cylinder Loop
- Redesigned the substation arena layout.
- Added battery pickup, carry, and drop (R/Q) mechanics.
- Built battery-to-cylinder socketing and matching logic, plus isometric camera settings.

2026-11-05 - Level Design, Camera, and Input Polish
- Added blockout materials, draft arena layout, and camera framing.
- Organized project assets and added gamepad support.

2026-11-06 - Laser Targets, Bushings, Health, and Audio
- Disabled jumping to fit the top-down arena design and expanded laser placements.
- Added laser targets and transformer bushings with neon lighting and linked activation.
- Added interaction prompts, player health/damage/death handling, and background music.

2026-11-07 - AI Opponents, Health HUD, and Polish
- Added the player health HUD with a dynamic color bar and burn damage on cylinder lasers.
- Implemented the Enemy Drone AI with laser projectiles and the Battery Thief AI with wave/replacement spawning.
- Added hold-to-interact progress UI and updated level placements.

2026-11-08 - Thief Loop, Grid Lasers, and Arena Organization
- Added the Battery Thief removal timer HUD and completed the thief's battery-stealing and drop-off loop.
- Added Grid Laser hazards, NavMesh navigation, drone danger avoidance, and enemy reset on player respawn.
- Organized World Outliner folders and fixed map-check warnings.

2026-11-15 to 2026-11-16 - Lives System and Refactoring
- Cleaned up old blockout leftovers and added comments to the C++ code.
- Added the 3-lives system and heart icons to the player HUD.
- Tuned Grid Laser damage, drone hover/rotation, tutorial text, and UI widgets.

2026-11-17 to 2026-11-28 - Shape-Matching Refactor and Balance
- Switched from ID-matching to 4-shape matching (Cube, Sphere, Cone, Cylinder) and simplified laser-to-bushing linking.
- Improved cylinder laser hit detection and balanced drone/laser damage.
- Cleaned up unused Blueprints and materials.

2026-12-04 to 2026-12-05 - Balance and Cleanup
- Refactored battery and utility helpers, removed unused assets, and adjusted gameplay balance values.

2026-12-17 - Win Condition, Spawning Fix, and Final Level Updates
- Added the Power Generator win condition once all transformer bushings are lit.
- Fixed delayed/replacement Battery Thief spawning and chase behavior.
- Exposed key variables for easier level tuning and organized materials.

2026-12-19 - Enemy Drone Cover Check and Speed Tuning
- Removed the carried-battery ignore check in IsPawnHidingUnderCover (EnemyDrone.cpp) because carried batteries already have collision disabled in BatteryCapsule.cpp.
- Lowered Enemy Drone MovementSpeed from 450.0f to 350.0f (EnemyDrone.h).
