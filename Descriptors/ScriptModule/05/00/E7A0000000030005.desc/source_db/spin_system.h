#pragma once

// Lesson 3 - a small script. A system is the code: every frame of Play it runs once for each entity that has all the components its
// operator() asks for - here a Transform and a Spinner - and turns and floats it. Change the numbers below, press Play: the editor builds
// the module again and the new code runs.
#include "spin_components.h"

namespace lesson
{
    struct spin_system : xecs::system::instance
    {
        constexpr static auto typedef_v = xecs::system::type::update{ .m_pName = "Lesson Spinner" };

        void operator()(xlioncore::transform& T, spinner& S) noexcept
        {
            const auto* pGame = xlioncore::game::From(getGameMgr());
            if (!pGame) return;
            const float Dt = pGame->m_Time.m_DeltaTime;            // seconds since the last frame (game time: the speed slider changes it)

            if (S.m_Time == 0.0f) S.m_BaseY = T.m_Position.m_Y;   // the first frame: remember where it started
            S.m_Time += Dt;

            const auto Turn = xmath::fquat::fromAxisAngle(xmath::fvec3(0.0f, 1.0f, 0.0f), xmath::radian{ S.m_DegreesPerSecond * Dt * 0.01745329f });
            T.setRotation(Turn * T.m_Rotation);
            T.setPositionY(S.m_BaseY + S.m_BobHeight * std::sin(S.m_Time * S.m_BobsPerSecond * 6.2831853f));
        }
    };
    XSCRIPT_REGISTER_SYSTEM(spin_system)
}
