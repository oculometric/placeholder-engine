<style>
    t { color: #3aebc4ff }
    b { font-weight: inherit; color: #548efaff }
    y { color: #e6ffabff }
    g { color: #b3b3b3ff }
    struct {color: rgb(43, 255, 0)}
    enum {color: rgb(0, 255, 136)}
    macro{color: rgb(255, 0, 255)}
    type{color: rgb(255, 174, 0)}
    function{color: rgb(250, 100, 0)}
    public {color:rgb(143, 252, 176)}
    private {color:rgb(0, 75, 22)}
</style>

# <b>namespace</b>: PEngine; <b>class</b>: <t>AudioClip</t>, <t>AudioComponent</t>, <t>AudioInstance</t>, <t>AudioServer</t>; <b>struct</b>: <struct>AudioClipSettings</struct>; <b>enum</b>: <enum>EngineDevelopmentSounds</enum>;

> Section Owner: Ryan Moakes, m015485n@student.staffs.ac.uk | First Created: 20/03/2026 Last Updated: 12/05/2026.

## Overview

The four audio class's manage the audio playback for the entire engine and is built using the header only library **MiniAudio**. Each one are exposed to the user (game developer) in various levels:

- The **Audio Server** is the main audio engine component which handles the general overview of each playing sound. It creates and pushes back audio instances to a queue and updates those **Audio Instances** on the fly if their properties change whilst they are being played.

- The **Audio Component** is the main user interface of how audio and sound is played within the engine, the user sets the audio components **Audio Clip** to the pathway of the audio resource and then toggles the settings they want that audio to have. It can then be played or removed from the audio queue at anytime. It is part of (and inherits from) the engines entity component system and can be attached to entities. By being attached to a entity it also allows the audio component to get its position in the world, which is useful for 3D attenuation and spatialisation.

- The **Audio Clip** is the main data holder of the raw sound data itself, the audio clip and its settings struct are pushed back to the audio server where a instance of that audio is made.

- The **Audio Instance** is a class that manages the lifetime of the audio inside the audio servers queue. It holds miniaudio's structs (which have a terrible lifetime management problem) and is deleted when the sound is stopped. It is created by the audio server when a audio clip and audio clip settings pair are requested to be played.

## Class Definition

|Class|Meaning|
|-|-|
|<t>Audio Server</t> <b>Class</b>|Manages the audio playback for the engine, pushes back audio into a queue and updates it on the fly.|
|<t>Audio Component</t> <b>Class</b>|Front-end facing class part of the entity component system, used by a game programmer to play and modify audio sound effects.|
|<t>Audio Clip</t> <b>Class</b>|The raw container class for the audio files.|
|<t>Audio Instance</t> <b>Class</b>|Created and destroyed by the audio server, manages the lifetime of miniaudio structs.|

## Structs & Enums

|Structs & Enums|Meaning|
|-|-|
|<b>Struct</b> <struct>AudioClipSettings</struct>|Contains the various settings used to modify audio before and after it begins playing, think loopin, play, pause etc.|
|<b>Enum</b> <enum>EngineDevelopmentSounds</enum>|A enum to quickly access default engine sounds used for development purposes. May be useful if no sound has been created for the game.|

## Functions

### Audio Server

|<public>Public</public> <t>Audio Server</t> Functions|Job|
|-|-|
|<type>static void</type> <function>CreateInstanceAndAddToAudioQueue</function>(<type>std::shared_ptr</type> <t>Audio Clip</t> audioClip)|Creates a new audio instance from the given audio clip and adds it to the audio queue.|
|<type>static <type>std::shared_ptr</type> <t>Audio Clip</t> </type> <function>GetDefaultEngineSound</function>(<enum>EngineDevelopmentSounds</enum> sound)|Gets the default engine sound for the given sound enum value.|
|<type>static void</type> <function>AddToAudioClipSettingsUpdateVector</function>(<type> std::pair -std:: string</type>, <struct>AudioClipSettings*</struct>- stringKeyandSettings)|Adds a new audio clip settings update to the vector.|
|<type>static bool</type> <function>IsAudioInstanceInQueue</function>(<type>std::shared_ptr</type> <t>Audio Clip</t> audioClip)|Checks if the given audio clip is currently in the audio instance queue.|
|<type>static void</type> <function>SetMasterEngineVolume</function>(</type> float </type>)|Sets the master engine volume for all audio instances, clamped 0.0 to 1.0.|
|<type>static float</type> <function>GetMasterEngineVolume</function>()|Gets the master engine volume for all audio instances.|
|<type>static <type>std::unordered_map-std::string,</type> <enum>EngineDevelopmentSounds</enum>- <function>GetSoundMap</function>()|Gets a map of all default engine sounds.|


|<private>Private</private> <t>Audio Server</t> Functions|Job|
|-|-|
|<type>static bool</type> <function>Init</function>()|Initialises the audio server and its components.|
|<type>static bool</type> <function>LoadDefaultEngineAudio</function>()|Loads the default engine audio clips.|
|<type>static void</type> <function>Update</function>(<type>Transform*</type> cameraTransform)|Updates the audio server queue/ currently playing sounds.|
|<type>static void</type> <function>ResetAudioQueue</function>()|Resets the audio queue and stops all currently playing sounds.|
|<type>static void</type> <function>Destroy</function>()|Destroys the audio server and releases its resources.|
|<type>static AudioServer*</type> <function>GetInstance</function>()|Gets the singleton instance of the audio server.|
|<type>ma_engine*</type> <function>GetAudioEngine</function>()|Gets the miniaudio engine object for the audio server, which is used to play audio and manage audio resources.|

### Audio Component

|<public>Public</public> <t>Audio Component</t> Functions|Job|
|-|-|
|<type>void</type> <function>PlayAudioClipInstance</function>()| Plays the audio clip instance associated with this component, by adding an audio instance created from the clip to the audio server's queue.Multiple calls to this function will create overlapping audio instances, so it should be used with caution. If you want to play the clip without overlapping, you can check if the clip is already in the audio queue before calling this function.|
|<type>void</type> <function>Pause</function>(<type>bool</type> pause)|Pauses or unpauses the audio clip instance associated with this component,by updating the paused setting of the clip and marking it for update in the audio server.|
|<type>bool</type> <function>IsPaused</function>()|Returns whether the audio clip instance associated with this component is currently paused, by checking the paused setting of the clip.|
|<type>void</type> <function>SetAudioClip</function>(<type>const std::string&</type>audioResourcePathway)|Sets the audio clip for this component, either by providing a resource pathway to load a new clip, or by providing a shared pointer to an existing clip.|
|<type>void</type> <function>SetAudioClip</function>(<type>std::shared_ptr</type> <t>Audio Clip</t> audioClip)|Sets the audio clip for this component, either by providing a resource pathway to load a new clip, or by providing a shared pointer to an existing clip.|
|<type>void</type> <function>Spatial</function>(<type>bool</type> spatial)|Sets the spatialisation setting for the audio clip, which determines whether the audio will be spatialised based on its position and the listener's position.|
|<type>void</type> <function>SetMaxSpatialDistance</function>(<type>float</type> maxDistance)|Sets the maximum spatial distance for the audio clip, which is the distance at which the audio will be at its quietest when spatialised.|
|<type>float</type> <function>GetMaxSpatialDistance</function>()|Returns the maximum spatial distance for the audio clip, which is the distance at which the audio will be at its quietest when spatialised.|
|<type>bool</type> <function>IsSpatial</function>()|Returns whether spatialisation is enabled for the audio clip, which determines whether the audio will be spatialised based on its position and the listener's position.|
|<type>void</type> <function>Loop</function>(<type>bool</type> loop)|Sets the looping setting for the audio clip, which determines whether the audio will loop when played.|
|<type>bool</type> <function>IsLooping</function>()|Returns whether looping is enabled for the audio clip, which determines whether the audio will loop when played.|
|<type>void</type> <function>SetVolumeMultipler</function>(<type>float</type> multiplier)|Sets the volume multiplier for the audio clip, which is a float value that increases or decreases the volume of the audio when played.|
|<type>float</type> <function>GetVolumeMultipler</function>()|Returns the volume multiplier for the audio clip, which is a float value that indicates the current volume level of the audio when played.|
|<type>void</type> <function>SetPitchMultipler</function>(<type>float</type> pitchMultiplier)|Sets the pitch multiplier for the audio clip, which is a float value that increases or decreases the pitch of the audio when played.|
|<type>float</type> <function>GetPitchMultipler</function>()|Returns the pitch multiplier for the audio clip, which is a float value that indicates the current pitch level of the audio when played.|
|<type>bool</type> <function>IsClipInAudioQueue</function>()|Returns whether the audio clip instance associated with this component is currently in the audio server's queue, which indicates that it is currently playing or paused.|
|<type>void</type> <function>Stop</function>()|Stops the audio clip instance associated with this component, by updating the stop setting of the clip and marking it for update in the audio server.|
|<type>void</type> <function>PlayOnAwake</function>(<type>bool</type> playonawake)|Toggles whether the audio clip instance associated with this component should play on awake, by updating the playOnAwake setting of the clip.|


|<private>Private</private> <t>Audio Component</t> Functions|Job|
|-|-|
|<type>bool</type> <function>CheckValidAudioClip</function>()|Checks if the audio clip associated with this component is valid (i.e. not a nullptr), and logs a warning if it is not.|
|<type>void</type> <function>Update</function>(<type>float</type> deltaTime)|Updates the audio component, which checks if the clip should play on awake and plays it if necessary, and also updates the clip's position based on the entity's transform if spatialisation is enabled.|
|<type>void</type> <function>MarkClipForUpdate</function>()|Marks the audio clip associated with this component for update in the audio server, by adding it to the audio server's update vector.|

### Audio Clip

|<public>Public</public> <t>Audio Clip</t> Functions|Job|
|-|-|
|<type>static <type>std::shared_ptr</type> <t>Audio Clip</t></type> <function>Init</function>(<type>const std::string&</type> audioResourcePathway)|Creates a new AudioClip object and loads the raw audio data from the specified resource pathway.|
|<type>std::vector<uint8_t>&</type> <function>GetRawAudioData</function>()|Gets the raw audio data of the AudioClip (stored as a vector of uint8_t bytes).|
|<type>std::string</type> <function>GetSoundResourcePathway</function>()|Gets the resource pathway of the AudioClip, which is the string pathway used to load the audio data for the clip.|
|<type>void</type> <function>Play</function>()|Adds an audio instance created from this clip to the audio server's queue, which will play the audio according to the clip's settings.|

### Audio Instance

|<public>Public</public> <t>Audio Instance</t> Functions|Job|
|-|-|
|<type>static <type>std::shared_ptr</type> <t>Audio Instance</t></type> <function>CreateAudioInstance</function>(<type>std::shared_ptr</type> <t>Audio Clip</t> audioclip)|Creates a new AudioInstance object from the given AudioClip, which initializes the miniaudio sound and decoder objects for the instance based on the raw audio data and settings of the clip.|
|<type>ma_sound*</type> <function>GetSound</function>()|Gets the miniaudio sound object for this audio instance, which is used to play the audio and apply settings such as spatialisation and looping.|
|<type>ma_decoder*</type> <function>GetDecoder</function>()|Gets the miniaudio decoder object for this audio instance, which is used to decode the raw audio data from the clip and provide it to the sound object.|
|<type>std::string</type> <function>GetSoundResourcePathway</function>()|Gets the resource pathway for the audio clip associated with this instance.|
|<type>glm::vec3</type> <function>GetPosition</function>()|Gets the position of the audio instance in world space.|
|<type>void</type> <function>SetPosition</function>(<type>glm::vec3</type> position)|Sets the position of the audio instance in world space.|
|<type>float</type> <function>GetMaxDistance</function>()|Gets the maximum distance for spatial attenuation of the audio instance.|
|<type>void</type> <function>SetMaxDistance</function>(<type>float</type> maxDistance)|Sets the maximum distance for spatial attenuation of the audio instance, which is the distance at which the audio will be at its quietest when spatialised.|
|<type>void</type> <function>UpdateSpatialisation</function>(<type>bool</type> update, <type>glm::vec3</type> newPosition)|Updates the spatialisation settings for the audio instance.|
|<type>void</type> <function>SetPaused</function>(<type>bool</type> paused)|Sets the paused state of the audio instance, which determines whether the audio is currently paused or playing.|
|<type>void</type> <function>SetVolumeMultipler</function>(<type>float</type> volumeMultiplier)|Sets the volume multiplier for the audio instance, which is a float value that increases or decreases the volume of the audio when played.|
|<type>float</type> <function>GetVolumeMultipler</function>()|Gets the volume multiplier for the audio instance, which is a float value that indicates the current volume level of the audio when played.|
|<type>void</type> <function>SetPitchMultipler</function>(<type>float</type> pitchMultiplier)|Sets the pitch multiplier for the audio instance, which is a float value that increases or decreases the pitch of the audio when played.|
|<type>float</type> <function>GetPitchMultipler</function>()|Gets the pitch multiplier for the audio instance, which is a float value that indicates the current pitch level of the audio when played.|


## Code Examples/Samples

See Below for a code snippet on how to use the audio component and the audio server:

### AudioComponent Usage

```c++
AudioComponent* audioComponent = audioCube->GetComponent<AudioComponent>();
audioComponent->SetAudioClip("audio/sfx/pickup.wav"); // Point to the audio resource here!

//Set Audio clip settings
audioComponent->Spatial(true);
audioComponent->SetMaxSpatialDistance(25.0f);
audioComponent->Loop(false);
audioComponent->SetVolumeMultipler(0.9f);
audioComponent->SetPitchMultipler(1.1f);
audioComponent->PlayOnAwake(true);

if (!audioComponent->IsClipInAudioQueue()) // Check to see if its in the queue
{
  audioComponent.PlayAudioClipInstance();
}
```

### Audio Server Usage

```c++
bool Engine::InitEngineComponents()
{
	if (GetInstance() == nullptr)
	{
		std::cout << "Failed to create engine instance!" << '\n';
		return false;
	}

	if (!AudioServer::Init())
	{
		return false; // You decide if you want to continue with the rest of the load, Here I stopped the engine init if the audio server does not load.
	}

  // More Init Code...
}
```

```c++
void Engine::GeneralUpdate()
{
	UpdateDeltaTime();

	AudioServer::Update(Scene::GetCurrentScene()->GetSceneCameraTransform()); // You have to pass in the scene camera transform for the listener postion if you want to use spatial 3D audio.

	m_application->Update();

	m_application->LateUpdate();

// More Update Code...
}
```



## Macros

|Macro Name|Definition|
|-|-|
|<macro>DELETE_COPY_AND_MOVE (</macro>name<macro>)</macro>|Macro used for deleting copy/move constructors/operators. Should be applied in all classes which are intended to be handled exclusively as pointers.|

## Audio Class Structure Diagram

See below for a basic structure diagram that lists the different layers and where the audio system is used at which layer. Miniaudio remains the backend of the audio framework but is heavily abstracted. On the front end, all the user has to worry about is the audio component which gives them access to all the Miniaudio features in a ECS without having to manage the lifetime of the Miniaudio objects.

<p align="center">
  <img src="Audio Class Structure Diagram.png" alt="Diagram of the Audio Class" width="600">
</p>

## Revisions/Updates

All updates, revisions and bug fixes to component go here

|Revision|Description|
|-|-|
|\[14.03.26] Started Audio Classes|Started testing with integrating miniaudio but found some difficulty scaling it up.|
|\[17.03.26] Global Sound Clip Playing|Got a global sound clip system set up to allow other developers instant feedback when testing.|
|\[23.03.26] First True Audio System Pass|First pass at fixing the audio system, figuring out how to manage miniaudio objects and lifetimes.|
|\[31.03.26] Spatial Audio|Working out how to 3D spatial audio with miniaudio, got a rough implementation, might switch to my own version.|
|\[10.04.26] Audio System Polish|Finally figured out all lifetimes of miniaudio assets, now just to add additional features!|
|\[13.04.26] Volume and Pitch Multipliers|Additional Audio Filters such as volume and pitch to give the developer more power in engine, also saves a bunch of time in audacity.|
|\[15.04.26] Master Volume Slider|A master volume slider was brought to my attention as we need it for the options menu, gives more power to the player.|

## Reflective Writings

Reflecting on the audio system architecture, I would approach this design quite differently with the benefit of hindsight and more time. The system, while functional, suffers from poor architectural decisions that have taught me some knowledge on building scalable game engine systems.

The initial decision to use **MiniAudio**[^1] was from prior experience with the library on a smaller project. However, this choice did not scale well in a full game engine context. The library itself provides good low-level audio functionality and good documentation[^1][^2], but the abstraction layer I built around it became apprent. The core issue lies in how miniaudio's object lifetime management is handled—the library has (in my opinion) poor lifetime semantics, which I encapsulated in the AudioInstance class, but this created coupling issues throughout the system.

A more robust approach would have involved researching established game engine audio architecture patterns before implementation. As Gregory outlines in *Game Engine Architecture*[^4], audio systems require careful consideration of entity-component interaction, resource management, and real-time update constraints. The AudioClip, AudioComponent, AudioInstance, and AudioServer layers I designed do follow some of these principles, and I am proud of the separation of concerns in the AudioServer and AudioComponent interfaces; they provide clean front-end APIs. However, the AudioClipSettings struct-based system for managing audio properties is quite poor and leads to significant code duplication across the system.

A unique sound identifier system would have eliminated much of this redundancy. Rather than using shared pointers and resource pathway strings to track audio clips, a centralized ID-based system would have reduced the complexity of settings management and instance tracking. The current approach requires multiple lookups and string comparisons, which is inefficient for a real-time system.

 Understanding the pitfalls of miniaudio's design has made me more cautious when adopting third-party libraries into critical engine systems. The abundance of duplicate code across clip settings management is a clear indicator that the abstraction is wrongly created. Had I spent more time doing pre-implementation research I would have closely followed established game engine architecture principles[^4], combined with more study of audio programming fundamentals[^3], these architectural issues could have been prevented.

Despite these shortcomings, the system successfully delivers spatial 3D audio, volume and pitch controls, and lifecycle management. The foundation is solid enough to build upon, but a full redesign incorporating a identifier system and cleaner settings architecture would be the right choice for future iterations.

## Relevant Sources

List of sources/materials used:

[^1]: [Miniaudio Documentation](https://miniaud.io/docs/manual/index.html)
[^2]: [Miniaudio Breakdown Video](https://www.youtube.com/watch?v=XIye2LeLLUc)
[^3]: Boulanger, R. and Lazzarini, V., 2010. The audio programming book. the MIT Press.
[^4]: Gregory, Jason. Game engine architecture. AK Peters/CRC Press, 2018.