#pragma once

// This file acts as a whole-engine include shortcut. It acts
// as an easy way for the *game* to pull in the entire engine
// in one include. It should *not* be used by any files within
// the engine, otherwise we may end up with circular includes
// or excessive build times.

#include <graphics.h>
#include <logger.h>
#include <input.h>
#include <filesystem.h>
#include <engine.h>
#include <scene.h>
#include <entity.h>
#include <component.h>
#include <renderable_components.h>
#include <physics_components.h>
#include <physics.h>
#include <timer.h>
#include <audio.h>
#include <ui_element.h>
#include <eventmanager.h>
#include <application.h>
#include <imgui/imgui.h>