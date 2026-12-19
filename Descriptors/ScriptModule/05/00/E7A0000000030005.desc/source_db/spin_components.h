#pragma once

// Lesson 3 - a small script. A component is data: the Spinner below is what you add to an entity (Inspector: Add Component, category
// "Lesson") and the numbers you can change. It does nothing by itself; the system in spin_system.h reads it and moves the entity.
#include "plugins/xscript_module.plugin/source/Runtime/xscript_registration.h"
#include "dependencies/xLIONCore/src/transform/xlioncore_transform.h"
#include "dependencies/xLIONCore/src/game/xlioncore_game.h"
#include <cmath>

// The system below changes the engine's Transform, which the engine registered (not this module): say so.
XSCRIPT_USES_COMPONENT(xlioncore::transform)

namespace lesson
{
    struct spinner
    {
        constexpr static auto typedef_v = xecs::component::type::data{ .m_pName = "Spinner" };

        float m_DegreesPerSecond = 90.0f;      // how fast it turns about the up axis (try 360)
        float m_BobHeight        = 0.25f;      // how far it floats up and down, in meters (try 1)
        float m_BobsPerSecond    = 0.5f;       // how often it does (try 2)

        float m_Time             = 0.0f;       // the system's: seconds since Play
        float m_BaseY            = 0.0f;       // the system's: the height it started at

        XPROPERTY_DEF
        ( "Spinner", spinner
        , obj_member<"DegreesPerSecond", &spinner::m_DegreesPerSecond>
        , obj_member<"BobHeight",        &spinner::m_BobHeight>
        , obj_member<"BobsPerSecond",    &spinner::m_BobsPerSecond>
        , obj_member<"Time",             &spinner::m_Time,  member_flags<xproperty::flags::DONT_SHOW>>
        , obj_member<"BaseY",            &spinner::m_BaseY, member_flags<xproperty::flags::DONT_SHOW>>
        )
    };
    XSCRIPT_REGISTER_COMPONENT(spinner, "Lesson", 300)
}
