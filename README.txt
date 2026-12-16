TAIGA   /   THE LONELY WHITE
0.6   /   Iron Line - Winter Light   |   Windows x64

Open Taiga.exe to play. The artwork and sound effects are built into the
executable. No installer or separate asset folder is required.

STARTING AN EXPEDITION
New Game uses the first available slot. When all three slots are full, choose
one to replace and confirm. Continue resumes the latest save, or starts your
first game. Load Game lets you choose a slot.

Progress saves every 30 seconds of simulation time and when you leave a live
expedition. Esc opens the pause menu for a manual save. Reloading restores
the survivor, camp, inventory, harvested resources, train and Kai. Pending
walks and unfinished jobs are canceled. Wildlife starts at its home locations.
Saves and settings are stored in %LOCALAPPDATA%\Taiga\RailsBelow.

FIELD CONTROLS
Click the ground to walk, or click a resource to walk over and collect it.
Aim near the base of a pine to chop it. Right-click cancels the current job.
Use the mouse wheel or the + and - buttons to zoom. F11 toggles fullscreen.
The buttons below the clock pause time or run at 1x, 2x, 4x and 8x speed.
The clock shows elapsed minutes and seconds in the current day.

C opens crafting, I opens inventory, J opens the journal, B builds and M opens
the field map. Rotate with Q and E. V resets the camera to north.
The seven numbered shortcuts match the bottom bar from left
to right. Use 1 to craft, 2 to eat, 3 to light or tend the fire, 4 to drink,
5 to build, 6 for inventory and 7 for the map. Click Kai's portrait to feed
him one ration. Open panels pause the simulation. Esc backs out or pauses.

SETTINGS
Click Settings from the title or the gear on the right edge of the field.
Click or drag the dials and sliders. Use Space to change the weather preview,
R to restore defaults and Enter to apply and save changes. Esc returns without
applying uncommitted changes. Test Sound in Audio sends a tone to the Windows
default playback device. Check the Windows volume mixer if it is silent.

SURVIVAL
The blizzard starts at 3:40. Finish a cabin and survive until dawn at 6:00.
The log lean-to at camp has an open front and reduces wind chill. Walk
through the opening. A completed cabin gives full warmth. The walls and roof
stay visible and a blue silhouette marks Arthur when the view is obstructed.
Collect 3 wood and 2 stone for a foundation. Press B and click a dry clearing.
Walls need another 3 wood and 2 stone. The roof needs 2 wood. Press B again
for each stage. A new campfire costs 2 wood. Tend a burning fire with 1 wood.
Choose Continue Exploring after dawn to keep playing.

Whiteout increases cold, hunger and thirst drain by 42 percent. Cold Start
begins without a fire or rations, with half warmth. Settings apply to both.

RAILWAY, RIVER AND MINE
Click a clear point on the map to walk there. Routes to the opposite bank use
the timber bridge south of camp. Click water to fill the flask from the bank.
The forest station is northwest of camp. Click a platform to call the train
or board it when present. T walks to the parked train and boards it directly.
Use the rail panel or tap W to increase the throttle and S to reduce it.
There are three speed settings. X brakes to a stop. W resumes the journey.
Step Off is available at the starting platform before departure. The train
stops automatically at the other platform and you step out.

F sends a freight train from the forest for up to 6 iron. If the train is at
the mine, F first calls it back empty. Freight reserves real ore, loads for
9 seconds, then returns. Press F again to walk over and collect the shipment.
You can gather or build while it runs. The train cannot board passengers on
freight duty. Freight, throttle, ore and delivery progress are saved.

At the mine, click the timber shaft entrance. Three seams hold 12 iron each.
Click a seam or use its panel button to mine 2 iron. The iron pickaxe raises
this to 4 and the reinforced pick speeds up the job. Freight and hand mining
share the same 36 iron. Surface ore deposits are independent.
Click the blue pool to refill from shore.
Use the ladder or Walk to Ladder to return with your supplies.
Iron is found near camp. Craft an iron pickaxe to mine gold and diamonds.
Gold makes a lantern. Diamonds and iron make a faster reinforced pickaxe.

SOUND
Boot contacts use different sounds on packed snow, timber and stone.
Footsteps, chopping, mining, tools, fire and train sounds are synthesized
and varied at runtime. Sound-Preview.wav contains snow, wood, chopping,
gravel, mining, the cab door, rail joints and braking.

BUILD AND TEST FROM SOURCE
Use Visual Studio with the C++ desktop workload and CMake.
  cmake -S . -B build -A x64
  cmake --build build --config Release
  ctest --test-dir build -C Release --output-on-failure

The Windows executable uses OpenGL, GDI+, Shell32, Shlwapi and WinMM.
--test checks the gameplay simulation and PCM mixer. --check-ui exercises
the rendered controls and temporary save files without using your saves.
--audio-check plays a Windows test tone. Exit code 0 indicates a completed
buffer, 5 an unavailable device and 6 a timeout. This cannot verify audibility.
--title, --settings, --preview, --camp, --rail, --shaft, --storm and --bridge
each write a screenshot named view.ppm in the working directory.

ART
The supplied Taiga concepts are used for the title, settings and interface.
The trees, log shelters, survivor and wildlife are 3D models. Snow builds
up in sculpted layers on branches, rocks, roofs and riverbanks. Use the
mouse wheel to see the fur, cloth and timber details. Q and E turn the view.

On compatible graphics drivers the game adds real-time cast shadows, contact
shading and warm light from the campfire and lantern. A simpler lighting
path is available on systems without the required OpenGL features.
--herd, --door, --hut and --turn capture additional close and rotated views.
