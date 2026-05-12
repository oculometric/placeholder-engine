#pragma once
#include <common.h>
#include <queue>
#include <map>
#include <component.h>

/*=====================================================================================\
* Audio System Designed by Ryan Moakes, m015485n.                                      *
* Note: I AM NOT DOING RAYTRACED AUDIO, this is all you are getting out of me.         *
*=====================================================================================*/

// Foward Decarations for miniaudio types to avoid including the miniaudio header in this file, which is included in the .cpp file instead
struct ma_engine;
struct ma_sound;
struct ma_decoder;

namespace PEngine
{
	// Forward declarations to avoid circular dependencies
	class Engine;
	class AudioComponent;
	class Transform;

	/**
	 * @brief Struct used to store settings for an audio clip, which can be updated in the audio server and applied to all audio instances using the clip.
	 * @author Ryan Moakes
	 */
	struct AudioClipSettings
	{
		AudioClipSettings() = default;

		// Bool to indicate if the audio should loop when played.
		bool m_looping = false;

		// Bool to indicate if the audio is currently paused.
		bool m_paused = false;

		// Bool to indicate if the audio should play as soon as the audio component is updated once.
		bool m_playOnAwake = false;

		// Bool to indicate if the audio should stop playing, which is checked in the audio server and will remove the audio instance from the queue if true.
		bool m_stop = false;

		// Float used to increase/decrease the volume of a sound.
		float m_volumeMultipler = 1.0f;

		// Float used to increase/decrease the pitch of the sound.
		float m_pitchMultiplier = 1.0f;

		// Bool to indicate if the audio should be spatialised, which will apply 3D attenuation and panning based on the position of the audio and the listener.
		bool m_spatial = false;

		// The maximum distance for spatial attenuation, which is the distance at which the audio will be at its quietest. This is only applied if spatial is true.
		float m_maxDistance = 50.0f;

		// The position of the audio in world space, which is used for spatialisation. This is only applied if spatial is true.
		glm::vec3 m_position = { 0.f, 0.f, 0.f };
	};

	/**
	* @brief The Base level class to hold raw audio data and a pathway to the audio resource, as well as settings which can be applied to all instances of the clip.
	* Audio components hold a reference to an audioclip, and audio instances are created from audioclips and added to the audio server's queue for playing.
	* You can play an audio clip without a audio component by calling Play() on the clip, which creates an audio instance and adds it to the audio server's queue.
	* @author Ryan Moakes
	*/
	class AudioClip
	{
		friend class AudioComponent;
		DELETE_COPY_AND_MOVE(AudioClip);

	public: // Public Functions

		/**
		* @brief Creates a new AudioClip object and loads the raw audio data from the specified resource pathway.
		* This is statically called to create a new AudioClip, and the returned shared pointer can be stored and used to play the audio or set on audio components.
		* The audio clip settings are set to default values, which can be changed after initialization.
		* @param audioResourcePathway The string pathway to the audio resource, which is used to load the raw audio data for the clip.
		* This should be a valid pathway to an audio file in the resources.
		* @returns A shared pointer to the newly created AudioClip object.
		*/
		static std::shared_ptr<AudioClip> Init(const std::string& audioResourcePathway);

		/**
		* @brief Gets the raw audio data of the AudioClip (stored as a vector of uint8_t bytes).
		* @returns A reference to the vector containing the raw audio data.
		*/
		std::vector<uint8_t>& GetRawAudioData();

		/**
		* @brief Gets the resource pathway of the AudioClip, which is the string pathway used to load the audio data for the clip.
		* This is used by audio instances to identify which clip they were created from, and to update settings when necessary.
		* @returns Returns the resource pathway of the AudioClip.
		*/
		std::string GetSoundResourcePathway();

		/**
		* @brief Adds an audio instance created from this clip to the audio server's queue, which will play the audio according to the clip's settings.
		*/
		void Play();

		~AudioClip() = default;

	private: // Private Functions

		AudioClip() = default;

	public: // Public Member Variables

		// The settings for this audio clip, which can be updated and will be applied to all audio instances created from this clip.
		AudioClipSettings m_audioClipSettings;

	private: // Private Memeber Variables

		// The raw audio data for this clip, stored as a vector of bytes. This is loaded from the resource pathway when the clip is initialised.
		std::vector<uint8_t> m_rawAudioData;

		// The resource pathway for this audio clip, which is used to load the raw audio data and identify the clip for audio instances.
		std::string m_audioResourcePathway;

		// A weak pointer to itself, used to create audio instances from this clip without creating circular shared pointer references.
		std::weak_ptr<AudioClip> m_selfRef;
	};

	/**
	* @brief The audio component class, which can be added to entities to play audio in the world, this holds the 'world presence' of an audio clip.
	* It holds a reference to an audio clip, and can play, pause, stop, and update the clip's settings.
	* It also updates the clip's position based on the entity's transform, and can be set to play on awake.
	*
	* @author Ryan Moakes
	*/
	class AudioComponent : public Component
	{
		DELETE_COPY_AND_MOVE(AudioComponent);

	public: // Public Functions

		/**
		* @brief Plays the audio clip instance associated with this component, by adding an audio instance created from the clip to the audio server's queue.
		* Multiple calls to this function will create overlapping audio instances, so it should be used with caution. If you want to play the clip without overlapping,
		* you can check if the clip is already in the audio queue before calling this function.
		* You can also use the IsClipInAudioQueue() function to check if the clip is already playing before calling this function.
		*/
		void PlayAudioClipInstance();

		/**
		* @brief Pauses or unpauses the audio clip instance associated with this component, by updating the paused setting of the clip and marking it for update in the audio server.
		* If the clip is not in the audio queue, this function will do nothing.
		* @param pause A boolean value indicating whether to pause (true) or unpause (false) the audio clip instance.
		*/
		void Pause(bool pause);

		/**
		* @brief Returns whether the audio clip instance associated with this component is currently paused, by checking the paused setting of the clip.
		* If the clip is not in the audio queue, this function will return false.
		* @returns A boolean value indicating whether the audio clip instance is currently paused (true) or not (false).
		*/
		bool IsPaused();

		/**
		* @brief Sets the audio clip for this component, either by providing a resource pathway to load a new clip, or by providing a shared pointer to an existing clip.
		* @param audioResourcePathway The string pathway to the audio resource, which is used to load the raw audio data for the clip.
		* This should be a valid pathway to an audio file in the resources.
		*/
		void SetAudioClip(const std::string& audioResourcePathway);

		/**
		* @brief Sets the audio clip for this component, either by providing a resource pathway to load a new clip, or by providing a shared pointer to an existing clip.
		* @param audioClip A shared pointer to an existing AudioClip object, which will be used as the clip for this component.
		* This can be used to share clips between multiple components without loading the audio data multiple times.
		*/
		void SetAudioClip(std::shared_ptr<AudioClip> audioClip);

		/**
		* @brief Sets the spatialisation setting for the audio clip, which determines whether the audio will be spatialised based on its position and the listener's position.
		* @param spatial A boolean value indicating whether to enable (true) or disable (false) spatialisation for the audio clip.
		*/
		void Spatial(bool spatial);

		/**
		 * @brief Sets the maximum spatial distance for the audio clip, which is the distance at which the audio will be at its quietest when spatialised.
		 * This is only applied if spatialisation is enabled for the clip.
		 * @param maxDistance A float value indicating the maximum spatial distance for the audio clip.
		 */
		void SetMaxSpatialDistance(float maxDistance);

		/**
		 * @brief Returns the maximum spatial distance for the audio clip, which is the distance at which the audio will be at its quietest when spatialised.
		 * @returns A float value indicating the maximum spatial distance for the audio clip.
		 */
		float GetMaxSpatialDistance();

		/**
		 * @brief Returns whether spatialisation is enabled for the audio clip, which determines whether the audio will be spatialised based on its position and the listener's position.
		 * @returns A boolean value indicating whether spatialisation is enabled for the audio clip.
		 */
		bool IsSpatial();

		/**
		 * @brief Sets the looping setting for the audio clip, which determines whether the audio will loop when played.
		 * @param loop A boolean value indicating whether to enable (true) or disable (false) looping for the audio clip.
		 */
		void Loop(bool loop);

		/**
		 * @brief Returns whether looping is enabled for the audio clip, which determines whether the audio will loop when played.
		 * @returns A boolean value indicating whether looping is enabled for the audio clip, (true) if looping is enabled & (false) if looping is disabled.
		 */
		bool IsLooping();

		/**
		 * @brief Sets the volume multiplier for the audio clip, which is a float value that increases or decreases the volume of the audio when played.
		 * @param multiplier A float value indicating the volume multiplier for the audio clip.
		 */
		void SetVolumeMultipler(float multiplier);

		/**
		 * @brief Returns the volume multiplier for the audio clip, which is a float value that indicates the current volume level of the audio when played.
		 * @returns A float value indicating the volume multiplier for the audio clip.
		 */
		float GetVolumeMultipler();


		/**
		 * @brief Sets the pitch multiplier for the audio clip, which is a float value that increases or decreases the pitch of the audio when played.
		 * @param pitchMultiplier A float value indicating the pitch multiplier for the audio clip.
		 */
		void SetPitchMultipler(float pitchMultiplier);

		/**
		 * @brief Returns the pitch multiplier for the audio clip, which is a float value that indicates the current pitch level of the audio when played.
		 * @returns A float value indicating the pitch multiplier for the audio clip.
		 */
		float GetPitchMultipler();

		/**
		 * @brief Returns whether the audio clip instance associated with this component is currently in the audio server's queue,
		 * which indicates that it is currently playing or paused.
		 * @returns A boolean value indicating whether the audio clip instance is in the audio server's queue, (true) if it is in the queue & (false) if it is not.
		 */
		bool IsClipInAudioQueue();

		/**
		 * @brief Stops the audio clip instance associated with this component, by updating the stop setting of the clip and marking it for update in the audio server.
		 * This will cause the audio server to remove the audio instance from the queue on the next update cycle.
		 * If the clip is not in the audio queue, this function will do nothing.
		 */
		void Stop();

		/**
		 * @brief Toggles whether the audio clip instance associated with this component should play on awake, by updating the playOnAwake setting of the clip.
		 * This will cause the audio clip to play automatically when the component is updated for the first time, if play on awake is enabled.
		 * @param playonawake A boolean value indicating whether to enable (true) or disable (false) play on awake for the audio clip.
		 */
		void PlayOnAwake(bool playonawake);

		//Defaulted Constructor and Destructor.
		AudioComponent() = default;
		~AudioComponent() = default;

	private: // Private Functions

		/**
		 * @brief Checks if the audio clip associated with this component is valid (i.e. not a nullptr), and logs a warning if it is not.
		 * @returns A boolean value indicating whether the audio clip is valid (true) or not (false).
		 */
		bool CheckValidAudioClip();

		/**
		 * @brief Updates the audio component, which checks if the clip should play on awake and plays it if necessary,
		 * and also updates the clip's position based on the entity's transform if spatialisation is enabled.
		 * @param deltaTime The time that has passed since the last update, which can be used for time-based updates if necessary.
		 */
		void Update(float deltaTime) override;

		/**
		 * @brief Marks the audio clip associated with this component for update in the audio server, by adding it to the audio server's update vector.
		 * This is called whenever a setting of the clip is changed, to ensure that the audio server applies the updated settings to all audio instances using the clip.
		 */
		void MarkClipForUpdate();

	private: // Private Member Variables

		// A shared pointer to the audio clip associated with this component, which holds the raw audio data and settings for the clip.
		std::shared_ptr<AudioClip> m_audioClip;
	};

	/**
	* @brief The audio instance class, which represents a single instance of an audio clip being played in the world.
	* This Class manages the lifetime of the miniaudio sound and decoder objects for the audio instance,
	* and applies settings such as spatialisation, volume, and pitch to the sound.
	*
	* Like most of the audio class it has to share some duplicated functions and data with the audio component and audio clip classes.
	* Most of these functions have to snipe the instance out of the audio server queue to apply the necessary changes, which is not ideal but it is what it is.
	* @author Ryan Moakes
	*/
	class AudioInstance
	{
		DELETE_COPY_AND_MOVE(AudioInstance);

	public: // Public Functions

		/**
		 * @brief Creates a new AudioInstance object from the given AudioClip,
		 * which initializes the miniaudio sound and decoder objects for the instance based on the raw audio data and settings of the clip.
		 * @param audioclip A shared pointer to the AudioClip object from which to create the audio instance. This clip provides the raw audio data and settings for the instance.
		 */
		static std::shared_ptr<AudioInstance> CreateAudioInstance(std::shared_ptr<AudioClip> audioclip);

		/**
		 * @brief Gets the miniaudio sound object for this audio instance, which is used to play the audio and apply settings such as spatialisation and looping.
		 * @returns A pointer to the ma_sound object for this audio instance.
		 */
		ma_sound* GetSound();

		/**
		 * @brief Gets the miniaudio decoder object for this audio instance, which is used to decode the raw audio data from the clip and provide it to the sound object.
		 * @returns A pointer to the ma_decoder object for this audio instance.
		 */
		ma_decoder* GetDecoder();

		/**
		 * @brief Gets the resource pathway for the audio clip associated with this instance.
		 * @returns A string representing the resource pathway for the audio clip.
		 */
		std::string GetSoundResourcePathway();

		/**
		 * @brief Gets the position of the audio instance in world space.
		 * @returns A glm::vec3 representing the position of the audio instance.
		 */
		glm::vec3 GetPosition();

		/**
		 * @brief Sets the position of the audio instance in world space.
		 * @param position A glm::vec3 representing the new position of the audio instance.
		 */
		void SetPosition(glm::vec3 position);

		/**
		 * @brief Gets the maximum distance for spatial attenuation of the audio instance.
		 * @returns A float representing the maximum distance for spatial attenuation.
		 */
		float GetMaxDistance();

		/**
		 *@brief Sets the maximum distance for spatial attenuation of the audio instance,
		 * which is the distance at which the audio will be at its quietest when spatialised.
		 *@param maxDistance A float value indicating the maximum distance for spatial attenuation of the audio instance.
		 */
		void SetMaxDistance(float maxDistance);

		/**
		 * @brief Updates the spatialisation settings for the audio instance.
		 * @param update A boolean indicating whether to toggle the spatialisation settings (turn it off/on).
		 * @param newPosition A glm::vec3 representing the new position of the audio instance.
		 */
		void UpdateSpatialisation(bool update, glm::vec3 newPosition);

		/**
		 * @brief Sets the paused state of the audio instance, which determines whether the audio is currently paused or playing.
		 * @param paused A boolean value indicating whether to pause (true) or unpause (false) the audio instance.
		 */
		void SetPaused(bool paused);

		/**
		 *@brief Sets the volume multiplier for the audio instance, which is a float value that increases or decreases the volume of the audio when played.
		 *@param volumeMultiplier A float value indicating the volume multiplier for the audio instance. 1.0 for no change, less than 1.0 to decrease volume, and greater than 1.0 to increase volume.
		 */
		void SetVolumeMultipler(float volumeMultiplier);

		/**
		 * @brief Gets the volume multiplier for the audio instance, which is a float value that indicates the current volume level of the audio when played.
		 * @returns A float value indicating the volume multiplier for the audio instance.
		 */
		float GetVolumeMultipler();

		/**
		 * @brief Sets the pitch multiplier for the audio instance, which is a float value that increases or decreases the pitch of the audio when played.
		 * @param pitchMultiplier A float value indicating the pitch multiplier for the audio instance.
		 */
		void SetPitchMultipler(float pitchMultiplier);

		/**
		 * @brief Gets the pitch multiplier for the audio instance, which is a float value that indicates the current pitch level of the audio when played.
		 * @returns A float value indicating the pitch multiplier for the audio instance.
		 */
		float GetPitchMultipler();

		//Defaulted Constructor.
		AudioInstance() = default;

		// The destructor for the audio instance, which uninitializes the miniaudio sound and decoder objects for the instance to free up resources when the instance is destroyed.
		~AudioInstance();

	private: // Private Member Variables

		// A bool to determine if the MA_SOUND variable has been initialised, which is important to avoid calling miniaudio functions on an uninitialised sound.
		bool m_soundInit;

		// A bool to determine if the MA_DECODER variable has been initialised, which is important to avoid calling miniaudio functions on an uninitialised decoder.
		bool m_decoderInit;

		// The position of the audio instance in world space, which is used for spatialisation.
		// This is only applied if spatialisation is enabled for the clip.
		glm::vec3 m_position;

		// The maximum distance for spatial attenuation, which is the distance at which the audio will be at its quietest.
		// This is only applied if spatialisation is enabled for the clip.
		float m_maxDistance;

		// The volume multiplier for the audio instance, which is a float value that increases or decreases the volume of the audio when played.
		// This is applied on top of the master engine volume and any spatial attenuation.
		float m_volumeMultiplier;

		// The pitch multiplier for the audio instance, which is a float value that increases or decreases the pitch of the audio when played.
		float m_pitchMultiplier;

		// The miniaudio sound object for this audio instance, which is used to play the audio and apply settings such as spatialisation and looping.
		ma_sound* m_sound;

		// The miniaudio decoder object for this audio instance, which is used to decode the raw audio data from the clip and provide it to the sound object.
		ma_decoder* m_decoder;

		// The resource pathway for the audio clip associated with this instance, which is used to identify which clip this instance was created from and to update settings when necessary.
		std::string m_audioResourcePathway;
	};

	/**
	* @brief The main audio server class, which manages the audio engine and the queue of audio instances that are currently playing in the world.
	* This class is responsible for initializing the audio engine, loading audio clips, and updating the audio instances each frame.
	* It's the main class responsible for playing audio in the engine, and provides functions for creating audio instances, getting default engine sounds, and updating audio settings.
	* @author Ryan Moakes
	*/
	class AudioServer
	{
		// Forward / Friend Declarations
		friend class Engine;
		friend class AudioInstance;
		friend class Scene;

	public: // Public Enums
		/**
		* @brief An enum to identify the default engine sounds, which can be accessed and played through the audio server.
		* @author Ryan Moakes
		*/
		enum EngineDevelopmentSounds
		{
			End,
			Fullscreen,
			GizmoPick,
			LightSelect,
			LightDeselect,
			ObjectSelect,
			ObjectDeselect,
			ResetCamera,
			Start,
			Teleport
		};

	public: // Public Functions

		/**
		 * @brief Creates a new audio instance from the given audio clip and adds it to the audio queue.
		 * @param audioClip A shared pointer to the audio clip to create an instance from.
		 */
		static void CreateInstanceAndAddToAudioQueue(std::shared_ptr<AudioClip> audioClip);

		/**
		 * @brief Gets the default engine sound for the given sound enum value.
		 * @param sound The enum value representing the default engine sound to retrieve.
		 * @returns A shared pointer to the audio clip associated with the default engine sound.
		 */
		static std::shared_ptr<AudioClip> GetDefaultEngineSound(EngineDevelopmentSounds sound);

		/**
		 * @brief Adds a new audio clip settings update to the vector.
		 * It uses the pair to find and update the settings for the audio instances using the clip with the matching string key.
		 * Using this info it can snipe the audio instances using the clip out of the audio queue and apply the updated settings to them.
		 * @param stringKeyandSettings A pair containing the string key and the audio clip settings to add.
		 */
		static void AddToAudioClipSettingsUpdateVector(std::pair < std:: string,AudioClipSettings* > stringKeyandSettings);

		/**
		 * @brief Checks if the given audio clip is currently in the audio instance queue.
		 * @param audioClip A shared pointer to the audio clip to check for.
		 * @returns True if the audio clip is in the queue, false otherwise.
		 */
		static bool IsAudioInstanceInQueue(std::shared_ptr<AudioClip> audioClip);

		/**
		 * @brief Sets the master engine volume for all audio instances, clamped 0.0 to 1.0.
		 * @param masterEngineVolume The new master engine volume to set.
		 */
		static void SetMasterEngineVolume(float masterEngineVolume);

		/**
		 * @brief Gets the master engine volume for all audio instances.
		 * @returns The current master engine volume, clamped 0.0 to 1.0.
		 */
		static float GetMasterEngineVolume();

		/**
		 * @brief Gets a map of all default engine sounds, it's kinda dumb but sure.
		 * @returns A map of string keys to engine sound enum values.
		 */
		static std::unordered_map<std::string, EngineDevelopmentSounds> GetSoundMap();

	private: // Private Functions
		DELETE_COPY_AND_MOVE(AudioServer);

		/**
		 * @brief Initializes the audio server and its components.
		 * @returns True if initialization was successful, false otherwise.
		 */
		static bool Init();

		/**
		 * @brief Loads the default engine audio clips.
		 * @returns True if loading was successful, false otherwise.
		 */
		static bool LoadDefaultEngineAudio();

		/**
		 * @brief Updates the audio server queue/ currently playing sounds.
		 * @param cameraTransform A pointer to the camera transform to use for audio spatialissation.
		 */
		static void Update(Transform* cameraTransform);

		/**
		 * @brief Resets the audio queue and stops all currently playing sounds.
		 * Called when changing scenes to ensure that no audio instances from the previous scene continue playing in the new scene.
		 */
		static void ResetAudioQueue();

		/**
		 * @brief Destroys the audio server and releases its resources.
		 */
		static void Destroy();

		/**
		 * @brief Gets the singleton instance of the audio server.
		 * @returns A pointer to the audio server instance.
		 */
		static AudioServer* GetInstance();

		/**
		 * @brief Gets the miniaudio engine object for the audio server, which is used to play audio and manage audio resources.
		 * @returns A pointer to the miniaudio engine object.
		 */
		ma_engine* GetAudioEngine();

		// Defaulted Constructor and Destructor.
		AudioServer() = default;
		~AudioServer() = default;

	private: // Private Member Variables

		// A vector of all audio instances that are currently playing in the world,
		// this is referred to as the audio queue, but really it's just a vector of audio instances
		// that the audio server updates each frame and removes from when they are finished playing.
		std::vector<std::shared_ptr<AudioInstance>> m_audioInstanceVector;

		// A vector of audio clip settings that need to be updated in the audio server, which is added to whenever a setting of an audio clip is changed.
		std::unordered_map< std::string,AudioClipSettings*> m_audioClipSettingsUpdateVector;

		// The position of the listener in world space, which is used for spatialisation.
		glm::vec3 m_listenerPosition;

		// A map of the default engine audio clips, which can be accessed and played through the audio server using the EngineDevelopmentSounds enum as a key.
		std::map<EngineDevelopmentSounds,std::shared_ptr<AudioClip>> m_defaultAudioClips;

		// The miniaudio engine object for the audio server, which is used to play audio and manage audio resources.
		ma_engine* m_audioEngine;

		// The master engine volume for all audio instances, which is a float value that increases or decreases the volume of all audio when played.
		float m_masterEngineVolume = 1.0f;

		// A map of string keys to engine sound enum values, which is used to access the default engine sounds through the audio server.
		 const std::unordered_map<std::string, AudioServer::EngineDevelopmentSounds> m_soundMap =
			{
			    {"Default Engine Sound: Start", AudioServer::Start},
				{"Default Engine Sound: End", AudioServer::End},
				{"Default Engine Sound: Fullscreen", AudioServer::Fullscreen},
				{"Default Engine Sound: Gizmo Pick", AudioServer::GizmoPick},
				{"Default Engine Sound: Light Select", AudioServer::LightSelect},
				{"Default Engine Sound: Light Deselect", AudioServer::LightDeselect},
				{"Default Engine Sound: Object Select", AudioServer::ObjectSelect},
				{"Default Engine Sound: Object Deselect", AudioServer::ObjectDeselect},
				{"Default Engine Sound: Reset Camera", AudioServer::ResetCamera},
				{"Default Engine Sound: Teleport", AudioServer::Teleport}
			};

	};
}