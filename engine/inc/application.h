#pragma once

namespace PEngine
{

/**
 * Base class providing overridable functions for the engine to call as appropriate. Developers should
 * inherit from this and maintain all of their game code, resources, and references within the
 * scope/context of their subclass.
 *
 * The type of their subclass should be passed as the template argument to `Engine::Run`.
 *
 * Child classes MUST override the destructor in order to destruct their resources properly.
 *
 * @author Cassette Costen
 */
class Application
{
public:
    virtual ~Application() {};

    /**
     * @brief Called shortly after instantiation upon `Engine::Run`.
     */
    virtual void Awake() {};

    /**
     * @brief Called once per frame, after the input has been polled.
     */
    virtual void Update() {};
    /**
     * @brief Called once per frame, after `Update` function has been called.
     */
    virtual void LateUpdate() {};
    /**
     * @brief Called once per physics update.
     */
    virtual void FixedUpdate() {};

	/**
     * @brief Called when the application is quitting, before all the resources are released.
     */
	virtual void OnQuit() {};

    /**
     * @brief Called once per frame to render debug ImGui UI.
     */
    virtual void ImGuiDebugDraw() {};

};

}