# **PEngine - A Cross-Platform Game Engine**

<p align="center">
  <img src="Placeholder Logo.png" width="1000">
</p>

PEngine is a cross-platform game engine that supports Linux, Windows, SteamOS, and Meta Quest 2.

It was made in a little over nine weeks by a team of eight.

## Demo's:
Open the top level directory and build with CMake, something like visual studio or visual studio code will do this automatically. 

When built, the demo's will appear in the newly made 'out' folder, navigate down the file pathway until you find the three demo's to test. They are '2D Game' 'Demo' and our main demo 'Jetball'. All of our demo's have steamworks API functionality, open steam and and try open the steamoverlay!

##### Steamworks Note:
Controller Input seems to stop working if steam is open in the background, to fix this either close steam or open the demo via steam by adding it as a non-steam game; then enable steam input (the controller icon next the to settings cogwheel).

#### JetBall:
This is our main project! With a custom UI Toolkit, replayable game loop and full 3D physics and collision. Drive around! Hit the ball! JETBALL!

#### 2D Game:
This is our networking and 2D physics showcase. To test open up two versions of this demo, in the console, for one type 'h' for host and for the other type 'j' for join.
When prompted type in the default feedback ip address '127.0.0.1'. Use 'A' to move left, 'D' to move right and 'Space' to jump. Hit the ball around!

#### Demo:
This is our default demo testing scene. Not much to see here, just a default demo scene with a debug fly camera.

## Building

### Windows:
1. Load Visual Studio (or any other IDE).
2. Select 'x64 Release' and build.
3. Then look in the 'out' folder generated for the built demo's.


### Linux:
1. Load Visual Studio Code (or any other IDE).
2. Select 'x64 Release (Linux)'.
3. Then look in the 'out' folder generated for the built demo's.

### Steamdeck:
1. Boot into the linux desktop mode.
2. Pull the latest linux release from github.
3. Extract the folder.
4. Add the executable as a non steam game (select all files to see the exe).
5. Add the same directory as the working directory.
6. Boot into game mode.
7. Find either 'Demo' or 'Jetball' (the 2DGame Demo will not work).
8. Enable steam input (the controller icon next to the settings cogwheel)
9. Load the game.

#### Bug Note:
If you experience a black screen when loading the demo, open the steam overlay with the 'Steam' button then press it again to close the overlay.

### Meta Quest 2:
1. On Windows (you might be able to do it on linux but like you would have better luck ripping your eyes out) open steamvr.
2. Then open the meta quest link app.
3. Inside the headset, connect to the pc via the meta quest link app.
4. Load Visual Studio (or any other IDE).
5. Select 'XR Release' and build.
6. Check that you are in the steamvr lounge area.
7. Then look into the 'out' folder and find the built demo.
8. Run the demo and put on the meta quest 2.

## Known Issues:

- Steamdeck Demo's start with a black screen, can be resolved by toggling the steam overlay.
- Jetball Audio does not work on the Steamdeck, use the 'Demo' demo to hear working steamdeck audio.
- Jetball Pause does not pause anything.
- Steam sometimes steals controller input when open in the background, to resolve this open the demo through steam with steam input enabled or just close steam entirely.

## The Team:

[Kieran Battistella](https://github.com/kbattistella)

[Kal Ansah](https://github.com/Kaladania)

[Kyle Edwards](https://github.com/bobbobson21)

[Ryan Moakes](https://github.com/ZWolferZ)

[Taiga Hookey](https://github.com/TaigaFish)

[Luke Coulson](https://github.com/LukeCoulson)

[Cassette Costen](https://cassette.graphics/)

[Reece Maclachlan](https://github.com/Lordtriakis)