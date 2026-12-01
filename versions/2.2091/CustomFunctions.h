/*
    CustomFunctions.h is a real file seen on RobTop's twitch stream in his
    Visual Studio explorer. These are my guesses as to what's in it (probably completely wrong).
*/

#pragma once

#include "cocos2d.h"

// Used only in LevelEditorLayer.
static bool isDefaultHSV(cocos2d::ccHSVValue& hsv)
{
    return hsv.h == 0.0f
        && hsv.s == 1.0f
        && hsv.v == 1.0f
        && !hsv.absoluteSaturation
        && !hsv.absoluteBrightness;
}

float Slerp2D(float fromAngle, float toAngle, float t)
{
    float halfFrom = fromAngle * 0.5f;
    float halfTo = toAngle   * 0.5f;

    float cosFrom = cosf(halfFrom);
    float sinFrom = sinf(halfFrom);
    float cosTo = cosf(halfTo);
    float sinTo = sinf(halfTo);

    float cosOmega = (sinTo * sinFrom) + (cosTo * cosFrom);

    if (cosOmega < 0.0f)
    {
        cosOmega = -cosOmega;
        sinTo = -sinTo;
        cosTo = -cosTo;
    }

    float coeff0 = 1.0f - t;
    float coeff1 = t;

    if ((1.0f - cosOmega) > 0.0001f)
    {
        float omega    = acosf(cosOmega);
        float sinOmega = sinf(omega);
        coeff0 = sinf((1.0f - t) * omega) / sinOmega;
        coeff1 = sinf(t * omega) / sinOmega;
    }

    double halfResult = atan2((sinFrom * coeff0) + (coeff1 * sinTo), (cosFrom * coeff0) + (coeff1 * cosTo));

    return (float)(halfResult + halfResult);
}
